/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024. All rights reserved.
 * Description: Interfaces of worker
 * Author: Huawei OS Kernel Lab
 * Create: Fri Oct 18 15:50:00 2024
 */

#include <sched.h>
#include <string.h>
#include <hongmeng/errno.h>
#include <libhmelf/vsymbol.h>
#ifdef PAC_FWCFI_SYSSERVICE
#include <lib/pac.h>
#endif
#include <lib/trace/tracepoint.h>
#include <libhmwq/trace_list.h>
#include <libhmlog/hmlog.h>
#include <libhmlog/hmlog_ratelimit.h>
#include <libhmwq/workqueue.h>
#include <libhmsrv_sys/hm_thread.h>
#include <libhmsrv_sys/hm_proc_affinity.h>
#include <libhmsrv_sys/hm_futex.h>
#include <libhmsrv_sys/hm_timer.h>
#include <libhmsrv_sys/hm_sysctrl.h>
#include <libsysif/sysmgr/api.h>
#include <libhmsrv_sys/hm_thread.h>
#include <libhmlog/hmlog_ratelimit.h>
#include <libhmsrv_sys/hm_dump.h>
#include <hmkernel/compiler.h>
#include <hmsysmgr/dumpstack.h>
#include "worker_manager.h"
#include "worker.h"

#define WG_TABLE_BUCKET_SIZE 32
#define WG_TABLE_ELEMENT_MAX 256

#define WORKER_NAME_LEN 16

#define WORKER_STATUS_DESTROY  0x1U
/* Indicates that the worker is selected by worker_group_wakeup_worker, so that
 * the worker can't free by idle timedout */
#define WORKER_STATUS_WAKED 0x2U

/* Indicates that worker is idle timedout */
#define WORKER_STATUS_TIMEDOUT 0x4U

#define DEFAULT_ILDE_TIMEDOUT (300U)

#define DEFAULT_HANDLE_TIMEDOUT (120U)

#define DEFAULT_WORK_TIMEDOUT (20U)

static unsigned int g_idle_timed_out = DEFAULT_ILDE_TIMEDOUT;

/* Timeout for workgroup assignments */
static unsigned int handle_timed_out = DEFAULT_HANDLE_TIMEDOUT;

/* Timeout for worker to process tasks */
static unsigned int work_timed_out = DEFAULT_WORK_TIMEDOUT;

static pid_t pid = 0;

#define WORKER_KEPT_ALIVE 2
static unsigned int g_worker_kept_alive[WORKER_KEPT_ALIVE] = {0, 0};
static int config_cpu_nr = -1;

struct worker_group_table_s {
	bool inited;
	struct easy_htable table;
	struct raw_rwlock rwlock;
	struct dlist_node wg_head;
};

static struct worker_group_table_s worker_group_table = {
	.table.ht = RBT_HTABLE_INITIALIZER,
	.table.node_off = 0UL,
	.table.key_off = 0UL,
	.rwlock = RAW_RWLOCK_INITIALIZER(worker_group_table.rwlock),
	.inited = false,
	.wg_head = DLIST_HEAD_INIT(worker_group_table.wg_head),
};

struct worker_thread_sched_s {
	unsigned int sched_policy;
	unsigned int sched_priority;
};

static struct easy_htable *wg_table(void)
{
	return &worker_group_table.table;
}

static struct raw_rwlock *wg_table_rwlock(void)
{
	return &worker_group_table.rwlock;
}

static inline uint64_t wg_hash(worker_group_attr_u *attr)
{
	return attr->key;
}

static inline bool wg_table_is_inited(void)
{
	return worker_group_table.inited;
}

static int wg_table_init(void)
{
	int ret = E_HM_OK;
	raw_rwlock_wrlock(wg_table_rwlock());
	if (!wg_table_is_inited()) {
		ret = easy_htable_init(wg_table(), malloc,
			WG_TABLE_BUCKET_SIZE, WG_TABLE_ELEMENT_MAX,
			offsetof(struct worker_group_s, attr.key), offsetof(struct worker_group_s, hash_node));
		if (ret == E_HM_OK) {
			worker_group_table.inited = true;
			pid = hm_getpid();
		} else {
			hm_error("init wg table failed ret=%s\n", hmstrerror(ret));
		}
	}
	raw_rwlock_unlock(wg_table_rwlock());
	return ret;
}

int worker_group_cpu_nr_of(void)
{
	if (config_cpu_nr == -1) {
		unsigned long nr_cpu = -1;
		int ret = hm_sysctrl_read_conf(__SYSCONF_REGISTER_CPU, &nr_cpu,
						sizeof(nr_cpu));
		if (ret < 0) {
			hm_info_ratelimited("read cpu num ret=%s\n", hmstrerror(ret));
		} else {
			config_cpu_nr = (int)nr_cpu;
		}
	}
	return config_cpu_nr;
}

static void workqueue_update_time(__u64 *time)
{
	struct timespec cur_time;

	NOFAIL(hm_clock_gettime(CLOCK_MONOTONIC, &cur_time));
	NOFAIL(timespec_to_values(&cur_time, time));
}

static inline bool worker_test_flag(struct worker_s *worker, unsigned int flag)
{
	RAW_MUTEX_GUARD(_, &worker->mutex);
	return ((worker->flags & flag) != 0U);
}

static inline void worker_set_flag(struct worker_s *worker, unsigned int flag)
{
	RAW_MUTEX_GUARD(_, &worker->mutex);
	worker->flags |= flag;
}

static inline void worker_clear_flag(struct worker_s *worker, unsigned int flag)
{
	RAW_MUTEX_GUARD(_, &worker->mutex);
	worker->flags &= (~flag);
}

static inline bool worker_group_test_flag(struct worker_group_s *wg, unsigned int flag)
{
	RAW_MUTEX_GUARD(_, &wg->mutex);
	return ((wg->flags & flag) != 0U);
}

static inline void worker_group_set_flag(struct worker_group_s *wg, unsigned int flag)
{
	RAW_MUTEX_GUARD(_, &wg->mutex);
	wg->flags |= flag;
}

static inline void worker_group_clear_flag(struct worker_group_s *wg, unsigned int flag)
{
	RAW_MUTEX_GUARD(_, &wg->mutex);
	wg->flags &= (~flag);
}

static void wg_table_remove_no_lock(struct worker_group_s *wg, uint64_t key)
{
	if (worker_group_test_flag(wg, WORKER_GROUP_IN_TABLE)) {
		int ret = easy_htable_remove_u64(wg_table(), key, &wg->hash_node);
		BUG_ON(ret != E_HM_OK);
		worker_group_clear_flag(wg, WORKER_GROUP_IN_TABLE);
	}
}

static void wg_table_remove(struct worker_group_s *wg)
{
	raw_rwlock_wrlock(wg_table_rwlock());
	dlist_delete(&wg->wg_node);
	wg_table_remove_no_lock(wg, wg->attr.key);
	raw_rwlock_unlock(wg_table_rwlock());
}

static int wg_table_insert_no_lock(struct worker_group_s *wg, uint64_t key)
{
	int ret = easy_htable_insert_u64(wg_table(), key, &wg->hash_node);
	if (ret == E_HM_OK) {
		worker_group_set_flag(wg, WORKER_GROUP_IN_TABLE);
	}
	dlist_insert(&worker_group_table.wg_head, &wg->wg_node);

	return ret;
}

static unsigned int worker_kept_alive(const struct worker_group_s *wg)
{
	unsigned int cnt = 0U;

	if (wg->attr.nice == 0 && wg->attr.cpu == worker_group_cpu_nr_of()) {
		cnt = g_worker_kept_alive[0];
	} else {
		cnt = g_worker_kept_alive[1];
	}

	return cnt;
}

static void worker_wait(struct worker_s *worker, unsigned int wait_time)
{
	int ret = E_HM_OK;
	struct timespec ts;
	ts.tv_sec = wait_time;
	ts.tv_nsec = 0;
	struct worker_group_s *wg = worker->wg;

	worker_clear_flag(worker, WORKER_STATUS_WAKED);

	if (worker->futex == 0) {
#ifdef CONFIG_USER_FUTEX
		unsigned long long timeout_ns;
		ret = timespec_to_values(&ts, &timeout_ns);
		if (ret == E_HM_OK) {
			ret = hm_thread_block(&worker->futex, 0, &timeout_ns, NULL, 0U, NULL);
		} else {
			hm_error("failed to translate time, err=%s\n", hmstrerror(ret));
		}
#else
		ret = hm_futex_wait_interruptible(&worker->futex, 0, &ts, 0U);
#endif
		if (ret < 0 && ret != E_HM_AGAIN && ret != E_HM_INTR &&
		    ret != E_HM_TIMEDOUT && ret != E_HM_RESTARTBLOCK &&
		    ret != E_HM_HMSIGINTR) {
			hm_info("futex wait ret=%s\n", hmstrerror(ret));
		}
	}

	if (ret == E_HM_TIMEDOUT) {
		raw_mutex_lock(&wg->mutex);
		if (wg->nr_workers > worker_kept_alive(wg)) {
			raw_mutex_lock(&worker->mutex);
			/* worker idle timedout and this worker does not
			 * selected by worker_group_wakeup_worker, mark the
			 * worker to WORKER_STATUS_DESTROY here. So that
			 * worker_group_wakeup_worker will not pick this worker
			 * anymore, and we will reclaim this worker */
			if ((worker->flags & WORKER_STATUS_WAKED) == 0U) {
				worker->flags |= (WORKER_STATUS_DESTROY | WORKER_STATUS_TIMEDOUT);
				/* we will destroy the worker, minus nr_workers
				 * here, so that scale out can calculate
				 * correctly when timedout and scale out
				 * concurrently. */
				wg->nr_workers--;
			}
			raw_mutex_unlock(&worker->mutex);
		}
		raw_mutex_unlock(&wg->mutex);
	}

	worker->futex = 0;
}

static void worker_wakeup(struct worker_s *worker)
{
	worker->futex = 1;
#ifdef CONFIG_USER_FUTEX
	(void)hm_thread_unblock(worker->tcb_cref, &worker->futex, 0U);
#else
	(void)hm_futex_wake(&worker->futex, 1, 0);
#endif
}

static int worker_group_mem_refcnt_get(struct worker_group_s *wg)
{
	return raw_refcnt_get(&wg->mem_refcnt);
}

static void worker_group_mem_refcnt_put(struct worker_group_s *wg)
{
	(void)raw_refcnt_put(&wg->mem_refcnt);
}

static void worker_group_attach_worker(struct worker_group_s *wg, struct worker_s *worker)
{
	int ret;

	ret = worker_group_mem_refcnt_get(wg);
	BUG_ON(ret <= 0);

	worker->wg = wg;
	RAW_MUTEX_GUARD(_, &wg->mutex);
	dlist_insert(&wg->workers, &worker->node);
	wg->nr_workers++;
}

static void worker_group_detach_worker(struct worker_s *worker)
{
	struct worker_group_s *wg = worker->wg;
	raw_mutex_lock(&wg->mutex);
	dlist_delete(&worker->node);
	/* for WORKER_STATUS_TIMEDOUT, we have minus the nr_workers at worker_wait */
	if (!worker_test_flag(worker, WORKER_STATUS_TIMEDOUT)) {
		wg->nr_workers--;
	}
	worker->wg = NULL;
	raw_mutex_unlock(&wg->mutex);
	worker_group_mem_refcnt_put(wg);
}

static int worker_group_destroy_workers(struct worker_group_s *wg)
{
	struct worker_s *worker = NULL;
	int ret = E_HM_OK;

	if (!dlist_empty(&wg->worklist)) {
		hm_warn("thers are tasks on worklist\n");
	}

	raw_mutex_lock(&wg->mutex);

	dlist_for_each_entry(worker, &wg->workers,
			    struct worker_s, node) {
		/* notify worker exit */
		worker_set_flag(worker, WORKER_STATUS_DESTROY);
		worker_wakeup(worker);
	}

	dlist_for_each_entry(worker, &wg->idle_workers,
			     struct worker_s, node) {
		/* notify worker exit */
		worker_set_flag(worker, WORKER_STATUS_DESTROY);
		worker_wakeup(worker);
	}
	raw_mutex_unlock(&wg->mutex);

	return ret;
}

/*
 * The operation that check whether work is handled and memory ordering.
 * ======================================
 * Note that smp_mb() is used to show where the ordering must be guaranteed.
 * if work is in worklist, the work will be handled by worker in the future.
 * worker->current_work is the work which the worker is handling.
 *
 *     worker_thread(handle work)                             work_is_pending(check whether work is handled)
 *
 *       pop_one_work                                           if (dlist_empty(&work->node))
 *
 *         cas(&worker->current_work, NULL, work)   +------------>smp_mb()
 *                                                  |
 *         smp_mb()<---------paired(A) with---------+             load(&worker->current_work)
 *
 *         dlist_delete(&work->node);                             if (worker->current_work != work)
 *
 *       handle_work                                +----------------->smp_mb()
 *                                                  |
 *         work->func(work)                         |                  work is handled, user may free work
 *                                                  |
 *         smp_mb()<---------paired(B) with---------+
 *
 *         store(&worker->current_work, work)
 *
 * The pair(A) can guarantee that the unhandled work must be in worklist or be being handled by worker.
 * The pair(B) can guarantee that work is handled before user free work.
 */
bool work_is_pending(struct work_s *work, struct worker_group_s *wg)
{
	bool pending = false;
	struct worker_s *worker;

	/* work may be in inactive worklist of wq, must call the function with wq mutex */
	raw_mutex_lock(&wg->work_mutex);
	pending = (!dlist_empty(&work->node));
	raw_mutex_unlock(&wg->work_mutex);

	RAW_MUTEX_GUARD(_, &wg->mutex);
	if (!pending) {
		dlist_for_each_entry(worker, &wg->workers, struct worker_s, node) {
			if (vatomicptr_read_acq(&worker->current_work) == work) {
				pending = true;
				break;
			}
		}
	}
	return pending;
}

static bool work_is_on_active_queue(const struct work_s *work, struct worker_group_s *wg)
{
	bool is_on_queue = false;
	struct work_s *active_work = NULL;

	dlist_for_each_entry(active_work, &wg->worklist, struct work_s, node) {
		if (active_work == work) {
			is_on_queue = true;
			break;
		}
	}
	return is_on_queue;
}

static int worker_group_cancel_work(struct work_s *work, struct worker_group_s *wg)
{
	int ret = E_HM_OK;

	raw_mutex_lock(&wg->work_mutex);
	if (work_is_on_active_queue(work, wg)) {
		/* do not dec nr_works, we will dec nr_works in do_post_hook when don't move
		 * inactive works to wg->worklist */
		dlist_delete(&work->node);
	} else {
		ret = E_HM_BUSY;
	}
	raw_mutex_unlock(&wg->work_mutex);
	return ret;
}

static struct work_s *pop_one_work(struct worker_group_s *wg, struct worker_s *worker)
{
	struct work_s *work = NULL;
	struct work_s *last_work = NULL;

	RAW_MUTEX_GUARD(_, &wg->work_mutex);
	if (!dlist_empty(&wg->worklist)) {
		work = dlist_first_entry(&wg->worklist, struct work_s, node);
		last_work = vatomicptr_xchg_acq(&worker->current_work, work);
		BUG_ON(last_work != NULL);
		dlist_delete(&work->node);
	}
	return work;
}

static void handle_work(struct work_s *work, struct worker_s *worker)
{
	struct workqueue_linker_s *linker = NULL;
	unsigned long func_addr;
	int err;
	raw_thread_t raw_thread = worker->thread;
	pid_t tid = raw_thread_tid_of(raw_thread);
	struct vsymbol_info info = {0};
	void *uentry;

	BUG_ON(work == NULL);
	BUG_ON(work->func == NULL);
	/*
	 * linker is always valid before handing work.
	 */
	linker = work_linker_of(work);
	BUG_ON(linker == NULL);

	worker->current_work_func = work->func;
	workqueue_update_time(&worker->start_time);
	/* after work->func, work may be free by user */
	uentry = ptr_to_type(work->func, void *);
#ifdef PAC_FWCFI_SYSSERVICE
	uentry = PAC_FECFI_XPAC(uentry);
#endif
	func_addr = ptr_to_type(uentry, unsigned long);
	trace_workqueue_execute_work(func_addr, worker->name, tid, pid, "start", &info);
	err = work->func(work);
	if (err != E_HM_OK) {
		hm_error("handle work failed: return value=%d, err=%s\n", err,
			 hmstrerror(err));
	}
	trace_workqueue_execute_work(func_addr, worker->name, tid, pid, "end", &info);

	worker->start_time = 0;
	worker->current_work_func = NULL;
	vatomicptr_write_rel(&worker->current_work, NULL);
	linker->notify(LINKER_EVENT_POST_HANDLE_WORK, linker, work);
}

static void worker_try_wait(struct worker_s *worker, struct worker_group_s *wg)
{
	bool wait = true;

	raw_mutex_lock(&wg->mutex);
	dlist_delete(&worker->node);
	dlist_insert(&wg->idle_workers, &worker->node);
	raw_mutex_unlock(&wg->mutex);

	/* check worklist after insert idle_workers */
	raw_mutex_lock(&wg->work_mutex);
	if (!dlist_empty(&wg->worklist)) {
		wait = false;
	}
	raw_mutex_unlock(&wg->work_mutex);

	if (wait) {
		worker_wait(worker, g_idle_timed_out);
	}

	raw_mutex_lock(&wg->mutex);
	dlist_delete(&worker->node);
	dlist_insert(&wg->workers, &worker->node);
	raw_mutex_unlock(&wg->mutex);
}

static inline void set_worker_freezable(void)
{
	int err = hm_thread_set_freezable();
	BUG_ON(err != E_HM_OK && err != E_HM_NOSYS, "woker thread set freezable failed, err=%s\n", hmstrerror(err));
}

static inline void try_freeze_worker(void)
{
	int err = hm_thread_try_to_freeze();
	if (err < 0 && err != E_HM_NOSYS) {
		hm_warn_ratelimited("worker thread try to freeze failed, err=%s\n", hmstrerror(err));
	}
}

void *worker_thread(void *_worker)
{
	struct worker_s *worker = (struct worker_s *)_worker;
	/* worker exit before releasing wg, we can use wg directly here */
	struct worker_group_s *wg = worker->wg;
	struct work_s *work = NULL;
	bool freezable = (wg->attr.freezable != 0);
	cpu_set_t cpuset = {0};
	int ret;

	worker->tcb_cref = raw_thread_cref_of(worker->thread);
	if (wg->attr.sched_policy == SCHED_OTHER && wg->attr.nice != 0) {
		ret = hm_thread_setpriority(0, 0, wg->attr.nice);
		if (ret < 0) {
			hm_warn("set priority failed ret=%s\n", hmstrerror(ret));
		}
	}

	if (wg->attr.cpu >= 0 && wg->attr.cpu < worker_group_cpu_nr_of()) {
		CPU_ZERO(&cpuset);
		CPU_SET(wg->attr.cpu, &cpuset);
		ret = hm_thread_sched_setaffinity(0, sizeof(cpuset), &cpuset);
		if (ret < 0) {
			hm_warn_ratelimited("bind cpu:%d failed ret=%s\n", wg->attr.cpu, hmstrerror(ret));
		}
	}

	if (freezable) {
		set_worker_freezable();
	}

	while (1) {
		work = pop_one_work(wg, worker);
		while (work != NULL) {
			handle_work(work, worker);
			if (freezable) {
				try_freeze_worker();
			}
			work = pop_one_work(wg, worker);
		}

		worker_try_wait(worker, wg);
		if (worker_test_flag(worker, WORKER_STATUS_DESTROY)) {
			worker_group_detach_worker(worker);
			free(worker);
			break;
		}
		if (freezable) {
			try_freeze_worker();
		}
	}

	return NULL;
}

static int worker_thread_create(struct worker_s *worker, void *(*func)(void *_worker),
				char *name, bool detach_mode, struct worker_thread_sched_s *sched_info)
{
	raw_thread_attr_t thread_attr;
	int ret = raw_thread_attr_init(&thread_attr);
	if (ret != E_HM_OK) {
		hm_warn("raw_thread_attr_init failed, ret=%s\n", hmstrerror(ret));
	}

	if (ret == E_HM_OK) {
		if (detach_mode) {
			ret = raw_thread_attr_setmode(&thread_attr, RAW_THREAD_DETACH_MODE);
			if (ret != E_HM_OK) {
				hm_error("raw_thread_attr_setmode failed: %s\n",  hmstrerror(ret));
			}
		}
	}

	if (ret == E_HM_OK) {
		ret = raw_thread_attr_setinheritsched(&thread_attr, RAW_THREAD_EXPLICIT_SCHED);
		if (ret != E_HM_OK) {
			hm_error("raw_thread_attr_setinheritsched failed, err=%s\n", hmstrerror(ret));
		}

		if (ret == E_HM_OK) {
			ret = raw_thread_attr_setschedpolicy(&thread_attr, sched_info->sched_policy);
			if (ret != E_HM_OK) {
				hm_error("raw_thread_attr_setschedpolicy failed, err=%s\n", hmstrerror(ret));
			}
		}

		if (ret == E_HM_OK) {
			struct raw_sched_param param;
			mem_zero_s(param);
			param.priority = sched_info->sched_priority;
			ret = raw_thread_attr_setschedparam(&thread_attr, &param);
			if (ret != E_HM_OK) {
				hm_error("raw_thread_attr_setschedparam failed, err=%s\n", hmstrerror(ret));
			}
		}
	}

	if (ret == E_HM_OK) {
		ret = raw_thread_create(&worker->thread, &thread_attr, func, worker);
		if (ret != E_HM_OK) {
			hm_warn("raw_thread_create failed, ret=%s\n", hmstrerror(ret));
		}
	}

	if (ret == E_HM_OK) {
		(void)hm_thread_setname(raw_thread_cref_of(worker->thread), name, NULL);
		NOFAIL(strncpy_s(worker->name, WORKQUEUE_NAME_LEN, name, WORKQUEUE_NAME_LEN - 1));
	}
	return ret;
}

static struct worker_s *worker_alloc(void)
{
	struct worker_s *worker = (struct worker_s *)malloc(sizeof(struct worker_s));
	if (worker != NULL) {
		mem_zero_s(*worker);
		dlist_init(&worker->node);
		raw_mutex_init(&worker->mutex);
		vatomicptr_init(&worker->current_work, NULL);
	}
	return worker;
}

struct worker_s *worker_create(struct worker_group_s *wg)
{
	struct worker_s *worker = NULL;
	char name[WORKER_NAME_LEN];
	int ret;
	struct worker_thread_sched_s sched_info;

	ret = snprintf_s(name, WORKER_NAME_LEN, WORKER_NAME_LEN - 1U,
			 "wk:%d/%d/%d/%d", wg->attr.sched_policy,
			 wg->attr.nice, wg->attr.freezable == 0 ? 0 : 1, wg->attr.cpu);
	if (ret < 0) {
		hm_warn("snprintf_s worker name failed\n");
	} else {
		worker = worker_alloc();
		if (worker != NULL) {
			worker_group_attach_worker(wg, worker);
			mem_zero_s(sched_info);
			sched_info.sched_policy = wg->attr.sched_policy;
			if (sched_info.sched_policy == SCHED_OTHER) {
				sched_info.sched_priority = 0U;
			} else {
				sched_info.sched_priority = (unsigned int)wg->attr.nice;
			}
			ret = worker_thread_create(worker, worker_thread, name, true, &sched_info);
			if (ret != E_HM_OK) {
				worker_group_detach_worker(worker);
				free(worker);
				worker = NULL;
			}
		}
	}

	return worker;
}

static void worker_group_destory(struct raw_refcnt *refcnt)
{
	struct worker_group_s *wg = container_of(refcnt, struct worker_group_s, refcnt);
	int ret;
	/*
	 * must be the first step of group free.
	 * after here, wg will not be found through wg table.
	 */
	wg_table_remove(wg);
	ret = worker_group_destroy_workers(wg);
	if (ret != E_HM_OK) {
		hm_error("destroy workers failed\n");
	}

	if (ret == E_HM_OK) {
		worker_group_mem_refcnt_put(wg);
	}
}

static void worker_group_free(struct raw_refcnt *refcnt)
{
	struct worker_group_s *wg = container_of(refcnt, struct worker_group_s, mem_refcnt);

	free(wg);
}

static struct worker_group_s *worker_group_alloc(worker_group_attr_u *attr)
{
	struct worker_group_s *wg = NULL;

	wg = (struct worker_group_s *)malloc(sizeof(struct worker_group_s));
	if (wg != NULL) {
		mem_zero_s(*wg);
		raw_mutex_init(&wg->mutex);
		raw_mutex_init(&wg->work_mutex);
		dlist_init(&wg->workers);
		dlist_init(&wg->idle_workers);
		dlist_init(&wg->worklist);
		dlist_init(&wg->scale_node);
		dlist_init(&wg->wg_node);
		raw_refcnt_init(&wg->refcnt, 1, worker_group_destory);
		raw_refcnt_init(&wg->mem_refcnt, 1, worker_group_free);
		wg->attr.nice = attr->nice;
		wg->attr.cpu = attr->cpu;
		wg->attr.freezable = attr->freezable;
		wg->attr.sched_policy = attr->sched_policy;
	}
	return wg;
}

static struct worker_group_s *do_worker_group_search_get(worker_group_attr_u *attr)
{
	struct worker_group_s *wg = NULL;
	uint64_t key = wg_hash(attr);
	int ret = E_HM_OK;

	raw_rwlock_wrlock(wg_table_rwlock());
	wg = (struct worker_group_s *)easy_htable_lookup_u64(wg_table(), key, NULL);
	if (wg != NULL) {
		ret = worker_group_get(wg);
		if (ret < 0) {
			/*
			 * indicate the wg will be free in worker_group_free,
			 * here, we removed the invalid wg from table ahead of time
			 * and alloc new wg with the key.
			 */
			wg_table_remove_no_lock(wg, key);
			wg = NULL;
		}
	}

	if (wg == NULL) {
		wg = worker_group_alloc(attr);
		if (wg != NULL) {
			ret = wg_table_insert_no_lock(wg, key);
		} else {
			ret = E_HM_NOMEM;
		}
	}
	raw_rwlock_unlock(wg_table_rwlock());

	if (ret < 0 && wg != NULL) {
		/*
		 * put for init refcnt, worker_group_free will hold wg table mutex,
		 * so must call worker_group_put without wg table mutex.
		 */
		worker_group_put(wg);
		wg = NULL;
		hm_info("search worker group:%d ret=%s\n", attr->nice, hmstrerror(ret));
	}

	return wg;
}

static struct worker_group_s *worker_group_search_get(worker_group_attr_u *attr)
{
	struct worker_group_s *wg = NULL;
	int ret = E_HM_OK;
	if (!wg_table_is_inited()) {
		ret = wg_table_init();
	}

	if (ret == E_HM_OK) {
		if (!wm_inited()) {
			ret = wm_init();
		}
	}

	if (ret == E_HM_OK) {
		wg = do_worker_group_search_get(attr);
	}
	return wg;
}

static void worker_group_attr_init(worker_group_attr_u *attr, int nice, int cpu,
				   int freezable, unsigned int sched_policy)
{
	mem_zero_s(*attr);
	attr->nice = nice;
	attr->cpu = cpu;
	attr->freezable = freezable;
	attr->sched_policy = (int)sched_policy;
}

static void worker_group_wakeup_worker(struct worker_group_s *wg, struct worker_s *rescuer)
{
	bool found_idle = false;
	bool need_scale = false;
	struct worker_s *worker = NULL;
	struct worker_s *tmp = NULL;

	raw_mutex_lock(&wg->mutex);
	if (!dlist_empty(&wg->idle_workers)) {
		dlist_for_each_entry_safe(worker, tmp, &wg->idle_workers,
					  struct worker_s, node)
		{
			raw_mutex_lock(&worker->mutex);
			if ((worker->flags & WORKER_STATUS_DESTROY) == 0U) {
				/* mark the worker to be WORKER_STATUS_WAKED, so
				 * that do not reclaim this worker when idle
				 * timedout */
				worker->flags |= WORKER_STATUS_WAKED;
				found_idle = true;
			}
			raw_mutex_unlock(&worker->mutex);
			if (found_idle) {
				dlist_delete(&worker->node);
				dlist_insert(&wg->workers, &worker->node);
				break;
			}
		}
	}

	raw_mutex_lock(&wg->work_mutex);
	if (wg->nr_works > wg->nr_workers) {
		need_scale = true;
	}
	raw_mutex_unlock(&wg->work_mutex);
	raw_mutex_unlock(&wg->mutex);

	if (found_idle) {
		worker_wakeup(worker);
	}

	if (!found_idle || need_scale) {
		int ret = wm_append_scale_request(wg);
		if (ret != E_HM_OK) {
			hm_error("failed to append scale request, err=%s\n", hmstrerror(ret));
		}
		if (rescuer != NULL) {
			worker_wakeup(rescuer);
		}
	}
}

static void worker_group_add_work(struct worker_group_s *wg, struct work_s *work, bool add_nr_works)
{
	raw_mutex_lock(&wg->work_mutex);
	dlist_insert_tail(&wg->worklist, &work->node);
	/* determine whether worklist is empty before adding work */
	if (wg->nr_works == 0) {
		workqueue_update_time(&wg->last_handle_time);
	}
	if (add_nr_works) {
		wg->nr_works++;
	}
	raw_mutex_unlock(&wg->work_mutex);
}

void workqueue_linker_add_work(struct workqueue_linker_s *linker, struct work_s *work,
			       const struct workqueue_linker_s *last_linker, bool add_nr_works)
{
	struct worker_group_s *wg = NULL;
	struct workqueue_s *wq = NULL;

	wg = linker_wg_of(linker);
	wq = linker_wq_of(linker);
	work_set_linker(work, linker);
	worker_group_add_work(wg, work, add_nr_works);
	trace_workqueue_queue_work(work, wq->name, "active");
	if (linker != last_linker) {
		worker_group_wakeup_worker(wg, wq_rescuer_of(wq));
	}
}

static void do_post_hook(struct workqueue_linker_s *linker)
{
	workqueue_post_hook_rc_t posthook_rc = WORKQUEUE_POSTHOOK_NOADD_WORK;
	struct workqueue_s *wq = linker_wq_of(linker);
	struct worker_group_s *wg = linker_wg_of(linker);

	posthook_rc = wq->post_hook(wq, linker);
	if (posthook_rc == WORKQUEUE_POSTHOOK_NOADD_WORK) {
		raw_mutex_lock(&wg->work_mutex);
		wg->nr_works--;
		raw_mutex_unlock(&wg->work_mutex);
	}
}

static int workqueue_linker_cancel_work(struct workqueue_linker_s *linker, struct work_s *work)
{
	int ret;

	ret = worker_group_cancel_work(work, linker_wg_of(linker));
	if (ret == E_HM_OK) {
		/* remove work from active queue, should trigger post_hook */
		do_post_hook(linker);
	}
	return ret;
}

static int workqueue_linker_post_handle_work(struct workqueue_linker_s *linker, struct work_s *work)
{
	struct worker_group_s *wg = NULL;

	UNUSED(work);

	wg = linker->group;
	BUG_ON(wg == NULL);

	workqueue_update_time(&wg->last_handle_time);

	do_post_hook(linker);
	return E_HM_OK;
}

static int workqueue_linker_notify(enum linker_event event, struct workqueue_linker_s *linker,
				   struct work_s *work)
{
	static const linker_event_hook_t event_hook[LINKER_EVENT_MAX] = {
		workqueue_linker_post_handle_work,   /* LINKER_EVENT_POST_HANDLE_WORK */
		workqueue_linker_cancel_work,        /* LINKER_EVENT_CANCEL_WORK */
	};

	BUG_ON(event >= LINKER_EVENT_MAX);
	return event_hook[event](linker, work);
}

void workqueue_linker_free(struct workqueue_linker_s *linker)
{
	if (linker->group != NULL) {
		worker_group_put(linker->group);
		linker->group = NULL;
	}
	free(linker);
}

struct workqueue_linker_s *workqueue_linker_alloc(struct workqueue_s *wq, int nice, int cpu,
		                                  unsigned int sched_policy)
{
	struct workqueue_linker_s *linker = NULL;
	worker_group_attr_u wg_attr = {0};
	struct worker_group_s *wg;
	int freezable = workqueue_test_flag(wq, WORKQUEUE_FLAG_FREEZABLE) ? 1 : 0;

	worker_group_attr_init(&wg_attr, nice, cpu, freezable, sched_policy);
	wg = worker_group_search_get(&wg_attr);
	if (wg != NULL) {
		linker = (struct workqueue_linker_s *)malloc(sizeof(struct workqueue_linker_s));
		if (linker != NULL) {
			mem_zero_s(*linker);
			linker->wq = wq;
			linker->group = wg;
			linker->notify = workqueue_linker_notify;
		} else {
			worker_group_put(wg);
			wg = NULL;
		}
	}

	return linker;
}

void worker_group_set_idle_timedout(unsigned int timedout)
{
	g_idle_timed_out = timedout;
}

void worker_group_set_kept_alive_num(int nice, unsigned int cnt)
{
	if (nice == 0) {
		g_worker_kept_alive[0] = cnt;
	} else {
		g_worker_kept_alive[1] = cnt;
	}
}

struct work_s *rescuer_pop_one_work(struct worker_group_s *wg, struct workqueue_s *wq,
				    struct worker_s *rescuer)
{
	struct work_s *work = NULL;
	struct work_s *last_work = NULL;
	struct work_s *result = NULL;

	RAW_MUTEX_GUARD(_, &wg->work_mutex);
	dlist_for_each_entry(work, &wg->worklist, struct work_s, node) {
		if (work_linker_of(work)->wq == wq) {
			last_work = vatomicptr_xchg_acq(&rescuer->current_work, work);
			BUG_ON(last_work != NULL);
			dlist_delete(&work->node);
			result = work;
			break;
		}
	}
	return result;
}

void *rescuer_thread(void *_worker)
{
	struct worker_s *rescuer = _worker;
	/* rescuer will be destroy before free wq */
	struct workqueue_s *wq = rescuer->wq;
	struct worker_group_s *wg = linker_wg_of((struct workqueue_linker_s *)wq->private);
	struct work_s *work = NULL;
	bool freezable = ((wq->flags & WORKQUEUE_FLAG_FREEZABLE) != 0U);
	cpu_set_t affinity;
	int ret;

	rescuer->tcb_cref = raw_thread_cref_of(rescuer->thread);
	if (wg->attr.sched_policy == SCHED_OTHER && wg->attr.nice != 0) {
		ret = hm_thread_setpriority(0, 0, wg->attr.nice);
		if (ret < 0) {
			hm_warn("set priority failed ret=%s\n", hmstrerror(ret));
		}
	}

	mem_zero_s(affinity);
	affinity.__bits[0] = (unsigned long)__cpuset_full.__bits;
	ret = hm_thread_sched_setaffinity(0, sizeof(affinity), &affinity);
	if (ret < 0) {
		hm_warn("set affinity failed ret=%s\n", hmstrerror(ret));
	}

	if (freezable) {
		set_worker_freezable();
	}

	while (1) {
		worker_wait(rescuer, (unsigned int)-1);
		if (worker_test_flag(rescuer, WORKER_STATUS_DESTROY)) {
			break;
		}

		if (freezable) {
			try_freeze_worker();
		}

		work = workqueue_rescuer_pop_one_active_work(wq);
		while (work != NULL) {
			handle_work(work, rescuer);
			if (freezable) {
				try_freeze_worker();
			}
			work = workqueue_rescuer_pop_one_active_work(wq);
		}
	}
	return NULL;
}

static void rescuer_attach_wq(struct worker_s *rescuer, struct workqueue_s *wq)
{
	rescuer->wq = wq;
	wq->rescuer = (void *)rescuer;
}

struct worker_s *rescuer_create(struct workqueue_s *wq, int nice, unsigned int sched_policy)
{
	struct worker_s *rescuer;
	char name[WORKER_NAME_LEN];
	int ret = E_HM_OK;
	struct worker_thread_sched_s sched_info;

	rescuer = worker_alloc();
	if (rescuer != NULL) {
		ret = snprintf_s(name, WORKER_NAME_LEN, WORKER_NAME_LEN - 1U,
			"%s", wq->name);
		if (ret < 0) {
			hm_warn("snprintf_s worker name failed\n");
			free(rescuer);
			rescuer = NULL;
		} else {
			rescuer_attach_wq(rescuer, wq);
			mem_zero_s(sched_info);
			sched_info.sched_policy = sched_policy;
			if (sched_info.sched_policy == SCHED_OTHER) {
				sched_info.sched_priority = 0U;
			} else {
				sched_info.sched_priority = (unsigned int)nice;
			}
			ret = worker_thread_create(rescuer, rescuer_thread, name, false, &sched_info);
			if (ret != E_HM_OK) {
				free(rescuer);
				rescuer = NULL;
			}
		}
	}

	return rescuer;
}

void rescuer_destroy(struct worker_s *rescuer)
{
	int ret;
	if (rescuer != NULL) {
		worker_set_flag(rescuer, WORKER_STATUS_DESTROY);
		worker_wakeup(rescuer);
		ret = raw_thread_join(rescuer->thread, NULL);
		if (ret != E_HM_OK) {
			hm_info("join rescuer ret=%s\n", hmstrerror(ret));
		}
		free(rescuer);
	}
}

unsigned int worker_group_get_handle_timedout(void)
{
	return handle_timed_out;
}

unsigned int worker_group_get_work_timedout(void)
{
	return work_timed_out;
}

void worker_group_set_handle_timedout(unsigned int timedout)
{
	handle_timed_out = timedout;
}

void worker_group_set_work_timedout(unsigned int timedout)
{
	work_timed_out = timedout;
}

static int init_check_attr(struct worker_group_check_attr *attr, unsigned int handle_timedout,
			   unsigned int work_timedout)
{
	int ret = E_HM_OK;
	struct timespec timeout_time_handle = {};
	struct timespec timeout_time_work = {};

	timeout_time_handle.tv_sec = handle_timedout;
	timeout_time_work.tv_sec = work_timedout;

	ret = timespec_to_values(&timeout_time_handle, &attr->timeout_time_handle);
	if (ret != E_HM_OK) {
		hm_warn("timespec to values failed:%s\n", hmstrerror(ret));
	}

	if (ret == E_HM_OK) {
		ret = timespec_to_values(&timeout_time_work, &attr->timeout_time_work);
		if (ret != E_HM_OK) {
			hm_warn("timespec to values failed:%s\n", hmstrerror(ret));
		}
	}

	if (ret == E_HM_OK) {
		workqueue_update_time(&attr->cur_time);
	}

	return ret;
}

static int do_dump_thread(pid_t tid)
{
	int ret = E_HM_OK;
	ret = hm_dump_thread_to_klog(tid,
			dumpstack_build_flags(DUMPSTACK_FLAGS_STACK_BACKTRACE,
				DUMPSTACK_FLAGS_SYMBOL_NO_LOAD,
				DUMPSTACK_FLAGS_SYMBOL_RELATIVE_ADDR,
				DUMPSTACK_FLAGS_SYMBOL_NO_FRAMEPOINTER),
				0U);
	if (ret != E_HM_OK) {
		hm_warn("procdump: dump thread failed, tid=%d, err=%s\n",
			tid, hmstrerror(ret));
	}

	return ret;
}

static void print_work_timeout_info(pid_t tid, struct worker_s *worker,
			      struct worker_group_check_attr *attr)
{
	int err = E_HM_OK;
	struct timespec start_time = {};
	struct timespec cur_time = {};
	struct timespec timeout_time = {};

	err = values_to_timespec(worker->start_time, &start_time);
	if (err != E_HM_OK) {
		hm_error("exit time:%"PRIu64" convert to timespec failed:%s\n",
			(uint64_t)worker->start_time, hmstrerror(err));
	}

	if (err == E_HM_OK) {
		err = values_to_timespec(attr->cur_time, &cur_time);
		if (err != E_HM_OK) {
			hm_error("cur time:%"PRIu64" convert to timespec failed:%s\n",
				(uint64_t)attr->cur_time, hmstrerror(err));
		}
	}

	if (err == E_HM_OK) {
		err = values_to_timespec(attr->timeout_time_work, &timeout_time);
		if (err != E_HM_OK) {
			hm_error("timeout time:%"PRIu64" convert to timespec failed:%s\n",
				(uint64_t)attr->timeout_time_work, hmstrerror(err));
		}
	}

	if (err == E_HM_OK) {
		struct vsymbol_info info = {0};
		void *uentry = ptr_to_type(worker->current_work_func, void *);
#ifdef PAC_FWCFI_SYSSERVICE
		uentry = PAC_FECFI_XPAC(uentry);
#endif
		unsigned long func_addr = ptr_to_type(uentry, unsigned long);
		err = hm_elf_lookup_vsymbol_by_addr(func_addr, &info);
		if (err == E_HM_OK) {
			hm_info("func name:%s\n", info.sname);
		} else {
			hm_error("hm_elf_lookup_vsymbol_by_addr, err=%s\n", hmstrerror(err));
		}
	}

	if (err == E_HM_OK) {
		hm_info("worker works timeout:tid=%d,cur_time:%ld.%ld-start_time:%ld.%ld>timeout:%ld\n",
			tid, cur_time.tv_sec, cur_time.tv_nsec,
			start_time.tv_sec, start_time.tv_nsec,
			timeout_time.tv_sec);
	}
}

static void print_handle_timeout_info(struct worker_group_s *wg, struct worker_group_check_attr *attr)
{
	int err = E_HM_OK;
	struct timespec handle_time = {};
	struct timespec cur_time = {};
	struct timespec timeout_time = {};

	err = values_to_timespec(wg->last_handle_time, &handle_time);
	if (err != E_HM_OK) {
		hm_error("exit time:%"PRIu64" convert to timespec failed:%s\n",
			(uint64_t)wg->last_handle_time, hmstrerror(err));
	}

	if (err == E_HM_OK) {
		err = values_to_timespec(attr->cur_time, &cur_time);
		if (err != E_HM_OK) {
			hm_error("cur time:%"PRIu64" convert to timespec failed:%s\n",
				(uint64_t)attr->cur_time, hmstrerror(err));
		}
	}

	if (err == E_HM_OK) {
		err = values_to_timespec(attr->timeout_time_handle, &timeout_time);
		if (err != E_HM_OK) {
			hm_error("timeout time:%"PRIu64" convert to timespec failed:%s\n",
				(uint64_t)attr->timeout_time_work, hmstrerror(err));
		}
	}

	if (err == E_HM_OK) {
		struct work_s *work = NULL;
		struct vsymbol_info info = {0};
		void *uentry = NULL;
		unsigned long func_addr;

		hm_info("handle timeout:cur_time:%ld.%ld-last_handle_time:%ld.%ld>timeout:%ld;nr_works=%d,nr_workers=%d\n",
			cur_time.tv_sec, cur_time.tv_nsec, handle_time.tv_sec, handle_time.tv_nsec,
			timeout_time.tv_sec, wg->nr_works, wg->nr_workers);

		dlist_for_each_entry(work, &wg->worklist, struct work_s, node) {
			uentry = ptr_to_type(work->func, void *);
#ifdef PAC_FWCFI_SYSSERVICE
			uentry = PAC_FECFI_XPAC(uentry);
#endif
			func_addr = ptr_to_type(uentry, unsigned long);
			err = hm_elf_lookup_vsymbol_by_addr(func_addr, &info);
			if (err == E_HM_OK) {
				hm_info("func name:%s\n", info.sname);
			} else {
				hm_error("hm_elf_lookup_vsymbol_by_addr, err=%s\n", hmstrerror(err));
			}
		}
	}
}

static int is_worker_work_timeout(const struct worker_s *worker, const struct worker_group_check_attr *attr)
{
	bool ret = false;

	if (attr->timeout_time_work != 0 && worker->start_time != 0) {
		__u64 start_time = worker->start_time;
		__u64 cur_time = attr->cur_time;
		__u64 hang_time = cur_time > start_time ? cur_time - start_time : 0ULL;
		if(hang_time >= attr->timeout_time_work) {
			ret = true;
		}
	}

	return ret;
}

static bool is_worker_group_handle_timeout(const struct worker_group_s *wg, const struct worker_group_check_attr *attr)
{
	bool ret = false;

	if (attr->timeout_time_handle != 0U && wg->nr_works != 0) {
		__u64 last_handle_time = wg->last_handle_time;
		__u64 cur_time = attr->cur_time;
		__u64 hangtime = cur_time > last_handle_time ? cur_time - last_handle_time : 0ULL;
		if (hangtime >= attr->timeout_time_handle) {
			ret = true;
		}
	}

	return ret;
}

static void do_worker_group_check_status(struct worker_group_s *wg, struct worker_group_check_attr *attr)
{
	int ret = E_HM_OK;
	struct worker_s *worker = NULL;

	BUG_ON(wg == NULL);
	BUG_ON(attr == NULL);

	raw_mutex_lock(&wg->work_mutex);
	if (is_worker_group_handle_timeout(ptr_add_const(struct worker_group_s, wg),
					   ptr_add_const(struct worker_group_check_attr, attr))) {
		print_handle_timeout_info(wg, attr);
	}
	raw_mutex_unlock(&wg->work_mutex);

	RAW_MUTEX_GUARD(_, &wg->mutex);
	dlist_for_each_entry(worker, &wg->workers, struct worker_s, node) {
		if (is_worker_work_timeout(ptr_add_const(struct worker_s, worker),
					   ptr_add_const(struct worker_group_check_attr, attr))) {
			raw_thread_t raw_thread = worker->thread;
			pid_t tid = raw_thread_tid_of(raw_thread);
			print_work_timeout_info(tid, worker, attr);
			ret = do_dump_thread(tid);
			if (ret != E_HM_OK) {
				hm_warn("dump thread failed:%s\n", hmstrerror(ret));
			}
		}
	}
}

void worker_group_check_status(unsigned int handle_timedout, unsigned int work_timedout)
{
	int ret = E_HM_OK;

	if (wg_table_is_inited()) {
		struct worker_group_check_attr attr;
		ret = init_check_attr(&attr, handle_timedout, work_timedout);
		if (ret != E_HM_OK) {
			hm_warn("init check attr failed:%s\n", hmstrerror(ret));
		} else {
			raw_rwlock_rdlock(wg_table_rwlock());
			struct worker_group_s *wg;
			dlist_for_each_entry(wg, &worker_group_table.wg_head, struct worker_group_s, wg_node) {
				do_worker_group_check_status(wg, &attr);
			}
			raw_rwlock_unlock(wg_table_rwlock());
		}
	}
}


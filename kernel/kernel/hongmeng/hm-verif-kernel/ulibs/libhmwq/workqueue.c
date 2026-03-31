/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: workqueue implementation
 * Author: Huawei OS Kernel Lab
 * Create: Fri Oct 18 15:18:46 2024
 */

#include <hongmeng/errno.h>
#include <lib/trace/tracepoint.h>
#include <libhmwq/trace_list.h>
#include <libhmlog/hmlog.h>
#include <libhmsrv_sys/hm_dump.h>
#include <libhmwq/workqueue.h>
#include <hmkernel/sched/sched.h>
#include <hmkernel/sched/priority.h>
#include <libhmelf/vsymbol.h>
#include "worker.h"

#define MAX_ACTIVE_WORKS_NUM 64U

/* Note the bit cannot be the same as the flag defined in workqueue.h */
#define WORKQUEUE_FLAG_DESTROYING 0x100U

struct flush_done {
	struct work_s *work;
	/* flush list link node */
	struct dlist_node node;
	struct raw_thread_cond cond;
};

#define ENTRY_CNT (100U)
#define HEAD_OFFSET (16U)
#define TAIL_MASK (0xffffU)

struct hmwq_debug_entry {
	unsigned long work_p;
	unsigned long caller_p;
};

struct hmwq_debug_info {
	vatomic32_t meta; /* high 16: head, low 16: tail */
	struct hmwq_debug_entry entrys[ENTRY_CNT];
};

static struct hmwq_debug_info g_debug_info = {
	.meta = VATOMIC_INIT(0U),
	.entrys = {
		[0 ... ENTRY_CNT - 1] = {
			.work_p = 0UL,
			.caller_p = 0UL,
		}
	},
};

static void hmwq_debug_push(unsigned long work_p, unsigned long caller_p)
{
	unsigned int current_meta;
	unsigned int current_head;
	unsigned int current_tail;
	unsigned int new_meta;
	do {
		current_meta = (unsigned int)vatomic32_read(&g_debug_info.meta);
		current_head = current_meta >> HEAD_OFFSET;
		current_tail = current_meta & TAIL_MASK;
		unsigned int new_head = (current_head + 1) % ENTRY_CNT;

		if (new_head == current_tail) {
			// queue is full, move tail
			current_tail = (current_tail + 1) % ENTRY_CNT;
		}
		new_meta = (new_head << HEAD_OFFSET) | current_tail;
	} while (vatomic32_cmpxchg(&g_debug_info.meta, current_meta, new_meta) != current_meta);

	g_debug_info.entrys[current_head].work_p = work_p;
	g_debug_info.entrys[current_head].caller_p = caller_p;
}

void hmwq_debug_print(void)
{
	unsigned int current_meta = (unsigned int)vatomic32_read(&g_debug_info.meta);
	unsigned int curr_head = current_meta >> HEAD_OFFSET;
	unsigned int curr_tail = current_meta & TAIL_MASK;
	struct vsymbol_info info = {0};
	int err;

	hm_error("HMWQ Content [H:%u T:%u]:\n", curr_head, curr_tail);

	if (curr_head == curr_tail) {
		hm_error("EMPTY\n");
	} else {
		unsigned int pos = (curr_head == 0U) ? (ENTRY_CNT - 1U) : (curr_head - 1U);
		while (true) {
			err = hm_elf_lookup_vsymbol_by_addr(g_debug_info.entrys[pos].caller_p, &info);
			hm_error("[%u]work=%lx, caller=%lx, name=%s\n", pos,
				 g_debug_info.entrys[pos].work_p,
				 g_debug_info.entrys[pos].caller_p,
				 (err == E_HM_OK) ? info.sname : "none");
			if (pos == curr_tail) {
				break;
			}
			pos = (pos == 0U) ? (ENTRY_CNT - 1U) : (pos - 1U);
		}
	}
}

static inline void workqueue_lock(struct workqueue_s *wq)
{
	raw_mutex_lock(&wq->mutex);
}

static inline void workqueue_unlock(struct workqueue_s *wq)
{
	raw_mutex_unlock(&wq->mutex);
}

static struct workqueue_linker_s *wq_linker_of(struct workqueue_s *wq, int cpu)
{
	struct workqueue_linker_s **cpu_linker = NULL;
	struct workqueue_linker_s *linker = NULL;

	if ((wq->flags & WORKQUEUE_FLAG_BOUND_CPU) == 0U) {
		linker = (struct workqueue_linker_s *)wq->private;
	} else {
		cpu_linker = (struct workqueue_linker_s **)wq->private;
		if (cpu < wq->nr_cpu && cpu >= 0) {
			linker = cpu_linker[cpu];
		}
	}
	return linker;
}

static void workqueue_free_bound_linker(struct workqueue_linker_s **cpu_linker, int nr_cpu)
{
	int index;
	for (index = 0; index < nr_cpu; index++) {
		workqueue_linker_free(cpu_linker[index]);
		cpu_linker[index] = NULL;
	}
	free(cpu_linker);
}

static void wq_change_private(struct workqueue_s *wq, void *private)
{
	void *old_private = NULL;

	workqueue_lock(wq);
	old_private = wq->private;
	wq->private = private;
	workqueue_unlock(wq);

	if (old_private != NULL) {
		if (workqueue_test_flag(wq, WORKQUEUE_FLAG_BOUND_CPU)) {
			workqueue_free_bound_linker((struct workqueue_linker_s **)old_private, wq->nr_cpu);
		} else {
			workqueue_linker_free((struct workqueue_linker_s *)old_private);
		}
	}
}

static int workqueue_attach_bound_worker_group(struct workqueue_s *wq, int nice, unsigned int sched_policy)
{
	int nr_cpu = worker_group_cpu_nr_of();
	struct workqueue_linker_s **cpu_linker = NULL;
	struct workqueue_linker_s *linker = NULL;
	int ret = E_HM_OK;
	int index, index_back;

	if (nr_cpu <= 0) {
		ret = E_HM_NOSYS;
	}

	if (ret == E_HM_OK) {
		cpu_linker = (struct workqueue_linker_s **)malloc(
			(unsigned long)(unsigned int)nr_cpu * sizeof(struct workqueue_linker_s *));
		if (cpu_linker == NULL) {
			ret = E_HM_NOMEM;
		}
	}

	if (ret == E_HM_OK) {
		for (index = 0; index < nr_cpu; index++) {
			linker = workqueue_linker_alloc(wq, nice, index, sched_policy);
			if (linker == NULL) {
				ret = E_HM_NOMEM;
				break;
			} else {
				cpu_linker[index] = linker;
			}
		}

		if (ret == E_HM_NOMEM) {
			for (index_back = 0; index_back < index; index_back++) {
				workqueue_linker_free(cpu_linker[index_back]);
				cpu_linker[index_back] = NULL;
			}
			free(cpu_linker);
			cpu_linker = NULL;
		}
	}

	if (ret == E_HM_OK) {
		wq->nr_cpu = nr_cpu;
		wq_change_private(wq, (void *)cpu_linker);
	}

	return ret;
}

static int workqueue_attach_unbound_worker_group(struct workqueue_s *wq, int nice, unsigned int sched_policy)
{
	struct workqueue_linker_s *linker = NULL;
	int ret = E_HM_OK;

	linker = workqueue_linker_alloc(wq, nice, worker_group_cpu_nr_of(),
					sched_policy);
	if (linker != NULL) {
		wq_change_private(wq, (void *)linker);
	} else {
		ret = E_HM_NOMEM;
	}

	return ret;
}

static int workqueue_attach_worker_group(struct workqueue_s *wq, int nice, unsigned int sched_policy)
{
	int ret = E_HM_OK;

	if (workqueue_test_flag(wq, WORKQUEUE_FLAG_BOUND_CPU)) {
		ret = workqueue_attach_bound_worker_group(wq, nice, sched_policy);
	} else {
		ret = workqueue_attach_unbound_worker_group(wq, nice, sched_policy);
	}

	return ret;
}

static void workqueue_detach_worker_group(struct workqueue_s *wq)
{
	wq_change_private(wq, NULL);
}

static bool is_valid_wq_linker(struct workqueue_s *wq, const struct workqueue_linker_s *linker)
{
	struct workqueue_linker_s **cpu_linker = NULL;
	bool is_valid = false;

	if ((wq->flags & WORKQUEUE_FLAG_BOUND_CPU) != 0U) {
		cpu_linker = (struct workqueue_linker_s **)wq->private;
		for (int index = 0; index < wq->nr_cpu; index++) {
			if (cpu_linker[index] == linker) {
				is_valid = true;
			}
		}
	} else {
		is_valid = (wq_linker_of(wq, -1) == linker);
	}
	return is_valid;
}

static bool check_flush_work_condition(struct workqueue_s *wq, struct work_s *work)
{
	bool is_on_queue = false;
	bool flush_done;
	struct workqueue_linker_s *linker = NULL;
	BUG_ON(work == NULL);

	is_on_queue = (!dlist_empty(&work->node));
	if (!is_on_queue) {
		/* if work is not in worklist, work may be being handled by worker */
		linker = work_linker_of(work);
		if (is_valid_wq_linker(wq, linker)) {
			is_on_queue = work_is_pending(work, linker_wg_of(linker));
		}
	}

	/* if work is not on queue, work is handled */
	flush_done = !is_on_queue;

	return flush_done;
}

static bool check_flush_workqueue_condition(struct workqueue_s *wq)
{
	return ((wq->nr_active_works == 0U) && (dlist_empty(&wq->inactive_works)));
}

static bool check_flush_done_condition(struct workqueue_s *wq, struct flush_done *flush)
{
	bool flush_done = true;

	if (flush->work != NULL) {
		flush_done = check_flush_work_condition(wq, flush->work);
	} else {
		flush_done = check_flush_workqueue_condition(wq);
	}
	return flush_done;
}

static int workqueue_flush(struct workqueue_s *wq, struct work_s *work)
{
	int err = E_HM_OK;
	struct flush_done flush;
	mem_zero_s(flush);
	flush.work = work;
	NOFAIL(raw_thread_cond_init(&flush.cond, NULL));

	workqueue_lock(wq);
	if (!check_flush_done_condition(wq, &flush)) {
		/* node will be remove from flushlist in workqueue_notify */
		dlist_insert_tail(&wq->flushlist, &flush.node);
		err = raw_thread_cond_wait(&flush.cond, &wq->mutex);
		if (err != 0) {
			dlist_delete(&flush.node);
			hm_warn("raw_thread_cond_wait failed, err=%s\n",
				hmstrerror(err));
		}
	}
	workqueue_unlock(wq);

	return err;
}

int hm_workqueue_attr_init(struct workqueue_attr_s *attr, const char *name,
			   unsigned int nr_workers)
{
	int ret = E_HM_OK;

	if (attr == NULL || name == NULL ||
	    nr_workers == 0 || nr_workers > MAX_ACTIVE_WORKS_NUM) {
		ret = E_HM_INVAL;
	}

	if (ret == E_HM_OK) {
		mem_zero_s(*attr);
		attr->nr_active_works = nr_workers;
		attr->sched_policy = SCHED_OTHER;
		ret = strncpy_s(attr->name, WORKQUEUE_NAME_LEN, name, WORKQUEUE_NAME_LEN - 1);
		if (ret != 0) {
			ret = E_HM_INVAL;
		}
	}

	return ret;
}

int hm_workqueue_attr_set_flags(struct workqueue_attr_s *attr, unsigned int flags)
{
	int ret = E_HM_OK;

	if ((flags & (~(WORKQUEUE_FLAG_BOUND_CPU | WORKQUEUE_FLAG_MEMRECLAIM | WORKQUEUE_FLAG_FREEZABLE))) != 0U) {
		ret = E_HM_INVAL;
	} else if ((flags & (WORKQUEUE_FLAG_BOUND_CPU | WORKQUEUE_FLAG_MEMRECLAIM)) ==
		(WORKQUEUE_FLAG_BOUND_CPU | WORKQUEUE_FLAG_MEMRECLAIM)) {
		/* not allowed to set WORKQUEUE_FLAG_BOUND_CPU | WORKQUEUE_FLAG_MEMRECLAIM at the same time */
		ret = E_HM_INVAL;
	}

	if (ret == E_HM_OK && attr == NULL) {
		ret = E_HM_INVAL;
	}

	if (ret == E_HM_OK) {
		attr->flags = flags;
	}
	return ret;
}

/*
 * int nice:
 * nice for sched_policy = SCHED_OTHER
 * priority for sched_policy = SCHED_RR
 */
int hm_workqueue_attr_set_sched(struct workqueue_attr_s *attr, unsigned int sched_policy, int nice)
{
	int ret = E_HM_OK;

	if (attr == NULL || sched_policy >= SCHED_NULL) {
		ret = E_HM_INVAL;
	}

	if (ret == E_HM_OK) {
		if (sched_policy != SCHED_OTHER) {
			if (nice > HM_PRIORITY_WQ || nice < 0) {
				ret = E_HM_INVAL;
			}
		}
	}

	if (ret == E_HM_OK) {
		attr->sched_policy = sched_policy;
		attr->nice = nice;
	}

	return ret;
}

static int check_attr(const struct workqueue_attr_s *attr)
{
	int ret = E_HM_OK;
	unsigned long len;

	if (attr == NULL || attr->nr_active_works == 0U ||
	    attr->nr_active_works > MAX_ACTIVE_WORKS_NUM) {
		ret = E_HM_INVAL;
	}

	if (ret == E_HM_OK) {
		if (attr->sched_policy >= SCHED_NULL) {
			ret = E_HM_INVAL;
		}
	}

	if (ret == E_HM_OK) {
		if (attr->sched_policy != SCHED_OTHER) {
			if (attr->nice > HM_PRIORITY_WQ || attr->nice < 0) {
				ret = E_HM_INVAL;
			}
		}
	}

	if (ret == E_HM_OK) {
		if ((attr->flags &
		     (~(WORKQUEUE_FLAG_BOUND_CPU | WORKQUEUE_FLAG_MEMRECLAIM |
			WORKQUEUE_FLAG_FREEZABLE))) != 0U) {
			ret = E_HM_INVAL;
		} else if ((attr->flags & (WORKQUEUE_FLAG_BOUND_CPU |
					   WORKQUEUE_FLAG_MEMRECLAIM)) ==
			   (WORKQUEUE_FLAG_BOUND_CPU |
			    WORKQUEUE_FLAG_MEMRECLAIM)) {
			ret = E_HM_INVAL;
		}
	}

	if (ret == E_HM_OK) {
		len = strnlen(attr->name, WORKQUEUE_NAME_LEN);
		if (len == 0U || len >= WORKQUEUE_NAME_LEN) {
			ret = E_HM_INVAL;
		}
	}
	return ret;
}

static void workqueue_notify(struct workqueue_s *wq)
{
	struct flush_done *flush = NULL;
	struct flush_done *next = NULL;

	dlist_for_each_entry_safe(flush, next, &wq->flushlist, struct flush_done, node) {
		if (check_flush_done_condition(wq, flush)) {
			dlist_delete(&flush->node);
			(void)raw_thread_cond_broadcast(&flush->cond);
		}
	}
}

static workqueue_post_hook_rc_t workqueue_post_handle_work(struct workqueue_s *wq,
				       void *private)
{
	bool add_nr_works = true;
	workqueue_post_hook_rc_t rc = WORKQUEUE_POSTHOOK_NOADD_WORK;
	struct workqueue_linker_s *linker;
	struct work_s *inactive_work = NULL;
	struct workqueue_linker_s *current_linker = (struct workqueue_linker_s *)private;

	workqueue_lock(wq);
	if (!dlist_empty(&wq->inactive_works)) {
		inactive_work = dlist_first_entry(&wq->inactive_works, struct work_s, node);
		dlist_delete(&inactive_work->node);
		linker = work_linker_of(inactive_work);
		if (linker == current_linker) {
			rc = WORKQUEUE_POSTHOOK_READD_WORK;
			add_nr_works = false;
		}
		workqueue_linker_add_work(linker, inactive_work, current_linker, add_nr_works);
	} else {
		wq->nr_active_works--;
	}
	/*
	 * if wq->nr_active_works == 0, wq may be free.
	 * so call notify with wq mutex to make sure wq is valid.
	 */
	workqueue_notify(wq);
	workqueue_unlock(wq);

	return rc;
}

static void workqueue_init_flags(struct workqueue_s *wq, const struct workqueue_attr_s *attr)
{
	if ((attr->flags & WORKQUEUE_FLAG_BOUND_CPU) != 0U) {
		wq->flags |= WORKQUEUE_FLAG_BOUND_CPU;
	}

	if ((attr->flags & WORKQUEUE_FLAG_MEMRECLAIM) != 0U) {
		wq->flags |= WORKQUEUE_FLAG_MEMRECLAIM;
	}

	if ((attr->flags & WORKQUEUE_FLAG_FREEZABLE) != 0U) {
		wq->flags |= WORKQUEUE_FLAG_FREEZABLE;
	}
}

static void workqueue_rescuer_free(struct workqueue_s *wq)
{
	if (wq->rescuer != NULL) {
		rescuer_destroy(wq->rescuer);
		wq->rescuer = NULL;
	}
}

static int workqueue_rescuer_init(struct workqueue_s *wq, int nice, unsigned int sched_policy)
{
	struct worker_s *rescuer = NULL;
	int ret = E_HM_OK;

	if (workqueue_test_flag(wq, WORKQUEUE_FLAG_MEMRECLAIM)) {
		rescuer = rescuer_create(wq, nice, sched_policy);
		if (rescuer == NULL) {
			ret = E_HM_NOMEM;
			hm_warn("create rescuer failed\n");
		}
	}
	return ret;
}

struct workqueue_s *hm_workqueue_alloc(const struct workqueue_attr_s *attr)
{
	int ret;
	struct workqueue_s *wq = NULL;

	ret = check_attr(attr);
	if (ret == E_HM_OK) {
		wq = (struct workqueue_s *)malloc(sizeof(struct workqueue_s));
		if (wq == NULL) {
			ret = E_HM_NOMEM;
		} else {
			mem_zero_s(*wq);
			raw_mutex_init(&wq->mutex);
			wq->max_active_works = attr->nr_active_works;
			dlist_init(&wq->flushlist);
			dlist_init(&wq->inactive_works);
			wq->post_hook = workqueue_post_handle_work;
			workqueue_init_flags(wq, attr);
			NOFAIL(strncpy_s(wq->name, WORKQUEUE_NAME_LEN, attr->name, WORKQUEUE_NAME_LEN - 1));
		}
	}

	if (ret == E_HM_OK) {
		ret = workqueue_attach_worker_group(wq, attr->nice, attr->sched_policy);
		if (ret != E_HM_OK) {
			hm_warn("alloc workqueue failed ret=%s\n", hmstrerror(ret));
			free(wq);
			wq = NULL;
		}
	}

	if (ret == E_HM_OK) {
		ret = workqueue_rescuer_init(wq, attr->nice, attr->sched_policy);
		if (ret != E_HM_OK) {
			workqueue_detach_worker_group(wq);
			free(wq);
			wq = NULL;
		}
	}

	return wq;
}

int hm_workqueue_destroy(struct workqueue_s *wq)
{
	int ret = E_HM_OK;

	if (wq == NULL) {
		ret = E_HM_INVAL;
	}

	if (ret == E_HM_OK) {
		workqueue_set_flag(wq, WORKQUEUE_FLAG_DESTROYING);
		ret = workqueue_flush(wq, NULL);
		if (ret != E_HM_OK) {
			hm_info("flush work ret=%s\n", hmstrerror(ret));
		}
	}

	if (ret == E_HM_OK) {
		/*
		 * rescuer worker may access linker, so rescuer must destroy before
		 * workqueue_detach_worker_group
		 */
		workqueue_rescuer_free(wq);
		workqueue_detach_worker_group(wq);
		free(wq);
	}

	return ret;
}

struct work_s *workqueue_rescuer_pop_one_active_work(struct workqueue_s *wq)
{
	return rescuer_pop_one_work(linker_wg_of(wq_linker_of(wq, -1)), wq, wq_rescuer_of(wq));
}

static int workqueue_add_work(struct workqueue_s *wq,
			      struct work_s *work,
			      int cpu)
{
	struct workqueue_linker_s *linker = NULL;
	int ret = E_HM_INVAL;

	trace_workqueue_queue_work(work, wq->name, "common");
	workqueue_lock(wq);
	linker = wq_linker_of(wq, cpu);
	if (((wq->flags & WORKQUEUE_FLAG_DESTROYING) != 0U) || (linker == NULL)) {
		ret = E_HM_BUSY;
	} else if (!dlist_empty(&work->node)) {
		/* indicate the work is already in worklist */
		ret = E_HM_BUSY;
	} else if (wq->nr_active_works < wq->max_active_works) {
		workqueue_linker_add_work(linker, work, NULL, true);
		wq->nr_active_works++;
		ret = E_HM_OK;
	} else {
		work_set_linker(work, linker);
		dlist_insert_tail(&wq->inactive_works, &work->node);
		ret = E_HM_OK;
	}

	workqueue_unlock(wq);

	return ret;
}

int hm_work_init(struct work_s *work, work_func_t func)
{
	int err = E_HM_OK;

	if (work == NULL || func == NULL) {
		err = E_HM_INVAL;
	}

	if (err == E_HM_OK) {
		mem_zero_s(*work);
		work->func = func;
		dlist_init(&work->node);
	}
	return err;
}

int hm_workqueue_add_work(struct workqueue_s *wq,
			  struct work_s *work,
			  int cpu)
{
	int ret = E_HM_OK;

	if (wq == NULL || work == NULL) {
		ret = E_HM_INVAL;
	}

	if (ret == E_HM_OK) {
		if (workqueue_test_flag(wq, WORKQUEUE_FLAG_BOUND_CPU)) {
			if (cpu < 0 || cpu >= wq->nr_cpu) {
				ret = E_HM_INVAL;
			}
		}
	}

	if (ret == E_HM_OK) {
		ret = workqueue_add_work(wq, work, cpu);
	}

	if (ret == E_HM_OK) {
		hmwq_debug_push(ptr_to_ulong(work), ptr_to_ulong(__builtin_return_address(0)));
	}

	return ret;
}

int hm_workqueue_flush_work(struct workqueue_s *wq, struct work_s *work)
{
	int ret = E_HM_OK;

	if (wq == NULL || work == NULL) {
		ret = E_HM_INVAL;
	}

	if (ret == E_HM_OK) {
		ret = workqueue_flush(wq, work);
	}

	return ret;
}

int hm_workqueue_flush(struct workqueue_s *wq)
{
	int ret = E_HM_OK;

	if (wq == NULL) {
		ret = E_HM_INVAL;
	}

	if (ret == E_HM_OK) {
		ret = workqueue_flush(wq, NULL);
	}

	return ret;
}

void hm_workqueue_set_idle_timedout(unsigned int timedout)
{
	worker_group_set_idle_timedout(timedout);
}

void hm_workqueue_set_kept_alive_num(int nice, unsigned int cnt)
{
	worker_group_set_kept_alive_num(nice, cnt);
}

static bool work_is_on_inactive_queue(struct workqueue_s *wq, const struct work_s *work)
{
	bool is_on_queue = false;

	struct work_s *inactive_work = NULL;
	dlist_for_each_entry(inactive_work, &wq->inactive_works, struct work_s, node) {
		if (inactive_work == work) {
			is_on_queue = true;
			break;
		}
	}
	return is_on_queue;
}

static int workqueue_cancel_work(struct workqueue_s *wq, struct work_s *work)
{
	struct workqueue_linker_s *linker = NULL;
	int err = E_HM_OK;

	workqueue_lock(wq);
	if (work_is_on_inactive_queue(wq, work)) {
		dlist_delete(&work->node);
	} else {
		err = E_HM_AGAIN;
	}
	workqueue_unlock(wq);

	/* work may be on active queue */
	if (err == E_HM_AGAIN) {
		linker = work_linker_of(work);
		if (is_valid_wq_linker(wq, linker)) {
			err = linker->notify(LINKER_EVENT_CANCEL_WORK, linker, work);
		} else {
			err = E_HM_BUSY;
		}
	}

	return err;
}

int hm_workqueue_cancel_work(struct workqueue_s *wq, struct work_s *work)
{
	int ret = E_HM_OK;

	if (wq == NULL || work == NULL) {
		ret = E_HM_INVAL;
	}

	if (ret == E_HM_OK) {
		ret = workqueue_cancel_work(wq, work);
	}

	return ret;
}

unsigned int hm_workqueue_get_handle_timedout(void)
{
	return worker_group_get_handle_timedout();
}

unsigned int hm_workqueue_get_work_timedout(void)
{
	return worker_group_get_work_timedout();
}

void hm_workqueue_set_handle_timedout(unsigned int timedout)
{
	worker_group_set_handle_timedout(timedout);
}

void hm_workqueue_set_work_timedout(unsigned int timedout)
{
	worker_group_set_work_timedout(timedout);
}

void hm_workqueue_check_status(unsigned int handle_timedout, unsigned int work_timedout)
{
	worker_group_check_status(handle_timedout, work_timedout);
}

/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: Interfaces of worker manager
 * Author: Huawei OS Kernel Lab
 * Create: Tue Dec 03 09:52:16 2024
 */
#include <hongmeng/errno.h>
#include <libhmlog/hmlog.h>
#include <libhmwq/workqueue.h>
#include <libhmsrv_sys/hm_thread.h>
#include <libhmsrv_sys/hm_proc_affinity.h>
#include <libhmsrv_sys/hm_futex.h>
#include <libstrict/strict.h>
#include <libhmsync/raw_mutex.h>
#include <libhmsync/raw_mutex_guard.h>
#include <libhmsync/raw_thread.h>
#include <libhmwq/workqueue.h>
#include <vsync/atomic.h>
#include <lib/dlist.h>
#include <libhmlog/hmlog_ratelimit.h>
#include <libhmsrv_sys/hm_timer.h>

#include <sched.h>
#include "worker_manager.h"

#define WORKER_MANAGER_NAME "worker_manager"

struct worker_manager_s {
	bool inited;
	struct raw_mutex mutex;
	unsigned long long tcb_cref;
	raw_thread_t thread;
	int futex;
	struct dlist_node scale_head; /* scale-out request list head */
};

static struct worker_manager_s g_worker_manager = {
	.inited = false,
	.mutex = RAW_MUTEX_INITIALIZER,
	.tcb_cref = 0ULL,
	.thread = NULL,
	.futex = 0,
	.scale_head = DLIST_HEAD_INIT(g_worker_manager.scale_head),
};

static struct raw_mutex *wm_mutex(void)
{
	return &g_worker_manager.mutex;
}

bool wm_inited(void)
{
	return g_worker_manager.inited;
}

void wm_wait(void)
{
	BUG_ON(!wm_inited());
	if (g_worker_manager.futex == 0) {
#ifdef CONFIG_USER_FUTEX
		int ret = hm_thread_block(&g_worker_manager.futex, 0, NULL, NULL, 0U, NULL);
#else
		int ret = hm_futex_wait(&g_worker_manager.futex, 0, NULL, 0U);
#endif
		if (ret < 0 && ret != E_HM_AGAIN && ret != E_HM_INTR) {
			hm_info("futex wait ret=%s\n", hmstrerror(ret));
		}
	}
	g_worker_manager.futex = 0;
}

void wm_wakeup(void)
{
	BUG_ON(!wm_inited());
	g_worker_manager.futex = 1;
#ifdef CONFIG_USER_FUTEX
	(void)hm_thread_unblock(g_worker_manager.tcb_cref, &g_worker_manager.futex, 0U);
#else
	(void)hm_futex_wake(&g_worker_manager.futex, 1, 0);
#endif
}

static int do_wg_scale_worker(struct worker_group_s *wg)
{
	int ret = E_HM_OK;
	unsigned int nr_scale_threads = 0U;
	unsigned int index;
	struct worker_s *worker = NULL;

	raw_mutex_lock(&wg->mutex);
	raw_mutex_lock(&wg->work_mutex);
	nr_scale_threads = (wg->nr_works > wg->nr_workers)
				   ? (wg->nr_works - wg->nr_workers)
				   : 0U;
	raw_mutex_unlock(&wg->work_mutex);
	raw_mutex_unlock(&wg->mutex);

	if (nr_scale_threads > 0) {
		hm_info("wg:%d/%d/%d/%d try to scale=%d threads, works=%d, "
			"workers=%d\n",
			wg->attr.sched_policy, wg->attr.nice,
			wg->attr.freezable == 0 ? 0 : 1, wg->attr.cpu, (int)nr_scale_threads,
			(int)wg->nr_works, (int)wg->nr_workers);
	}

	for (index = 0U; index < nr_scale_threads; index++) {
		worker = worker_create(wg);
		if (worker == NULL) {
			ret = E_HM_NOMEM;
			break;
		}
	}

	return ret;
}

static void readd_scale_request(struct worker_group_s *wg)
{
	bool insert = false;

	raw_mutex_lock(wm_mutex());
	if (dlist_empty(&wg->scale_node)) {
		dlist_insert(&g_worker_manager.scale_head, &wg->scale_node);
		insert = true;
	}
	raw_mutex_unlock(wm_mutex());

	if (!insert) {
		/* wg had been added by another wm_append_scale_request, put the original
		 * refcnt of wg */
		worker_group_put(wg);
	}
}

#define CREATE_WAIT_TIME 1000U   /* time to wait after create fail */

static void do_handle_scale_request(void)
{
	int ret;
	struct worker_group_s *pos = NULL;

	while (1) {
		pos = NULL;
		raw_mutex_lock(wm_mutex());
		if (!dlist_empty(&g_worker_manager.scale_head)) {
			pos = dlist_last_entry(&g_worker_manager.scale_head,
						struct worker_group_s,
						scale_node);
			dlist_delete(&pos->scale_node);
		}
		raw_mutex_unlock(wm_mutex());
		if (pos == NULL) {
			break;
		}
		ret = do_wg_scale_worker(pos);
		if (ret == E_HM_OK) {
			worker_group_put(pos);
		} else {
			hm_error_ratelimited("failed to do wg scale ret=%s\n", hmstrerror(ret));
			readd_scale_request(pos);
			(void)hm_usleep(CREATE_WAIT_TIME);
		}
	}
}

void *wm_thread(void *_wm)
{
	UNUSED(_wm);

	while (!wm_inited()) {
		(void)hm_thread_yield();
	}

	while (1) {
		wm_wait();
		do_handle_scale_request();
#ifdef __HOST_UT__
		break;
#endif
	}

	return NULL;
}

static int wm_thread_create(struct worker_manager_s *wm, void *(*func)(void *_wm))
{
	raw_thread_attr_t thread_attr;
	int ret = raw_thread_attr_init(&thread_attr);
	if (ret != E_HM_OK) {
		hm_warn("raw_thread_attr_init failed, ret=%s\n", hmstrerror(ret));
	}

	if (ret == E_HM_OK) {
		ret = raw_thread_create(&wm->thread, &thread_attr, func, wm);
	}

	if (ret == E_HM_OK) {
		wm->tcb_cref = raw_thread_cref_of(wm->thread);
		(void)hm_thread_setname(raw_thread_cref_of(wm->thread), WORKER_MANAGER_NAME, NULL);
	}
	return ret;
}

int wm_init(void)
{
	int ret = E_HM_OK;
	raw_mutex_lock(wm_mutex());
	if (!wm_inited()) {
		ret = wm_thread_create(&g_worker_manager, wm_thread);
		if (ret == E_HM_OK) {
			g_worker_manager.inited = true;
		} else {
			hm_error("init worker manager failed ret=%s\n", hmstrerror(ret));
		}
	}
	raw_mutex_unlock(wm_mutex());
	return ret;
}

int wm_append_scale_request(struct worker_group_s *wg)
{
	int ret = E_HM_OK;
	int rc = 0;
	bool insert = false;

	BUG_ON(!wm_inited());

	rc = worker_group_get(wg);
	if (rc <= 0) {
		ret = E_HM_INVAL;
	}

	if (ret == E_HM_OK) {
		raw_mutex_lock(wm_mutex());
		if (dlist_empty(&wg->scale_node)) {
			dlist_insert(&g_worker_manager.scale_head, &wg->scale_node);
			insert = true;
		}
		raw_mutex_unlock(wm_mutex());
		if (!insert) {
			worker_group_put(wg);
		} else {
			wm_wakeup();
		}
	}

	return ret;
}

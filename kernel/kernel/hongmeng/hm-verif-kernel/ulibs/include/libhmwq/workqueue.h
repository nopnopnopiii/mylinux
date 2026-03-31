/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: Interfaces of workqueue
 * Author: Huawei OS Kernel Lab
 * Create: Fri Oct 18 15:18:46 2024
 */

#ifndef LIBHMWQ_WORKQUEUE_H
#define LIBHMWQ_WORKQUEUE_H

#include <libhmsync/raw_mutex.h>
#include <libhmsync/raw_thread_cond.h>
#include <libhmsync/raw_mutex_guard.h>
#include <libhmsync/raw_scopedptr.h>
#include <libhmsync/raw_thread.h>
#include <libalgo/rb_htable.h>
#include <lib/dlist.h>

#define WORKQUEUE_FLAG_BOUND_CPU  	0x1U    /* bound cpu */
#define WORKQUEUE_FLAG_MEMRECLAIM	0x2U    /* used for memory reclaim work, not allowed to set with BOUND_CPU */
#define WORKQUEUE_FLAG_FREEZABLE	0x4U    /* used for freezable work */

#define WORKQUEUE_NAME_LEN 16U
#define EVENT_NAME_LEN	    8U

struct work_s;
struct workqueue_s;
typedef int (*work_func_t)(struct work_s *);

typedef enum {
	WORKQUEUE_POSTHOOK_NOADD_WORK = 0, /* indicate didn't add inactive work to current
					      linker, should decrease wg->nr_works */
	WORKQUEUE_POSTHOOK_READD_WORK /* indicate add inactive work to current linker, keep
					 wg->nr_works */
} workqueue_post_hook_rc_t;

typedef workqueue_post_hook_rc_t (*workqueue_post_hook_t)(struct workqueue_s *wq, void *private);

struct work_s {
	work_func_t func;
	void *private;
	/* linked to worklist */
	struct dlist_node node;
};

struct workqueue_s {
	unsigned int flags;
	unsigned int nr_active_works;
	unsigned int max_active_works;
	int nr_cpu;
	void *private;
	void *rescuer;
	struct dlist_node inactive_works;
	struct dlist_node flushlist;
	struct raw_mutex mutex;
	char name[WORKQUEUE_NAME_LEN];
	workqueue_post_hook_t post_hook;
};

struct workqueue_attr_s {
	/*
	 * nice for sched_policy = SCHED_OTHER
	 * priority for sched_policy = SCHED_RR
	 */
	int nice;
	unsigned int flags;
	/* max number of active work */
	unsigned int nr_active_works;
	unsigned int sched_policy;
	/* name of workqueue */
	char name[WORKQUEUE_NAME_LEN];
};

static inline void workqueue_set_flag(struct workqueue_s *wq, unsigned int flag)
{
	RAW_MUTEX_GUARD(_, &wq->mutex);
	wq->flags |= flag;
}

static inline bool workqueue_test_flag(struct workqueue_s *wq, unsigned int flag)
{
	RAW_MUTEX_GUARD(_, &wq->mutex);
	return ((wq->flags & flag) != 0U);
}

int hm_workqueue_attr_init(struct workqueue_attr_s *attr, const char *name,
			   unsigned int nr_workers);
int hm_workqueue_attr_set_sched(struct workqueue_attr_s *attr, unsigned int sched_policy, int nice);
int hm_workqueue_attr_set_flags(struct workqueue_attr_s *attr, unsigned int flags);
struct workqueue_s *hm_workqueue_alloc(const struct workqueue_attr_s *attr);
int hm_workqueue_destroy(struct workqueue_s *wq);
int hm_workqueue_add_work(struct workqueue_s *wq,
			  struct work_s *work,
			  int cpu);
int hm_work_init(struct work_s *work, work_func_t func);
/*
 * notice: work and wq must match, otherwise the interface may be permanently blocked
 * if work is inserted into another wq.
 */
int hm_workqueue_flush_work(struct workqueue_s *wq, struct work_s *work);
int hm_workqueue_flush(struct workqueue_s *wq);
void hm_workqueue_set_idle_timedout(unsigned int timedout);
void hm_workqueue_set_kept_alive_num(int nice, unsigned int cnt);
int hm_workqueue_cancel_work(struct workqueue_s *wq, struct work_s *work);
unsigned int hm_workqueue_get_handle_timedout(void);
unsigned int hm_workqueue_get_work_timedout(void);
void hm_workqueue_set_handle_timedout(unsigned int timedout);
void hm_workqueue_set_work_timedout(unsigned int timedout);
void hm_workqueue_check_status(unsigned int handle_timedout, unsigned int work_timedout);
void hmwq_debug_print(void);
#endif

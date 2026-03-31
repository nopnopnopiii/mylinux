/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: Interfaces of worker
 * Author: Huawei OS Kernel Lab
 * Create: Fri Oct 18 15:52:47 2024
 */

#ifndef LIBHMWQ_WORKER_H
#define LIBHMWQ_WORKER_H

#include <libhmsync/raw_mutex.h>
#include <libhmsync/raw_mutex_guard.h>
#include <libhmsync/raw_thread.h>
#include <libhmwq/workqueue.h>
#include <libhmsrv_sys/hm_dump.h>
#include <vsync/atomic.h>
#include <lib/dlist.h>

#define WORKER_GROUP_IN_TABLE 0x1U

enum linker_event {
	LINKER_EVENT_POST_HANDLE_WORK = 0,
	LINKER_EVENT_CANCEL_WORK,
	LINKER_EVENT_MAX,
};

struct workqueue_linker_s;
typedef int (*linker_notify_hook_t)(enum linker_event event,
	struct workqueue_linker_s *linker, struct work_s *work);

typedef int (*linker_event_hook_t)(struct workqueue_linker_s *linker, struct work_s *work);

typedef union {
	uint64_t key;
	struct {
		int nice;  /* nice level */
		int freezable     : 1;    /* freezable wg */
		int sched_policy  : 4;    /* sched policy */
		int reserved      : 11;   /* reserved */
		int cpu           : 16;   /* bound cpu */
	};
} worker_group_attr_u;

struct worker_group_s {
	worker_group_attr_u attr;
	unsigned int flags;
	unsigned int nr_workers;
	unsigned int nr_works;
	/* Record the time when workergroup last processed a work */
	__u64 last_handle_time;
	/* protect worker and flags */
	struct raw_mutex mutex;
	/* protect worklist */
	struct raw_mutex work_mutex;
	struct dlist_node workers;
	struct dlist_node idle_workers;
	struct dlist_node worklist;
	/* refcnt is used for record how many linker linked to the wg, when
	 * refcnt equal to 0, means no linker links the wg, try to destroy all
	 * worker threads */
	struct raw_refcnt refcnt;
	/* mem_refcnt is used for record how many worker thread hold the wg,
	 * when mem_refcnt equal to 0, free the memory of wg */
	struct raw_refcnt mem_refcnt;
	/* linked to wg table rbt */
	struct rbt_hnode hash_node;
	struct dlist_node scale_node;
	/* linked to wg table list */
	struct dlist_node wg_node;
};

struct workqueue_linker_s {
	struct worker_group_s *group;
	struct workqueue_s *wq;
	linker_notify_hook_t notify;
};

struct worker_s {
	char name[WORKQUEUE_NAME_LEN];
	int futex;
	unsigned int flags;
	unsigned long long tcb_cref;
	/* Record the time when the work started */
	__u64 start_time;
	work_func_t current_work_func;
	raw_thread_t thread;
	struct raw_mutex mutex;
	struct worker_group_s *wg;
	/* linked to wg */
	struct dlist_node node;
	/* work which the worker is handling */
	vatomicptr(struct work_s *) current_work;
	/* rescuer wq */
	struct workqueue_s *wq;
};

struct worker_group_check_attr {
	__u64 timeout_time_handle;
	__u64 timeout_time_work;
	__u64 cur_time;
};

static inline struct worker_s *wq_rescuer_of(struct workqueue_s *wq)
{
	return (struct worker_s *)wq->rescuer;
}

static inline struct worker_group_s *linker_wg_of(struct workqueue_linker_s *linker)
{
	return linker->group;
}

static inline struct workqueue_s *linker_wq_of(struct workqueue_linker_s *linker)
{
	return linker->wq;
}

static inline struct workqueue_linker_s *work_linker_of(struct work_s *work)
{
	return (struct workqueue_linker_s *)work->private;
}

static inline void work_set_linker(struct work_s *work, struct workqueue_linker_s *linker)
{
	work->private = (void *)linker;
}

static inline int worker_group_get(struct worker_group_s *wg)
{
	return raw_refcnt_get(&wg->refcnt);
}

static inline void worker_group_put(struct worker_group_s *wg)
{
	(void)raw_refcnt_put(&wg->refcnt);
}

/* if cpu < worker_group_cpu_nr_of() && cpu >= 0, worker will bind cpu. */
struct workqueue_linker_s *workqueue_linker_alloc(struct workqueue_s *wq, int nice, int cpu,
						  unsigned int sched_policy);
void workqueue_linker_free(struct workqueue_linker_s *linker);
void workqueue_linker_add_work(struct workqueue_linker_s *linker, struct work_s *work,
			       const struct workqueue_linker_s *last_linker, bool add_nr_works);
int worker_group_cpu_nr_of(void);
bool work_is_pending(struct work_s *work, struct worker_group_s *wg);
void *worker_thread(void *worker);
void *rescuer_thread(void *worker);
struct worker_s *worker_create(struct worker_group_s *wg);
void worker_group_set_idle_timedout(unsigned int timedout);
void worker_group_set_kept_alive_num(int nice, unsigned int cnt);
struct worker_s *rescuer_create(struct workqueue_s *wq, int nice, unsigned int sched_policy);
void rescuer_destroy(struct worker_s *rescuer);
struct work_s *rescuer_pop_one_work(struct worker_group_s *wg, struct workqueue_s *wq,
				    struct worker_s *rescuer);
struct work_s *workqueue_rescuer_pop_one_active_work(struct workqueue_s *wq);
unsigned int worker_group_get_handle_timedout(void);
unsigned int worker_group_get_work_timedout(void);
void worker_group_set_handle_timedout(unsigned int timedout);
void worker_group_set_work_timedout(unsigned int timedout);
void worker_group_check_status(unsigned int handle_timedout, unsigned int work_timedout);

#endif

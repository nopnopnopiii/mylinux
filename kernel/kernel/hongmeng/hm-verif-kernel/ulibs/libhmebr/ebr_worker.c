/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Ebr worker thread to recycling ebr thread
 * Author: Huawei OS Kernel Lab
 * Create: Sat Mar 8 15:00:51 2025
 */
#include "ebr_worker.h"
#include <malloc.h>
#include <vsync/atomic.h>
#include <hongmeng/errno.h>
#include <libhmlog/hmlog.h>
#include <libmem/debug.h>
#include <hmkernel/attributes/hmattributes.h>
#ifdef __HOST_LLT__
#include <libstrict/strict.h>
#endif
#include <libhmsrv_sys/hm_thread.h>
#include "cb_stack.h"
#include "ebr_common.h"

#include <libhmebr/ebr.h>

__hmattr_tag(EBR);

#ifdef __HOST_LLT__
int ebr_worker_register(struct epoch_set *es)
{
	return E_HM_OK;
}

int ebr_worker_mgr_init(void)
{
	return E_HM_OK;
}
#else
static struct ebr_worker_mgr worker_mgr = {0};

static inline struct raw_mutex *ebr_call_lock_of(struct ebr_worker_mgr *mgr)
{
	return &(mgr->call_mgr.call_lock);
}

static inline struct raw_thread_cond *ebr_call_cond_of(struct ebr_worker_mgr *mgr)
{
	return &(mgr->call_mgr.call_cond);
}

static inline struct raw_mutex *ebr_es_dlist_lock_of(struct ebr_worker_mgr *mgr)
{
	return &(mgr->dlist_mgr.es_dlist_lock);
}

static inline struct dlist_node *ebr_es_head_of(struct ebr_worker_mgr *mgr)
{
	return &(mgr->dlist_mgr.es_head);
}

static inline void ebr_set_wtid(raw_thread_t thread_id)
{
	worker_mgr.wthread_mgr.ebr_worker_wtid = thread_id;
}

static inline raw_thread_t ebr_get_wtid_of(struct ebr_worker_mgr *mgr)
{
	return mgr->wthread_mgr.ebr_worker_wtid;
}

#define EE_DUMP_SIZE 64
static void ebr_dump(const struct epoch_set *es, struct ebr_entry *ee)
{
	if (es != NULL) {
		hm_error("es info: reclaim_watermark = %d name = %s\n",
			es->reclaim_watermark, es->name);
		dump_mem_content((uintptr_t)es, sizeof(struct epoch_set));
		if (es->call_obj) {
			dump_mem_content((uintptr_t)(es->call_obj), sizeof(struct call_ebr_obj));
		}
	}

	if (ee != NULL) {
		/* 2 * EE_DUMP_SIZE to dump mem before and after ee object */
		dump_mem_content((uintptr_t)ee - EE_DUMP_SIZE, 2 * EE_DUMP_SIZE);
	}
}

#define EBR_BUG_ON(cond, es, ee)	\
do {					\
	bool _c = (cond);		\
	if (_c) {			\
		ebr_dump(es, ee);	\
		BUG_ON(true, #cond);	\
	}				\
} while (0)

static int ebr_set_worker_name(raw_thread_t tid, const char *name)
{
	int err = hm_thread_setname(raw_thread_cref_of(tid), name, NULL);
	if (err < 0) {
		hm_error("set ebr worker name[%s] failed, err[%s]\n",
			 name, hmstrerror(err));
	}
	return err;
}

void ebr_send_batch_signal(bool blocking)
{
	int ret = E_HM_OK;
	struct raw_mutex *call_lock = ebr_call_lock_of(&worker_mgr);
	struct raw_thread_cond *call_cond = ebr_call_cond_of(&worker_mgr);

	if (blocking) {
		raw_mutex_lock(call_lock);
	} else {
		ret = raw_mutex_trylock(call_lock);
	}
	if (ret == E_HM_OK) {
		(void)raw_thread_cond_signal(call_cond);
		raw_mutex_unlock(call_lock);
	}
}

static void ebr_set_worker_state(enum worker_state state_type)
{
	__write_once(worker_mgr.wthread_mgr.state, state_type);
}

bool ebr_check_batch_triggered(const struct epoch_set *es)
{
	return raw_atomic_int_read_relaxed(&es->call_obj->call_watermark) >=
	       es->reclaim_watermark;
}

static bool ebr_check_worker_stop(void)
{
	return __read_once(worker_mgr.wthread_mgr.state) == EBR_WORKER_STOP;
}

static void ebr_do_batch_reclaim(struct epoch_set *es)
{
	struct cb_stack_entry *entry_head = NULL;
	struct cb_stack_entry *entry = NULL;
	struct cb_stack_entry *next = NULL;
	struct call_ebr_obj *obj = ebr_dereference(es->call_obj);
	int count = 0;

	if (obj != NULL) {
		entry_head = cb_stack_pop_all(&obj->cb_head);
		/* Waiting for readers to leave critical section */
		(void)synchronize_ebr(es);
		/* For now on, it's safe to excute callbacks of writers */
		cb_stack_for_each_continue_safe(entry, next, entry_head) {
			struct ebr_entry *ee = container_of(entry,
							    struct ebr_entry,
							    stack_entry);
			EBR_BUG_ON(ee->cb_func == NULL, es, ee);
			ee->cb_func(ee);
			count++;
		}
		(void)raw_atomic_int_sub_relaxed(&obj->call_watermark, count);
	}
}

static void create_filtered_chain(struct dlist_node *recycle)
{
	struct epoch_set *curr = NULL;
	struct dlist_node *es_head = ebr_es_head_of(&worker_mgr);

	dlist_for_each_entry(curr, es_head, struct epoch_set, es_node) {
		if (ebr_check_batch_triggered(curr)) {
			struct triggered_es *new = ebr_malloc(sizeof(struct triggered_es));
			if (new == NULL) {
				hm_info("NO_MEM to malloc in func create_filtered_chain\n");
				break;
			}
			new->es = curr;
			dlist_insert(recycle, &new->node);
		}
	}
}

static void ebr_find_recyclable_es(void)
{
	DLIST_HEAD(recycle);
	struct raw_mutex *es_dlist_lock = ebr_es_dlist_lock_of(&worker_mgr);

	raw_mutex_lock(es_dlist_lock);
	if (!dlist_empty(ebr_es_head_of(&worker_mgr))) {
		create_filtered_chain(&recycle);
	}
	raw_mutex_unlock(es_dlist_lock);

	if (!dlist_empty(&recycle)) {
		struct triggered_es *now = NULL;
		struct triggered_es *next = NULL;
		dlist_for_each_entry_safe(now, next, &recycle, struct triggered_es, node) {
			ebr_do_batch_reclaim(now->es);
			dlist_delete(&now->node);
			ebr_free(now);
		}
	}
}

static void *call_ebr_worker(void *arg)
{
	UNUSED(arg);
	struct raw_mutex *call_lock = ebr_call_lock_of(&worker_mgr);
	struct raw_thread_cond *call_cond = ebr_call_cond_of(&worker_mgr);

	/* this while loop will be ended during epoch set destruction process */
	while (!ebr_check_worker_stop()) {
		raw_mutex_lock(call_lock);
		(void)raw_thread_cond_wait(call_cond, call_lock);
		raw_mutex_unlock(call_lock);
		ebr_find_recyclable_es();
	}
	/*
	 * Considering reclaimation signaled in batch, so
	 * there may have some callbacks left to be processed
	 */
	ebr_find_recyclable_es();

	return NULL;
}

void ebr_do_reset_worker_thread(void)
{
	ebr_set_worker_state(EBR_WORKER_STOP);
	ebr_send_batch_signal(true);
	(void)raw_thread_join(ebr_get_wtid_of(&worker_mgr), NULL);
	ebr_set_wtid(NULL);
}

static int ebr_do_worker_thread_create(void)
{
	char ebr_worker_name[] = "call_ebr";
	int ret = E_HM_OK;
	struct raw_thread_cond *call_cond = ebr_call_cond_of(&worker_mgr);

	ebr_set_worker_state(EBR_WORKER_START);

	ret = raw_thread_cond_init(call_cond, NULL);
	if (ret != E_HM_OK) {
		goto cond_err;
	}

	ret = raw_thread_create(&(worker_mgr.wthread_mgr.ebr_worker_wtid),
			NULL, call_ebr_worker, NULL);
	if (ret != E_HM_OK) {
		goto destroy_cond;
	}
	/* Set call_ebr worker name, failure is not allowed here!!! */
	ret = ebr_set_worker_name(ebr_get_wtid_of(&worker_mgr), ebr_worker_name);
	if (ret != E_HM_OK) {
		ebr_do_reset_worker_thread();
	}

destroy_cond:
	if (ret != E_HM_OK) {
		(void)raw_thread_cond_destroy(call_cond);
	}
cond_err:
	return ret;
}

int ebr_worker_mgr_init(void)
{
	int ret = E_HM_OK;

	if (!worker_mgr.inited) {
		raw_mutex_init(ebr_call_lock_of(&worker_mgr));
		raw_mutex_init(ebr_es_dlist_lock_of(&worker_mgr));
		dlist_init(ebr_es_head_of(&worker_mgr));
		ebr_set_wtid(NULL);
		ret = ebr_do_worker_thread_create();
		if (ret == E_HM_OK) {
			worker_mgr.inited = true;
		}
	}

	return ret;
}

/*
 * this func must be used after ebr_worker_mgr_init,
 * sysmgr process has been inited, but other processes
 * still need call ebr_worker_mgr_init first
 * before call ebr_worker_register
 */
int ebr_worker_register(struct epoch_set *es)
{
	int ret = E_HM_OK;
#ifdef __HOST_UT__
	if (!worker_mgr.inited) {
		int err;
		err = ebr_worker_mgr_init();
		BUG_ON(err != E_HM_OK, "ebr_worker_mgr_init failed: %s\n", hmstrerror(err));
	}
#endif
	if (worker_mgr.inited) {
		struct raw_mutex *es_dlist_lock = ebr_es_dlist_lock_of(&worker_mgr);
		raw_mutex_lock(es_dlist_lock);
		if (!es->es_in_dlist) {
			dlist_insert(ebr_es_head_of(&worker_mgr), &es->es_node);
			es->es_in_dlist = true;
		}
		raw_mutex_unlock(es_dlist_lock);
	} else {
		ret = E_HM_NOOBJ;
	}

	return ret;
}

void ebr_worker_unregister(struct epoch_set *es)
{
	if (worker_mgr.inited) {
		struct raw_mutex *es_dlist_lock = ebr_es_dlist_lock_of(&worker_mgr);
		raw_mutex_lock(es_dlist_lock);
		if (es->es_in_dlist) {
			dlist_delete(&es->es_node);
			es->es_in_dlist = false;
		}
		raw_mutex_unlock(es_dlist_lock);
	}
}
#endif

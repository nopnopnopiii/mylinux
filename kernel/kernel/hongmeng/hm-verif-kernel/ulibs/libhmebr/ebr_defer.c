/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2020. All rights reserved.
 * Description: Implementation of ebr deferring synchronization
 * Author: Huawei OS Kernel Lab
 * Create: Wed Jul 29 10:55:00 2020
 */
#include "ebr_defer.h"

#include <vsync/atomic.h>
#ifdef __HOST_LLT__
#include <libstrict/strict.h>
#endif
#include "cb_stack.h"
#include "ebr_common.h"

__hmattr_tag(EBR);

#ifdef __HOST_LLT__
int call_ebr_obj_create(struct epoch_set *es)
{
	return E_HM_OK;
}

void call_ebr_obj_destroy(struct epoch_set *es)
{
	UNUSED(es);
}

int call_ebr(struct epoch_set *es, struct ebr_entry *entry,
	     void (*cb_func)(struct ebr_entry *entry))
{
	UNUSED(es);
	UNUSED(entry);
	UNUSED(cb_func);

	return E_HM_OK;
}

#else

/* Initializaiton lock must be hold before calling this function */
int call_ebr_obj_create(struct epoch_set *es)
{
	int ret = E_HM_OK;
	struct call_ebr_obj *obj = NULL;

	if (es->call_obj == NULL) {
		obj = (struct call_ebr_obj *)call_ebr_obj_malloc(sizeof(struct call_ebr_obj));
		if (obj == NULL) {
			ret = E_HM_NOMEM;
		} else {
			cb_stack_init(&obj->cb_head);
			raw_atomic_int_init(&obj->call_watermark, 0);

			/* Assign es->call_obj after its initializaiton */
			ebr_assign_pointer(es->call_obj, obj);
		}
	}

	return ret;
}

/* Initializaiton lock must be hold before calling this function */
void call_ebr_obj_destroy(struct epoch_set *es)
{
	if ((es != NULL) && (es->call_obj != NULL)) {
		ebr_worker_unregister(es);
		call_ebr_obj_free(es->call_obj);
		es->call_obj = NULL;
	}
}

static int
do_call_ebr(struct epoch_set *es, struct ebr_entry *entry,
	    void (*cb_func)(struct ebr_entry *entry))
{
	int ret = E_HM_OK;
	/*
	 * call_obj should not be null, if so, object logically removed has
	 * not been referenced by any readers and it's safe to do reclaimation
	 */
	struct call_ebr_obj *obj = ebr_dereference(es->call_obj);
	if (obj == NULL) {
		cb_func(entry);
	} else {
		ret = ebr_worker_register(es);
		if (ret >= 0) {
			entry->cb_func = cb_func;
			cb_stack_push(&obj->cb_head, &entry->stack_entry);
			smp_wmb();
			(void)raw_atomic_int_inc_relaxed(&obj->call_watermark);
			/* Check if it's ready to do batch reclaimation */
			if (ebr_check_batch_triggered(es)) {
				/*
				 * Send the batch signal with non-blocking semantic to worker
				 * considering others may send signal at the same time, so it will
				 * return success always.
				 */
				ebr_send_batch_signal(false);
			}
		} else {
			hm_error("ebr_worker_register failed, ret is %d\n", ret);
		}
	}
	return ret;
}

int call_ebr(struct epoch_set *es, struct ebr_entry *entry,
	     void (*cb_func)(struct ebr_entry *entry))
{
	int ret = E_HM_INVAL;

	if ((es != NULL) && (entry != NULL) && (cb_func != NULL)) {
		ret = do_call_ebr(es, entry, cb_func);
	}

	return ret;
}

#endif

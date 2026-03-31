/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: ulibs for raw_thread_list_lock
 * Author: Huawei OS Kernel Lab
 * Create: Thu Jul 17 10:36:53 2025
 */

#include <hongmeng/types.h>
#include <hongmeng/errno.h>
#include <hongmeng/compiler.h>
#include <libhmsync/atomic.h>
#include <libhmsync/raw_thread.h>
#include <libstrict/strict.h>
#include <libhmsrv_sys/hm_futex.h>
#include <libsysif/sysmgr/api.h>
#include <libhmlog/hmlog_ratelimit.h>
#include "raw_thread_impl.h"

/*
 * This interface is used to protect the shared stack address when a
 * detach-raw_thread exits. The lock is released after the raw_thread
 * exits. Therefore, the unlock interface is not provided.
 */
void raw_thread_list_lock(volatile int *raw_tl_lock)
{
	struct raw_thread *self = __raw_thread_self();
	int tid = CMPT_THREAD_REG(self, tid);
	int val = *raw_tl_lock;

	if (val != tid) {
		while ((val = raw_atomic_int_cas(ptr_to_type(raw_tl_lock,
						 raw_atomic_int_t *), 0, tid)) != 0) {
			int ret = lsyscall_thread_futex(ptr_to_type(raw_tl_lock, int *),
						   __FUTEX_OP_WAIT, val, 0, NULL, 0);
			if (ret != 0) {
				hm_error_ratelimited("failed to wait:%d\n", ret);
			}
		}
	}
}

/*
 * This interface is used to protect the global thread list when a
 * joinable-raw_thread exits. The lock is released after the raw_thread
 * exits. Therefore, the unlock interface is not provided.
 */
void raw_thread_futex_lock(struct raw_thread *target)
{
	int tid;

	while ((tid = CMPT_THREAD_REG(target, tid)) != 0) {
		int ret = lsyscall_thread_futex(CMPT_THREAD_REF(target, tid), __FUTEX_OP_WAIT,
						tid, 0, NULL, 0);
		if (ret != 0) {
			hm_error_ratelimited("failed to wait:%d\n", ret);
		}
	}
}

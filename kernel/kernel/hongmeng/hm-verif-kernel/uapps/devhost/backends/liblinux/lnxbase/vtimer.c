/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023. All rights reserved.
 * Description: vtimer pal interfaces
 * Author: Huawei OS Kernel Lab
 * Create: Tue Mar 14 11:36:50 2023
 */
#include <limits.h>
#include <hongmeng/errno.h>
#include <hmkernel/kvic_timer_module.h>
#include <hmkernel/cpuset.h>
#include <libhmsrv_sys/hm_timer.h>
#include <libhmsrv_sys/hm_module.h>
#include <libhmsrv_sys/hm_sysctrl.h>
#include <devhost/log.h>
#include <devhost/utils.h>
#include <libpreempt/preempt.h>
#include "../../../utils/utils.h"
#include "../../../devhost_backend.h"

#include <lnxbase/lnxbase.h>

static rref_t module_rref;

int lnxbase_vtimer_init(event_handler_p handler_func, thread_init_p init_func,
			uint32_t cpu_mask)
{
	int ret = E_HM_OK;

	if ((handler_func == NULL) || (init_func == NULL) || (cpu_mask == 0U)) {
		dh_error("invalid parameters\n");
		ret = E_HM_INVAL;
	}

	if (ret == E_HM_OK) {
		module_rref = hm_module_open(KVIC_TIMER_MODULE_NAME);
		if (IS_REF_ERR(module_rref)) {
			dh_error("failed to open kvic timer module (%s), err=%s\n",
				KVIC_TIMER_MODULE_NAME, hmstrerror(REF_TO_ERR(module_rref)));
			ret = E_HM_NODEV;
		}
	}

	if (ret == E_HM_OK) {
		ret = devhost_vtimer_bind(handler_func, init_func, module_rref, cpu_mask);
		if (ret != E_HM_OK) {
			dh_error("binding devhost vtimer to thread failed, ret=%s\n", hmstrerror(ret));
			hm_module_close(module_rref);
		}
	}

	return -hmerrno2posix(ret);
}

#if !defined(CONFIG_TIMERKIT_LEVEL_TIMER)
static long long expire_ns_to_ts(int expires_ns)
{
	unsigned long long tock;
	long long timeout = (long long)expires_ns;
	struct timespec ts;
	ts.tv_sec = 0;
	ts.tv_nsec = 0;

	if (expires_ns >= 0) {
		ts.tv_sec += (long)(expires_ns / NSEC_PER_SEC);
		ts.tv_nsec += (long)(expires_ns % NSEC_PER_SEC);

		(void)timespec_to_values(&ts, &tock);
		timeout = (long long)tock;
	}

	return timeout;
}
#endif

int lnxbase_vtimer_set_next_event(int expires_ns)
{
	int ret = E_HM_OK;
#if !defined(CONFIG_TIMERKIT_LEVEL_TIMER)
	long long timeout = expire_ns_to_ts(expires_ns);
#else
	long long timeout = (long long)expires_ns;
#endif

	if (IS_REF_ERR(module_rref)) {
		return -hmerrno2posix(E_HM_INVAL);
	}

	ret = hm_module_ioctl(module_rref, __KVIC_TIMER_SET_NEXT_EVENT,
			      &timeout, sizeof(timeout), NULL, 0);

	return -hmerrno2posix(ret);
}

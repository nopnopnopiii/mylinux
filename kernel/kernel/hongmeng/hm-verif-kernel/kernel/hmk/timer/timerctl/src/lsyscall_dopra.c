/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2022. All rights reserved.
 * Description: Implementation of time
 * Author: Huawei OS Kernel Lab
 * Create: Sat Feb 29 11:31:37 2020
 */

#include <lib/div.h>
#include <hmkernel/rtc.h>
#include <hmkernel/tcb.h>
#include <hmkernel/klocks.h>
#include <hmkernel/syscall.h>
#include <hmkernel/mm/udata.h>
#include <hmkernel/timer/time.h>
#include <hmkernel/timer/timer.h>
#include <hmkernel/timer/vtimekeep.h>
#include <hmkernel/trace/events/trace_list.h>
#include <hmkernel/capability/cap_permission.h>

struct tcb_s *hmk_timerctl_lsyscall_dopra_tick(struct tcb_s *caller, void *ticks)
{
	int err = E_HM_OK;
	u64 tock = 0ULL;

	UNUSED(caller);

	if (ticks == NULL) {
		err = E_HM_POSIX_FAULT;
	} else {
		tock = vtimekeep_tock();
		err = copy_to_user_faultin(ticks, &tock, sizeof(tock));
	}

	return ERR_TO_TCB(err);
}

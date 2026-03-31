/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: sysfast tock read
 * Author: Huawei OS Kernel Lab
 * Create: Fri Apr 26 17:05:47 2024
 */

#include <hmk/timer/timerctl.h>

#include <hmkernel/uaccess.h>
#include <hmkernel/tcb.h>

struct tcb_s *hmk_timerctl_sysfast_tock_read(
		struct tcb_s *caller, unsigned int clkid, u64 *__user tock_urp)
{
	int err = E_HM_OK;
	struct hmk_timeunit_s curr_unit = HMK_TIMEUNIT_MAX;

	switch (clkid) {
	case LSYSCALL_CLOCK_REALTIME:
		curr_unit = hmk_timereal_of(hmk_time_real_read());
		break;
	case LSYSCALL_CLOCK_MONOTONIC:
		curr_unit = hmk_timemono_of(hmk_time_mono_read());
		break;
	case LSYSCALL_CLOCK_REALTIME_COARSE:
		curr_unit = hmk_timereal_of(hmk_time_real_coarse_read());
		break;
	case LSYSCALL_CLOCK_MONOTONIC_COARSE:
		curr_unit = hmk_timemono_of(hmk_time_mono_coarse_read());
		break;
	case LSYSCALL_CLOCK_BOOTTIME:
		curr_unit = hmk_timeboot_of(hmk_time_boot_read());
		break;
	default:
		err = E_HM_NOSYS;
		break;
	}

	if (err == E_HM_OK) {
		u64 tock_data = hmk_timehwcnt_of(hmk_time_unit_to_hwcnt(curr_unit));
		err = copy_to_user_faultin(tock_urp, &tock_data, sizeof(tock_data));
	}
	tcb_set_retval(caller, err);
	return ERR_TO_TCB(err);
}

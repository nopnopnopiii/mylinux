/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2022. All rights reserved.
 * Description: Implementation of time
 * Author: Huawei OS Kernel Lab
 * Create: Sat Feb 29 11:31:37 2020
 */

#include <hmk/timer/timerctl.h>
#include <hmk/timer/timerctl_utils.h>

#include <hmkernel/tcb.h>
#include <hmkernel/uaccess.h>

struct tcb_s *hmk_timerctl_lsyscall_clock_gettime(struct tcb_s *caller, unsigned int clk_id, void __user *ts)
{
	int err = E_HM_OK;
	struct hmk_timeunit_s timeunit;

	if (ts == NULL) {
		err = E_HM_POSIX_FAULT;
	} else {
		err = hmk_time_clock_gettime(clk_id, &timeunit);
		if (err == E_HM_INVAL) {
			err = E_HM_NOSYS;
		}
	}

	if (err == E_HM_OK) {
		struct ktimespec kts = timeunit_to_ktimespec(timeunit);

		if (tcb_is_32bit(caller)) {
			struct ktimespec32 kts32 = ktimespec_to_ktimespec32(kts);
			err = copy_to_user_faultin(ts, &kts32, sizeof(kts32));
		} else {
			err = copy_to_user_faultin(ts, &kts, sizeof(kts));
		}
	}

	return ERR_TO_TCB(err);
}

struct tcb_s *hmk_timerctl_lsyscall_gettimeofday(struct tcb_s *caller, void __user *tv, void __user *tz)
{
	int err = E_HM_OK;
	struct hmk_timereal_s realunit = hmk_timereal(HMK_TIMEUNIT_MAX);
	struct hmk_timezone_s timezone = {0};

	hmk_time_gettimeofday(&realunit, &timezone);

	if (tv != NULL) {
		struct ktimeval ktv = timeunit_to_ktimeval(hmk_timereal_of(realunit));

		if (tcb_is_32bit(caller)) {
			struct ktimeval32 ktv32 = ktimeval_to_ktimeval32(ktv);
			err = copy_to_user_faultin(tv, &ktv32, sizeof(ktv32));
		} else {
			err = copy_to_user_faultin(tv, &ktv, sizeof(ktv));
		}
	}

	if (err == E_HM_OK && tz != NULL) {
		struct ktimezone_s ktz = timezone_to_ktimezone(timezone);
		err = copy_to_user_faultin(tz, &ktz, sizeof(ktz));
	}

	return ERR_TO_TCB(err);
}

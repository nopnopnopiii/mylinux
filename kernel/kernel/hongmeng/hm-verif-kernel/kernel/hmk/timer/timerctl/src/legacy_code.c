/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: legacy
 * Author: Huawei OS Kernel Lab
 * Create: Fri Apr 26 17:55:06 2024
 */

#include <hmkernel/timer/vtimekeep.h>
#include <hmkernel/errno.h>
#include <hmkernel/interrupt/kvic.h>
#include <hmkernel/kernel.h>
#include <hmkernel/klocks.h>
#include <hmkernel/mm/udata.h>
#include <hmkernel/syscall.h>
#include <hmkernel/timer/time.h>
#include <hmkernel/trigger.h>
#include <hmkernel/uaccess.h>
#include <hmkernel/rtc.h>
#include <hmasm/irqflags.h>
#include <lib/string.h>

static int vtimekeep_read_tock32(const void __user *utimeout, u64 *tock)
{
	struct ktimespec32 ts32;
	u32 freq = vtimekeep_freq();
	int err = E_HM_OK;

	err = copy_from_user_faultin(&ts32, utimeout,  sizeof(ts32));
	/* we return error rather than segmentation fault */
	if (err == E_HM_OK) {
		if (ts32.tv_sec >= 0 && ts32.tv_nsec >= 0 && ts32.tv_nsec < __NSEC_PER_SEC) {
			*tock = (u64)(u32)ts32.tv_sec * freq;
			*tock = *tock + (u64)(u32)ts32.tv_nsec * freq / __NSEC_PER_SEC;
		} else {
			err = E_HM_INVAL;
		}
	}

	return err;
}

static int vtimekeep_read_tock64(const void __user *utimeout, u64 *tock)
{
	struct ktimespec ts;
	u32 freq = vtimekeep_freq();
	int err = E_HM_OK;

	err = copy_from_user_faultin(&ts, utimeout,  sizeof(ts));
	if (err == E_HM_OK) {
		if (ts.tv_sec >= 0 && ts.tv_nsec >= 0 && ts.tv_nsec < __NSEC_PER_SEC) {
			*tock = (u64)ts.tv_sec * (u64)freq;
			*tock = *tock + (u64)ts.tv_nsec * freq / __NSEC_PER_SEC;
		} else {
			err = E_HM_INVAL;
		}
	}

	return err;
}

int vtimekeep_read_tock_from_user(bool is_uctx32, const void __user *utimeout, u64 *tock)
{
	int err = E_HM_OK;

	if (utimeout == NULL) {
		*tock = ~0ULL;
	} else if (is_uctx32) {
		err = vtimekeep_read_tock32(utimeout, tock);
	} else {
		err = vtimekeep_read_tock64(utimeout, tock);
	}

	return err;
}

/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2019-2020. All rights reserved.
 * Description: Vgettime
 * Author: Huawei OS Kernel Lab
 * Create: Mon Oct 28 09:49:33 2019
 */

#include <time.h>
#include <errno.h>
#include <syscall.h>
#include <sys/time.h>
#include <hmasm/types.h>
#include <hmasm/processor.h>
#include <hmkernel/barrier.h>
#include <hmkernel/compiler.h>

#include "vdso.h"

static
int clock_read_realtime_coarse(
		struct kshare_udata_s *vdata,
		struct timespec *ts)
{
	int ret = E_HM_OK;
	struct hmk_timespec_s real_spec = hmk_timeread_real_coarse_spec(
			&vdata->hmk_time_spec, &vdata->hmk_time_lock);
	ts->tv_sec = hmk_timespec_sec_of(real_spec);
	ts->tv_nsec = hmk_timespec_nsec_of(real_spec);
	return ret;
}

static
int clock_read_monotime_coarse(
		struct kshare_udata_s *vdata,
		struct timespec *ts)
{
	int ret = E_HM_OK;
	struct hmk_timespec_s mono_spec = hmk_timeread_mono_coarse_spec(
			&vdata->hmk_time_spec, &vdata->hmk_time_lock);
	ts->tv_sec = hmk_timespec_sec_of(mono_spec);
	ts->tv_nsec = hmk_timespec_nsec_of(mono_spec);
	return ret;
}

static int gettime_syscall(long clk, long _ts)
{
	register long clkid asm("r0") = clk;
	register long ts asm("r1") = _ts;
	register long ret asm ("r0");
	register long nr asm("r7") = __NR_clock_gettime;

	asm volatile(
	"svc #0\n"
	: "=r" (ret)
	: "r" (clkid), "r" (ts), "r" (nr)
	: "memory");

	return ret;
}

int __vdso_clock_gettime(clockid_t clk, struct timespec *ts)
{
	struct kshare_udata_s *vdata = NULL;
	int ret = E_HM_OK;

	if (ts == NULL) {
		ret = -EFAULT;
	}

	if (ret == E_HM_OK) {
		vdata = (struct kshare_udata_s*)__vdso_get_data();
		if (vdata == NULL) {
			ret = gettime_syscall(clk, (long)ts);
		}
	}

	if (ret == E_HM_OK) {
		/* 1210 only support coarse clk_id */
		switch (clk) {
		case CLOCK_REALTIME_COARSE:
			ret = clock_read_realtime_coarse(vdata, ts);
			break;
		case CLOCK_MONOTONIC_COARSE:
			ret = clock_read_monotime_coarse(vdata, ts);
			break;
		default:
			ret = gettime_syscall(clk, (long)ts);
			break;
		}
	}

	return ret;
}

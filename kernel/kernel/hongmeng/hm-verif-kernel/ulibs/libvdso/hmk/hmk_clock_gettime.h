/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Hmk clock gettime function
 * Author: Huawei OS Kernel Lab
 * Create: Mon Jan 20 03:07:42 2025
 */
#ifndef _ULIBS_LIBVDSO_HMK_CLOCK_GETTIME_H
#define _ULIBS_LIBVDSO_HMK_CLOCK_GETTIME_H

#include <time.h>
#include <sys/time.h>
#include <hmasm/types.h>
#include <hmkernel/mm/udata.h>
#include <hmkernel/barrier.h>

#ifdef CONFIG_AARCH64
#include <hmasm/pmu.h>

static inline __u64 arch_time_read(void)
{
	isb();
	return read_sysreg("cntpct_el0");
}
#else
static inline __u64 arch_time_read(void)
{
	__u64 cval = 0;

	isb();
	asm volatile("mrrc p15, 0, %Q0, %R0, c14" : "=r" (cval));
	return cval;
}
#endif

#define rato_read_nolock_fn(tkh) hmk_timehwcnt(arch_time_read())

static inline int hmk_vdso_clock_gettime(struct kshare_udata_s *vdata, clockid_t clk, struct timespec *ts)
{
	int ret = E_HM_OK;
	struct hmk_timespec_s clk_spec;

	ret = hmk_timeread_clock_gettime_spec(
			&vdata->hmk_time_spec, &vdata->hmk_time_lock,
			rato_read_nolock_fn, clk, &clk_spec);
	if (ret == E_HM_OK) {
		ts->tv_sec = (time_t)clk_spec.sec;
		ts->tv_nsec = (long)clk_spec.nsec;
	}

	return ret;
}
#endif

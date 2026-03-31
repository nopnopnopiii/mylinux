/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Hmk interface for gettimeofday
 * Author: Huawei OS Kernel Lab
 * Create: Thu Jan 16 03:01:30 2025
 */

#ifndef _ULIBS_LIBVDSO_HMK_GETTIMEOFDAY_H
#define _ULIBS_LIBVDSO_HMK_GETTIMEOFDAY_H

#include <time.h>
#include <sys/time.h>
#include <errno.h>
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

static inline void hmk_vdso_gettimeofday(struct kshare_udata_s *vdata, struct timeval *tv, struct timezone *tz)
{
	struct hmk_timespec_s spec;
	struct hmk_timezone_s zone;
	hmk_timeread_gettimeofday(&vdata->hmk_time_spec, &vdata->hmk_time_zone,
				  &vdata->hmk_time_lock, rato_read_nolock_fn,
				  &spec, &zone);
	if (likely(tv)) {
		tv->tv_sec = (time_t)hmk_timespec_sec_of(spec);
		tv->tv_usec = (long)(hmk_timespec_nsec_of(spec) / HMK_TIMEUNIT_NSEC_PER_USEC);
	}
	if (unlikely(tz)) {
		tz->tz_minuteswest = zone.tz_minuteswest;
		tz->tz_dsttime = zone.tz_dsttime;
	}
}
#endif

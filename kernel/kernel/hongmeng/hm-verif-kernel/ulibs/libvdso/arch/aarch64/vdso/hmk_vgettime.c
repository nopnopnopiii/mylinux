/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Author: Huawei OS Kernel Lab
 * Create: Sun Sept 29 09:49:33 2019
 */

#include <time.h>
#include <errno.h>
#include <syscall.h>
#include <sys/time.h>
#include <hmasm/types.h>
#include <hmasm/pmu.h>
#include <hmkernel/mm/udata.h>
#include <hmkernel/barrier.h>
#include <hmkernel/compiler.h>
#include <string.h>
#include "vdso.h"
#include "hmk_clock_gettime.h"

static int gettime_syscall(long clk, long _ts)
{
	register long clkid asm("x0") = clk;
	register long ts asm("x1") = _ts;
	register long nr asm("x8") = __NR_clock_gettime;
	register int ret asm ("x0");

	asm volatile(
	"svc #0\n" : "=r" (ret)
	: "r" (clkid), "r" (ts), "r" (nr)
	: "memory");

	return ret;
}

int __kernel_clock_gettime(clockid_t clk, struct timespec *ts)
{
	struct kshare_udata_s *vdata = NULL;
	int ret = 0;

	if (unlikely(ts == NULL)) {
		ret = -EFAULT;
	}

	if (likely(ret == 0)) {
		vdata = (struct kshare_udata_s*)__vdso_get_data();
		if (likely(vdata != NULL)) {
			int err = hmk_vdso_clock_gettime(vdata, clk, ts);
			if (unlikely(err != E_HM_OK)) {
				ret = gettime_syscall(clk, (long)(uintptr_t)ts);
			}
		} else {
			/* if return E_HM_INVAL, will not go to the syscall */
			ret = gettime_syscall(clk, (long)(uintptr_t)ts);
		}
	}

	return ret;
}

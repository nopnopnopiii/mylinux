/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2020. All rights reserved.
 * Author: Huawei OS Kernel Lab
 * Create: Wed Mar 18 19:08:04 2020
 */
#include <time.h>
#include <errno.h>
#include <sys/time.h>
#include <hmasm/pmu.h>
#include <hmkernel/mm/udata.h>
#include <string.h>
#include "vdso.h"
#include "vgettime.h"
#include "hmk_gettimeofday.h"

int __kernel_gettimeofday(struct timeval *tv, struct timezone *tz)
{
	int ret = 0;

	struct kshare_udata_s *vdata = NULL;

	vdata = (struct kshare_udata_s*)__vdso_get_data();
	if (vdata != NULL) {
		hmk_vdso_gettimeofday(vdata, tv, tz);
	} else {
		ret = -ENOSYS;
	}

	return ret;
}

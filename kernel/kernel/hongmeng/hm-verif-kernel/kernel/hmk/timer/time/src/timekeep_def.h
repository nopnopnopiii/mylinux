/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: timekeep
 * Author: Huawei OS Kernel Lab
 * Create: Sun Apr  7 20:41:09 2024
 */
#ifndef HMK_TIMER_TIME___TIMEKEEP_DEF_H
#define HMK_TIMER_TIME___TIMEKEEP_DEF_H

#include <hmk/timer/time/timedev.h>
#include <hmk/timer/time/timeread.h>
#include <hmk/timer/time/timecallback.h>

#include <hmkernel/klocks.h>
#include <hmkernel/errno.h>

#include "timekeep_adj.h"

struct timekeep_dev_s {
	struct hmk_timedev_rato_ops_s		*rato_ops_global;
	struct hmk_timedev_rato_ops_s		*rato_ops_percpu_list[CONFIG_NR_CPUS];
	struct hmk_timedev_rtc_ops_s		*rtc_ops;
};

struct timekeep_s {
	struct timekeep_dev_s			dev;

	struct kspinlock_s			state_lock;

	struct hmk_timeholdlock_s		lock;
	struct hmk_timeholdspec_s		spec;
	struct hmk_timeholdzone_s		zone;
	struct hmk_timeholdadjt_s		adjt;

	struct hmk_timereal_s			last_suspend_real_unit;
	struct hmk_timereal_s			last_settime_real_unit;

	hmk_timecallback_refresh_fn		callback_refresh;
	hmk_timecallback_refresh_zone_fn	callback_refresh_zone;
	hmk_timecallback_settime_fn		callback_settime;
	hmk_timecallback_setzone_fn		callback_setzone;
	hmk_timecallback_suspend_fn		callback_suspend;
	hmk_timecallback_resume_fn		callback_resume;
};

#endif

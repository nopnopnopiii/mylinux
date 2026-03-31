/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: time zone
 * Author: Huawei OS Kernel Lab
 * Create: Fri Apr 19 10:35:56 2024
 */
#ifndef HMK_TIMER_TIME_TIMEZONE_H
#define HMK_TIMER_TIME_TIMEZONE_H

#include <hmkernel/attributes/hmattributes.h>
#include <hmkernel/compiler.h>

struct hmk_timezone_s {
	int tz_minuteswest;
	int tz_dsttime;
};

hmk_state(hmk_timezone_s);

static inline
struct hmk_timezone_s hmk_timezone_init(int tz_minuteswest, int tz_dsttime)
{
	struct hmk_timezone_s tz = {
		.tz_minuteswest = tz_minuteswest,
		.tz_dsttime = tz_dsttime,
	};
	return tz;
}

static inline
int hmk_timezone_minuteswest_of(struct hmk_timezone_s tz)
{
	return tz.tz_minuteswest;
}

static inline
int hmk_timezone_dsttime_of(struct hmk_timezone_s tz)
{
	return tz.tz_dsttime;
}

#endif

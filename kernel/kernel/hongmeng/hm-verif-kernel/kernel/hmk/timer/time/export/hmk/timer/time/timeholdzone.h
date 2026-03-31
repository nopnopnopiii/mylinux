/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: timekeep zone
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr 22 16:56:47 2024
 */
#ifndef HMK_TIMER_TIME_TIMEHOLDZONE_H
#define HMK_TIMER_TIME_TIMEHOLDZONE_H

#include "timezone.h"

struct hmk_timeholdzone_s {
	struct hmk_timezone_s			timezone;
};

static inline __notnull
struct hmk_timezone_s hmk_timeholdzone_timezone_of(
		const struct hmk_timeholdzone_s *thz)
{
	return thz->timezone;
}

#endif

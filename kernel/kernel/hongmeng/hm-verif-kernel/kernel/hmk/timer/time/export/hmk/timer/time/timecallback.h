/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: time callback
 * Author: Huawei OS Kernel Lab
 * Create: Sat May  4 15:27:46 2024
 */
#ifndef HMK_TIMER_TIME_TIMECALLBACK_H
#define HMK_TIMER_TIME_TIMECALLBACK_H

#include "timeholdspec.h"
#include "timeholdzone.h"

typedef void (*hmk_timecallback_refresh_fn)(const struct hmk_timeholdspec_s *ths);
typedef void (*hmk_timecallback_refresh_zone_fn)(const struct hmk_timeholdzone_s *thz);
typedef void (*hmk_timecallback_settime_fn)(const struct hmk_timeholdspec_s *ths);
typedef void (*hmk_timecallback_setzone_fn)(const struct hmk_timeholdzone_s *thz);
typedef void (*hmk_timecallback_suspend_fn)(const struct hmk_timeholdspec_s *ths);
typedef void (*hmk_timecallback_resume_fn)(const struct hmk_timeholdspec_s *ths);

#endif

/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: ldk update
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr 22 14:20:35 2024
 */
#ifndef HMK_TIMER_TIMERCTL___SETTIME_UPDATE_H
#define HMK_TIMER_TIMERCTL___SETTIME_UPDATE_H

#include <hmk/timer/time.h>

#include <hmkernel/trigger.h>

void timerctl_settime_update_init(void);

void timerctl_settime_update_handle(const struct hmk_timeholdspec_s *ths);

void timerctl_setzone_update_handle(const struct hmk_timeholdzone_s *thz);

#endif

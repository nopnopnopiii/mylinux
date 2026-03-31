/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: ldk update
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr 22 14:20:35 2024
 */
#ifndef HMK_TIMER_TIMERCTL___LDK_UPDATE_H
#define HMK_TIMER_TIMERCTL___LDK_UPDATE_H

#include <hmk/timer/time.h>

void timerctl_ldk_update_init(void);

void timerctl_ldk_update_settime(const struct hmk_timeholdspec_s *ths);
void timerctl_ldk_update_setzone(const struct hmk_timeholdzone_s *thz);

#endif

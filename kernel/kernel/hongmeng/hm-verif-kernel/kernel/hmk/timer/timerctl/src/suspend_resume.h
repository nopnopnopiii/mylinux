/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: suspend resume
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr 22 15:03:28 2024
 */
#ifndef HMK_TIMER_TIMERCTL___SUSPEND_RESUME_H
#define HMK_TIMER_TIMERCTL___SUSPEND_RESUME_H

#define ALARM_TIMERQUEUE_SUSPEND_MIN_INTERVAL_TO_LAST		hmk_timeunit_sns(2, 0)
#define ALARM_TIMERQUEUE_SUSPEND_MIN_INTERVAL_TO_NEXT		hmk_timeunit_sns(2, 0)

void timerctl_suspend_resume_init(void);

#endif

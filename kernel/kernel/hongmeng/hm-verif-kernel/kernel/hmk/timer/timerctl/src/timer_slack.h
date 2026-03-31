/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: tcb slack
 * Author: Huawei OS Kernel Lab
 * Create: Thu Apr 25 16:33:46 2024
 */
#ifndef HMK_TIMER_TIMERCTL___TCB_TIMER_SLACK_H
#define HMK_TIMER_TIMERCTL___TCB_TIMER_SLACK_H

#include <hmk/timer/time.h>

struct tcb_s;
struct hmk_timeunit_s timerctl_slack_relative_unit(
		struct tcb_s *tcb, struct hmk_timeunit_s expire_unit);
#endif

/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024. All rights reserved.
 * Description: Timer usage for kernel
 * Author: Huawei OS Kernel Lab
 * Create: Tue Mar 26 07:40:09 2024
 */
#include <hmk/timer/timerctl/timer_usage.h>

#ifdef CONFIG_GROUP_BANDWIDTH_TIMER
static struct hmk_timer_s hmk_timer_usage_sched __rw_after_init_bss;

struct hmk_timer_s *hmk_timerctl_usage_sched_fetch(void)
{
	return &hmk_timer_usage_sched;
}
#endif

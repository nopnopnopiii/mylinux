/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: idke wake
 * Author: Huawei OS Kernel Lab
 * Create: Thu Apr 18 11:39:54 2024
 */
#ifndef HMK_TIMER_TIMERCTL_IDLE_BROADCAST_TIMER_H
#define HMK_TIMER_TIMERCTL_IDLE_BROADCAST_TIMER_H

#ifdef CONFIG_BROADCAST_TIMER

struct ptimedev_s;
void idle_broadcast_timer_enable(void);
void idle_broadcast_timer_disable(void);
int idle_broadcast_timer_enter(void);
int idle_broadcast_timer_exit(void);
void idle_broadcast_timer_register(struct ptimedev_s *pdev);
void idle_broadcast_timer_output(void);
#else
static inline void idle_broadcast_timer_output(void)
{
	return;
}
#endif

#endif

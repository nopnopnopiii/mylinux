/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: hwdogfeed
 * Author: Huawei OS Kernel Lab
 * Create: Thu Apr 18 21:14:29 2024
 */
#ifndef HMK_TIMER_TIMERCTL_IDLE_HWDOGFEED_TIMER_H
#define HMK_TIMER_TIMERCTL_IDLE_HWDOGFEED_TIMER_H

#include <hmkernel/types.h>

/* default invalid hwdogfeed cpuid is CONFIG_NR_CPUS */
#define INVALID_HWDOGFEED_CPU CONFIG_NR_CPUS

enum hwdogfeed_timer_state_e {
	HWDOGFEED_TIMER_STATE_FREE,
	HWDOGFEED_TIMER_STATE_BUSY,
};

#ifdef CONFIG_BROADCAST_TIMER
void hwdogfeed_timer_init(void);
void hwdogfeed_timer_maybe_add(void);
void hwdogfeed_timer_maybe_remove(unsigned int cpuid);
void hwdogfeed_cpu_update(unsigned int cpuid);
u32 hwdogfeed_timer_get_state(void);
u64 hwdogfeed_timer_get_expire_rato_tock(void);
u64 hwdogfeed_timer_get_remove_rato_tock(void);
unsigned int hwdogfeed_last_tickless_feed_cpu_fetch(void);
unsigned int hwdogfeed_cpu_fetch(void);
extern bool hwdogfeed_is_feed_cpu(unsigned int cpuid);
#else
static inline bool hwdogfeed_is_feed_cpu(unsigned int cpuid)
{
	return cpuid == 0;
}

static inline void hwdogfeed_timer_maybe_add(void)
{
	return;
}

static inline void hwdogfeed_timer_maybe_remove(unsigned int cpuid)
{
	UNUSED(cpuid);
	return;
}

static inline void hwdogfeed_cpu_update(unsigned int cpuid)
{
	UNUSED(cpuid);
	return;
}

static inline u32 hwdogfeed_timer_get_state(void)
{
	return 0;
}

static inline u64 hwdogfeed_timer_get_expire_rato_tock(void)
{
	return 0ULL;
}

static inline u64 hwdogfeed_timer_get_remove_rato_tock(void)
{
	return 0ULL;
}

static inline unsigned int hwdogfeed_last_tickless_feed_cpu_fetch(void)
{
	return 0U;
}

static inline unsigned int hwdogfeed_cpu_fetch(void)
{
	return 0;
}
#endif /* CONFIG_BROADCAST_TIMER */

#endif

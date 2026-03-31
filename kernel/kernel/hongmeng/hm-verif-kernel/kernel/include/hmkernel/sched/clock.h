/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Scheduler clock module header for hook functions
 * Author: Huawei OS Kernel Lab
 * Create: Tue Feb 25 08:07:00 2025
 */
#ifndef KERNEL_SCHED_CLOCK_HOOK_H
#define KERNEL_SCHED_CLOCK_HOOK_H

#include <hmasm/types.h>
#include <hmkernel/timer/time.h>
#include <hmkernel/timer/vtimekeep.h>

#if defined(CONFIG_TIMERKIT_LEVEL_TIMER)
#include <hmk/timer/time.h>
#endif

static inline u64 curr_mono_time(void)
{
#if !defined(CONFIG_TIMERKIT_LEVEL_TIMER)
	return vtimekeep_tock();
#else
	return hmk_time_mono_unitcnt_read_nolock();
#endif
}

#if !defined(CONFIG_TIMERKIT_LEVEL_TIMER)
/* Called to do conversion between microsecond between kernel time unit */
static inline u64 us_to_ktime(u64 us)
{
	return (us * (u64)vtimekeep_freq()) / (u64)__USEC_PER_SEC;
}

/* Called to do conversion between millisecond between kernel time unit */
static inline u64 ms_to_ktime(u64 ms)
{
	return (ms * (u64)vtimekeep_freq()) / (u64)__MSEC_PER_SEC;
}

/* Called to do conversion between nanosecond between kernel time unit */
static inline u64 ns_to_ktime(u64 ns)
{
	return (ns * (u64)vtimekeep_freq()) / (u64)__NSEC_PER_SEC;
}

static inline u64 ktime_to_us(u64 curr_time)
{
	return curr_time * __USEC_PER_SEC / vtimekeep_freq();
}

static inline u64 ktime_to_ms(u64 curr_time)
{
	return curr_time * __MSEC_PER_SEC / vtimekeep_freq();
}

static inline u64 ktime_to_ns(u64 curr_time)
{
	return curr_time * __NSEC_PER_SEC / vtimekeep_freq();
}

static inline u64 ktime_to_tock(u64 curr_time)
{
	return curr_time;
}

static inline u64 tock_to_ktime(u64 curr_time)
{
	return curr_time;
}
#else /* CONFIG_TIMERKIT_LEVEL_TIMER */
/* Called to do conversion between microsecond between kernel time unit */
static inline u64 us_to_ktime(u64 us)
{
	return us * __NSEC_PER_USEC;
}

/* Called to do conversion between millisecond between kernel time unit */
static inline u64 ms_to_ktime(u64 ms)
{
	return ms * __NSEC_PER_MSEC;
}

/* Called to do conversion between nanosecond between kernel time unit */
static inline u64 ns_to_ktime(u64 ns)
{
	return ns;
}

static inline u64 ktime_to_us(u64 curr_time)
{
	return curr_time / __NSEC_PER_USEC;
}

static inline u64 ktime_to_ms(u64 curr_time)
{
	return curr_time / __NSEC_PER_MSEC;
}

static inline u64 ktime_to_ns(u64 curr_time)
{
	return curr_time;
}

static inline u64 ktime_to_tock(u64 curr_time)
{
	return hmk_timehwcnt_of(hmk_time_unit_to_hwcnt(hmk_timeunit(curr_time)));
}

static inline u64 tock_to_ktime(u64 curr_time)
{
	return hmk_timeunit_of(hmk_time_hwcnt_to_unit(hmk_timehwcnt(curr_time)));
}
#endif /* CONFIG_TIMERKIT_LEVEL_TIMER */

static inline u64 tock_to_us(u64 tock)
{
	return tock * __USEC_PER_SEC / vtimekeep_freq();
}

#endif /* KERNEL_SCHED_CLOCK_HOOK_H */

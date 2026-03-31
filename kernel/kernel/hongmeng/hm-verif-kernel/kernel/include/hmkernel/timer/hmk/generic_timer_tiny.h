/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: generic timer
 * Author: Huawei OS Kernel Lab
 * Create: Thu Apr 25 19:57:17 2024
 */
#ifndef HMK_TIMER_TIMER_GENERIC_TIMER_TINY_H
#define HMK_TIMER_TIMER_GENERIC_TIMER_TINY_H

#if !defined(CONFIG_TIMERKIT_LEVEL_TIMER)

#include "hmk_tiny.h"

static inline
bool_t hmk_generic_timer_lsyscall_is_alarm(int lsys_clkid)
{
	bool_t ret = false;
	switch (lsys_clkid) {
	case LSYSCALL_CLOCK_REALTIME_ALARM:
	case LSYSCALL_CLOCK_BOOTTIME_ALARM:	ret = true; break;
	default:				ret = false; break;
	}
	return ret;
}

static inline
enum hmk_timeunit_clockid_e hmk_generic_timer_lsyscall_clockid_to_timeunit_clockid(int lsys_clkid)
{
	enum hmk_timeunit_clockid_e ret = HMK_TIMEUNIT_CLOCKID_MAX;
	switch (lsys_clkid) {
	case LSYSCALL_CLOCK_REALTIME:		ret = HMK_TIMEUNIT_CLOCKID_REALTIME; break;
	case LSYSCALL_CLOCK_MONOTONIC:		ret = HMK_TIMEUNIT_CLOCKID_MONOTONIC; break;
	case LSYSCALL_CLOCK_BOOTTIME:		ret = HMK_TIMEUNIT_CLOCKID_BOOTTIME; break;
	case LSYSCALL_CLOCK_REALTIME_ALARM:	ret = HMK_TIMEUNIT_CLOCKID_REALTIME; break;
	case LSYSCALL_CLOCK_BOOTTIME_ALARM:	ret = HMK_TIMEUNIT_CLOCKID_BOOTTIME; break;
	default: break;
	}
	return ret;
}

static inline
bool hmk_generic_timer_normalize_is_abstime(int flags)
{
	return flags & LSYSCALL_TIMER_ABSTIME;
}

struct hmk_generic_timer_s {
	union {
		struct hmk_timer_s basic_timer;
		struct hmk_alarm_timer_s alarm_timer;
	};
	bool is_alarm;
};

static inline
void hmk_generic_timer_set_is_alarm(struct hmk_generic_timer_s *generic_timer, bool is_alarm)
{
	generic_timer->is_alarm = is_alarm;
}

static inline
bool hmk_generic_timer_is_alarm(struct hmk_generic_timer_s *generic_timer)
{
	return generic_timer->is_alarm;
}

static inline
struct hmk_timer_s *hmk_generic_timer_basic_of(struct hmk_generic_timer_s *generic_timer)
{
	return &generic_timer->basic_timer;
}

static inline
struct hmk_alarm_timer_s *hmk_generic_timer_alarm_of(struct hmk_generic_timer_s *generic_timer)
{
	return &generic_timer->alarm_timer;
}

static inline
struct hmk_timer_s *hmk_generic_timer_of(struct hmk_generic_timer_s *generic_timer)
{
	static_assert(__builtin_offsetof(struct hmk_generic_timer_s, basic_timer) ==
		      __builtin_offsetof(struct hmk_generic_timer_s, alarm_timer.timer), invalid_timer_align);

	return hmk_generic_timer_basic_of(generic_timer);
}

static inline
struct hmk_generic_timer_s *hmk_generic_timer_of_timer(struct hmk_timer_s *timer)
{
	return container_of(timer, struct hmk_generic_timer_s, basic_timer);
}

#endif
#endif

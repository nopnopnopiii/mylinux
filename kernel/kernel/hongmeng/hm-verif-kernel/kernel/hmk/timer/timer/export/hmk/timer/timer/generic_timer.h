/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: generic timer
 * Author: Huawei OS Kernel Lab
 * Create: Thu Apr 25 19:57:17 2024
 */
#ifndef HMK_TIMER_TIMER_GENERIC_TIMER_H
#define HMK_TIMER_TIMER_GENERIC_TIMER_H

#include <hmkernel/timerkit/timer_def.h>

#include "timer.h"
#include "alarm_timer.h"

static inline
hmk_bool_t hmk_generic_timer_lsyscall_is_alarm(__maybe_unused int lsys_clkid)
{
	hmk_bool_t ret = false;
#ifdef CONFIG_RTC
	switch (lsys_clkid) {
	case LSYSCALL_CLOCK_REALTIME_ALARM:
	case LSYSCALL_CLOCK_BOOTTIME_ALARM:	ret = true; break;
	default:				ret = false; break;
	}
#endif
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

int hmk_generic_timer_normalize_clock_expire(
		int lsys_clkid,
		int lsys_flags,
		struct hmk_timeunit_s lsys_clk_unit,
		enum hmk_timeunit_clockid_e *clkid_rp,
		struct hmk_timeunit_s *clk_unit_rp);

static inline
enum hmk_timer_usage_e hmk_generic_timer_alarm_usage(enum hmk_timer_usage_e usage)
{
	enum hmk_timer_usage_e ret = HMK_TIMER_USAGE_INVALID;
	switch (usage) {
	case HMK_TIMER_USAGE_PTIMER:	ret = HMK_TIMER_USAGE_PTIMER_ALARM; break;
	case HMK_TIMER_USAGE_TIMERFD:	ret = HMK_TIMER_USAGE_TIMERFD_ALARM; break;
	default:			break;
	}
	return ret;
}

struct hmk_generic_timer_s {
#ifdef CONFIG_RTC
	union {
		struct hmk_timer_s basic_timer;
		struct hmk_alarm_timer_s alarm_timer;
	};
	bool is_alarm;
#else
	struct hmk_timer_s basic_timer;
#endif
};

static inline
void hmk_generic_timer_set_is_alarm(struct hmk_generic_timer_s *generic_timer, bool is_alarm)
{
#ifdef CONFIG_RTC
	generic_timer->is_alarm = is_alarm;
#else
	UNUSED(generic_timer, is_alarm);
#endif
}

static inline
bool hmk_generic_timer_is_alarm(struct hmk_generic_timer_s *generic_timer)
{
	bool is_alarm = false;
#ifdef CONFIG_RTC
	is_alarm = generic_timer->is_alarm;
#else
	UNUSED(generic_timer);
#endif
	return is_alarm;
}

static inline
struct hmk_timer_s *hmk_generic_timer_basic_of(struct hmk_generic_timer_s *generic_timer)
{
	return &generic_timer->basic_timer;
}

static inline
struct hmk_alarm_timer_s *hmk_generic_timer_alarm_of(struct hmk_generic_timer_s *generic_timer)
{
	struct hmk_alarm_timer_s *alarm = NULL;
#ifdef CONFIG_RTC
	alarm = &generic_timer->alarm_timer;
#else
	BUG_ON(true, "should not get alarm_timer while CONFIG_RTC is off");
	UNUSED(generic_timer);
#endif
	return alarm;
}

static inline
struct hmk_timer_s *hmk_generic_timer_of(struct hmk_generic_timer_s *generic_timer)
{
#ifdef CONFIG_RTC
	static_assert(__builtin_offsetof(struct hmk_generic_timer_s, basic_timer) ==
		      __builtin_offsetof(struct hmk_generic_timer_s, alarm_timer.timer), invalid_timer_align);
#endif

	return hmk_generic_timer_basic_of(generic_timer);
}

static inline
struct hmk_generic_timer_s *hmk_generic_timer_of_timer(struct hmk_timer_s *timer)
{
	return container_of(timer, struct hmk_generic_timer_s, basic_timer);
}

static inline
int hmk_generic_timer_lsys_clkid_of(struct hmk_generic_timer_s *generic_timer)
{
	return hmk_timer_lsys_clkid_of(hmk_generic_timer_of(generic_timer));
}

#endif

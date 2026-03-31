/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: interval timer
 * Author: Huawei OS Kernel Lab
 * Create: Sun Apr 14 09:55:07 2024
 */
#ifndef HMK_TIMER_TIMER_INTERVAL_TIMER_H
#define HMK_TIMER_TIMER_INTERVAL_TIMER_H

#include "generic_timer.h"

/*
 *  interval_timer state transition:
 *
 *       ______(   start   )__________     ________
 *      /                             |   /        |
 *     /                              V  /         |
 *   INIT                           PENDING    (period_timer)
 *     ^                              | ^          |
 *     |       (   cancel   )         | |          |
 *     \_______(tcb_destroy)__________/ \__________/
 *      (single-shot timer timeout)
 */
enum hmk_interval_timer_state_e {
	HMK_INTERVAL_TIMER_STATE_UNINIT,
	HMK_INTERVAL_TIMER_STATE_INIT,
	HMK_INTERVAL_TIMER_STATE_PENDING,
};

struct hmk_interval_timer_s;
typedef bool (*hmk_interval_timer_callback_expire_fn)(
		struct hmk_interval_timer_s *interval_timer, struct hmk_timeunit_s curr_unit);
typedef int (*hmk_interval_timer_callback_start_fn)(
		struct hmk_interval_timer_s *interval_timer);
typedef int (*hmk_interval_timer_callback_cancel_fn)(
		struct hmk_interval_timer_s *interval_timer);

struct hmk_interval_timer_s {
	struct hmk_generic_timer_s generic_timer;

	enum hmk_interval_timer_state_e state;

	hmk_interval_timer_callback_expire_fn callback_expire;
	hmk_interval_timer_callback_start_fn callback_start;
	hmk_interval_timer_callback_cancel_fn callback_cancel;

	struct hmk_timeunit_s interval_unit;
	hmk_u64_t runcount;
};

static inline
struct hmk_generic_timer_s *hmk_interval_timer_generic_of(struct hmk_interval_timer_s *interval_timer)
{
	return &interval_timer->generic_timer;
}

static inline
struct hmk_interval_timer_s *hmk_interval_timer_of_timer(struct hmk_timer_s *timer)
{
	struct hmk_interval_timer_s *ret = NULL;
	switch (hmk_timer_lsys_clkid_of(timer)) {
	case LSYSCALL_CLOCK_REALTIME:
	case LSYSCALL_CLOCK_MONOTONIC:
	case LSYSCALL_CLOCK_BOOTTIME:
		ret = container_of(timer, struct hmk_interval_timer_s, generic_timer.basic_timer);
		break;
#ifdef CONFIG_RTC
	case LSYSCALL_CLOCK_REALTIME_ALARM:
	case LSYSCALL_CLOCK_BOOTTIME_ALARM:
		ret = container_of(timer, struct hmk_interval_timer_s, generic_timer.alarm_timer);
		break;
#endif
	default: break;
	}
	return ret;
}

static inline
hmk_u64_t hmk_interval_timer_runcount(
		struct hmk_timeunit_s expire_unit,
		struct hmk_timeunit_s curr_unit,
		struct hmk_timeunit_s interval_unit,
		struct hmk_timeunit_s *next_expire_unit_rp)
{
	struct hmk_timeunit_s diff_unit = hmk_timeunit_sub_saturation(curr_unit, expire_unit);
	hmk_u64_t runcount = hmk_timeunit_divcnt(diff_unit, interval_unit);
	struct hmk_timeunit_s next_diff_unit = hmk_timeunit_mul(interval_unit, runcount + 1);
	struct hmk_timeunit_s next_expire_unit = hmk_timeunit_add_saturation(expire_unit, next_diff_unit);
	if (next_expire_unit_rp) {
		*next_expire_unit_rp = next_expire_unit;
	}
	return runcount;
}

static inline
hmk_u64_t hmk_interval_timer_next_step_count(
		struct hmk_timeunit_s expire_clk_unit,
		struct hmk_timeunit_s curr_clk_unit,
		struct hmk_timeunit_s interval_unit,
		struct hmk_timeunit_s min_handle_interval_unit,
		struct hmk_timeunit_s *next_expire_unit_rp)
{
	struct hmk_timeunit_s elapsed_clk_unit = hmk_timeunit_sub_saturation(curr_clk_unit, expire_clk_unit);

	hmk_u64_t curr_count = hmk_timeunit_divcnt(elapsed_clk_unit, interval_unit);

	hmk_u64_t next_step_count = curr_count + 1;
	hmk_u64_t min_step_count = hmk_timeunit_divcnt(
			hmk_timeunit_sub(hmk_timeunit_add_saturation(min_handle_interval_unit, interval_unit), hmk_timeunit(1)),
			interval_unit);
	if (next_step_count < min_step_count) {
		next_step_count = min_step_count;
	}

	if (next_expire_unit_rp) {
		struct hmk_timeunit_s next_step_unit = hmk_timeunit_mul(interval_unit, next_step_count);
		struct hmk_timeunit_s next_expire_unit = hmk_timeunit_add_saturation(expire_clk_unit, next_step_unit);
		*next_expire_unit_rp = next_expire_unit;
	}
	return next_step_count;
}

HMK_TIMER_DEFINE_OPS(hmk_interval_timer, struct hmk_interval_timer_s, enum hmk_interval_timer_state_e, state);
HMK_TIMER_DEFINE_OPS(hmk_interval_timer,
		struct hmk_interval_timer_s, hmk_interval_timer_callback_expire_fn, callback_expire);
HMK_TIMER_DEFINE_OPS(hmk_interval_timer,
		struct hmk_interval_timer_s, hmk_interval_timer_callback_start_fn, callback_start);
HMK_TIMER_DEFINE_OPS(hmk_interval_timer,
		struct hmk_interval_timer_s, hmk_interval_timer_callback_cancel_fn, callback_cancel);
HMK_TIMER_DEFINE_OPS(hmk_interval_timer, struct hmk_interval_timer_s, struct hmk_timeunit_s, interval_unit);
HMK_TIMER_DEFINE_OPS(hmk_interval_timer, struct hmk_interval_timer_s, hmk_u64_t, runcount);

#endif

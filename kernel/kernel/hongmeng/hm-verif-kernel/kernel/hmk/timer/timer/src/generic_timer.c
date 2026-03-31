/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: generic timer
 * Author: Huawei OS Kernel Lab
 * Create: Thu Apr 25 20:08:59 2024
 */

#include <hmk/timer/timer.h>
#include <hmk/log.h>

int hmk_generic_timer_normalize_clock_expire(
		int lsys_clkid,
		int lsys_flags,
		struct hmk_timeunit_s lsys_clk_unit,
		enum hmk_timeunit_clockid_e *clkid_rp,
		struct hmk_timeunit_s *clk_unit_rp)
{
	int err = E_HM_OK;

	enum hmk_timeunit_clockid_e clkid = HMK_TIMEUNIT_CLOCKID_MAX;
	struct hmk_timeunit_s clk_unit = HMK_TIMEUNIT_MAX;
	switch (lsys_clkid) {
	case LSYSCALL_CLOCK_MONOTONIC:
		clkid = HMK_TIMEUNIT_CLOCKID_MONOTONIC;
		if (!hmk_generic_timer_normalize_is_abstime(lsys_flags)) {
			clk_unit = hmk_timeunit_add_saturation(hmk_timemono_of(hmk_time_mono_read()), lsys_clk_unit);
		} else {
			clk_unit = lsys_clk_unit;
		}
		break;
	case LSYSCALL_CLOCK_REALTIME:
	case LSYSCALL_CLOCK_REALTIME_ALARM:
		if (!hmk_generic_timer_normalize_is_abstime(lsys_flags)) {
			clkid = HMK_TIMEUNIT_CLOCKID_MONOTONIC;
			/* We use monotime to be compatible with Linux */
			clk_unit = hmk_timeunit_add_saturation(hmk_timemono_of(hmk_time_mono_read()), lsys_clk_unit);
		} else {
			clkid = HMK_TIMEUNIT_CLOCKID_REALTIME;
			clk_unit = lsys_clk_unit;
		}
		break;
	case LSYSCALL_CLOCK_BOOTTIME:
	case LSYSCALL_CLOCK_BOOTTIME_ALARM:
		clkid = HMK_TIMEUNIT_CLOCKID_BOOTTIME;
		if (!hmk_generic_timer_normalize_is_abstime(lsys_flags)) {
			clk_unit = hmk_timeunit_add_saturation(hmk_timeboot_of(hmk_time_boot_read()), lsys_clk_unit);
		} else {
			clk_unit = lsys_clk_unit;
		}
		break;
	default:
		err = E_HM_INVAL;
	}
	if (err == E_HM_OK) {
		if (clkid_rp) {
			*clkid_rp = clkid;
		}
		if (clk_unit_rp) {
			*clk_unit_rp = clk_unit;
		}
	}
	return err;
}

struct hmk_generic_timer_s *hmk_generic_timer_create(
		hmk_timer_handler_fn handler,
		enum hmk_timer_usage_e usage,
		int lsys_clkid,
		struct hmk_generic_timer_s *memory)
{
	struct hmk_generic_timer_s *ret = NULL;
	/* assign an initialized clockid, which might be updated in start */
	enum hmk_timeunit_clockid_e clkid = hmk_generic_timer_lsyscall_clockid_to_timeunit_clockid(lsys_clkid);
	if (clkid != HMK_TIMEUNIT_CLOCKID_MAX) {
		if (!hmk_generic_timer_lsyscall_is_alarm(lsys_clkid)) {
			struct hmk_timer_s *memory_timer = hmk_generic_timer_basic_of(memory);
			struct hmk_timer_s *timer = hmk_timer_create(
					handler, usage, lsys_clkid, clkid, 0, memory_timer);
			ret = container_of(timer, struct hmk_generic_timer_s, basic_timer);
			hmk_generic_timer_set_is_alarm(ret, false);
		} else {
#ifdef CONFIG_RTC
			struct hmk_alarm_timer_s *memory_alarm_timer = hmk_generic_timer_alarm_of(memory);
			enum hmk_timer_usage_e alarm_usage = hmk_generic_timer_alarm_usage(usage);
			struct hmk_alarm_timer_s *alarm_timer = hmk_alarm_timer_create(
					handler, alarm_usage, lsys_clkid, clkid, 0, memory_alarm_timer);
			ret = container_of(alarm_timer, struct hmk_generic_timer_s, alarm_timer);
			hmk_generic_timer_set_is_alarm(ret, true);
#endif
		}
	}
	return ret;
}

void hmk_generic_timer_destroy(
		struct hmk_generic_timer_s *generic_timer)
{
	if (!hmk_generic_timer_is_alarm(generic_timer)) {
		hmk_timer_destroy(hmk_generic_timer_basic_of(generic_timer));
	} else {
		hmk_alarm_timer_destroy(hmk_generic_timer_alarm_of(generic_timer));
	}
}

int hmk_generic_timer_attach_directly(
		struct hmk_generic_timer_s *generic_timer,
		struct hmk_timeunit_s clk_unit,
		struct hmk_timeunit_s slack_unit)
{
	int err = E_HM_OK;
	if (!hmk_generic_timer_is_alarm(generic_timer)) {
		struct hmk_timer_s *basic_timer = hmk_generic_timer_basic_of(generic_timer);
		err = hmk_timer_attach(basic_timer, clk_unit, slack_unit);
	} else {
		struct hmk_alarm_timer_s *alarm_timer = hmk_generic_timer_alarm_of(generic_timer);
		err = hmk_alarm_timer_attach(alarm_timer, clk_unit);
	}
	return err;
}

int hmk_generic_timer_attach(
		struct hmk_generic_timer_s *generic_timer,
		int lsys_flags,
		struct hmk_timeunit_s expire_unit,
		struct hmk_timeunit_s slack_unit)
{
	enum hmk_timeunit_clockid_e clkid = HMK_TIMEUNIT_CLOCKID_MAX;
	struct hmk_timeunit_s clk_unit = HMK_TIMEUNIT_MAX;
	int err = hmk_generic_timer_normalize_clock_expire(
			hmk_generic_timer_lsys_clkid_of(generic_timer), lsys_flags, expire_unit, &clkid, &clk_unit);
	if (err == E_HM_OK) {
		struct hmk_timer_s *timer = hmk_generic_timer_of(generic_timer);
		hmk_timer_set_clkid(timer, clkid);
		if (!hmk_generic_timer_is_alarm(generic_timer)) {
			struct hmk_timer_s *basic_timer = hmk_generic_timer_basic_of(generic_timer);
			err = hmk_timer_attach(basic_timer, clk_unit, slack_unit);
		} else {
			struct hmk_alarm_timer_s *alarm_timer = hmk_generic_timer_alarm_of(generic_timer);
			err = hmk_alarm_timer_attach(alarm_timer, clk_unit);
		}
	}
	return err;
}

int hmk_generic_timer_try_detach(
		struct hmk_generic_timer_s *generic_timer)
{
	int err = E_HM_OK;
	if (!hmk_generic_timer_is_alarm(generic_timer)) {
		err = hmk_timer_try_detach(hmk_generic_timer_basic_of(generic_timer));
	} else {
		err = hmk_alarm_timer_try_detach(hmk_generic_timer_alarm_of(generic_timer));
	}
	return err;
}

int hmk_generic_timer_detach(
		struct hmk_generic_timer_s *generic_timer)
{
	int err = E_HM_OK;
	if (!hmk_generic_timer_is_alarm(generic_timer)) {
		err = hmk_timer_detach(hmk_generic_timer_basic_of(generic_timer));
	} else {
		err = hmk_alarm_timer_detach(hmk_generic_timer_alarm_of(generic_timer));
	}
	return err;
}

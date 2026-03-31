/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: alarm timer
 * Author: Huawei OS Kernel Lab
 * Create: Sat Apr 13 16:51:57 2024
 */

#include <hmk/timer/timer.h>

#include <hmkernel/smp.h>
#include <hmkernel/timer/vtimekeep.h>
#include <hmkernel/timer/alarm_timer.h>
#include <hmk/log.h>

#include "timerqueue.h"
#include "alarm_timerqueue.h"

__lltexport
struct alarm_timerqueue_s alarm_timerqueue_global_data = {0};

int hmk_alarm_timer_init(void)
{
	int err = alarm_timerqueue_init(&alarm_timerqueue_global_data);
	return err;
}

static
struct hmk_alarm_timer_s *alarm_timer_alloc(
		enum hmk_timer_usage_e usage,
		struct hmk_alarm_timer_s *memory)
{
	UNUSED(usage);
	return memory;
}

static struct hmk_timereal_s alarm_timer_last_suspend_real_unit = {0};
int alarm_timer_curr_suspend_time(void)
{
	alarm_timer_last_suspend_real_unit = hmk_time_real_read();
	hmk_time_log1("timer.alarm", "suspend.start", alarm_timer_last_suspend_real_unit);
	return E_HM_OK;
}

bool alarm_timer_last_expire_too_close(struct hmk_timereal_s last_expire_real_unit)
{
	return hmk_timeunit_lt(
			hmk_timereal_diff_saturation(alarm_timer_last_suspend_real_unit, last_expire_real_unit),
			hmk_timeunit(MIN_ALARM_SUSPEND_PREGAP_MSEC * __NSEC_PER_MSEC)
			);
}

static
struct hmk_timer_handler_ret_s hmk_alarm_timer_handler(
		struct hmk_timer_s *timer,
		struct hmk_timeunit_s curr_unit)
{
	struct hmk_alarm_timer_s *alarm_timer = hmk_alarm_timer_of_timer(timer);
	timerqueue_lock();
	alarm_timerqueue_detach_ctnr_and_set_state_nolock(
			alarm_timerqueue_global_of(), alarm_timer, HMK_ALARM_TIMER_STATE_INHDLR);
	hmk_timer_handler_fn handler = alarm_timer->handler;
	timerqueue_unlock();

	struct hmk_timer_handler_ret_s ret = handler(timer, curr_unit);

	timerqueue_lock();
	if (hmk_alarm_timer_state_of(alarm_timer) == HMK_ALARM_TIMER_STATE_INHDLR) {
		struct hmk_timeunit_s ret_unit = ret.next_expire_clkid_unit;
		if (hmk_timeunit_of(ret_unit) == hmk_timeunit_of(HMK_TIMEUNIT_MAX)) {
			hmk_alarm_timer_set_state(alarm_timer, HMK_ALARM_TIMER_STATE_INIT);
		} else {
			hmk_timer_set_expire_unit(timer, ret_unit, ret_unit);
			alarm_timerqueue_attach_ctnr_and_set_state_nolock(alarm_timerqueue_global_of(), alarm_timer);
		}
	} else {
		/* Note: log */
	}
	struct hmk_timereal_s last_expire_real_unit = hmk_timer_unify_expire_real_unit(timer, curr_unit);
	alarm_timerqueue_set_last_expire_nolock(alarm_timerqueue_global_of(), last_expire_real_unit);
	timerqueue_unlock();

	return ret;
}

struct hmk_alarm_timer_s *hmk_alarm_timer_create(
		hmk_timer_handler_fn handler,
		enum hmk_timer_usage_e usage,
		int lsys_clkid,
		enum hmk_timeunit_clockid_e clkid,
		int flags,
		struct hmk_alarm_timer_s *alarm_memory)
{
	struct hmk_alarm_timer_s *alarm_timer = alarm_timer_alloc(usage, alarm_memory);
	struct hmk_timer_ctnrlinkdata_s ctnrlinkdata;
	mem_zero_s(ctnrlinkdata);
	hmk_timer_create(hmk_alarm_timer_handler, usage, lsys_clkid, clkid, flags, hmk_alarm_timer_of(alarm_timer));

	hmk_alarm_timer_set_ctnrlinkdata(alarm_timer, ctnrlinkdata);
	hmk_alarm_timer_set_handler(alarm_timer, handler);
	hmk_alarm_timer_set_clkid(alarm_timer, hmk_timeunit_clockid_to_alarm_timer_clockid(clkid));
	hmk_alarm_timer_set_state(alarm_timer, HMK_ALARM_TIMER_STATE_INIT);
	return alarm_timer;
}

struct hmk_alarm_timer_s *hmk_alarm_timer_create_hwcnt(
		hmk_timer_handler_hwcnt_fn handler_hwcnt,
		int type,
		int lsys_clkid,
		enum hmk_timeunit_clockid_e clkid,
		int flags,
		struct hmk_alarm_timer_s *alarm_memory)
{
	struct hmk_alarm_timer_s *alarm_timer = alarm_timer_alloc((enum hmk_timer_usage_e)type, alarm_memory);
	struct hmk_timer_ctnrlinkdata_s ctnrlinkdata;
	mem_zero_s(ctnrlinkdata);
	hmk_timer_create(hmk_alarm_timer_handler, type, lsys_clkid, clkid, flags, hmk_alarm_timer_of(alarm_timer));

	hmk_alarm_timer_set_ctnrlinkdata(alarm_timer, ctnrlinkdata);
	hmk_alarm_timer_set_handler_hwcnt(alarm_timer, handler_hwcnt);
	hmk_alarm_timer_set_clkid(alarm_timer, hmk_timeunit_clockid_to_alarm_timer_clockid(clkid));
	hmk_alarm_timer_set_state(alarm_timer, HMK_ALARM_TIMER_STATE_INIT);
	return alarm_timer;
}

void hmk_alarm_timer_destroy(struct hmk_alarm_timer_s *alarm_timer)
{
	hmk_alarm_timer_set_state(alarm_timer, HMK_ALARM_TIMER_STATE_UNINIT);
	hmk_timer_destroy(hmk_alarm_timer_of(alarm_timer));
}

int hmk_alarm_timer_attach(
		struct hmk_alarm_timer_s *alarm_timer,
		struct hmk_timeunit_s expire_unit)
{
	struct timerqueue_s *tq = timerqueuelist_at(timerqueuelist_global_of(), smp_current_cpu_id());
	int err = alarm_timerqueue_attach(tq, alarm_timerqueue_global_of(), alarm_timer, expire_unit);
	return err;
}

int hmk_alarm_timer_try_detach(
		struct hmk_alarm_timer_s *alarm_timer)
{
	return alarm_timerqueue_try_detach(
			timerqueuelist_global_of(),
			alarm_timerqueue_global_of(),
			alarm_timer);
}

int hmk_alarm_timer_detach(
		struct hmk_alarm_timer_s *alarm_timer)
{
	return alarm_timerqueue_detach(
			timerqueuelist_global_of(),
			alarm_timerqueue_global_of(),
			alarm_timer);
}

struct hmk_alarm_timer_s *hmk_alarm_timer_first(
		struct hmk_timereal_s *expire_real_unit_rp)
{
	return alarm_timerqueue_first(alarm_timerqueue_global_of(), expire_real_unit_rp);
}

int hmk_alarm_timer_suspend(
		struct hmk_timeunit_s min_interval_to_last,
		struct hmk_timeunit_s min_interval_to_next)
{
	return alarm_timerqueue_suspend(
			alarm_timerqueue_global_of(),
			min_interval_to_last,
			min_interval_to_next);
}

int hmk_alarm_timer_resume(void)
{
	return alarm_timerqueue_resume(alarm_timerqueue_global_of());
}

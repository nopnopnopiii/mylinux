/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: alarm timer queue
 * Author: Huawei OS Kernel Lab
 * Create: Sat May  4 18:14:22 2024
 */

#include "alarm_timerqueue.h"

#include <hmk/log.h>
#include <hmkernel/timer/timer.h>
#include <hmkernel/timer/alarm_timer.h>

__lltexport
struct alarm_timerqueue_s *alarm_timerqueue_global = NULL;

struct alarm_timerqueue_s *alarm_timerqueue_global_of(void)
{
	return alarm_timerqueue_global;
}

int alarm_timerqueue_init(
		struct alarm_timerqueue_s *atq)
{
	for (int i = 0; i < HMK_ALARM_TIMER_CLOCKID_MAX; i++) {
		alarm_timerctnr_init_nolock(&atq->ctnr_list[i], (enum hmk_alarm_timer_clockid_e)i);
	}

	BUG_ON(alarm_timerqueue_global != NULL);
	alarm_timerqueue_global = atq;
	return E_HM_OK;
}

static
int alarm_timerqueue_attach_nolock(
		struct timerqueue_s *tq,
		struct alarm_timerqueue_s *atq,
		struct hmk_alarm_timer_s *alarm_timer,
		struct hmk_timeunit_s expire_unit)
{
	int err = timerqueue_attach_nolock(tq, hmk_alarm_timer_of(alarm_timer), expire_unit, expire_unit);
	if (err == E_HM_OK) {
		alarm_timerqueue_attach_ctnr_and_set_state_nolock(atq, alarm_timer);
	}
	return err;
}

static
int alarm_timerqueue_try_detach_nolock(
		struct timerqueuelist_s tqlist,
		struct alarm_timerqueue_s *atq,
		struct hmk_alarm_timer_s *alarm_timer)
{
	int err = timerqueue_detach_nolock(tqlist, hmk_alarm_timer_of(alarm_timer), HMK_TIMER_STATE_INIT);
	if (err == E_HM_OK) {
		alarm_timerqueue_detach_ctnr_and_set_state_nolock(atq, alarm_timer, HMK_ALARM_TIMER_STATE_INIT);
	}
	return err;
}

static
struct hmk_alarm_timer_s *alarm_timerqueue_first_nolock(
		struct alarm_timerqueue_s *atq,
		struct hmk_timereal_s *expire_real_unit_rp)
{
	struct hmk_alarm_timer_s *first = NULL;
	struct hmk_timereal_s first_hard_expire_real_unit = hmk_timereal(HMK_TIMEUNIT_MAX);

	for (int clkid = 0; clkid < HMK_ALARM_TIMER_CLOCKID_MAX; clkid++) {
		struct hmk_alarm_timer_s *clkid_first_alarm_timer = alarm_timerctnr_first_nolock(&atq->ctnr_list[clkid]);
		if (clkid_first_alarm_timer == NULL) {
			continue;
		}

		struct hmk_timer_s *clkid_first_timer = hmk_alarm_timer_of(clkid_first_alarm_timer);
		struct hmk_timereal_s clkid_hard_expire_real_unit = hmk_timer_unify_expire_real_unit(
				clkid_first_timer, hmk_timer_hard_expire_unit_of(clkid_first_timer));
		if (first == NULL || hmk_timereal_lt(clkid_hard_expire_real_unit, first_hard_expire_real_unit)) {
			first = clkid_first_alarm_timer;
			first_hard_expire_real_unit = clkid_hard_expire_real_unit;
		}
	}

	if (first != NULL && expire_real_unit_rp != NULL) {
		*expire_real_unit_rp = first_hard_expire_real_unit;
	}
	return first;
}

static
int alarm_timerqueue_suspend_nolock(
		struct alarm_timerqueue_s *atq,
		struct hmk_timeunit_s min_interval_to_last,
		struct hmk_timeunit_s min_interval_to_next)
{
	UNUSED(min_interval_to_last);
	struct hmk_timereal_s curr_real_unit = hmk_timereal(HMK_TIMEUNIT_MAX);

	int err = hmk_time_rtc_event_enable_nolock();
	if (err == E_HM_OK) {
		curr_real_unit = hmk_time_real_read();
		if (alarm_timer_last_expire_too_close(atq->last_expire_real_unit)) {
			hmk_time_log2("timer.alarm", "suspend.busy", atq->last_expire_real_unit, curr_real_unit);
			err = E_HM_BUSY;
		}
	}

	struct hmk_timereal_s first_expire_real_unit = hmk_timereal(HMK_TIMEUNIT_MAX);
	struct hmk_alarm_timer_s *first_alarm_timer = NULL;
	if (err == E_HM_OK) {
		first_alarm_timer = alarm_timerqueue_first_nolock(atq, &first_expire_real_unit);
		if (first_alarm_timer == NULL) {
			hmk_log("timer.alarm", "no next alarm timer", "\n");
		} else if (hmk_timeunit_lt(hmk_timereal_diff_saturation(
						first_expire_real_unit, curr_real_unit), min_interval_to_next)) {
			hmk_time_log2("timer.alarm", "next time too early", curr_real_unit, first_expire_real_unit);
			err = E_HM_BUSY;
		}
	}

	if (err == E_HM_OK) {
		hmk_time_log2("timer.alarm", "suspend.set", curr_real_unit, first_expire_real_unit);
		err = hmk_time_rtc_event_set_nolock(first_expire_real_unit);
#ifdef CONFIG_HISI_TIMERKIT_STR_TYPE
		if(!hmk_time_rtc_str_status_read_nolock()) {
			hmk_error("str mode: disable rtc0!");
			err = hmk_time_rtc_event_disable_nolock();
		}
#endif /* CONFIG_HISI_TIMERKIT_STR_TYPE */
	}
	if (err != E_HM_OK) {
		(void)hmk_time_rtc_event_disable_nolock();
	}
	return err;
}

static
int alarm_timerqueue_resume_nolock(
		struct alarm_timerqueue_s *atq)
{
	UNUSED(atq);
	hmk_time_log0("timer.alarm","resume");
	int err = hmk_time_rtc_event_disable_nolock();
	return err;
}

int alarm_timerqueue_attach(
		struct timerqueue_s *tq,
		struct alarm_timerqueue_s *atq,
		struct hmk_alarm_timer_s *alarm_timer,
		struct hmk_timeunit_s expire_unit)
{
	timerqueue_lock();
	int err = alarm_timerqueue_attach_nolock(tq, atq, alarm_timer, expire_unit);
	timerqueue_unlock();
	return err;
}

int alarm_timerqueue_try_detach(
		struct timerqueuelist_s tqlist,
		struct alarm_timerqueue_s *atq,
		struct hmk_alarm_timer_s *alarm_timer)
{
	timerqueue_lock();
	int err = alarm_timerqueue_try_detach_nolock(tqlist, atq, alarm_timer);
	timerqueue_unlock();
	return err;
}

int alarm_timerqueue_detach(
		struct timerqueuelist_s tqlist,
		struct alarm_timerqueue_s *atq,
		struct hmk_alarm_timer_s *alarm_timer)
{
	int err = alarm_timerqueue_try_detach(tqlist, atq, alarm_timer);
	int cpu_relax_curr_round = 0;
	while (err == E_HM_BUSY) {
		cpu_relax_round(&cpu_relax_curr_round);
		err = alarm_timerqueue_try_detach(tqlist, atq, alarm_timer);
	}
	return err;
}

struct hmk_alarm_timer_s *alarm_timerqueue_first(
		struct alarm_timerqueue_s *atq,
		struct hmk_timereal_s *expire_real_unit_rp)
{
	timerqueue_lock();
	struct hmk_alarm_timer_s *alarm_timer = alarm_timerqueue_first_nolock(atq, expire_real_unit_rp);
	timerqueue_unlock();
	return alarm_timer;
}

int alarm_timerqueue_suspend(
		struct alarm_timerqueue_s *atq,
		struct hmk_timeunit_s min_interval_to_last,
		struct hmk_timeunit_s min_interval_to_next)
{
	timerqueue_lock();
	int err = alarm_timerqueue_suspend_nolock(atq, min_interval_to_last, min_interval_to_next);
	timerqueue_unlock();
	return err;
}

int alarm_timerqueue_resume(
		struct alarm_timerqueue_s *atq)
{
	timerqueue_lock();
	int err = alarm_timerqueue_resume_nolock(atq);
	timerqueue_unlock();
	return err;
}

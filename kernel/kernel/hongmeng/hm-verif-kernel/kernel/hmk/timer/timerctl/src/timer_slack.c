/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: tcb slack
 * Author: Huawei OS Kernel Lab
 * Create: Thu Apr 25 16:31:11 2024
 */

#include "timer_slack.h"
#include "sched/lt.h"
#include "hmk/timer/timer/src/timerqueue.h"

#include <hmkernel/tcb.h>
#include <hmkernel/trace/events/trace_list.h>
#include <hmk/timer/timerctl.h>

#ifdef CONFIG_TIMER_SLACK
#define MAX_RT_SLACK_PCT 		10U

static
struct hmk_timeunit_s timerctl_slack_current_unit(struct tcb_s *tcb)
{
	u64 current_slack_ns = vatomic64_read(&tcb->kobj_thread->timerslack_current_ns);
	return hmk_timeunit(current_slack_ns);
}

static
u64 timerctl_slack_unit_to_msec(struct hmk_timeunit_s expire_unit)
{
	u64 msec = (hmk_timeunit_of(expire_unit) + (HMK_TIMEUNIT_NSEC_PER_MSEC >> 1)) / HMK_TIMEUNIT_NSEC_PER_MSEC;
	return msec;
}

void timer_slack_unihb_notify_hdlr(void)
{
	struct timerqueue_s *tq = timerqueuelist_at(timerqueuelist_global_of(), smp_current_cpu_id());
	struct hmk_timemono_s curr_mono_unit = hmk_time_mono_read();

	hmk_tick_timer_set_preempted_tcb(tcb_current());
	(void)timerqueue_run_until(tq, curr_mono_unit,
			TIMER_SLACK_MAX_HANDLE_CNT, TIMER_SLACK_CLK_LOOKAHEAD_CNT);
}

struct hmk_timeunit_s timerctl_slack_relative_unit(
		struct tcb_s *tcb, struct hmk_timeunit_s expire_unit)
{
	struct hmk_timeunit_s default_slack_unit = HMK_TIMEUNIT_ZERO;
	if (!tcb_is_rt(tcb) && (tcb->kobj_thread != NULL)) {
		default_slack_unit = timerctl_slack_current_unit(tcb);
	}

	struct hmk_timeunit_s slack_unit = HMK_TIMEUNIT_ZERO;
	if (tcb->in_restart_block) {
		slack_unit = HMK_TIMEUNIT_ZERO;
	} else if (hmk_timeunit_lt(expire_unit, hmk_timeunit(MAX_TIME))) {
		unsigned int pct = tcb_lt_ts_pct_of(tcb);
		struct hmk_timeunit_s exempt_unit = hmk_timeunit((u64)tcb_lt_ts_exempt_time_of(tcb));
		struct hmk_timeunit_s max_delay_unit = hmk_timeunit((u64)tcb_lt_ts_max_delay_time_of(tcb));

		u64 slack_pct = 0;
		if (hmk_timeunit_le(expire_unit, exempt_unit)) {
			slack_pct = 0;
		} else if (tcb_is_rt(tcb)) {
			slack_pct = min(pct, MAX_RT_SLACK_PCT);
		} else {
			slack_pct = pct;
		}

		slack_unit = hmk_timeunit_max(
			hmk_timeunit_min(
				max_delay_unit,
				hmk_timeunit_div(hmk_timeunit_mul(expire_unit, slack_pct), TIMER_SLACK_PERCENT)),
			default_slack_unit);

		trace_relative_slack_ns(timerctl_slack_unit_to_msec(expire_unit), 1, pct,
					timerctl_slack_unit_to_msec(slack_unit));
	} else {
		slack_unit = default_slack_unit;
	}
	return slack_unit;
}
#else

struct hmk_timeunit_s timerctl_slack_relative_unit(
		struct tcb_s *tcb, struct hmk_timeunit_s expire_unit)
{
	UNUSED(tcb, expire_unit);
	return HMK_TIMEUNIT_ZERO;
}

#endif

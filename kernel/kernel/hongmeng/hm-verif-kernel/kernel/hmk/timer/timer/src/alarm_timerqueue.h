/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: alarm timer queue
 * Author: Huawei OS Kernel Lab
 * Create: Sat May  4 18:14:18 2024
 */
#ifndef HMK_TIMER_TIMER___ALARM_TIMERQUEUE_H
#define HMK_TIMER_TIMER___ALARM_TIMERQUEUE_H

#include "timerqueue.h"

static inline
void alarm_timerctnr_init_nolock(union hmk_timerctnr_s *ctnr, enum hmk_alarm_timer_clockid_e clkid)
{
	ctnr->ctnr_rbtree.base.clkid = clkid;
	ctnr->ctnr_rbtree.tree.root = NULL;
}

static inline
struct hmk_alarm_timer_s *alarm_timerctnr_first_nolock(union hmk_timerctnr_s *ctnr)
{
	struct hmk_alarm_timer_s *ret = hmk_timerctnr_rbtree_first_clspre(
			&ctnr->ctnr_rbtree, struct hmk_alarm_timer_s, hmk_alarm_timer);
	return ret;
}

static inline
struct hmk_alarm_timer_s *alarm_timerctnr_next_nolock(
		union hmk_timerctnr_s *ctnr, struct hmk_alarm_timer_s *alarm_timer)
{
	UNUSED(ctnr);
	struct hmk_alarm_timer_s *ret = hmk_timerctnr_rbtree_next_clspre(
			struct hmk_alarm_timer_s, hmk_alarm_timer, alarm_timer);
	return ret;
}

static inline
void alarm_timerctnr_attach_nolock(union hmk_timerctnr_s *ctnr, struct hmk_alarm_timer_s *alarm_timer)
{
	hmk_timerctnr_rbtree_attach_clspre(&ctnr->ctnr_rbtree, struct hmk_alarm_timer_s, hmk_alarm_timer, alarm_timer);
}

static inline
void alarm_timerctnr_detach_nolock(union hmk_timerctnr_s *ctnr, struct hmk_alarm_timer_s *alarm_timer)
{
	hmk_timerctnr_rbtree_detach_clspre(&ctnr->ctnr_rbtree, struct hmk_alarm_timer_s, hmk_alarm_timer, alarm_timer);
}

struct alarm_timerqueue_s {
	union hmk_timerctnr_s ctnr_list[HMK_ALARM_TIMER_CLOCKID_MAX];
	struct hmk_timereal_s last_expire_real_unit;
};

struct alarm_timerqueue_s *alarm_timerqueue_global_of(void);

static inline
void alarm_timerqueue_attach_ctnr_and_set_state_nolock(
		struct alarm_timerqueue_s *atq,
		struct hmk_alarm_timer_s *alarm_timer)
{
	alarm_timerctnr_attach_nolock(&atq->ctnr_list[alarm_timer->clkid], alarm_timer);
	hmk_alarm_timer_set_state(alarm_timer, HMK_ALARM_TIMER_STATE_PENDING);
}

static inline
void alarm_timerqueue_detach_ctnr_and_set_state_nolock(
		struct alarm_timerqueue_s *atq,
		struct hmk_alarm_timer_s *alarm_timer,
		enum hmk_alarm_timer_state_e state)
{
	alarm_timerctnr_detach_nolock(&atq->ctnr_list[alarm_timer->clkid], alarm_timer);
	hmk_alarm_timer_set_state(alarm_timer, state);
}

int alarm_timerqueue_init(
		struct alarm_timerqueue_s *atq);

static inline
void alarm_timerqueue_set_last_expire_nolock(
		struct alarm_timerqueue_s *atq,
		struct hmk_timereal_s last_expire_real_unit)
{
	atq->last_expire_real_unit = last_expire_real_unit;
}

int alarm_timerqueue_attach(
		struct timerqueue_s *tq,
		struct alarm_timerqueue_s *atq,
		struct hmk_alarm_timer_s *alarm_timer,
		struct hmk_timeunit_s expire_unit);

int alarm_timerqueue_try_detach(
		struct timerqueuelist_s tqlist,
		struct alarm_timerqueue_s *atq,
		struct hmk_alarm_timer_s *alarm_timer);

int alarm_timerqueue_detach(
		struct timerqueuelist_s tqlist,
		struct alarm_timerqueue_s *atq,
		struct hmk_alarm_timer_s *alarm_timer);

struct hmk_alarm_timer_s *alarm_timerqueue_first(
		struct alarm_timerqueue_s *atq,
		struct hmk_timereal_s *expire_real_unit_rp);

int alarm_timerqueue_suspend(
		struct alarm_timerqueue_s *atq,
		struct hmk_timeunit_s min_interval_to_last,
		struct hmk_timeunit_s min_interval_to_next);

int alarm_timerqueue_resume(
		struct alarm_timerqueue_s *atq);

#endif

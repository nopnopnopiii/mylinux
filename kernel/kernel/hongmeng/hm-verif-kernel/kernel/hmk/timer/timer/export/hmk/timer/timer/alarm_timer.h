/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: alarm timer
 * Author: Huawei OS Kernel Lab
 * Create: Sat Apr 13 15:30:58 2024
 */
#ifndef HMK_TIMER_TIMER_ALARM_TIMER_H
#define HMK_TIMER_TIMER_ALARM_TIMER_H

#include "timer.h"

enum hmk_alarm_timer_clockid_e {
	HMK_ALARM_TIMER_CLOCKID_REALTIME,
	HMK_ALARM_TIMER_CLOCKID_BOOTTIME,
	HMK_ALARM_TIMER_CLOCKID_MAX,
};

static inline
enum hmk_alarm_timer_clockid_e hmk_timeunit_clockid_to_alarm_timer_clockid(enum hmk_timeunit_clockid_e clkid)
{
	enum hmk_alarm_timer_clockid_e ret = HMK_ALARM_TIMER_CLOCKID_MAX;
	switch (clkid) {
	case HMK_TIMEUNIT_CLOCKID_REALTIME: ret = HMK_ALARM_TIMER_CLOCKID_REALTIME; break;
	case HMK_TIMEUNIT_CLOCKID_BOOTTIME: ret = HMK_ALARM_TIMER_CLOCKID_BOOTTIME; break;
	default: break;
	}
	return ret;
}

enum hmk_alarm_timer_state_e {
	HMK_ALARM_TIMER_STATE_UNINIT,
	HMK_ALARM_TIMER_STATE_INIT,
	HMK_ALARM_TIMER_STATE_PENDING,
	HMK_ALARM_TIMER_STATE_INHDLR,
};

struct hmk_alarm_timer_s {
	struct hmk_timer_s timer;
	struct hmk_timer_ctnrlinkdata_s ctnrlinkdata;
	union {
		hmk_timer_handler_fn handler;
		hmk_timer_handler_hwcnt_fn handler_hwcnt;
	};
	enum hmk_alarm_timer_clockid_e clkid;
	enum hmk_alarm_timer_state_e state;
};
hmk_state(hmk_alarm_timer_s);

static inline
struct hmk_timer_s *hmk_alarm_timer_of(struct hmk_alarm_timer_s *alarm_timer)
{
	return &alarm_timer->timer;
}

static inline
struct hmk_alarm_timer_s *hmk_alarm_timer_of_timer(struct hmk_timer_s *timer)
{
	return container_of(timer, struct hmk_alarm_timer_s, timer);
}

static inline
struct rbt_node *hmk_alarm_timer_rbt_node_of(struct hmk_alarm_timer_s *alarm_timer)
{
	return &alarm_timer->ctnrlinkdata.u.rbt_node;
}

static inline
struct hmk_alarm_timer_s *hmk_alarm_timer_rbt_node_entry(struct rbt_node *node)
{
	return rbt_entry(node, struct hmk_alarm_timer_s, ctnrlinkdata.u.rbt_node);
}

static inline
bool hmk_alarm_timer_hard_expire_unit_lt(struct hmk_alarm_timer_s *lhs, struct hmk_alarm_timer_s *rhs)
{
	bool ret = hmk_timer_hard_expire_unit_lt(hmk_alarm_timer_of(lhs), hmk_alarm_timer_of(rhs));
	return ret;
}

HMK_TIMER_DEFINE_OPS(hmk_alarm_timer, struct hmk_alarm_timer_s, struct hmk_timer_ctnrlinkdata_s, ctnrlinkdata);
HMK_TIMER_DEFINE_OPS(hmk_alarm_timer, struct hmk_alarm_timer_s, hmk_timer_handler_fn, handler);
HMK_TIMER_DEFINE_OPS(hmk_alarm_timer, struct hmk_alarm_timer_s, hmk_timer_handler_hwcnt_fn, handler_hwcnt);
HMK_TIMER_DEFINE_OPS(hmk_alarm_timer, struct hmk_alarm_timer_s, enum hmk_alarm_timer_clockid_e, clkid);
HMK_TIMER_DEFINE_OPS(hmk_alarm_timer, struct hmk_alarm_timer_s, enum hmk_alarm_timer_state_e, state);

#endif

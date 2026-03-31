/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: timer ctnr
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr  8 20:13:31 2024
 */
#ifndef HMK_TIMER_TIMER_TIMERCTNR_H
#define HMK_TIMER_TIMER_TIMERCTNR_H

#include "timerctnr_rbtree.h"
#include "timerctnr_twheel.h"

union hmk_timerctnr_s {
	struct hmk_timerctnr_base_s ctnr_base;
	struct hmk_timerctnr_twheel_s ctnr_twheel;
	struct hmk_timerctnr_rbtree_s ctnr_rbtree;
};

#define hmk_timerctnr_ctnrname					rbtree

#define hmk_timerctnr_action_nolock_(ctnrname, action)		hmk_timerctnr_##ctnrname##_##action##_nolock
#define hmk_timerctnr_action_nolock(ctnrname, action)		hmk_timerctnr_action_nolock_(ctnrname, action)

static inline
void hmk_timerctnr_init_nolock(union hmk_timerctnr_s *ctnr, enum hmk_timeunit_clockid_e clkid)
{
	hmk_timerctnr_action_nolock(hmk_timerctnr_ctnrname, init)(&ctnr->ctnr_base, clkid);
}

static inline
struct hmk_timer_s *hmk_timerctnr_first_nolock(union hmk_timerctnr_s *ctnr)
{
	struct hmk_timer_s *ret = hmk_timerctnr_action_nolock(hmk_timerctnr_ctnrname, first)(&ctnr->ctnr_base);
	return ret;
}

static inline
struct hmk_timer_s *hmk_timerctnr_next_nolock(union hmk_timerctnr_s *ctnr, struct hmk_timer_s *timer)
{
	struct hmk_timer_s *ret = hmk_timerctnr_action_nolock(hmk_timerctnr_ctnrname, next)(&ctnr->ctnr_base, timer);
	return ret;
}

static inline
void hmk_timerctnr_attach_nolock(union hmk_timerctnr_s *ctnr, struct hmk_timer_s *timer)
{
	hmk_timerctnr_action_nolock(hmk_timerctnr_ctnrname, attach)(&ctnr->ctnr_base, timer);
}

static inline
void hmk_timerctnr_detach_nolock(union hmk_timerctnr_s *ctnr, struct hmk_timer_s *timer)
{
	hmk_timerctnr_action_nolock(hmk_timerctnr_ctnrname, detach)(&ctnr->ctnr_base, timer);
}

static inline
hmk_bool_t hmk_timerctnr_empty_nolock(union hmk_timerctnr_s *ctnr)
{
	return hmk_timerctnr_action_nolock(hmk_timerctnr_ctnrname, empty)(&ctnr->ctnr_base);
}

#define hmk_timerctnr_for_each_timer_safe_nolock(curr, next, ctnr)		\
	for ((curr) = hmk_timerctnr_first_nolock(ctnr),			\
	     (next) = ((curr) == NULL ? NULL :                          \
		       hmk_timerctnr_next_nolock(ctnr, curr));		\
	     (curr) != NULL;						\
	     (curr) = (next),						\
	     (next) = ((curr) == NULL ? NULL :                          \
		       hmk_timerctnr_next_nolock(ctnr, curr)))

#endif

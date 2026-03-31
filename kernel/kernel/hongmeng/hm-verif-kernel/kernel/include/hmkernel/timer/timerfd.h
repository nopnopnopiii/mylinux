/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2019-2020. All rights reserved.
 * Description: Initialization of timewheel
 * Author: Huawei OS Kernel Lab
 * Create: Fri Dec 27 11:48:33 2019
 */
#ifndef HMKERNEL_TIMERFD_H
#define HMKERNEL_TIMERFD_H

#if !defined(CONFIG_TIMERKIT_LEVEL_TIMER)
#include "hmk/generic_timer_tiny.h"
#else
#include <hmk/timer/timerctl.h>
#endif

#include <mapi/hmkernel/futex.h>

#include <hmkernel/ctrlmem/kobjs/polllist.h>

#include <lib/refcnt.h>

#ifndef TFD_TIMER_CANCEL_ON_SET
#define TFD_TIMER_CANCEL_ON_SET (1U << 1)
#endif

#ifndef TFD_TIMER_ABSTIME
#define TFD_TIMER_ABSTIME (1U << 0)
#endif

struct cap_fdtable_s;

struct timerfd_timer_s {
	struct hmk_generic_timer_s generic_timer;

#if !defined(CONFIG_TIMERKIT_LEVEL_TIMER)
	u64 interval_rato_tock;
#else
	struct hmk_timeunit_s interval_unit;
#endif

	struct futex_s block_read_futex;
	struct ctrlmem_kobj_polllist_s *block_epoll_polllist;

	bool expired;
	u64 expire_count;
	u64 expire_count_last_read;

	vatomic32_t refcnt;

	unsigned char lsys_clkid;
	/* The first read after cancel after last read does not block, while the subsequential
	 * read blocks */
	bool cancel_after_last_read;
	struct kitimerspec value;
	bool is_canceled_on_set;
	bool is_disarmed;
	struct dlist_node cancel_notify_node;
	char thread_name[HMCAP_THREAD_NAME_SIZE];
	s32 thread_pid;
	s32 thread_tid;
};

struct timerfd_timer_s *timerfd_timer_create(
		int lsys_clkid, int flags,
		struct futex_s block_read_futex,
		struct ctrlmem_kobj_polllist_s *block_epoll_polllist);

#if !defined(CONFIG_TIMERKIT_LEVEL_TIMER)
int timerfd_timer_settime(
		struct timerfd_timer_s *timerfd_timer,
		int lsys_flags, struct kitimerspec new_value, struct kitimerspec *old_value);
#else
int timerfd_timer_settime(
		struct timerfd_timer_s *timerfd_timer,
		int lsys_flags, struct kitimerspec new_value, struct kitimerspec *old_value, struct tcb_s *tcb);

#endif

int timerfd_timer_gettime(
		struct timerfd_timer_s *timerfd_timer,
		struct kitimerspec *curr_value);

int timerfd_timer_expire_count(
		struct timerfd_timer_s *timerfd_timer,
		u64 *curr_expire_count, bool is_read);

int timerfd_timer_ref_add(
		struct timerfd_timer_s **timerfd_timer_ptr,
		struct timerfd_timer_s **timerfd_timer_src);

int timerfd_timer_ref_del(
		struct timerfd_timer_s **timerfd_timer_ptr);

int timerfd_timer_update_polllist(
		struct timerfd_timer_s *timerfd_timer,
		struct ctrlmem_kobj_polllist_s *block_epoll_polllist);

int timerfd_timer_cancel_on_set(void);

int timerfd_timer_disarm_prolock(
		struct timerfd_timer_s *timerfd_timer);

static inline
u64 interval_timer_next_step_count(
		u64 expect_clk_tock, u64 curr_clk_tock, u64 interval_tock, u64 min_handle_interval_tock)
{
	u64 elapsed_clk_tock = 0;
	if (curr_clk_tock > expect_clk_tock) {
		elapsed_clk_tock = curr_clk_tock - expect_clk_tock;
	}

	u64 curr_count = elapsed_clk_tock / interval_tock;

	u64 next_step_count = curr_count + 1;
	u64 min_step_count = (min_handle_interval_tock + interval_tock - 1) / interval_tock;
	if (next_step_count < min_step_count) {
		next_step_count = min_step_count;
	}
	return next_step_count;
}

static inline
bool timerfd_is_need_cancel_on_set(const struct timerfd_timer_s *timerfd_timer)
{
	// If g_cancel_notify_list contains cancel_notify_node, current timerfd need cancel on set
	return !dlist_empty(&timerfd_timer->cancel_notify_node);
}

static inline
bool timerfd_is_canceled(struct timerfd_timer_s *timerfd_timer)
{
	if (timerfd_is_need_cancel_on_set(timerfd_timer) && timerfd_timer->is_canceled_on_set) {
		timerfd_timer->is_canceled_on_set = false;
		return true;
	}
	return false;
}

static inline
bool timerfd_is_disarmed(const struct timerfd_timer_s *timerfd_timer)
{
	return timerfd_timer->is_disarmed;
}

static inline
void timerfd_cancel_on_set_add(struct dlist_node *list_head,
			       struct timerfd_timer_s *timerfd_timer, unsigned int flags)
{
	unsigned char lsys_clkid = timerfd_timer->lsys_clkid;

	if ((lsys_clkid == LSYSCALL_CLOCK_REALTIME || lsys_clkid == LSYSCALL_CLOCK_REALTIME_ALARM) &&
	    ((flags & TFD_TIMER_ABSTIME) != 0) && ((flags & TFD_TIMER_CANCEL_ON_SET) != 0)) {
		dlist_delete(&timerfd_timer->cancel_notify_node);
		dlist_insert(list_head, &timerfd_timer->cancel_notify_node);
	} else {
		dlist_delete(&timerfd_timer->cancel_notify_node);
	}
}

#if defined(CONFIG_TIMERKIT_LEVEL_TIMER)
static inline
struct timerfd_timer_s *timerfd_timer_of_timer(struct hmk_timer_s *timer)
{
	struct timerfd_timer_s *ret = NULL;

	switch (hmk_timer_lsys_clkid_of(timer)) {
	case LSYSCALL_CLOCK_REALTIME:
	case LSYSCALL_CLOCK_MONOTONIC:
	case LSYSCALL_CLOCK_BOOTTIME:
		ret = container_of(timer, struct timerfd_timer_s, generic_timer.basic_timer);
		break;
#ifdef CONFIG_RTC
	case LSYSCALL_CLOCK_REALTIME_ALARM:
	case LSYSCALL_CLOCK_BOOTTIME_ALARM:
		ret = container_of(timer, struct timerfd_timer_s, generic_timer.alarm_timer);
		break;
#endif
	default:
		break;
	}

	return ret;
}
#endif

static inline
u64 timerfd_interval_unit_of(const struct timerfd_timer_s *timerfd_timer)
{
#if !defined(CONFIG_TIMERKIT_LEVEL_TIMER)
	return time_mono_to_ns(time_tock_to_mono(timerfd_timer->interval_rato_tock));
#else
	return hmk_timeunit_of(timerfd_timer->interval_unit);
#endif
}

static inline
struct hmk_timeunit_s timerfd_expire_mono_unit_of(struct timerfd_timer_s *timerfd_timer)
{
	struct hmk_timer_s *timer = hmk_generic_timer_of(&timerfd_timer->generic_timer);
#if !defined(CONFIG_TIMERKIT_LEVEL_TIMER)
	return hmk_timeunit(time_mono_to_ns(time_tock_to_mono(unify_timer_expire(timer))));
#else
	return hmk_timemono_of(hmk_timer_unify_hard_expire_mono_unit(timer));
#endif
}
#endif

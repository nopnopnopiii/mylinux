/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: timerqueue
 * Author: Huawei OS Kernel Lab
 * Create: Wed Apr 10 08:33:31 2024
 */
#ifndef HMK_TIMER_TIMER___TIMERQUEUE_H
#define HMK_TIMER_TIMER___TIMERQUEUE_H

#include <hmk/timer/timer.h>

/*
 * All the timers are based on monotonic tock
 * and the expire time is a absolute tock.
 */

struct timerqueue_first_s {
	struct hmk_timer_s			*timer;
	struct hmk_timemono_s			soft_expire_mono_unit;
	struct hmk_timemono_s			hard_expire_mono_unit;
};

static inline
struct timerqueue_first_s timerqueue_first_init(void)
{
	struct timerqueue_first_s first = {
		.timer = NULL,
		.soft_expire_mono_unit = hmk_timemono(HMK_TIMEUNIT_MAX),
		.hard_expire_mono_unit = hmk_timemono(HMK_TIMEUNIT_MAX),
	};
	return first;
}

static inline
bool timerqueue_first_compare(
		struct timerqueue_first_s *first,
		struct hmk_timer_s *timer)
{
	struct hmk_timemono_s hmk_timer_hard_expire_mono_unit = hmk_timer_unify_hard_expire_mono_unit(timer);
	bool update = (first->timer == NULL) || hmk_timemono_lt(hmk_timer_hard_expire_mono_unit, first->hard_expire_mono_unit);
	return update;
}

static inline
void timerqueue_first_update(
		struct timerqueue_first_s *first,
		struct hmk_timer_s *timer)
{
	first->timer = timer;
	first->soft_expire_mono_unit = hmk_timer_unify_soft_expire_mono_unit(timer);
	first->hard_expire_mono_unit = hmk_timer_unify_hard_expire_mono_unit(timer);
}

static inline
bool timerqueue_first_compare_and_update(
		struct timerqueue_first_s *first,
		struct hmk_timer_s *timer)
{
	bool update = timerqueue_first_compare(first, timer);
	if (update) {
		timerqueue_first_update(first, timer);
	}
	return update;
}

struct timerqueue_s;
typedef int (*timerqueue_manidev_fn)(struct timerqueue_s *tq, bool ipi);

struct timerqueue_s {
	struct timerqueue_first_s		first;

	union hmk_timerctnr_s			ctnr_list[HMK_TIMEUNIT_CLOCKID_MAX];
	unsigned int				cpuid;

	timerqueue_manidev_fn			manidev_nolock;

	bool					is_inited;
};
hmk_state(timerqueue_s);

static inline
struct timerqueue_first_s timerqueue_next_first_nolock(
		struct timerqueue_s *tq)
{
	struct timerqueue_first_s next_first = timerqueue_first_init();
	for (int clkid = 0; clkid < HMK_TIMEUNIT_CLOCKID_MAX; clkid++) {
		struct hmk_timer_s *clock_first_timer = hmk_timerctnr_first_nolock(&tq->ctnr_list[clkid]);
		if (clock_first_timer == NULL) {
			continue;
		}

		timerqueue_first_compare_and_update(&next_first, clock_first_timer);
	}
	return next_first;
}

static inline
struct hmk_timer_s *timerqueue_first_nolock(
		struct timerqueue_s *tq,
		int clockid)
{
	struct hmk_timer_s *ret = hmk_timerctnr_first_nolock(&tq->ctnr_list[clockid]);
	return ret;
}

static inline
struct timerqueue_first_s timerqueue_next_next_nolock(
		struct timerqueue_s *tq)
{
	struct timerqueue_first_s next_first = timerqueue_next_first_nolock(tq);
	struct timerqueue_first_s next_next = timerqueue_first_init();

	struct hmk_timer_s *first = next_first.timer;
	if (first != NULL) {
		for (int clkid = 0; clkid < HMK_TIMEUNIT_CLOCKID_MAX; clkid++) {
			struct hmk_timer_s *clock_next_timer = NULL;
			if ((int)hmk_timer_clkid_of(first) == clkid) {
				clock_next_timer = hmk_timerctnr_next_nolock(&tq->ctnr_list[clkid], first);
			} else {
				clock_next_timer = hmk_timerctnr_first_nolock(&tq->ctnr_list[clkid]);
			}
			if (clock_next_timer == NULL) {
				continue;
			}
			timerqueue_first_compare_and_update(&next_next, clock_next_timer);
		}
	}
	return next_next;
}

static inline
struct hmk_timer_s *timerqueue_find_by_usage_and_cpuid_nolock(
		struct timerqueue_s *tq, enum hmk_timer_usage_e usage, unsigned int cpuid)
{
	for (int clkid = 0; clkid < HMK_TIMEUNIT_CLOCKID_MAX; clkid++) {
		struct hmk_timer_s *clock_next_timer = hmk_timerctnr_first_nolock(&tq->ctnr_list[clkid]);
		while (clock_next_timer != NULL) {
			if (hmk_timer_usage_of(clock_next_timer) == usage &&
			    hmk_timer_cpuid_of(clock_next_timer) == cpuid) {
				return clock_next_timer;
			}
			clock_next_timer = hmk_timerctnr_next_nolock(&tq->ctnr_list[clkid], clock_next_timer);
		}
	}
	return NULL;
}


static inline
struct hmk_timer_s *timerqueue_next_nolock(
		struct timerqueue_s *tq,
		int clockid,
		struct hmk_timer_s *timer)
{
	struct hmk_timer_s *ret = hmk_timerctnr_next_nolock(&tq->ctnr_list[clockid], timer);
	return ret;
}

struct timerqueuelist_s {
	struct timerqueue_s *tqlist;
};

/* Only multithreading-safe functions are allowed in the kit's interface */
static inline
struct timerqueue_s *timerqueuelist_at(struct timerqueuelist_s tqlist, unsigned int cpuid)
{
	return &tqlist.tqlist[cpuid];
}

struct timerqueuelist_s timerqueuelist_global_of(void);

int timerqueue_init(
		struct timerqueuelist_s tqlist,
		int cpu_cnt,
		timerqueue_manidev_fn manidev_nolock);

int timerqueue_attach(
		struct timerqueue_s *tq,
		struct hmk_timer_s *timer,
		struct hmk_timeunit_s expire_unit,
		struct hmk_timeunit_s slack_unit);

int timerqueue_try_detach(
		struct timerqueuelist_s tqlist,
		struct hmk_timer_s *timer);

int timerqueue_detach(
		struct timerqueuelist_s tqlist,
		struct hmk_timer_s *timer);

int timerqueue_migrate(
		struct timerqueuelist_s tqlist,
		unsigned int dst_cpuid,
		struct hmk_timer_s *timer);

int timerqueue_migrate_all(
		struct timerqueue_s *dst_timerqueue,
		struct timerqueue_s *src_timerqueue);

void timerqueue_lock(void);

void timerqueue_unlock(void);

int timerqueue_attach_nolock(
		struct timerqueue_s *tq,
		struct hmk_timer_s *timer,
		struct hmk_timeunit_s soft_expire_unit,
		struct hmk_timeunit_s hard_expire_unit);

int timerqueue_detach_nolock(
		struct timerqueuelist_s tqlist,
		struct hmk_timer_s *timer,
		enum hmk_timer_state_e state);

int timerqueue_manidev_self_nolock(
		struct timerqueue_s *tq,
		const struct timerqueue_first_s first,
		struct hmk_timehwcnt_s curr_hwcnt);

struct timerqueue_first_s timerqueue_refresh_first(
				struct timerqueue_s *tq);

int timerqueue_lookahead_nolock(
		struct timerqueue_s *tq,
		struct hmk_timemono_s curr_mono_unit,
		int clk_lookahead_cnt,
		int bufsize,
		struct hmk_timer_s **buf,
		bool check_any);

bool timerqueue_lookahead_need_unihb_nolock(
		struct timerqueue_s *tq,
		struct hmk_timemono_s curr_mono_unit,
		int clk_lookahead_cnt);

/* Return false when not exhausted */
bool timerqueue_run_until(
		struct timerqueue_s *tq,
		struct hmk_timemono_s curr_mono_unit,
		int max_handle_cnt,
		int clk_lookahead_cnt);

#if defined(CONFIG_TIMER_SLACK) || defined(__HOST_LLT__)
#define TIMER_SLACK_MAX_HANDLE_CNT			32
#define TIMER_SLACK_CLK_LOOKAHEAD_CNT			8
#else
#define TIMER_SLACK_MAX_HANDLE_CNT			1
#define TIMER_SLACK_CLK_LOOKAHEAD_CNT			0
#endif
#define TIMER_SLACK_UNIHB_INTERVAL_UNIT			hmk_timeunit(HMK_TIMEUNIT_NSEC_PER_SEC / CONFIG_VTIMEDEV_ONESHOT_TICK_HZ)

#endif

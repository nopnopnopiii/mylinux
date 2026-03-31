/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: timer container
 * Author: Huawei OS Kernel Lab
 * Create: Sun Mar 24 23:04:58 2024
 */

#include <hmk/log.h>
#include <hmkernel/cpu.h>
#include <hmkernel/timer/timer.h>
#include <hmasm/drivers/arch_timer.h>
#include <hmkernel/debug/dumpstack.h>
#include "timerqueue.h"

#include "adapter.h"

__lltexport
struct timerqueuelist_s timerqueuelist_global;

struct timerqueuelist_s timerqueuelist_global_of(void)
{
	return timerqueuelist_global;
}

void timerqueue_lock(void)
{
	lock_timer();
}

void timerqueue_unlock(void)
{
	unlock_timer();
}

static
void timerqueue_attach_ctnr_and_set_state_nolock(
		struct timerqueue_s *tq,
		struct hmk_timer_s *timer)
{
	hmk_timerctnr_attach_nolock(&tq->ctnr_list[timer->clkid], timer);
	hmk_timer_set_state(timer, HMK_TIMER_STATE_PENDING);
	hmk_timer_set_cpuid(timer, tq->cpuid);
}

static
void timerqueue_detach_ctnr_and_set_state_nolock(
		struct timerqueue_s *tq,
		struct hmk_timer_s *timer,
		enum hmk_timer_state_e state)
{
	hmk_timerctnr_detach_nolock(&tq->ctnr_list[timer->clkid], timer);
	hmk_timer_set_state(timer, state);
	/* We dont set back timer's cpuid, because it is still used for dfx */
}

static
bool timerqueue_attach_ctnr_and_set_first_nolock(
		const struct timerqueue_s *tq,
		struct timerqueue_first_s *first,
		struct hmk_timer_s *timer)
{
	UNUSED(tq);
	bool first_updated = timerqueue_first_compare_and_update(first, timer);
	return first_updated;
}

static
bool timerqueue_detach_ctnr_and_set_first_nolock(
		struct timerqueue_s *tq,
		struct timerqueue_first_s *first,
		struct hmk_timer_s *timer)
{
	bool first_updated = false;
	if (first->timer == timer) {
		first_updated = true;
		*first = timerqueue_next_first_nolock(tq);
	}
	return first_updated;
}

static
bool timerqueue_attach_ctnr_nolock(
		struct timerqueue_s *tq,
		struct hmk_timer_s *timer,
		struct hmk_timeunit_s soft_expire_unit,
		struct hmk_timeunit_s hard_expire_unit)
{
	hmk_timer_set_expire_unit(timer, soft_expire_unit, hard_expire_unit);

	timerqueue_attach_ctnr_and_set_state_nolock(tq, timer);

	bool first_updated = timerqueue_attach_ctnr_and_set_first_nolock(tq, &tq->first, timer);

	return first_updated;
}

static
bool timerqueue_detach_ctnr_nolock(
		struct timerqueue_s *tq,
		struct hmk_timer_s *timer,
		enum hmk_timer_state_e state)
{
	timerqueue_detach_ctnr_and_set_state_nolock(tq, timer, state);
	bool first_updated = timerqueue_detach_ctnr_and_set_first_nolock(tq, &tq->first, timer);

	return first_updated;
}

int timerqueue_manidev_self_nolock(
		struct timerqueue_s *tq,
		const struct timerqueue_first_s first,
		struct hmk_timehwcnt_s curr_hwcnt)
{
	int err = 0;
	if (first.timer == NULL) {
		err = hmk_time_rato_percpu_event_cancel_nolock(tq->cpuid);
	} else {
		struct hmk_timehwcnt_s hwcnt = HMK_TIMEHWCNT_ZERO;
		struct hmk_timehwcnt_s min_hwcnt = HMK_TIMEHWCNT_ZERO;
		if (hmk_timemono_eq(first.hard_expire_mono_unit, hmk_timemono(HMK_TIMEUNIT_MAX))) {
			/* Note: add error log */
			hwcnt = HMK_TIMEHWCNT_MAX;
		} else {
			hwcnt = hmk_time_mono_to_rato(first.hard_expire_mono_unit);
			if (hmk_timehwcnt_le(hwcnt, curr_hwcnt)) {
				/* timer not exhausted, expire again from the current time */
				hwcnt = curr_hwcnt;
			} else {
				/* timer exhausted, expire from max(next timer, curr + delta) */
				min_hwcnt = hmk_timehwcnt_add_saturation(curr_hwcnt, HMK_TIMEHWCNT_MIN_DELTA);
				hwcnt = hmk_timehwcnt_max(hwcnt, min_hwcnt);
			}
		}
		err = hmk_time_rato_percpu_event_set_nolock(tq->cpuid, hwcnt);
	}
	return err;
}

static
void timerqueue_manidev_nolock(
		struct timerqueue_s *tq,
		bool ipi)
{
	if (tq->manidev_nolock) {
		tq->manidev_nolock(tq, ipi);
	}
}

static
int timerqueue_attach_nodevops_nolock(
		struct timerqueue_s *tq,
		struct hmk_timer_s *timer,
		struct hmk_timeunit_s soft_expire_unit,
		struct hmk_timeunit_s hard_expire_unit,
		bool *first_updated_rp)
{
	int err = E_HM_OK;
	bool first_updated = false;

	switch (hmk_timer_state_of(timer)) {
	case HMK_TIMER_STATE_UNINIT:
		err = E_HM_INVAL;
		break;
	case HMK_TIMER_STATE_INIT:
		first_updated = timerqueue_attach_ctnr_nolock(tq, timer, soft_expire_unit, hard_expire_unit);
		break;
	case HMK_TIMER_STATE_PENDING:
		err = E_HM_EXIST;
		break;
	case HMK_TIMER_STATE_INHDLR:
		err = E_HM_BUSY;
		break;
	default:
		hmk_error("timer.timerqueue: timerqueue attach nodevops nolock INVAL cpuid=%lu\n", tq->cpuid);
		err = E_HM_INVAL;
		break;
	}
	if (first_updated_rp) {
		*first_updated_rp = first_updated;
	}
	return err;
}

static int timerqueue_attach_with_ipi_nolock(
		struct timerqueue_s *tq,
		struct hmk_timer_s *timer,
		struct hmk_timeunit_s soft_expire_unit,
		struct hmk_timeunit_s hard_expire_unit,
		bool ipi)
{
	bool first_updated = false;

	int err = timerqueue_attach_nodevops_nolock(
			tq, timer, soft_expire_unit, hard_expire_unit, &first_updated);
	if (err == E_HM_OK && first_updated) {
		timerqueue_manidev_nolock(tq, ipi);
	}
	return err;
}

int timerqueue_attach_nolock(
		struct timerqueue_s *tq,
		struct hmk_timer_s *timer,
		struct hmk_timeunit_s soft_expire_unit,
		struct hmk_timeunit_s hard_expire_unit)
{
	return timerqueue_attach_with_ipi_nolock(
			tq, timer, soft_expire_unit, hard_expire_unit, false);
}

static
int timerqueue_detach_nodevops_nolock(
		struct timerqueue_s *tq,
		struct hmk_timer_s *timer,
		enum hmk_timer_state_e state,
		bool *first_updated_rp)
{
	int err = E_HM_OK;
	bool first_updated = false;

	switch (hmk_timer_state_of(timer)) {
	case HMK_TIMER_STATE_UNINIT:
		err = E_HM_INVAL;
		break;
	case HMK_TIMER_STATE_INIT:
		err = E_HM_NOOBJ;
		break;
	case HMK_TIMER_STATE_PENDING:
		switch (state) {
		case HMK_TIMER_STATE_INIT:
		case HMK_TIMER_STATE_INHDLR:
			break;
		default:
			err = E_HM_INVAL;
			break;
		}
		if (err == E_HM_OK) {
			first_updated = timerqueue_detach_ctnr_nolock(tq, timer, state);
		}
		break;
	case HMK_TIMER_STATE_INHDLR:
		err = E_HM_BUSY;
		break;
	default:
		hmk_error("timer.timerqueue: timerqueue detach nodevops nolock INVAL cpuid=%lu\n", tq->cpuid);
		err = E_HM_INVAL;
		break;
	}

	if (first_updated_rp) {
		*first_updated_rp = first_updated;
	}
	return err;
}

int timerqueue_detach_nolock(
		struct timerqueuelist_s tqlist,
		struct hmk_timer_s *timer,
		enum hmk_timer_state_e state)
{
	int err = E_HM_OK;
	struct timerqueue_s *tq = timerqueuelist_at(tqlist, hmk_timer_cpuid_of(timer));
	bool first_updated = false;
	err = timerqueue_detach_nodevops_nolock(
			tq, timer, state, &first_updated);
	if (err == E_HM_OK && first_updated) {
		timerqueue_manidev_nolock(tq, false);
	}
	return err;
}

static
int timerqueue_migrate_nolock(
		struct timerqueue_s *dst_timerqueue,
		struct timerqueue_s *src_timerqueue,
		struct hmk_timer_s *timer)
{
	int err = E_HM_OK;

	if (!hmk_timer_state_is_pending_nolock(timer)) {
		err = E_HM_BUSY;
	} else if (hmk_timer_cpuid_of(timer) == dst_timerqueue->cpuid) {
		err = E_HM_EXIST;
	} else if (hmk_timer_cpuid_of(timer) != src_timerqueue->cpuid) {
		err = E_HM_NOOBJ;
	} else if (timerqueue_first_compare(&dst_timerqueue->first, timer)) {
		err = E_HM_INVAL;
	} else {
		bool src_first_updated = false;
		timerqueue_detach_nodevops_nolock(
			src_timerqueue, timer, HMK_TIMER_STATE_INIT, &src_first_updated);
		if (src_first_updated) {
			timerqueue_manidev_nolock(src_timerqueue, true);
		}

		bool dst_first_updated = false;
		timerqueue_attach_nodevops_nolock(
				dst_timerqueue, timer,
				hmk_timer_soft_expire_unit_of(timer),
				hmk_timer_hard_expire_unit_of(timer),
				&dst_first_updated);
		if (dst_first_updated) {
			timerqueue_manidev_nolock(dst_timerqueue, false);
		}
	}
	return err;
}

static
int timerqueue_migrate_all_nolock(
		struct timerqueue_s *dst_timerqueue,
		struct timerqueue_s *src_timerqueue)
{
	bool src_first_updated = false;
	bool dst_first_updated = false;
	for (int clkid = 0; clkid < HMK_TIMEUNIT_CLOCKID_MAX; clkid++) {
		struct hmk_timer_s *timer = hmk_timerctnr_first_nolock(&src_timerqueue->ctnr_list[clkid]);
		while (timer != NULL) {
			BUG_ON(!hmk_timer_state_is_pending_nolock(timer), HMK_TIMER_LOGFMT, hmk_timer_logarg(timer));

			bool hmk_timersrc_first_updated = false;
			timerqueue_detach_nodevops_nolock(src_timerqueue, timer, HMK_TIMER_STATE_INIT, &hmk_timersrc_first_updated);
			src_first_updated = src_first_updated || hmk_timersrc_first_updated;

			bool hmk_timerdst_first_updated = false;
			timerqueue_attach_nodevops_nolock(
					dst_timerqueue, timer,
					hmk_timer_soft_expire_unit_of(timer), hmk_timer_hard_expire_unit_of(timer),
					&hmk_timerdst_first_updated);
			dst_first_updated = dst_first_updated || hmk_timerdst_first_updated;
			timer = hmk_timerctnr_first_nolock(&src_timerqueue->ctnr_list[clkid]);
		}
	}

	if (src_first_updated) {
		timerqueue_manidev_nolock(src_timerqueue, false);
	}
	if (dst_first_updated) {
		timerqueue_manidev_nolock(dst_timerqueue, true);
	}
	return E_HM_OK;
}

static
void timerqueue_initqueue(
		struct timerqueue_s *tq,
		int cpuid,
		timerqueue_manidev_fn manidev_nolock)
{
	tq->first = timerqueue_first_init();
	for (int i = 0; i < HMK_TIMEUNIT_CLOCKID_MAX; i++) {
		hmk_timerctnr_init_nolock(&tq->ctnr_list[i], (enum hmk_timeunit_clockid_e)i);
	}
	tq->cpuid = (unsigned int)cpuid;
	tq->manidev_nolock = manidev_nolock;
	tq->is_inited = true;
}

int timerqueue_init(
		struct timerqueuelist_s tqlist,
		int cpu_cnt,
		timerqueue_manidev_fn manidev_nolock)
{
	BUG_ON(manidev_nolock == NULL);
	BUG_ON(timerqueuelist_global.tqlist != NULL);
	timerqueuelist_global = tqlist;

	for (int cpuid = 0; cpuid < cpu_cnt; cpuid++) {
		timerqueue_initqueue(timerqueuelist_at(tqlist, (unsigned int)cpuid), cpuid, manidev_nolock);
	}
	return E_HM_OK;
}

int timerqueue_attach(
		struct timerqueue_s *tq,
		struct hmk_timer_s *timer,
		struct hmk_timeunit_s expire_unit,
		struct hmk_timeunit_s slack_unit)
{
	int err = E_HM_OK;
	struct hmk_timeunit_s soft_expire_unit = expire_unit;
	struct hmk_timeunit_s hard_expire_unit = hmk_timeunit_add_saturation(expire_unit, slack_unit);

	timerqueue_lock();
	err = timerqueue_attach_nolock(tq, timer, soft_expire_unit, hard_expire_unit);
	timerqueue_unlock();
	return err;
}

int timerqueue_try_detach(
		struct timerqueuelist_s tqlist,
		struct hmk_timer_s *timer)
{
	int err = E_HM_OK;
	timerqueue_lock();
	err = timerqueue_detach_nolock(tqlist, timer, HMK_TIMER_STATE_INIT);
	timerqueue_unlock();
	return err;
}

int timerqueue_detach(
		struct timerqueuelist_s tqlist,
		struct hmk_timer_s *timer)
{
	int cpu_relax_curr_round = 0;
	int err = timerqueue_try_detach(tqlist, timer);
	while (err == E_HM_BUSY) {
		cpu_relax_round(&cpu_relax_curr_round);
		err = timerqueue_try_detach(tqlist, timer);
	}
	return err;
}

int timerqueue_migrate(
		struct timerqueuelist_s tqlist,
		unsigned int dst_cpuid,
		struct hmk_timer_s *timer)
{
	int err = E_HM_OK;
	timerqueue_lock();
	struct timerqueue_s *dst_timerqueue = timerqueuelist_at(tqlist, dst_cpuid);
	struct timerqueue_s *src_timerqueue = timerqueuelist_at(tqlist, hmk_timer_cpuid_of(timer));
	err = timerqueue_migrate_nolock(dst_timerqueue, src_timerqueue, timer);
	timerqueue_unlock();
	return err;
}

int timerqueue_migrate_all(
		struct timerqueue_s *dst_timerqueue,
		struct timerqueue_s *src_timerqueue)
{
	int err = E_HM_OK;
	timerqueue_lock();
	err = timerqueue_migrate_all_nolock(dst_timerqueue, src_timerqueue);
	timerqueue_unlock();
	return err;
}

#define MIN_INTERVAL_UNIT			hmk_timeunit(HMK_TIMEUNIT_NSEC_PER_SEC / CONFIG_VTIMEDEV_PERIODIC_HZ)

static void check_timer_handler_ret(struct hmk_timer_s *timer, struct hmk_timer_handler_ret_s *ret)
{
	struct hmk_timeunit_s ret_unit = ret->next_expire_clkid_unit;
	if (hmk_timeunit_of(ret_unit) != hmk_timeunit_of(HMK_TIMEUNIT_MAX)) {
		struct hmk_timemono_s expire_mono = hmk_time_clockid_to_mono(hmk_timer_clkid_of(timer), ret_unit);
		struct hmk_timemono_s curr_mono = hmk_time_mono_read();
		if (hmk_timemono_le(expire_mono, curr_mono)) {
			struct hmk_timeunit_s clk_base = hmk_time_mono_to_clockid(hmk_timer_clkid_of(timer), curr_mono);
			ret->next_expire_clkid_unit = hmk_timeunit_add_saturation(clk_base, MIN_INTERVAL_UNIT);
		}
	}
}


static
struct hmk_timer_handler_ret_s timerqueue_run_until_handler_inlock(
		struct timerqueue_s *tq,
		struct hmk_timemono_s curr_mono_unit,
		struct hmk_timer_s *timer)
{
	UNUSED(tq);
	/* Note: record usage */
	hmk_timer_handler_fn handler = hmk_timer_handler_of(timer);
	struct hmk_timeunit_s curr_unit = hmk_timer_unify_expire_to_clockid_unit(timer, curr_mono_unit);

	timerqueue_unlock();

	struct hmk_timer_handler_ret_s ret = handler(timer, curr_unit);
	check_timer_handler_ret(timer, &ret);

	timerqueue_lock();
	return ret;
}


static
struct hmk_timer_handler_ret_s timerqueue_run_until_handler_hwcnt_inlock(
		struct timerqueue_s *tq,
		struct hmk_timemono_s curr_mono_unit,
		struct hmk_timer_s *timer)
{
	UNUSED(tq);
	/* Note: record usage */
	hmk_timer_handler_hwcnt_fn handler_hwcnt = hmk_timer_handler_hwcnt_of(timer);
	u64 curr_rato_hwcnt = hmk_timehwcnt_of(hmk_time_mono_to_rato(curr_mono_unit));

	timerqueue_unlock();

	struct hmk_timer_handler_ret_s ret = handler_hwcnt(timer, curr_rato_hwcnt);
	check_timer_handler_ret(timer, &ret);

	timerqueue_lock();
	return ret;
}

#ifdef CONFIG_TIMER_FEATURE
static bool is_timer_need_migrate(struct hmk_timer_s *timer)
{
	bool ret = false;
	unsigned int timer_cpu = hmk_timer_cpuid_of(timer);
	enum hmk_timer_usage_e timer_usage = hmk_timer_usage_of(timer);
	/*
	 * Timer under migrating with tcb should be of capability type, also has not expired
	 * during this interrupt handling. The target CPU must be online, otherwise this timer
	 * may not expire later due to the offline CPU.
	 */
	if (timer_usage == HMK_TIMER_USAGE_PTIMER || timer_usage == HMK_TIMER_USAGE_PTIMER_ALARM ||
	    timer_usage == (enum hmk_timer_usage_e)TIMER_TYPE_SCHED ||
	    timer_usage == (enum hmk_timer_usage_e)TIMER_TYPE_RT) {
		if (timer_cpu != smp_current_cpu_id() && cpu_is_online(timer_cpu)) {
			ret = true;
		}
	}
	return ret;
}
#endif

static void timerqueue_attach_timer_nolock(struct timerqueue_s *tq, struct hmk_timer_s *timer,
					   struct hmk_timeunit_s expire_unit)
{
#ifdef CONFIG_TIMER_FEATURE
	if (is_timer_need_migrate(timer)) {
		struct timerqueue_s *timer_tq = timerqueuelist_at(timerqueuelist_global_of(),
				hmk_timer_cpuid_of(timer));
		timerqueue_attach_with_ipi_nolock(timer_tq, timer, expire_unit, expire_unit, true);
	} else {
		timerqueue_attach_nodevops_nolock(tq, timer, expire_unit, expire_unit, NULL);
	}
#else
	timerqueue_attach_nodevops_nolock(tq, timer, expire_unit, expire_unit, NULL);
#endif
}

static
void timerqueue_run_until_inlock(
		struct timerqueue_s *tq,
		struct hmk_timemono_s curr_mono_unit,
		struct hmk_timer_s **hmk_timerlist,
		int hmk_timersize)
{
	for (int idx = 0; idx < hmk_timersize; idx++) {
		struct hmk_timer_s *timer = hmk_timerlist[idx];
		timerqueue_detach_nodevops_nolock(tq, timer, HMK_TIMER_STATE_INHDLR, NULL);
	}
	for (int idx = 0; idx < hmk_timersize; idx++) {
		struct hmk_timer_s *timer = hmk_timerlist[idx];
		int usage = hmk_timer_usage_of(timer);

		struct hmk_timer_handler_ret_s ret = {HMK_TIMEUNIT_MAX};
		if (usage >= HMK_TIMER_USAGE_INVALID) {
			ret = timerqueue_run_until_handler_inlock(tq, curr_mono_unit, timer);
		} else {
			ret = timerqueue_run_until_handler_hwcnt_inlock(tq, curr_mono_unit, timer);
		}

		if (hmk_timer_state_of(timer) == HMK_TIMER_STATE_INHDLR) {
			struct hmk_timeunit_s ret_unit = ret.next_expire_clkid_unit;
			hmk_timer_set_state(timer, HMK_TIMER_STATE_INIT);
			if (hmk_timeunit_of(ret_unit) != hmk_timeunit_of(HMK_TIMEUNIT_MAX)) {
				timerqueue_attach_timer_nolock(tq, timer, ret_unit);
			}
		} else {
			klog_info("timer.debug pre.usage=%d, post.usage=%d, lsys_clkid=%d, clkid=%d, state=%d, flags=%d\n",
					usage, timer->usage, (int)timer->lsys_clkid, (int)timer->clkid,
					(int)timer->state, (int)timer->flags);
		}
	}
}

int timerqueue_lookahead_nolock(
		struct timerqueue_s *tq,
		struct hmk_timemono_s curr_mono_unit,
		int clk_lookahead_cnt,
		int bufsize,
		struct hmk_timer_s **buf,
		bool check_any)
{
	bool cont = true;
	int bufcnt = 0;
	for (int clkid = 0; clkid < HMK_TIMEUNIT_CLOCKID_MAX && cont; clkid++) {
		int clkidx = 0;
		struct hmk_timer_s *timer = hmk_timerctnr_first_nolock(&tq->ctnr_list[clkid]);
		while (timer != NULL) {
			clkidx++;
			if (clkidx > clk_lookahead_cnt) {
				/* Don't lookahead too many in the same clock */
				break;
			}

			if (hmk_timemono_lt(curr_mono_unit, hmk_timer_unify_soft_expire_mono_unit(timer))) {
				/* Skip when not expired */
				timer = hmk_timerctnr_next_nolock(&tq->ctnr_list[clkid], timer);
				continue;
			}

			enum hmk_timer_usage_e usage = hmk_timer_usage_of(timer);
			if (HMK_TIMER_USAGE_INTERNAL_BEGIN <= usage && usage < HMK_TIMER_USAGE_INTERNAL_END) {
				/* Skip internal timer */
				timer = hmk_timerctnr_next_nolock(&tq->ctnr_list[clkid], timer);
				continue;
			}

			if (check_any) {
				buf[bufcnt] = timer;
				bufcnt = 1;
				cont = false;
				break;
			}

			if (bufcnt < bufsize) {
				buf[bufcnt] = timer;
				bufcnt++;
			}

			if (bufcnt >= bufsize) {
				cont = false;
				break;
			}

			timer = hmk_timerctnr_next_nolock(&tq->ctnr_list[clkid], timer);
		}
	}
	return bufcnt;
}

#define TIMERQUEUE_LOOKAHEAD_BUFSIZE 12
struct timerqueue_lookahead_s {
	int bufcnt;
	struct hmk_timer_s *buf[TIMERQUEUE_LOOKAHEAD_BUFSIZE];
};

static
void timerqueue_run_until_lookahead_inlock(
		struct timerqueue_s *tq,
		struct hmk_timemono_s curr_mono_unit,
		int clk_lookahead_cnt)
{
	struct timerqueue_lookahead_s lookahead = { .bufcnt = 0 };
	lookahead.bufcnt = timerqueue_lookahead_nolock(
		tq, curr_mono_unit, clk_lookahead_cnt,
		TIMERQUEUE_LOOKAHEAD_BUFSIZE, lookahead.buf, false);
	timerqueue_run_until_inlock(tq, curr_mono_unit, lookahead.buf, lookahead.bufcnt);
}

bool timerqueue_lookahead_need_unihb_nolock(
		struct timerqueue_s *tq,
		struct hmk_timemono_s curr_mono_unit,
		int clk_lookahead_cnt)
{
	bool notify = false;
	if (hmk_timemono_le(tq->first.soft_expire_mono_unit, curr_mono_unit)) {
		notify = true;
	}

	if (!notify) {
		struct hmk_timer_s *next = NULL;
		int next_cnt = timerqueue_lookahead_nolock(
			tq, curr_mono_unit, clk_lookahead_cnt,
			1, &next, true);
		if (next_cnt != 0) {
			notify = true;
		}
	}
	return notify;
}

bool timerqueue_run_until(
		struct timerqueue_s *tq,
		struct hmk_timemono_s curr_mono_unit,
		int max_handle_cnt,
		int clk_lookahead_cnt)
{
	bool exhausted = true;
	int handle_cnt = 0;
	struct timerqueue_first_s first;
	timerqueue_lock();

	struct hmk_timer_s *timer = tq->first.timer;

	while (timer != NULL && hmk_timemono_le(hmk_timer_unify_soft_expire_mono_unit(timer), curr_mono_unit)) {
		if (handle_cnt >= max_handle_cnt) {
			exhausted = false;
			break;
		}

		timerqueue_run_until_inlock(tq, curr_mono_unit, &timer, 1);
		handle_cnt++;
		tq->first = timerqueue_next_first_nolock(tq);
		timer = tq->first.timer;
	}
	if (exhausted && (clk_lookahead_cnt != 0)) {
		timerqueue_run_until_lookahead_inlock(tq, curr_mono_unit, clk_lookahead_cnt);
	}
	first = timerqueue_refresh_first(tq);
	timerqueue_unlock();

	timerqueue_manidev_self_nolock(tq, first, hmk_time_rato_time_read_nolock());

	return exhausted;
}

struct timerqueue_first_s timerqueue_refresh_first(
				struct timerqueue_s *tq)
{
	struct timerqueue_first_s first = timerqueue_next_first_nolock(tq);
	tq->first = first;

	return first;
}

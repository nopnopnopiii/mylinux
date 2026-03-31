/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: interval timer
 * Author: Huawei OS Kernel Lab
 * Create: Sun Apr 14 10:24:35 2024
 */

#include <hmk/timer/timer.h>
#include <hmk/log.h>

#include <hmkernel/spinlock.h>
#include <hmkernel/klocks.h>
#include <hmkernel/ticketlock.h>

#ifdef CONFIG_SMP
static struct kticketlock_s hmk_interval_timer_mutex = KTICKETLOCK_INIT(LOCK_timer);
static
void hmk_interval_timer_lock(void)
{
	kticketlock_lock(&hmk_interval_timer_mutex);
}

static
void hmk_interval_timer_unlock(void)
{
	kticketlock_unlock(&hmk_interval_timer_mutex);
}
#else
static
void hmk_interval_timer_lock(void)
{
}

static
void hmk_interval_timer_unlock(void)
{
}
#endif

#ifdef __HOST_LLT__
#define MIN_INTERVAL_UNIT			HMK_TIMEUNIT_ZERO
#else
#define MIN_INTERVAL_UNIT			hmk_timeunit(HMK_TIMEUNIT_NSEC_PER_SEC / CONFIG_VTIMEDEV_PERIODIC_HZ)
#endif

static
struct hmk_timer_handler_ret_s hmk_interval_timer_handler(struct hmk_timer_s *timer, struct hmk_timeunit_s curr_unit)
{
	struct hmk_timer_handler_ret_s ret = {0};

	hmk_interval_timer_lock();
	struct hmk_interval_timer_s *interval_timer = hmk_interval_timer_of_timer(timer);
	hmk_interval_timer_callback_expire_fn callback_expire = hmk_interval_timer_callback_expire_of(interval_timer);

	struct hmk_timeunit_s next_expire_unit = HMK_TIMEUNIT_MAX;
	struct hmk_timeunit_s expire_unit = hmk_timer_hard_expire_unit_of(timer);
	struct hmk_timeunit_s interval_unit = hmk_interval_timer_interval_unit_of(interval_timer);
	if (!hmk_timeunit_eq(interval_unit, HMK_TIMEUNIT_ZERO)) {
		hmk_u64_t curr_runcount = hmk_interval_timer_runcount_of(interval_timer);
		hmk_u64_t runcount = hmk_interval_timer_next_step_count(
				expire_unit, curr_unit, interval_unit, MIN_INTERVAL_UNIT,
				&next_expire_unit);
		hmk_interval_timer_set_runcount(interval_timer, curr_runcount + runcount);
	} else {
		hmk_interval_timer_set_runcount(interval_timer, 0);
	}
	ret.next_expire_clkid_unit = next_expire_unit;
	hmk_interval_timer_unlock();

	if (callback_expire != NULL) {
		if (!callback_expire(interval_timer, curr_unit)) {
			ret.next_expire_clkid_unit = HMK_TIMEUNIT_MAX;
			hmk_interval_timer_lock();
			hmk_interval_timer_set_state(interval_timer, HMK_INTERVAL_TIMER_STATE_INIT);
			hmk_interval_timer_unlock();
		}
	}
	return ret;
}

static
int hmk_interval_timer_create_nolock(
		struct hmk_interval_timer_s *interval_timer,
		hmk_interval_timer_callback_expire_fn callback_expire,
		hmk_interval_timer_callback_start_fn callback_start,
		hmk_interval_timer_callback_cancel_fn callback_cancel,
		enum hmk_timer_usage_e usage,
		int lsys_clkid)
{
	int err = E_HM_OK;
	struct hmk_generic_timer_s *generic_timer =
		hmk_generic_timer_create(hmk_interval_timer_handler, usage, lsys_clkid,
					hmk_interval_timer_generic_of(interval_timer));

	if (generic_timer != NULL) {
		hmk_interval_timer_set_state(interval_timer, HMK_INTERVAL_TIMER_STATE_INIT);
		hmk_interval_timer_set_callback_expire(interval_timer, callback_expire);
		hmk_interval_timer_set_callback_start(interval_timer, callback_start);
		hmk_interval_timer_set_callback_cancel(interval_timer, callback_cancel);
		hmk_interval_timer_set_interval_unit(interval_timer, HMK_TIMEUNIT_ZERO);
		hmk_interval_timer_set_runcount(interval_timer, 0);
	} else {
		err = E_HM_INVAL;
	}

	return err;
}

static
int hmk_interval_timer_attach_nolock(
		struct hmk_interval_timer_s *interval_timer,
		int lsys_flags,
		struct hmk_timeunit_s first_expire_unit,
		struct hmk_timeunit_s first_slack_unit)
{
	struct hmk_generic_timer_s *generic_timer = hmk_interval_timer_generic_of(interval_timer);
	int err = hmk_generic_timer_attach(generic_timer, lsys_flags, first_expire_unit, first_slack_unit);
	if (err == E_HM_OK) {
		hmk_interval_timer_set_state(interval_timer, HMK_INTERVAL_TIMER_STATE_PENDING);
	}
	return err;
}

static
int hmk_interval_timer_try_detach_nolock(
		struct hmk_interval_timer_s *interval_timer)
{
	struct hmk_generic_timer_s *generic_timer = hmk_interval_timer_generic_of(interval_timer);
	int err = hmk_generic_timer_try_detach(generic_timer);
	if (err == E_HM_OK) {
		hmk_interval_timer_set_state(interval_timer, HMK_INTERVAL_TIMER_STATE_INIT);
	}
	return err;
}

static
int hmk_interval_timer_detach_nolock(
		struct hmk_interval_timer_s *interval_timer)
{
	struct hmk_generic_timer_s *generic_timer = hmk_interval_timer_generic_of(interval_timer);
	int err = hmk_generic_timer_detach(generic_timer);
	if (err == E_HM_OK) {
		hmk_interval_timer_set_state(interval_timer, HMK_INTERVAL_TIMER_STATE_INIT);
	}
	return err;
}

static
int hmk_interval_timer_destroy_generic_nolock(
		struct hmk_interval_timer_s *interval_timer)
{
	int err = E_HM_OK;
	struct hmk_generic_timer_s *generic_timer = hmk_interval_timer_generic_of(interval_timer);
	hmk_generic_timer_destroy(generic_timer);
	hmk_interval_timer_set_state(interval_timer, HMK_INTERVAL_TIMER_STATE_UNINIT);
	return err;
}

static
int hmk_interval_timer_remain_nolock(
		struct hmk_interval_timer_s *interval_timer,
		struct hmk_timeunit_s *remain_unit_rp,
		struct hmk_timeunit_s *interval_unit_rp)
{
	int err = E_HM_OK;
	struct hmk_generic_timer_s *generic_timer = hmk_interval_timer_generic_of(interval_timer);
	struct hmk_timeunit_s remain_unit = HMK_TIMEUNIT_ZERO;
	struct hmk_timer_s *timer = hmk_generic_timer_of(generic_timer);
	if (hmk_timer_state_is_pending_nolock(timer)) {
		remain_unit = hmk_timer_remain(timer);
	}
	if (remain_unit_rp) {
		*remain_unit_rp = remain_unit;
	}
	if (interval_unit_rp) {
		*interval_unit_rp = hmk_interval_timer_interval_unit_of(interval_timer);
	}
	return err;
}

static
int hmk_interval_timer_destroy_nolock(
		struct hmk_interval_timer_s *interval_timer)
{
	int err = hmk_interval_timer_detach_nolock(interval_timer);
	if (err == E_HM_OK) {
		hmk_interval_timer_destroy_generic_nolock(interval_timer);
	}
	return err;
}

static
int hmk_interval_timer_start_nolock(
		struct hmk_interval_timer_s *interval_timer,
		int lsys_flags,
		struct hmk_timeunit_s first_expire_unit,
		struct hmk_timeunit_s first_slack_unit,
		struct hmk_timeunit_s interval_unit)
{
	int err = E_HM_OK;

	err = hmk_interval_timer_attach_nolock(interval_timer, lsys_flags, first_expire_unit, first_slack_unit);
	if (err == E_HM_OK) {
		hmk_interval_timer_set_interval_unit(interval_timer, interval_unit);
		hmk_interval_timer_set_runcount(interval_timer, -1);

		hmk_interval_timer_callback_start_fn callback_start = hmk_interval_timer_callback_start_of(interval_timer);
		if (callback_start != NULL) {
			err = callback_start(interval_timer);
			if (err != E_HM_OK) {
				hmk_interval_timer_detach_nolock(interval_timer);
			}
		}
	}
	return err;
}

static
int hmk_interval_timer_try_cancel_nolock(
		struct hmk_interval_timer_s *interval_timer)
{
	int err = hmk_interval_timer_try_detach_nolock(interval_timer);
	if (err == E_HM_OK) {
		hmk_interval_timer_callback_cancel_fn callback_cancel = hmk_interval_timer_callback_cancel_of(interval_timer);
		if (callback_cancel != NULL) {
			err = callback_cancel(interval_timer);
		}
	}
	return err;
}

static
hmk_u64_t hmk_interval_timer_overrun_count_nolock(
		struct hmk_interval_timer_s *interval_timer)
{
	hmk_u64_t count = hmk_interval_timer_runcount_of(interval_timer);
	hmk_interval_timer_set_runcount(interval_timer, -1);
	return count;
}

int hmk_interval_timer_create(
		struct hmk_interval_timer_s *interval_timer,
		hmk_interval_timer_callback_expire_fn callback_expire,
		hmk_interval_timer_callback_start_fn callback_start,
		hmk_interval_timer_callback_cancel_fn callback_cancel,
		enum hmk_timer_usage_e usage,
		int lsys_clkid)
{
	hmk_interval_timer_lock();
	int err = hmk_interval_timer_create_nolock(
			interval_timer, callback_expire, callback_start, callback_cancel, usage, lsys_clkid);
	hmk_interval_timer_unlock();
	return err;
}

int hmk_interval_timer_destroy(
		struct hmk_interval_timer_s *interval_timer)
{
	hmk_interval_timer_lock();
	int err = hmk_interval_timer_destroy_nolock(interval_timer);
	hmk_interval_timer_unlock();
	return err;
}

int hmk_interval_timer_start(
		struct hmk_interval_timer_s *interval_timer,
		int lsys_flags,
		struct hmk_timeunit_s first_expire_unit,
		struct hmk_timeunit_s first_slack_unit,
		struct hmk_timeunit_s interval_unit)
{
	hmk_interval_timer_lock();
	int err = hmk_interval_timer_start_nolock(
			interval_timer, lsys_flags, first_expire_unit, first_slack_unit, interval_unit);
	hmk_interval_timer_unlock();
	return err;
}

int hmk_interval_timer_try_cancel(
		struct hmk_interval_timer_s *interval_timer,
		struct hmk_timeunit_s *remain_rp,
		struct hmk_timeunit_s *interval_rp)
{
	int err = E_HM_OK;
	hmk_interval_timer_lock();
	(void)hmk_interval_timer_remain_nolock(interval_timer, remain_rp, interval_rp);
	err = hmk_interval_timer_try_cancel_nolock(interval_timer);
	hmk_interval_timer_unlock();
	return err;
}

int hmk_interval_timer_remain(
		struct hmk_interval_timer_s *interval_timer,
		struct hmk_timeunit_s *remain_rp,
		struct hmk_timeunit_s *interval_rp)
{
	hmk_interval_timer_lock();
	int err = hmk_interval_timer_remain_nolock(interval_timer, remain_rp, interval_rp);
	hmk_interval_timer_unlock();
	return err;
}

hmk_u64_t hmk_interval_timer_overrun_count(
		struct hmk_interval_timer_s *interval_timer)
{
	hmk_interval_timer_lock();
	hmk_u64_t count = hmk_interval_timer_overrun_count_nolock(interval_timer);
	hmk_interval_timer_unlock();
	return count;
}

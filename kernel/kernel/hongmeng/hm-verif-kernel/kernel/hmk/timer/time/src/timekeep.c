/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: timekeep
 * Author: Huawei OS Kernel Lab
 * Create: Wed Mar 20 08:21:41 2024
 */

#include "timekeep.h"
#include "timekeep_adj.h"

#include <hmasm/irqflags.h>
#include <hmk/log.h>

static
void timekeep_state_lock(struct timekeep_s *tk)
{
	kspinlock_lock(&tk->state_lock);
}

static
void timekeep_state_unlock(struct timekeep_s *tk)
{
	kspinlock_unlock(&tk->state_lock);
}

#define hmk_timeholdlock_write_lock(tk) \
	do { \
		unsigned long __seq_block_flags = arch_local_irq_save(); \
		timekeep_state_lock(tk); \
		__seqcnt_begin_write(&(tk)->lock.seqcnt_lock)

#define hmk_timeholdlock_write_unlock(tk) \
		__seqcnt_end_write(&(tk)->lock.seqcnt_lock); \
		timekeep_state_unlock(tk); \
		arch_local_irq_restore(__seq_block_flags); \
	} while (0)


#define hmk_timeholdlock_write_lock_settime(tk) \
	do { \
		unsigned long __seq_block_flags = arch_local_irq_save(); \
		timekeep_state_lock(tk); \
		__seqcnt_begin_write(&(tk)->lock.seqcnt_lock)

#define hmk_timeholdlock_write_unlock_settime(tk) \
		__seqcnt_end_write(&(tk)->lock.seqcnt_lock); \
		timekeep_state_unlock(tk); \
		arch_local_irq_restore(__seq_block_flags); \
	} while (0)


__notnull
void timekeep_init(struct timekeep_s *tk)
{
	*tk = (struct timekeep_s) {};

	hmk_timeholdlock_init(&tk->lock);
	tk->state_lock = (struct kspinlock_s)KSPINLOCK_INIT(LOCK_timekeep);
}

__notnull
void timekeep_register_callback_refresh(
		struct timekeep_s *tk,
		hmk_timecallback_refresh_fn callback_refresh)
{
	tk->callback_refresh = callback_refresh;
}

__notnull
void timekeep_register_callback_refresh_zone(
		struct timekeep_s *tk,
		hmk_timecallback_refresh_zone_fn callback_refresh_zone)
{
	tk->callback_refresh_zone = callback_refresh_zone;
}

__notnull
void timekeep_register_callback_settime(
		struct timekeep_s *tk,
		hmk_timecallback_settime_fn callback_settime)
{
	tk->callback_settime = callback_settime;
}

__notnull
void timekeep_register_callback_setzone(
		struct timekeep_s *tk,
		hmk_timecallback_setzone_fn callback_setzone)
{
	tk->callback_setzone = callback_setzone;
}

void timekeep_register_callback_suspend(
		struct timekeep_s *tk,
		hmk_timecallback_suspend_fn callback_suspend)
{
	tk->callback_suspend = callback_suspend;
}

__notnull
void timekeep_register_callback_resume(
		struct timekeep_s *tk,
		hmk_timecallback_resume_fn callback_resume)
{
	tk->callback_resume = callback_resume;
}

__notnull
void timekeep_rato_global_register(
		struct timekeep_s *tk,
		struct hmk_timedev_rato_ops_s *rato_ops)
{
	BUG_ON(rato_ops->init2dev_state == NULL);

	BUG_ON(rato_ops->start == NULL);

	BUG_ON(rato_ops->freq_read == NULL);
	BUG_ON(rato_ops->time_read == NULL);

	tk->dev.rato_ops_global = rato_ops;
}

__notnull
void timekeep_rato_percpu_register(
		struct timekeep_s *tk,
		struct hmk_timedev_rato_ops_s *rato_ops,
		unsigned int cpuid)
{
	BUG_ON(rato_ops->init2dev_state == NULL);
	BUG_ON(rato_ops->init2dev_event_handler == NULL);

	BUG_ON(rato_ops->event_set == NULL);
	BUG_ON(rato_ops->event_cancel == NULL);

	BUG_ON(rato_ops->suspend == NULL);
	BUG_ON(rato_ops->resume == NULL);
	tk->dev.rato_ops_percpu_list[cpuid] = rato_ops;
}

__notnull
int timekeep_rtc_register(
		struct timekeep_s *tk,
		struct hmk_timedev_rtc_ops_s *rtc_ops)
{
	BUG_ON(rtc_ops->init2dev_state == NULL);
	BUG_ON(rtc_ops->init2dev_event_handler == NULL);

	BUG_ON(rtc_ops->time_read == NULL);
	BUG_ON(rtc_ops->time_set == NULL);

	BUG_ON(rtc_ops->event_read == NULL);
	BUG_ON(rtc_ops->event_set == NULL);
	BUG_ON(rtc_ops->event_cancel == NULL);

	BUG_ON(rtc_ops->event_enable == NULL);
	BUG_ON(rtc_ops->event_disable == NULL);
	int err = E_HM_OK;
	if (tk->dev.rtc_ops != NULL) {
		err = E_HM_OBJEXIST;
	} else {
		tk->dev.rtc_ops = rtc_ops;
	}
	return err;
}

static __notnull
void timekeep_start_nolock(struct timekeep_s *tk)
{
	u32 freq = timekeep_rato_freq_read_nolock(tk);
	tk->spec.hwfreq = freq;
	tk->spec.cvter = hmk_timehwcnt_cvter_init(freq);
	tk->spec.cvter_strategy = hmk_timehwcnt_cvter_strategy_init(freq);
	tk->spec.lare_rato_hwcnt = timekeep_rato_time_read_nolock(tk);
	tk->spec.rato_mono_diff_hwcnt = hmk_timehwcnt_of(tk->spec.lare_rato_hwcnt);
	tk->spec.lare_mono_unit = HMK_TIMEUNIT_ZERO;
	tk->spec.lare_mono_spec = hmk_timespec_unit(HMK_TIMEUNIT_ZERO);
	tk->spec.lare_calib = hmk_timehwcnt_calib(0);

	tk->spec.boot_mono_diff_spec = hmk_timespec_unit(HMK_TIMEUNIT_ZERO);

	struct hmk_timereal_s now_rtc_unit = hmk_timereal(HMK_TIMEUNIT_MAX);
	int err = timekeep_rtc_time_read_nolock(tk, &now_rtc_unit);
	if (err == E_HM_OK) {
		tk->spec.real_mono_diff_spec = hmk_timespec_unit(hmk_timereal_of(now_rtc_unit));
	}

	tk->last_suspend_real_unit = hmk_timereal(HMK_TIMEUNIT_MAX);
	tk->last_settime_real_unit = hmk_timereal(HMK_TIMEUNIT_MAX);

	hmk_timeholdadjt_init(&tk->adjt, &tk->spec.cvter);
}

__notnull
void timekeep_start(struct timekeep_s *tk)
{
	hmk_timeholdlock_write_lock(tk);
	timekeep_start_nolock(tk);
	hmk_timeholdlock_write_unlock(tk);
}

static __notnull
void timekeep_refresh_by_rtc_nolock(struct timekeep_s *tk)
{
	struct hmk_timereal_s now_rtc_unit = hmk_timereal(HMK_TIMEUNIT_MAX);
	int err = timekeep_rtc_time_read_nolock(tk, &now_rtc_unit);
	if (err == E_HM_OK) {
		struct hmk_timemono_s now_mono_unit = timekeep_mono_read_nolock(tk);
		struct hmk_timespec_s now_rtc_spec = hmk_timespec_unit(hmk_timereal_of(now_rtc_unit));
		tk->spec.real_mono_diff_spec = hmk_timespec_sub_saturation(now_rtc_spec, hmk_timemono_of(now_mono_unit));
	}

	if (tk->callback_refresh) {
		tk->callback_refresh(&tk->spec);
	}
}

__notnull
void timekeep_refresh_by_rtc(struct timekeep_s *tk)
{
	hmk_timeholdlock_write_lock(tk);
	timekeep_refresh_by_rtc_nolock(tk);
	hmk_timeholdlock_write_unlock(tk);
}

static __notnull_nr(1)
void timekeep_refresh_nolock(struct timekeep_s *tk, enum hmk_timeholdadjt_update_e *update_rp)
{
	struct hmk_timehwcnt_s curr_rato_hwcnt = timekeep_rato_time_read_nolock(tk);
	struct hmk_timehwcnt_s diff_hwcnt = hmk_timehwcnt_sub_saturation(curr_rato_hwcnt, tk->spec.lare_rato_hwcnt);

	struct hmk_timeunit_s diff_unit =
		hmk_timehwcnt_cvter_refresh(&tk->spec.cvter, diff_hwcnt, &tk->spec.lare_calib);
	struct hmk_timespec_s curr_mono_spec =
		hmk_timespec_add(tk->spec.lare_mono_spec, diff_unit);
	struct hmk_timeunit_s curr_mono_unit = hmk_timeunit_add(tk->spec.lare_mono_unit, diff_unit);

	tk->spec.lare_rato_hwcnt = curr_rato_hwcnt;
	tk->spec.lare_mono_unit = curr_mono_unit;
	tk->spec.lare_mono_spec = curr_mono_spec;

	if (update_rp != NULL) {
		*update_rp = hmk_timeholdadjt_maybe_update(&tk->adjt, &tk->spec.cvter, &tk->spec.lare_calib);
	}

	if (tk->callback_refresh) {
		tk->callback_refresh(&tk->spec);
	}
}

__notnull
void timekeep_refresh(struct timekeep_s *tk)
{
	enum hmk_timeholdadjt_update_e update;
	hmk_timecallback_settime_fn callback_settime = NULL;
	hmk_timeholdlock_write_lock(tk);
	timekeep_refresh_nolock(tk, &update);
	callback_settime = tk->callback_settime;
	hmk_timeholdlock_write_unlock(tk);
	if (update == HMK_TIMEHOLDADJT_UPDATE_FINISH) {
		if (callback_settime) {
			callback_settime(&tk->spec);
		}
	}
}

static __notnull
void timekeep_suspend_nolock(struct timekeep_s *tk)
{
	tk->last_suspend_real_unit = timekeep_real_read_nolock(tk);
}

__notnull
void timekeep_suspend(struct timekeep_s *tk)
{
	hmk_timecallback_suspend_fn callback_suspend = NULL;
	hmk_timeholdlock_write_lock(tk);
	/* pre suspend refresh, ignore adjtime */
	timekeep_refresh_nolock(tk, NULL);
	timekeep_suspend_nolock(tk);
	callback_suspend = tk->callback_suspend;
	hmk_timeholdlock_write_unlock(tk);

	struct hmk_timereal_s curr_rtc_unit = hmk_timereal(HMK_TIMEUNIT_MAX);
	timekeep_rtc_time_read_nolock(tk, &curr_rtc_unit);

	hmk_info_nolock("timer.vtimekeep: suspend freq:%lu curr_rato=%llu curr_mono=%llu.%09lu, \
			curr_mono_unit=%llu suspend real unit=%llu curr_rtc_unit=%llu.%llu\n",
			tk->spec.hwfreq, tk->spec.lare_rato_hwcnt.cnt,
			tk->spec.lare_mono_spec.sec, tk->spec.lare_mono_spec.nsec,
			hmk_timeunit_of(tk->spec.lare_mono_unit), hmk_timereal_of(tk->last_suspend_real_unit),
			hmk_timeunit_sec_of(hmk_timereal_of(curr_rtc_unit)),
			hmk_timeunit_nsec_of(hmk_timereal_of(curr_rtc_unit)));

	if (callback_suspend) {
		callback_suspend(&tk->spec);
	}
}

static __notnull
void timekeep_resume_nolock(struct timekeep_s *tk)
{
	struct hmk_timereal_s curr_rtc_unit = hmk_timereal(HMK_TIMEUNIT_MAX);
	if (timekeep_rtc_time_read_nolock(tk, &curr_rtc_unit) != E_HM_OK) {
		/* rtc device does exists */
		curr_rtc_unit = tk->last_suspend_real_unit;
	}

	struct hmk_timereal_s curr_real_unit =
		hmk_timereal_add_saturation(curr_rtc_unit, hmk_timeunit(HMK_TIMEUNIT_NSEC_PER_SEC / 2));
	struct hmk_timeunit_s duri_unit =
		hmk_timereal_diff_saturation(curr_real_unit, tk->last_suspend_real_unit);

	/* Only update rato, so that mono does not change. */
	struct hmk_timehwcnt_s curr_rato_hwcnt = timekeep_rato_time_read_nolock(tk);
	tk->spec.rato_mono_diff_hwcnt +=
		(hmk_s64_t)hmk_timehwcnt_of(curr_rato_hwcnt) - (hmk_s64_t)hmk_timehwcnt_of(tk->spec.lare_rato_hwcnt);
	tk->spec.lare_rato_hwcnt = curr_rato_hwcnt;

	struct hmk_timespec_s real_mono_diff_spec =
		hmk_timespec_add(tk->spec.real_mono_diff_spec, duri_unit);
	struct hmk_timespec_s boot_mono_diff_spec =
		hmk_timespec_add(tk->spec.boot_mono_diff_spec, duri_unit);

	tk->spec.real_mono_diff_spec = real_mono_diff_spec;
	tk->spec.boot_mono_diff_spec = boot_mono_diff_spec;
}

__notnull
void timekeep_resume(struct timekeep_s *tk)
{
	hmk_timeholdlock_write_lock(tk);
	timekeep_resume_nolock(tk);
	/* post resume refresh, ignore adjtime */
	timekeep_refresh_nolock(tk, NULL);
	hmk_timeholdlock_write_unlock(tk);

	struct hmk_timereal_s curr_rtc_unit = hmk_timereal(HMK_TIMEUNIT_MAX);
	timekeep_rtc_time_read_nolock(tk, &curr_rtc_unit);

	hmk_info_nolock("timer.vtimekeep: resume curr_rato=%llu, curr_mono=%llu.%09lu curr_mono_unit=%llu \
			curr_real_mono=%llu.%09lu curr_boot_mono=%llu.%09lu curr_rtc_unit=%llu.%llu\n",
			tk->spec.lare_rato_hwcnt.cnt,
			tk->spec.lare_mono_spec.sec, tk->spec.lare_mono_spec.nsec,
			hmk_timeunit_of(tk->spec.lare_mono_unit),
			tk->spec.real_mono_diff_spec.sec, tk->spec.real_mono_diff_spec.nsec,
			tk->spec.boot_mono_diff_spec.sec, tk->spec.boot_mono_diff_spec.nsec,
			hmk_timeunit_sec_of(hmk_timereal_of(curr_rtc_unit)),
			hmk_timeunit_nsec_of(hmk_timereal_of(curr_rtc_unit)));

	if (tk->callback_resume) {
		tk->callback_resume(&tk->spec);
	}
}

static __notnull
void timekeep_settime_nolock(struct timekeep_s *tk, struct hmk_timereal_offset_s offset)
{
	struct hmk_timespec_s next_real_mono_diff_spec =
		hmk_timespec_add_offset(tk->spec.real_mono_diff_spec, offset);
	tk->spec.real_mono_diff_spec = next_real_mono_diff_spec;

	struct hmk_timereal_s next_real_unit = timekeep_real_read_nolock(tk);
	timekeep_rtc_time_set_nolock(tk, next_real_unit);

	tk->last_settime_real_unit = timekeep_real_read_nolock(tk);

	if (tk->callback_refresh) {
		tk->callback_refresh(&tk->spec);
	}
}

__notnull
void timekeep_settime(struct timekeep_s *tk, struct hmk_timereal_offset_s offset)
{
	hmk_timecallback_settime_fn callback_settime = NULL;
	hmk_timeholdlock_write_lock_settime(tk);
	timekeep_settime_nolock(tk, offset);
	callback_settime = tk->callback_settime;
	hmk_timeholdlock_write_unlock_settime(tk);
	if (callback_settime) {
		callback_settime(&tk->spec);
	}
}

static __notnull
int timekeep_adjtime_nolock(struct timekeep_s *tk, hmk_s64_t adj_freq, hmk_s64_t adj_round)
{
	int err = hmk_timeholdadjt_chkarg(tk->spec.hwfreq, adj_freq, adj_round);
	if (err == E_HM_OK) {
		hmk_timeholdadjt_start(&tk->adjt, adj_freq, adj_round, &tk->spec.cvter, &tk->spec.lare_calib);
		if (tk->callback_refresh) {
			tk->callback_refresh(&tk->spec);
		}
	}
	return err;
}

__notnull
int timekeep_adjtime(struct timekeep_s *tk, hmk_s64_t adj_freq, hmk_s64_t adj_round)
{
	int err = E_HM_OK;
	hmk_timecallback_settime_fn callback_settime = NULL;
	hmk_timeholdlock_write_lock_settime(tk);
	err = timekeep_adjtime_nolock(tk, adj_freq, adj_round);
	callback_settime = tk->callback_settime;
	hmk_timeholdlock_write_unlock_settime(tk);
	if (err == E_HM_OK) {
		if (callback_settime) {
			callback_settime(&tk->spec);
		}
	}
	return err;
}

static __notnull
void timekeep_setzone_nolock(struct timekeep_s *tk, struct hmk_timezone_s zone)
{
	tk->zone.timezone = zone;
	if (tk->callback_refresh_zone) {
		tk->callback_refresh_zone(&tk->zone);
	}
}

__notnull
void timekeep_setzone(struct timekeep_s *tk, struct hmk_timezone_s zone)
{
	hmk_timecallback_setzone_fn callback_setzone = NULL;
	hmk_timeholdlock_write_lock(tk);
	timekeep_setzone_nolock(tk, zone);
	callback_setzone = tk->callback_setzone;
	hmk_timeholdlock_write_unlock(tk);
	if (callback_setzone) {
		callback_setzone(&tk->zone);
	}
}

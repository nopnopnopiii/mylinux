/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: timekeep
 * Author: Huawei OS Kernel Lab
 * Create: Sun Apr  7 20:41:09 2024
 */
#ifndef HMK_TIMER_TIME___TIMEKEEP_TIME_H
#define HMK_TIMER_TIME___TIMEKEEP_TIME_H

#include "timekeep_def.h"

static inline __notnull
struct hmk_timeunit_s timekeep_hwcnt_to_unit(struct timekeep_s *tk, struct hmk_timehwcnt_s hwcnt)
{
	struct hmk_timeunit_s unit;
	hmk_timeholdlock_read_lock(&tk->lock);
	unit = hmk_timehwcnt_cvter_to_unit_noerr(&tk->spec.cvter, hwcnt);
	hmk_timeholdlock_read_unlock(&tk->lock);
	return unit;
}

static inline __notnull
struct hmk_timehwcnt_s timekeep_unit_to_hwcnt(struct timekeep_s *tk, struct hmk_timeunit_s unit)
{
	struct hmk_timehwcnt_s hwcnt;
	hmk_timeholdlock_read_lock(&tk->lock);
	hwcnt = hmk_timehwcnt_cvter_to_hwcnt(&tk->spec.cvter, unit);
	hmk_timeholdlock_read_unlock(&tk->lock);
	return hwcnt;
}

static inline __notnull
struct hmk_timemono_s timekeep_rato_to_mono_nolock(struct timekeep_s *tk, struct hmk_timehwcnt_s rato_hwcnt)
{
	struct hmk_timemono_s mono_unit = hmk_timeholdspec_rato_to_mono_nolock(&tk->spec, rato_hwcnt);
	return mono_unit;
}

static inline __notnull
struct hmk_timemono_s timekeep_rato_to_mono(struct timekeep_s *tk, struct hmk_timehwcnt_s rato_hwcnt)
{
	struct hmk_timemono_s mono_unit;
	hmk_timeholdlock_read_lock(&tk->lock);
	mono_unit = timekeep_rato_to_mono_nolock(tk, rato_hwcnt);
	hmk_timeholdlock_read_unlock(&tk->lock);
	return mono_unit;
}

static inline __notnull
struct hmk_timehwcnt_s timekeep_mono_to_rato(struct timekeep_s *tk, struct hmk_timemono_s mono_unit)
{
	struct hmk_timehwcnt_s rato_hwcnt;
	hmk_timeholdlock_read_lock(&tk->lock);
	rato_hwcnt = hmk_timeholdspec_mono_to_rato_nolock(&tk->spec, mono_unit);
	hmk_timeholdlock_read_unlock(&tk->lock);
	return rato_hwcnt;
}

static inline __notnull
struct hmk_timereal_s timekeep_mono_to_real_nolock(struct timekeep_s *tk, struct hmk_timemono_s mono_unit)
{
	struct hmk_timereal_s real_unit = hmk_timeholdspec_mono_to_real_nolock(&tk->spec, mono_unit);
	return real_unit;
}

static inline __notnull
struct hmk_timereal_s timekeep_mono_to_real(struct timekeep_s *tk, struct hmk_timemono_s mono_unit)
{
	struct hmk_timereal_s real_unit;
	hmk_timeholdlock_read_lock(&tk->lock);
	real_unit = timekeep_mono_to_real_nolock(tk, mono_unit);
	hmk_timeholdlock_read_unlock(&tk->lock);
	return real_unit;
}

static inline __notnull
struct hmk_timemono_s timekeep_real_to_mono(struct timekeep_s *tk, struct hmk_timereal_s real_unit)
{
	struct hmk_timemono_s mono_unit;
	hmk_timeholdlock_read_lock(&tk->lock);
	mono_unit = hmk_timeholdspec_real_to_mono_nolock(&tk->spec, real_unit);
	hmk_timeholdlock_read_unlock(&tk->lock);
	return mono_unit;
}

static inline __notnull
struct hmk_timeboot_s timekeep_mono_to_boot_nolock(struct timekeep_s *tk, struct hmk_timemono_s mono_unit)
{
	struct hmk_timeboot_s boot_unit = hmk_timeholdspec_mono_to_boot_nolock(&tk->spec, mono_unit);
	return boot_unit;
}

static inline __notnull
struct hmk_timeboot_s timekeep_mono_to_boot(struct timekeep_s *tk, struct hmk_timemono_s mono_unit)
{
	struct hmk_timeboot_s boot_unit;
	hmk_timeholdlock_read_lock(&tk->lock);
	boot_unit = timekeep_mono_to_boot_nolock(tk, mono_unit);
	hmk_timeholdlock_read_unlock(&tk->lock);
	return boot_unit;
}

static inline __notnull
struct hmk_timemono_s timekeep_boot_to_mono(struct timekeep_s *tk, struct hmk_timeboot_s boot_unit)
{
	struct hmk_timemono_s mono_unit;
	hmk_timeholdlock_read_lock(&tk->lock);
	mono_unit = hmk_timeholdspec_boot_to_mono_nolock(&tk->spec, boot_unit);
	hmk_timeholdlock_read_unlock(&tk->lock);
	return mono_unit;
}

static inline __notnull
struct hmk_timemono_s timekeep_clockid_to_mono(
		struct timekeep_s *tk,
		enum hmk_timeunit_clockid_e clockid,
		struct hmk_timeunit_s clockid_unit)
{
	struct hmk_timemono_s ret = hmk_timemono(HMK_TIMEUNIT_MAX);
	switch (clockid) {
	case HMK_TIMEUNIT_CLOCKID_MONOTONIC:
		ret = hmk_timemono(clockid_unit);
		break;
	case HMK_TIMEUNIT_CLOCKID_REALTIME:
		ret = timekeep_real_to_mono(tk, hmk_timereal(clockid_unit));
		break;
	case HMK_TIMEUNIT_CLOCKID_BOOTTIME:
		ret = timekeep_boot_to_mono(tk, hmk_timeboot(clockid_unit));
		break;
	default:
		break;
	}
	return ret;
}

static inline __notnull
struct hmk_timeunit_s timekeep_mono_to_clockid(
		struct timekeep_s *tk,
		enum hmk_timeunit_clockid_e clockid,
		struct hmk_timemono_s mono_unit)
{
	struct hmk_timeunit_s ret = HMK_TIMEUNIT_MAX;
	switch (clockid) {
	case HMK_TIMEUNIT_CLOCKID_MONOTONIC:
		ret = hmk_timemono_of(mono_unit);
		break;
	case HMK_TIMEUNIT_CLOCKID_REALTIME:
		ret = hmk_timereal_of(timekeep_mono_to_real(tk, mono_unit));
		break;
	case HMK_TIMEUNIT_CLOCKID_BOOTTIME:
		ret = hmk_timeboot_of(timekeep_mono_to_boot(tk, mono_unit));
		break;
	default:
		break;
	}
	return ret;
}

static inline __notnull
struct hmk_timereal_s timekeep_clockid_to_real(
		struct timekeep_s *tk,
		enum hmk_timeunit_clockid_e clockid,
		struct hmk_timeunit_s clockid_unit)
{
	struct hmk_timemono_s mono_unit = timekeep_clockid_to_mono(tk, clockid, clockid_unit);
	struct hmk_timereal_s ret = timekeep_mono_to_real(tk, mono_unit);
	return ret;
}

static inline __notnull
struct hmk_timemono_s timekeep_mono_read_nolock(struct timekeep_s *tk)
{
	struct hmk_timeunit_s mono_unit =
		hmk_timeread_mono_unit_nolock(&tk->spec, timekeep_rato_read_nolock);
	return hmk_timemono(mono_unit);
}

static inline __notnull
struct hmk_timemono_s timekeep_mono_read_nobarrier_nolock(struct timekeep_s *tk)
{
	struct hmk_timespec_s mono_spec =
		hmk_timeread_mono_spec_nolock(&tk->spec, timekeep_rato_read_nobarrier_nolock);
	return hmk_timemono_spec(mono_spec);
}

static inline __notnull
struct hmk_timereal_s timekeep_real_read_nolock(struct timekeep_s *tk)
{
	struct hmk_timespec_s real_spec =
		hmk_timeread_real_spec_nolock(&tk->spec, timekeep_rato_read_nolock);
	return hmk_timereal_spec(real_spec);
}

static inline __notnull
struct hmk_timeboot_s timekeep_boot_read_nolock(struct timekeep_s *tk)
{
	struct hmk_timespec_s boot_spec	=
		hmk_timeread_boot_spec_nolock(&tk->spec, timekeep_rato_read_nolock);
	return hmk_timeboot_spec(boot_spec);
}

static inline __notnull
struct hmk_timemono_s timekeep_mono_read(struct timekeep_s *tk)
{
	struct hmk_timeunit_s mono_unit =
		hmk_timeread_mono_unit(&tk->spec, &tk->lock, timekeep_rato_read_nolock);
	return hmk_timemono(mono_unit);
}

static inline __notnull
hmk_u64_t timekeep_mono_unitcnt_read_nobarrier_nolock(struct timekeep_s *tk)
{
	hmk_u64_t mono_unitcnt = hmk_timeread_mono_unitcnt_nolock(&tk->spec, timekeep_rato_read_nobarrier_nolock);
	return mono_unitcnt;
}

static inline __notnull
hmk_u64_t timekeep_mono_unitcnt_read_nolock(struct timekeep_s *tk)
{
	hmk_u64_t mono_unitcnt = hmk_timeread_mono_unitcnt_nolock(&tk->spec, timekeep_rato_read_nolock);
	return mono_unitcnt;
}

static inline __notnull
struct hmk_timemono_s timekeep_mono_read_nobarrier(struct timekeep_s *tk)
{
	struct hmk_timespec_s mono_spec =
		hmk_timeread_mono_spec(&tk->spec, &tk->lock, timekeep_rato_read_nobarrier_nolock);
	return hmk_timemono_spec(mono_spec);
}

static inline __notnull
struct hmk_timereal_s timekeep_real_read(struct timekeep_s *tk)
{
	struct hmk_timespec_s real_spec =
		hmk_timeread_real_spec(&tk->spec, &tk->lock, timekeep_rato_read_nolock);
	return hmk_timereal_spec(real_spec);
}

static inline __notnull
struct hmk_timeboot_s timekeep_boot_read(struct timekeep_s *tk)
{
	struct hmk_timespec_s boot_spec =
		hmk_timeread_boot_spec(&tk->spec, &tk->lock, timekeep_rato_read_nolock);
	return hmk_timeboot_spec(boot_spec);
}

static inline __notnull
struct hmk_timehwcnt_s timekeep_rato_coarse_read(struct timekeep_s *tk)
{
	struct hmk_timehwcnt_s rato_hwcnt =
		hmk_timeread_rato_coarse_read(&tk->spec, &tk->lock);
	return rato_hwcnt;
}

static inline __notnull
struct hmk_timemono_s timekeep_mono_coarse_read_nolock(struct timekeep_s *tk)
{
	struct hmk_timespec_s mono_spec =
		hmk_timeread_mono_coarse_spec_nolock(&tk->spec);
	return hmk_timemono_spec(mono_spec);
}

static inline __notnull
struct hmk_timereal_s timekeep_real_coarse_read_nolock(struct timekeep_s *tk)
{
	struct hmk_timespec_s real_spec =
		hmk_timeread_real_coarse_spec_nolock(&tk->spec);
	return hmk_timereal_spec(real_spec);
}

static inline __notnull
struct hmk_timeboot_s timekeep_boot_coarse_read_nolock(struct timekeep_s *tk)
{
	struct hmk_timespec_s boot_spec =
		hmk_timeread_boot_coarse_spec_nolock(&tk->spec);
	return hmk_timeboot_spec(boot_spec);
}

static inline __notnull
struct hmk_timemono_s timekeep_mono_coarse_read(struct timekeep_s *tk)
{
	struct hmk_timespec_s mono_spec =
		hmk_timeread_mono_coarse_spec(&tk->spec, &tk->lock);
	return hmk_timemono_spec(mono_spec);
}

static inline __notnull
struct hmk_timereal_s timekeep_real_coarse_read(struct timekeep_s *tk)
{
	struct hmk_timespec_s real_spec =
		hmk_timeread_real_coarse_spec(&tk->spec, &tk->lock);
	return hmk_timereal_spec(real_spec);
}

static inline __notnull
struct hmk_timeboot_s timekeep_boot_coarse_read(struct timekeep_s *tk)
{
	struct hmk_timespec_s boot_spec =
		hmk_timeread_boot_coarse_spec(&tk->spec, &tk->lock);
	return hmk_timeboot_spec(boot_spec);
}

static inline __notnull
int timekeep_clock_gettime(struct timekeep_s *tk, int lsys_clkid, struct hmk_timeunit_s *unit_rp)
{
	struct hmk_timespec_s spec;
	int err = hmk_timeread_clock_gettime_spec(
			&tk->spec, &tk->lock, timekeep_rato_read_nolock, lsys_clkid, &spec);
	if (err != E_HM_OK) {
		err = hmk_timeread_clock_gettime_spec_alarm(
			&tk->spec, &tk->lock, timekeep_rato_read_nolock, lsys_clkid, &spec);
	}
	if (err == E_HM_OK) {
		*unit_rp = hmk_timeunit_spec(spec);
	}
	return err;
}

static inline __notnull
int timekeep_gettimeofday(struct timekeep_s *tk, struct hmk_timereal_s *real_unit_rp, struct hmk_timezone_s *zone_rp)
{
	struct hmk_timespec_s spec;
	int err = hmk_timeread_gettimeofday(
			&tk->spec, &tk->zone, &tk->lock, timekeep_rato_read_nolock, &spec, zone_rp);
	if (err == E_HM_OK) {
		*real_unit_rp = hmk_timereal(hmk_timeunit_spec(spec));
	}
	return err;
}

static inline __notnull
struct hmk_timeunit_s timekeep_clockid_read(
		struct timekeep_s *tk,
		enum hmk_timeunit_clockid_e clockid)
{
	struct hmk_timemono_s mono_unit = timekeep_mono_read(tk);
	struct hmk_timeunit_s ret = timekeep_mono_to_clockid(tk, clockid, mono_unit);
	return ret;
}

#endif

/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2024. All rights reserved.
 * Description: Definition of time keep
 * Author: Huawei OS Kernel Lab
 * Create: Mon Mar 18 14:04:30 2024
 */
#ifndef HMK_TIMER_TIME_TIMEHOLDSPEC_H
#define HMK_TIMER_TIME_TIMEHOLDSPEC_H

#include "timeunit.h"
#include "timehwcnt.h"

struct hmk_timeholdspec_s {
	hmk_u32_t				hwfreq;
	struct hmk_timehwcnt_cvter_s		cvter;
	struct hmk_timehwcnt_cvter_strategy_s	cvter_strategy;

	/* lare: LAst REfresh */
	struct hmk_timehwcnt_s			lare_rato_hwcnt;
	hmk_s64_t				rato_mono_diff_hwcnt;
	/* In order to get the time faster for the kernel */
	struct hmk_timeunit_s			lare_mono_unit;
	struct hmk_timespec_s			lare_mono_spec;
	struct hmk_timehwcnt_calib_s		lare_calib;

	/* We use mono as the base, because boot and real is always greater than mono */
	/* boot_mono = boot - mono */
	struct hmk_timespec_s			boot_mono_diff_spec;
	/* real_mono = real - mono */
	struct hmk_timespec_s			real_mono_diff_spec;
};

static inline __notnull
hmk_u32_t hmk_timeholdspec_cvter_freq(
		const struct hmk_timeholdspec_s *ths)
{
	return ths->cvter.freq;
}

static inline __notnull
hmk_u32_t hmk_timeholdspec_cvter_ms32_mul(
		const struct hmk_timeholdspec_s *ths)
{
	return hmk_math_div_amp_ms32_mul(&ths->cvter.hwcnt_to_unit);
}

static inline __notnull
hmk_u32_t hmk_timeholdspec_cvter_ms32_shr(
		const struct hmk_timeholdspec_s *ths)
{
	return hmk_math_div_amp_ms32_shr(&ths->cvter.hwcnt_to_unit);
}

static inline __notnull
struct hmk_timespec_s hmk_timeholdspec_cvter_to_spec(
		const struct hmk_timeholdspec_s *ths,
		struct hmk_timehwcnt_s hwcnt)
{
	return hmk_timehwcnt_cvter_to_spec(&ths->cvter, hwcnt);
}

static inline __notnull
struct hmk_timehwcnt_s hmk_timeholdspec_cvter_spec_to_hwcnt(
		const struct hmk_timeholdspec_s *ths,
		struct hmk_timespec_s spec,
		hmk_u64_t max_hwcnt)
{
	return hmk_timehwcnt_cvter_spec_to_hwcnt(&ths->cvter, spec, max_hwcnt);
}

static inline __notnull
struct hmk_timemono_s hmk_timeholdspec_lare_mono_unit_nolock(
		const struct hmk_timeholdspec_s *ths)
{
	struct hmk_timeunit_s ret_unit = ths->lare_mono_unit;
	return hmk_timemono(ret_unit);
}

static inline __notnull
struct hmk_timeunit_s hmk_timeholdspec_boot_mono_diff_unit_nolock(
		const struct hmk_timeholdspec_s *ths)
{
	struct hmk_timeunit_s ret = hmk_timeunit_spec(ths->boot_mono_diff_spec);
	return ret;
}

static inline __notnull
struct hmk_timeunit_s hmk_timeholdspec_real_mono_diff_unit_nolock(
		const struct hmk_timeholdspec_s *ths)
{
	struct hmk_timeunit_s ret = hmk_timeunit_spec(ths->real_mono_diff_spec);
	return ret;
}

static inline __notnull
struct hmk_timespec_s hmk_timeholdspec_mono_to_real_spec_nolock(
		const struct hmk_timeholdspec_s *ths,
		struct hmk_timespec_s mono_spec)
{
	struct hmk_timespec_s ret = hmk_timespec_sum(mono_spec, ths->real_mono_diff_spec);
	return ret;
}

static inline __notnull
struct hmk_timereal_s hmk_timeholdspec_mono_to_real_nolock(
		const struct hmk_timeholdspec_s *ths,
		struct hmk_timemono_s mono_unit)
{
	struct hmk_timespec_s mono_spec = hmk_timespec_unit(hmk_timemono_of(mono_unit));
	struct hmk_timespec_s real_spec = hmk_timespec_sum(mono_spec, ths->real_mono_diff_spec);
	return hmk_timereal(hmk_timeunit_spec(real_spec));
}

static inline __notnull
struct hmk_timemono_s hmk_timeholdspec_real_to_mono_nolock(
		const struct hmk_timeholdspec_s *ths,
		struct hmk_timereal_s real_unit)
{
	struct hmk_timeunit_s unit = hmk_timeunit_sub_saturation(
			hmk_timereal_of(real_unit), hmk_timeholdspec_real_mono_diff_unit_nolock(ths));
	return hmk_timemono(unit);
}

static inline __notnull
struct hmk_timespec_s hmk_timeholdspec_mono_to_boot_spec_nolock(
		const struct hmk_timeholdspec_s *ths,
		struct hmk_timespec_s mono_spec)
{
	struct hmk_timespec_s ret = hmk_timespec_sum(mono_spec, ths->boot_mono_diff_spec);
	return ret;
}

static inline __notnull
struct hmk_timeboot_s hmk_timeholdspec_mono_to_boot_nolock(
		const struct hmk_timeholdspec_s *ths,
		struct hmk_timemono_s mono_unit)
{
	struct hmk_timespec_s mono_spec = hmk_timespec_unit(hmk_timemono_of(mono_unit));
	struct hmk_timespec_s boot_spec = hmk_timespec_sum(mono_spec, ths->boot_mono_diff_spec);
	return hmk_timeboot(hmk_timeunit_spec(boot_spec));
}

static inline __notnull
struct hmk_timemono_s hmk_timeholdspec_boot_to_mono_nolock(
		const struct hmk_timeholdspec_s *ths,
		struct hmk_timeboot_s boot_unit)
{
	struct hmk_timeunit_s unit = hmk_timeunit_sub_saturation(
			hmk_timeboot_of(boot_unit), hmk_timeholdspec_boot_mono_diff_unit_nolock(ths));
	return hmk_timemono(unit);
}

static inline __notnull
struct hmk_timespec_s hmk_timeholdspec_rato_to_mono_future_spec_nolock(
		const struct hmk_timeholdspec_s *ths,
		struct hmk_timehwcnt_s rato_hwcnt)
{
	struct hmk_timehwcnt_s diff_hwcnt = hmk_timehwcnt_sub_saturation(rato_hwcnt, ths->lare_rato_hwcnt);
	struct hmk_timeunit_s diff_unit = hmk_timehwcnt_cvter_to_unit(&ths->cvter, diff_hwcnt, ths->lare_calib);
	struct hmk_timespec_s mono_spec = hmk_timespec_add(ths->lare_mono_spec, diff_unit);
	return mono_spec;
}

static inline __notnull
hmk_u64_t hmk_timeholdspec_rato_nsec_diff_nolock(
		const struct hmk_timeholdspec_s *ths,
		struct hmk_timehwcnt_s rato_hwcnt)
{
	hmk_u64_t nsec_diff = 0;
	hmk_u64_t curr_rato_hwcnt = hmk_timehwcnt_of(rato_hwcnt);
	hmk_u64_t last_rato_hwcnt = hmk_timehwcnt_of(ths->lare_rato_hwcnt);
	if(curr_rato_hwcnt > last_rato_hwcnt) {
		nsec_diff = hmk_math_div_amp(&ths->cvter.hwcnt_to_unit,
				curr_rato_hwcnt - last_rato_hwcnt, ths->lare_calib.keep.data);
	}
	return nsec_diff;
}

static inline __notnull
hmk_u64_t hmk_timeholdspec_cal_rato_nsec_diff_nolock(
		const struct hmk_timeholdspec_s *ths,
		hmk_u64_t curr_rato_hwcnt,
		hmk_u64_t last_rato_hwcnt)
{
	hmk_u64_t nsec_diff = 0;
	if(curr_rato_hwcnt > last_rato_hwcnt) {
		nsec_diff = hmk_math_div_amp(&ths->cvter.hwcnt_to_unit,
				curr_rato_hwcnt - last_rato_hwcnt, ths->lare_calib.keep.data);
	}
	return nsec_diff;
}

static inline __notnull
struct hmk_timespec_s hmk_timeholdspec_real_base_spec_nolock(
		const struct hmk_timeholdspec_s *ths)
{
	struct hmk_timespec_s real_spec = hmk_timespec_sum_no_norm(ths->lare_mono_spec, ths->real_mono_diff_spec);
	return real_spec;
}

static inline __notnull
struct hmk_timespec_s hmk_timeholdspec_boot_base_spec_nolock(
		const struct hmk_timeholdspec_s *ths)
{
	struct hmk_timespec_s boot_spec = hmk_timespec_sum_no_norm(ths->lare_mono_spec, ths->boot_mono_diff_spec);
	return boot_spec;
}

static inline __notnull
struct hmk_timemono_s hmk_timeholdspec_rato_to_mono_future_nolock(
		const struct hmk_timeholdspec_s *ths,
		struct hmk_timehwcnt_s rato_hwcnt)
{
	struct hmk_timehwcnt_s diff_hwcnt = hmk_timehwcnt_sub(rato_hwcnt, ths->lare_rato_hwcnt);
	struct hmk_timeunit_s diff_unit = hmk_timehwcnt_cvter_to_unit(&ths->cvter, diff_hwcnt, ths->lare_calib);
	struct hmk_timemono_s mono_unit = hmk_timemono(
			hmk_timeunit_add_saturation(hmk_timeunit_spec(ths->lare_mono_spec), diff_unit));
	return mono_unit;
}

static inline __notnull
struct hmk_timemono_s hmk_timeholdspec_rato_to_mono_past_nolock(
		const struct hmk_timeholdspec_s *ths,
		struct hmk_timehwcnt_s rato_hwcnt)
{
	struct hmk_timehwcnt_s diff_hwcnt = hmk_timehwcnt_sub(ths->lare_rato_hwcnt, rato_hwcnt);
	struct hmk_timeunit_s diff_unit = hmk_timehwcnt_cvter_to_unit(&ths->cvter, diff_hwcnt, ths->lare_calib);
	struct hmk_timemono_s mono_unit = hmk_timemono_sub_saturation(hmk_timeholdspec_lare_mono_unit_nolock(ths), diff_unit);
	return mono_unit;
}

static inline __notnull
struct hmk_timemono_s hmk_timeholdspec_rato_to_mono_nolock(
		const struct hmk_timeholdspec_s *ths,
		struct hmk_timehwcnt_s rato_hwcnt)
{
	struct hmk_timemono_s mono_unit = {0};
	if (__likely(hmk_timehwcnt_le(ths->lare_rato_hwcnt, rato_hwcnt))) {
		mono_unit = hmk_timeholdspec_rato_to_mono_future_nolock(ths, rato_hwcnt);
	} else {
		mono_unit = hmk_timeholdspec_rato_to_mono_past_nolock(ths, rato_hwcnt);
	}
	return mono_unit;
}

static inline __notnull
struct hmk_timehwcnt_s hmk_timeholdspec_mono_to_rato_future_nolock(
		const struct hmk_timeholdspec_s *ths,
		struct hmk_timemono_s mono_unit)
{
	struct hmk_timeunit_s diff_unit = hmk_timemono_diff(mono_unit, hmk_timeholdspec_lare_mono_unit_nolock(ths));
	struct hmk_timehwcnt_s diff_hwcnt = hmk_timehwcnt_cvter_to_hwcnt(&ths->cvter, diff_unit);
	struct hmk_timehwcnt_s rato_hwcnt = hmk_timehwcnt_add_saturation(ths->lare_rato_hwcnt, diff_hwcnt);
	return rato_hwcnt;
}

static inline __notnull
struct hmk_timehwcnt_s hmk_timeholdspec_mono_to_rato_past_nolock(
		const struct hmk_timeholdspec_s *ths,
		struct hmk_timemono_s mono_unit)
{
	struct hmk_timeunit_s diff_unit = hmk_timemono_diff(hmk_timeholdspec_lare_mono_unit_nolock(ths), mono_unit);
	struct hmk_timehwcnt_s diff_hwcnt = hmk_timehwcnt_cvter_to_hwcnt(&ths->cvter, diff_unit);
	struct hmk_timehwcnt_s rato_hwcnt = hmk_timehwcnt_sub_saturation(ths->lare_rato_hwcnt, diff_hwcnt);
	return rato_hwcnt;
}

static inline __notnull
struct hmk_timehwcnt_s hmk_timeholdspec_mono_to_rato_nolock(
		const struct hmk_timeholdspec_s *ths,
		struct hmk_timemono_s mono_unit)
{
	struct hmk_timehwcnt_s rato_hwcnt = {0};
	if (__likely(hmk_timemono_le(hmk_timeholdspec_lare_mono_unit_nolock(ths), mono_unit))) {
		rato_hwcnt = hmk_timeholdspec_mono_to_rato_future_nolock(ths, mono_unit);
	} else {
		rato_hwcnt = hmk_timeholdspec_mono_to_rato_past_nolock(ths, mono_unit);
	}
	return rato_hwcnt;
}

static inline __notnull
struct hmk_timespec_s hmk_timeholdspec_rato_to_real_future_spec_nolock(
		const struct hmk_timeholdspec_s *ths,
		struct hmk_timehwcnt_s rato_hwcnt)
{
	struct hmk_timespec_s mono_spec = hmk_timeholdspec_rato_to_mono_future_spec_nolock(ths, rato_hwcnt);
	struct hmk_timespec_s real_spec = hmk_timeholdspec_mono_to_real_spec_nolock(ths, mono_spec);
	return real_spec;
}

static inline __notnull
struct hmk_timespec_s hmk_timeholdspec_rato_to_boot_future_spec_nolock(
		const struct hmk_timeholdspec_s *ths,
		struct hmk_timehwcnt_s rato_hwcnt)
{
	struct hmk_timespec_s mono_spec = hmk_timeholdspec_rato_to_mono_future_spec_nolock(ths, rato_hwcnt);
	struct hmk_timespec_s boot_spec = hmk_timeholdspec_mono_to_boot_spec_nolock(ths, mono_spec);
	return boot_spec;
}

static inline __notnull
struct hmk_timehwcnt_s hmk_timeholdspec_rato_lare_nolock(
		const struct hmk_timeholdspec_s *ths)
{
	struct hmk_timehwcnt_s rato_hwcnt = ths->lare_rato_hwcnt;
	return rato_hwcnt;
}

static inline __notnull
struct hmk_timeunit_s hmk_timeholdspec_mono_lare_unit_nolock(
		const struct hmk_timeholdspec_s *ths)
{
	struct hmk_timeunit_s mono_unit = ths->lare_mono_unit;
	return mono_unit;
}

static inline __notnull
struct hmk_timespec_s hmk_timeholdspec_mono_lare_spec_nolock(
		const struct hmk_timeholdspec_s *ths)
{
	struct hmk_timespec_s mono_spec = ths->lare_mono_spec;
	return mono_spec;
}

static inline __notnull
struct hmk_timespec_s hmk_timeholdspec_real_lare_spec_nolock(
		const struct hmk_timeholdspec_s *ths)
{
	struct hmk_timespec_s mono_spec = hmk_timeholdspec_mono_lare_spec_nolock(ths);
	struct hmk_timespec_s real_spec = hmk_timeholdspec_mono_to_real_spec_nolock(ths, mono_spec);
	return real_spec;
}

static inline __notnull
struct hmk_timespec_s hmk_timeholdspec_boot_lare_spec_nolock(
		const struct hmk_timeholdspec_s *ths)
{
	struct hmk_timespec_s mono_spec = hmk_timeholdspec_mono_lare_spec_nolock(ths);
	struct hmk_timespec_s boot_spec = hmk_timeholdspec_mono_to_boot_spec_nolock(ths, mono_spec);
	return boot_spec;
}

#endif

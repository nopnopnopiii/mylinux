/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: timekeep
 * Author: Huawei OS Kernel Lab
 * Create: Sun Apr  7 20:15:24 2024
 */
#ifndef HMK_TIMER_TIME_TIMEREAD_H
#define HMK_TIMER_TIME_TIMEREAD_H

#include <hmkernel/timerkit/timer_def.h>

#include "timeholdlock.h"
#include "timeholdspec.h"
#include "timeholdzone.h"

/* We define hmk_timeread_<clock>_nolock and hmk_timeread_<clock>_read_lock as macro,
 * so that it is always inlined */
#define hmk_timeread_mono_spec_nolock(ths_ptr, rato_read_nolock_fn) \
	({ \
		struct hmk_timehwcnt_s _rato_hwcnt_raw = rato_read_nolock_fn(ths_ptr); \
		struct hmk_timespec_s _mono_spec_nl = \
			hmk_timeholdspec_rato_to_mono_future_spec_nolock(ths_ptr, _rato_hwcnt_raw); \
		_mono_spec_nl; \
	})

#define hmk_timeread_real_spec_nolock(ths_ptr, rato_read_nolock_fn) \
	({ \
		struct hmk_timehwcnt_s _rato_hwcnt_raw = rato_read_nolock_fn(ths_ptr); \
		struct hmk_timespec_s _real_spec_nl = \
			hmk_timeholdspec_rato_to_real_future_spec_nolock(ths_ptr, _rato_hwcnt_raw); \
		_real_spec_nl; \
	})

#define hmk_timeread_boot_spec_nolock(ths_ptr, rato_read_nolock_fn) \
	({ \
		struct hmk_timehwcnt_s _rato_hwcnt_raw = rato_read_nolock_fn(ths_ptr); \
		struct hmk_timespec_s _boot_spec_nl = \
			hmk_timeholdspec_rato_to_boot_future_spec_nolock(ths_ptr, _rato_hwcnt_raw); \
		_boot_spec_nl; \
	})

#define hmk_timeread_rato_coarse_nolock(ths_ptr) \
	({ \
		struct hmk_timehwcnt_s _rato_hwcnt_lare = hmk_timeholdspec_rato_lare_nolock(ths_ptr); \
		_rato_hwcnt_lare; \
	})

#define hmk_timeread_mono_coarse_spec_nolock(ths_ptr) \
	({ \
		struct hmk_timespec_s _mono_spec_nl = hmk_timeholdspec_mono_lare_spec_nolock(ths_ptr); \
		_mono_spec_nl; \
	})

#define hmk_timeread_real_coarse_spec_nolock(ths_ptr) \
	({ \
		struct hmk_timespec_s _real_spec_nl = hmk_timeholdspec_real_lare_spec_nolock(ths_ptr); \
		_real_spec_nl; \
	})

#define hmk_timeread_boot_coarse_spec_nolock(ths_ptr) \
	({ \
		struct hmk_timespec_s _boot_spec_nl = hmk_timeholdspec_boot_lare_spec_nolock(ths_ptr); \
		_boot_spec_nl; \
	})

#define hmk_timeread_mono_coarse_nolock(ths_ptr) \
	({ \
		struct hmk_timespec_s _mono_spec = hmk_timeholdspec_mono_lare_spec_nolock(ths_ptr); \
		struct hmk_timemono_s _mono_unit = hmk_timemono_spec(_mono_spec); \
		_mono_unit; \
	})

#define hmk_timeread_real_coarse_nolock(ths_ptr) \
	({ \
		struct hmk_timespec_s _real_spec = hmk_timeholdspec_real_lare_spec_nolock(ths_ptr); \
		struct hmk_timereal_s _real_unit = hmk_timereal_spec(_real_spec); \
		_real_unit; \
	})

#define hmk_timeread_boot_coarse_nolock(ths_ptr) \
	({ \
		struct hmk_timespec_s _boot_spec = hmk_timeholdspec_boot_lare_spec_nolock(ths_ptr); \
		struct hmk_timeboot_s _boot_unit = hmk_timeboot_spec(_boot_spec); \
		_boot_unit; \
	})

#define hmk_timeread_timezone_nolock(thz_ptr) \
	({ \
		struct hmk_timezone_s _timezone = hmk_timeholdzone_timezone_of(thz_ptr); \
		_timezone; \
	})

#define hmk_timeread_real_spec(ths_ptr, thl_ptr, rato_read_nolock_fn) \
	({ \
		struct hmk_timespec_s _real_spec, _base_spec; \
		hmk_u64_t _nsec_diff; \
		hmk_timeholdlock_read_lock(thl_ptr); \
		_nsec_diff = hmk_timeholdspec_rato_nsec_diff_nolock(ths_ptr, rato_read_nolock_fn(ths_ptr)); \
		_base_spec = hmk_timeholdspec_real_base_spec_nolock(ths_ptr); \
		hmk_timeholdlock_read_unlock(thl_ptr); \
		_real_spec = hmk_timespec_add_nsec(_base_spec, _nsec_diff); \
		_real_spec; \
	})

#define hmk_timeread_boot_spec(ths_ptr, thl_ptr, rato_read_nolock_fn) \
	({ \
		struct hmk_timespec_s _boot_spec, _base_spec; \
		hmk_u64_t _nsec_diff; \
		hmk_timeholdlock_read_lock(thl_ptr); \
		_nsec_diff = hmk_timeholdspec_rato_nsec_diff_nolock(ths_ptr, rato_read_nolock_fn(ths_ptr)); \
		_base_spec = hmk_timeholdspec_boot_base_spec_nolock(ths_ptr); \
		hmk_timeholdlock_read_unlock(thl_ptr); \
		_boot_spec = hmk_timespec_add_nsec(_base_spec, _nsec_diff); \
		_boot_spec; \
	})

#define hmk_timeread_mono_spec(ths_ptr, thl_ptr, rato_read_nolock_fn) \
	({ \
		struct hmk_timespec_s _mono_spec, _base_spec; \
		hmk_u64_t _nsec_diff; \
		hmk_timeholdlock_read_lock(thl_ptr); \
		_nsec_diff = hmk_timeholdspec_rato_nsec_diff_nolock(ths_ptr, rato_read_nolock_fn(ths_ptr)); \
		_base_spec = hmk_timeholdspec_mono_lare_spec_nolock(ths_ptr); \
		hmk_timeholdlock_read_unlock(thl_ptr); \
		_mono_spec = hmk_timespec_add_nsec(_base_spec, _nsec_diff); \
		_mono_spec; \
	})

#define hmk_timeread_mono_unitcnt_nolock(ths_ptr, rato_read_nolock_fn) \
	({ \
		hmk_u64_t _mono_hwcnt = (hmk_u64_t)((hmk_s64_t)hmk_timehwcnt_of( \
					rato_read_nolock_fn(ths_ptr)) - (ths_ptr)->rato_mono_diff_hwcnt); \
		hmk_u64_t _mono_unitcnt = hmk_timehwcnt_cvter_to_unit_with_strategy( \
				&(ths_ptr)->cvter_strategy, &(ths_ptr)->cvter, _mono_hwcnt); \
		_mono_unitcnt; \
	})

#define hmk_timeread_mono_unit(ths_ptr, thl_ptr, rato_read_nolock_fn) \
	({ \
		struct hmk_timeunit_s _mono_unit, _base_unit; \
		hmk_u64_t _nsec_diff; \
		hmk_timeholdlock_read_lock(thl_ptr); \
		_nsec_diff = hmk_timeholdspec_rato_nsec_diff_nolock(ths_ptr, rato_read_nolock_fn(ths_ptr)); \
		_base_unit = hmk_timeholdspec_mono_lare_unit_nolock(ths_ptr); \
		hmk_timeholdlock_read_unlock(thl_ptr); \
		_mono_unit = hmk_timeunit_add(_base_unit, hmk_timeunit(_nsec_diff)); \
		_mono_unit; \
	})

#define hmk_timeread_mono_unit_nolock(ths_ptr, rato_read_nolock_fn) \
	({ \
		struct hmk_timeunit_s _mono_unit, _base_unit; \
		hmk_u64_t _nsec_diff; \
		_nsec_diff = hmk_timeholdspec_rato_nsec_diff_nolock(ths_ptr, rato_read_nolock_fn(ths_ptr)); \
		_base_unit = hmk_timeholdspec_mono_lare_unit_nolock(ths_ptr); \
		_mono_unit = hmk_timeunit_add(_base_unit, hmk_timeunit(_nsec_diff)); \
		_mono_unit; \
	})

#define hmk_timeread_rato_coarse_read(ths_ptr, thl_ptr) \
	({ \
		struct hmk_timehwcnt_s _rato_hwcnt; \
		hmk_timeholdlock_read_lock(thl_ptr); \
		_rato_hwcnt = hmk_timeread_rato_coarse_nolock(ths_ptr); \
		hmk_timeholdlock_read_unlock(thl_ptr); \
		_rato_hwcnt; \
	})

#define hmk_timeread_mono_coarse_spec(ths_ptr, thl_ptr) \
	({ \
		struct hmk_timespec_s _mono_spec; \
		hmk_timeholdlock_read_lock(thl_ptr); \
		_mono_spec = hmk_timeread_mono_coarse_spec_nolock(ths_ptr); \
		hmk_timeholdlock_read_unlock(thl_ptr); \
		_mono_spec; \
	})

#define hmk_timeread_real_coarse_spec(ths_ptr, thl_ptr) \
	({ \
		struct hmk_timespec_s _real_spec; \
		hmk_timeholdlock_read_lock(thl_ptr); \
		_real_spec = hmk_timeread_real_coarse_spec_nolock(ths_ptr); \
		hmk_timeholdlock_read_unlock(thl_ptr); \
		_real_spec; \
	})

#define hmk_timeread_boot_coarse_spec(ths_ptr, thl_ptr) \
	({ \
		struct hmk_timespec_s _boot_spec; \
		hmk_timeholdlock_read_lock(thl_ptr); \
		_boot_spec = hmk_timeread_boot_coarse_spec_nolock(ths_ptr); \
		hmk_timeholdlock_read_unlock(thl_ptr); \
		_boot_spec; \
	})

#define hmk_timeread_clock_gettime_spec_alarm(ths_ptr, thl_ptr, rato_read_nolock_fn, lsys_clkid, spec_rp) \
	({ \
		int __err = E_HM_OK; \
		switch (lsys_clkid) { \
		case LSYSCALL_CLOCK_REALTIME_ALARM: \
			*(spec_rp) = hmk_timeread_real_spec(ths_ptr, thl_ptr, rato_read_nolock_fn); break; \
		case LSYSCALL_CLOCK_BOOTTIME_ALARM: \
			*(spec_rp) = hmk_timeread_boot_spec(ths_ptr, thl_ptr, rato_read_nolock_fn); break; \
		default: \
			__err = E_HM_INVAL; break; \
		} \
		__err; \
	})

#define hmk_timeread_clock_gettime_spec(ths_ptr, thl_ptr, rato_read_nolock_fn, lsys_clkid, spec_rp) \
	({ \
		int err = E_HM_OK; \
		switch (lsys_clkid) { \
		case LSYSCALL_CLOCK_REALTIME: \
			*(spec_rp) = hmk_timeread_real_spec(ths_ptr, thl_ptr, rato_read_nolock_fn); break; \
		case LSYSCALL_CLOCK_MONOTONIC:\
		case LSYSCALL_CLOCK_MONOTONIC_RAW:\
			*(spec_rp) = hmk_timeread_mono_spec(ths_ptr, thl_ptr, rato_read_nolock_fn); break; \
		case LSYSCALL_CLOCK_BOOTTIME: \
			*(spec_rp) = hmk_timeread_boot_spec(ths_ptr, thl_ptr, rato_read_nolock_fn); break; \
		case LSYSCALL_CLOCK_REALTIME_COARSE: \
			*(spec_rp) = hmk_timeread_real_coarse_spec(ths_ptr, thl_ptr); break; \
		case LSYSCALL_CLOCK_MONOTONIC_COARSE: \
			*(spec_rp) = hmk_timeread_mono_coarse_spec(ths_ptr, thl_ptr); break; \
		default: \
			err = E_HM_INVAL; break; \
		} \
		err; \
	})

#define hmk_timeread_clock_gettime_spec_nolock(ths_ptr, rato_read_nolock_fn, lsys_clkid, spec_rp) \
	({ \
		int __err = E_HM_OK; \
		switch (lsys_clkid) { \
		case LSYSCALL_CLOCK_REALTIME: \
			*(spec_rp) = hmk_timeread_real_spec_nolock(ths_ptr, rato_read_nolock_fn); break; \
		case LSYSCALL_CLOCK_MONOTONIC:\
		case LSYSCALL_CLOCK_MONOTONIC_RAW:\
			*(spec_rp) = hmk_timeread_mono_spec_nolock(ths_ptr, rato_read_nolock_fn); break; \
		case LSYSCALL_CLOCK_BOOTTIME: \
			*(spec_rp) = hmk_timeread_boot_spec_nolock(ths_ptr, rato_read_nolock_fn); break; \
		case LSYSCALL_CLOCK_REALTIME_COARSE: \
			*(spec_rp) = hmk_timeread_real_coarse_spec_nolock(ths_ptr); break; \
		case LSYSCALL_CLOCK_MONOTONIC_COARSE: \
			*(spec_rp) = hmk_timeread_mono_coarse_spec_nolock(ths_ptr); break; \
		default: \
			__err = E_HM_INVAL; break; \
		} \
		__err; \
	})

#define hmk_timeread_gettimeofday(ths_ptr, thz_ptr, thl_ptr, rato_read_nolock_fn, spec_rp, zone_rp) \
	({ \
		struct hmk_timespec_s _real_spec, _base_spec; \
		struct hmk_timezone_s _zone; \
		hmk_u64_t _nsec_diff; \
		hmk_timeholdlock_read_lock(thl_ptr); \
		_nsec_diff = hmk_timeholdspec_rato_nsec_diff_nolock(ths_ptr, rato_read_nolock_fn(ths_ptr)); \
		_base_spec = hmk_timeholdspec_real_base_spec_nolock(ths_ptr); \
		_zone = hmk_timeread_timezone_nolock(thz_ptr); \
		hmk_timeholdlock_read_unlock(thl_ptr); \
		_real_spec = hmk_timespec_add_nsec(_base_spec, _nsec_diff); \
		*(spec_rp) = _real_spec; \
		*(zone_rp) = _zone; \
		E_HM_OK; \
	})

#define hmk_timeread_gettimeofday_nolock(ths_ptr, thz_ptr, rato_read_nolock_fn, spec_rp, zone_rp) \
	({ \
		struct hmk_timespec_s _real_spec; \
		struct hmk_timezone_s _zone; \
		_real_spec = hmk_timeread_real_spec_nolock(ths_ptr, rato_read_nolock_fn); \
		_zone = hmk_timeread_timezone_nolock(thz_ptr); \
		*(spec_rp) = _real_spec; \
		*(zone_rp) = _zone; \
		E_HM_OK; \
	})


#endif

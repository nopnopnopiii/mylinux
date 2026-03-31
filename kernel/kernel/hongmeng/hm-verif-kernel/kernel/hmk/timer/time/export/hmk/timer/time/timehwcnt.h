/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: hwcnt
 * Author: Huawei OS Kernel Lab
 * Create: Wed Apr  3 12:01:45 2024
 */
#ifndef HMK_TIMER_TIME_TIMEHWCNT_H
#define HMK_TIMER_TIME_TIMEHWCNT_H

#include <hmk/math.h>

#include "timeunit.h"

struct hmk_timehwcnt_s {
	hmk_u64_t cnt;
};

hmk_state(hmk_timehwcnt_s);

#define DEFAULT_MIN_DELTA_HWCNT				15

#define HMK_TIMEHWCNT_MAX				(struct hmk_timehwcnt_s) { .cnt = (hmk_u64_t)(~0) }
#define HMK_TIMEHWCNT_ZERO				(struct hmk_timehwcnt_s) { .cnt = 0 }
#define HMK_TIMEHWCNT_MIN_DELTA				(struct hmk_timehwcnt_s) { .cnt = (hmk_u64_t)DEFAULT_MIN_DELTA_HWCNT }

static inline
struct hmk_timehwcnt_s hmk_timehwcnt(hmk_u64_t cnt)
{
	struct hmk_timehwcnt_s hwcnt = { .cnt = cnt };
	return hwcnt;
}

static inline
hmk_u64_t hmk_timehwcnt_of(struct hmk_timehwcnt_s hwcnt)
{
	hmk_u64_t cnt = hwcnt.cnt;
	return cnt;
}

static inline
struct hmk_timehwcnt_s hmk_timehwcnt_add(
		struct hmk_timehwcnt_s lhs_hwcnt,
		struct hmk_timehwcnt_s rhs_hwcnt)
{
	struct hmk_timehwcnt_s ret_hwcnt = hmk_timehwcnt(lhs_hwcnt.cnt + rhs_hwcnt.cnt);
	return ret_hwcnt;
}

static inline
struct hmk_timehwcnt_s hmk_timehwcnt_add_saturation(
		struct hmk_timehwcnt_s lhs_hwcnt,
		struct hmk_timehwcnt_s rhs_hwcnt)
{
	struct hmk_timehwcnt_s ret_hwcnt = hmk_timehwcnt_add(lhs_hwcnt, rhs_hwcnt);
	if (__unlikely(ret_hwcnt.cnt < lhs_hwcnt.cnt || ret_hwcnt.cnt < rhs_hwcnt.cnt)) {
		ret_hwcnt = HMK_TIMEHWCNT_MAX;
	}
	return ret_hwcnt;
}

static inline
struct hmk_timehwcnt_s hmk_timehwcnt_sub(
		struct hmk_timehwcnt_s lhs_hwcnt,
		struct hmk_timehwcnt_s rhs_hwcnt)
{
	struct hmk_timehwcnt_s ret_hwcnt = hmk_timehwcnt(lhs_hwcnt.cnt - rhs_hwcnt.cnt);
	return ret_hwcnt;
}

static inline
struct hmk_timehwcnt_s hmk_timehwcnt_sub_saturation(
		struct hmk_timehwcnt_s lhs_hwcnt,
		struct hmk_timehwcnt_s rhs_hwcnt)
{
	struct hmk_timehwcnt_s ret_hwcnt = HMK_TIMEHWCNT_ZERO;
	if (lhs_hwcnt.cnt > rhs_hwcnt.cnt) {
		ret_hwcnt = hmk_timehwcnt_sub(lhs_hwcnt, rhs_hwcnt);
	}
	return ret_hwcnt;
}

static inline
hmk_bool_t hmk_timehwcnt_le(struct hmk_timehwcnt_s lhs, struct hmk_timehwcnt_s rhs)
{
	hmk_bool_t ret = lhs.cnt <= rhs.cnt;
	return ret;
}

static inline
struct hmk_timehwcnt_s hmk_timehwcnt_max(
		struct hmk_timehwcnt_s lhs_hwcnt,
		struct hmk_timehwcnt_s rhs_hwcnt)
{
	return hmk_timehwcnt_le(lhs_hwcnt, rhs_hwcnt) ? rhs_hwcnt : lhs_hwcnt;
}

struct hmk_timehwcnt_calib_s {
	struct hmk_math_div_amp_calib_s keep;
};

hmk_state(hmk_timehwcnt_calib_s);

static inline
struct hmk_timehwcnt_calib_s hmk_timehwcnt_calib(hmk_u64_t calib)
{
	struct hmk_timehwcnt_calib_s ret = { hmk_math_div_amp_calib_init(calib) };
	return ret;
}

struct hmk_timehwcnt_cvter_s {
	/* ms32 only accept 32-bit frequency */
	hmk_u32_t freq;
	struct hmk_math_div_amp_s hwcnt_to_unit;
	struct hmk_math_div_amp_s unit_to_hwcnt;
	struct hmk_math_divconst_amp_s unit_to_hwcnt_const;
};
hmk_state(hmk_timehwcnt_cvter_s);

#define HMK_TIMEHWCNT_CVTER_REDUCER		32
#define HMK_TIMEHWCNT_CVTER_REDUCER_MASK	0xffffffff

/* Naming from the perspective of tock conversion to ns */
typedef enum {
	CVTER_IDENTITY_WAY, // tock is the same size as ns units.
	CVTER_MUL_WAY, // tock is converted to ns by multiplication.
	CVTER_MUL_ADD_WAY, // tock is converted to ns by multiplication and addition of a non-zero remainder.
	CVTER_LEFT_SHIFT_WAY, // tock is converted to ns by left shifting.
	CVTER_DIV_WAY, // tock is converted to ns by division.
	CVTER_DIV_ADD_WAY, // tock is converted to ns by division and addition of a non-zero remainder.
	CVTER_RIGHT_SHIFT_WAY, // tock is converted to ns by right shifting.
	CVTER_WAY_MAX
} cvter_way_t;

struct hmk_timehwcnt_cvter_reducer {
	hmk_u32_t multiplier;
	hmk_u32_t remainder;
	hmk_u64_t multiplierXamp;
};

struct hmk_timehwcnt_cvter_strategy_s {
	cvter_way_t way; // convert way

	union {
		hmk_u32_t shift_bits;
		hmk_u32_t multiplier;
		hmk_u32_t divisor;
	} params;

	struct hmk_timehwcnt_cvter_reducer hwcnt_reducer;
	struct hmk_timehwcnt_cvter_reducer unit_reducer;

	hmk_u64_t hwcnt_max;
	hmk_u64_t unit_max;
};

static inline hmk_bool_t hmk_is_power_of_two(hmk_u64_t n)
{
	return (n & (n - 1)) == 0;
}

static inline
void hmk_timehwcnt_cvter_setup_mul_shift_strategy(
		struct hmk_timehwcnt_cvter_strategy_s *strategy, hmk_u64_t freq)
{
	hmk_u32_t multiplier = (hmk_u32_t)(HMK_TIMEUNIT_NSEC_PER_SEC / freq);
	hmk_u32_t remainder = (hmk_u32_t)(HMK_TIMEUNIT_NSEC_PER_SEC % freq);
	if (remainder == 0) {
		if (hmk_is_power_of_two(multiplier)) {
			strategy->way = CVTER_LEFT_SHIFT_WAY;
			strategy->params.shift_bits = __builtin_ctz(multiplier);
		} else {
			strategy->way = CVTER_MUL_WAY;
			strategy->params.multiplier = multiplier;
		}
	} else {
		strategy->way = CVTER_MUL_ADD_WAY;
	}
}

static inline
void hmk_timehwcnt_cvter_setup_div_shift_strategy(
		struct hmk_timehwcnt_cvter_strategy_s *strategy, hmk_u64_t freq)
{
	hmk_u32_t divisor = (hmk_u32_t)(freq / HMK_TIMEUNIT_NSEC_PER_SEC);
	hmk_u32_t remainder = (hmk_u32_t)(freq % HMK_TIMEUNIT_NSEC_PER_SEC);
	if (remainder == 0) {
		if (hmk_is_power_of_two(divisor)) {
			strategy->way = CVTER_RIGHT_SHIFT_WAY;
			strategy->params.shift_bits = __builtin_ctz(divisor);
		} else {
			strategy->way = CVTER_DIV_WAY;
			strategy->params.divisor = divisor;
		}
	} else {
		strategy->way = CVTER_DIV_ADD_WAY;
	}
}

static inline
void hmk_timehwcnt_cvter_strategy_reducer_fill(
		struct hmk_timehwcnt_cvter_strategy_s *strategy, hmk_u64_t freq)
{
	strategy->hwcnt_reducer.multiplier = (hmk_u32_t)(((hmk_u64_t)1 << HMK_TIMEHWCNT_CVTER_REDUCER) / freq);
	strategy->hwcnt_reducer.remainder = (hmk_u32_t)(((hmk_u64_t)1 << HMK_TIMEHWCNT_CVTER_REDUCER) % freq);
	strategy->hwcnt_reducer.multiplierXamp = strategy->hwcnt_reducer.multiplier * HMK_TIMEUNIT_NSEC_PER_SEC;

	strategy->unit_reducer.multiplier =
		(hmk_u32_t)(((hmk_u64_t)1 << HMK_TIMEHWCNT_CVTER_REDUCER) / HMK_TIMEUNIT_NSEC_PER_SEC);
	strategy->unit_reducer.remainder =
		(hmk_u32_t)(((hmk_u64_t)1 << HMK_TIMEHWCNT_CVTER_REDUCER) % HMK_TIMEUNIT_NSEC_PER_SEC);
	strategy->unit_reducer.multiplierXamp = strategy->unit_reducer.multiplier * freq;
}

static inline
struct hmk_timehwcnt_cvter_strategy_s hmk_timehwcnt_cvter_strategy_init(hmk_u64_t freq)
{
	struct hmk_timehwcnt_cvter_strategy_s strategy = { 0 };
	hmk_timehwcnt_cvter_strategy_reducer_fill(&strategy, freq);
	if (freq == HMK_TIMEUNIT_NSEC_PER_SEC) {
		strategy.unit_max = hmk_timeunit_of(HMK_TIMEUNIT_MAX);
		strategy.hwcnt_max = hmk_timehwcnt_of(HMK_TIMEHWCNT_MAX);
		strategy.way = CVTER_IDENTITY_WAY;
	} else if (freq < HMK_TIMEUNIT_NSEC_PER_SEC) {
		strategy.unit_max = hmk_timeunit_of(HMK_TIMEUNIT_MAX);
		strategy.hwcnt_max = hmk_timehwcnt_of(HMK_TIMEHWCNT_MAX) / HMK_TIMEUNIT_NSEC_PER_SEC * freq;
		hmk_timehwcnt_cvter_setup_mul_shift_strategy(&strategy, freq);
	} else {
		strategy.hwcnt_max = hmk_timehwcnt_of(HMK_TIMEHWCNT_MAX);
		strategy.unit_max = hmk_timeunit_of(HMK_TIMEUNIT_MAX) / freq * HMK_TIMEUNIT_NSEC_PER_SEC;
		hmk_timehwcnt_cvter_setup_div_shift_strategy(&strategy, freq);
	}
	return strategy;
}

/* struct hmk_timehwcnt_cvter_s hmk_timehwcnt_cvter_init(hmk_u32_t freq) */
#define hmk_timehwcnt_cvter_init(freq_) \
	((struct hmk_timehwcnt_cvter_s) { \
		.freq = (freq_), \
		.hwcnt_to_unit = hmk_math_div_amp_init((freq_), HMK_TIMEUNIT_NSEC_PER_SEC), \
		.unit_to_hwcnt = hmk_math_div_amp_init(HMK_TIMEUNIT_NSEC_PER_SEC, (freq_)), \
		.unit_to_hwcnt_const = hmk_math_divconst_amp_init(HMK_TIMEUNIT_NSEC_PER_SEC, (freq_)), \
	})

static inline
struct hmk_timehwcnt_s hmk_timehwcnt_cvter_to_hwcnt(
		const struct hmk_timehwcnt_cvter_s *cvter,
		struct hmk_timeunit_s unit)
{
	hmk_u64_t unit_nsec = hmk_timeunit_nsec_of(unit);
	hmk_u64_t unit_sec = hmk_timeunit_sec_of(unit);
	hmk_u64_t nsec_hwcnt = hmk_math_divconst_amp(&cvter->unit_to_hwcnt_const, HMK_TIMEUNIT_NSEC_PER_SEC, unit_nsec);
	hmk_u64_t sec_hwcnt = unit_sec * cvter->freq;
	struct hmk_timehwcnt_s hwcnt = hmk_timehwcnt(sec_hwcnt + nsec_hwcnt);
	return hwcnt;
}

static inline
struct hmk_timehwcnt_s hmk_timehwcnt_cvter_spec_to_hwcnt(
		const struct hmk_timehwcnt_cvter_s *cvter,
		struct hmk_timespec_s spec,
		hmk_u64_t max_hwcnt)
{
	hmk_u64_t unit_nsec = hmk_timespec_nsec_of(spec);
	hmk_u64_t unit_sec = hmk_timespec_sec_of(spec);
	struct hmk_timehwcnt_s hwcnt = {max_hwcnt};
	if (unit_sec < max_hwcnt / cvter->freq) {
		hmk_u64_t nsec_hwcnt = hmk_math_divconst_amp(&cvter->unit_to_hwcnt_const, HMK_TIMEUNIT_NSEC_PER_SEC, unit_nsec);
		hmk_u64_t sec_hwcnt = unit_sec * cvter->freq;
		hwcnt = hmk_timehwcnt(sec_hwcnt + nsec_hwcnt);
	}
	return hwcnt;
}

static inline
struct hmk_timeunit_s hmk_timehwcnt_cvter_to_unit(
		const struct hmk_timehwcnt_cvter_s *cvter,
		struct hmk_timehwcnt_s hwcnt,
		struct hmk_timehwcnt_calib_s calib)
{
	hmk_u64_t hwcnt_data = hmk_timehwcnt_of(hwcnt);
	hmk_u64_t unit_data = hmk_math_div_amp(&cvter->hwcnt_to_unit, hwcnt_data, calib.keep.data);
	struct hmk_timeunit_s unit = hmk_timeunit(unit_data);
	return unit;
}

static inline
hmk_u64_t hmk_timehwcnt_cvter_indentity_way(
		hmk_u64_t data)
{
	return data;
}

static inline
hmk_u64_t hmk_timehwcnt_cvter_with_reducer(
		const struct hmk_timehwcnt_cvter_reducer *reducer,
		const struct hmk_math_div_amp_s *div_amp,
		hmk_u64_t data)
{
	hmk_u64_t target_data = 0;
	hmk_u64_t base_part = 0;
	hmk_u64_t part0 = data >> HMK_TIMEHWCNT_CVTER_REDUCER;
	hmk_u64_t part1 = data & HMK_TIMEHWCNT_CVTER_REDUCER_MASK;
	hmk_u64_t part2 = part0 * reducer->remainder + part1;
	base_part += part0;
	while ((part2 >> HMK_TIMEHWCNT_CVTER_REDUCER) != 0) {
		part0 = part2 >> HMK_TIMEHWCNT_CVTER_REDUCER;
		part1 = part2 & HMK_TIMEHWCNT_CVTER_REDUCER_MASK;
		part2 = part0 * reducer->remainder + part1;
		base_part += part0;
	}
	target_data = base_part * reducer->multiplierXamp;
	target_data += hmk_math_div_amp_mams32(div_amp, part2).quotient;
	return target_data;
}

static inline
hmk_u64_t hmk_timehwcnt_cvter_to_unit_mul_add_way(
		const struct hmk_timehwcnt_cvter_strategy_s *strategy,
		const struct hmk_timehwcnt_cvter_s *cvter,
		hmk_u64_t hwcnt_data)
{
	if (__likely(hwcnt_data < strategy->hwcnt_max)) {
		return hmk_timehwcnt_cvter_with_reducer(&strategy->hwcnt_reducer, &cvter->hwcnt_to_unit, hwcnt_data);
	} else {
		return strategy->unit_max;
	}
}

static inline
hmk_u64_t hmk_timehwcnt_cvter_to_unit_div_way(
		const struct hmk_timehwcnt_cvter_strategy_s *strategy,
		const struct hmk_timehwcnt_cvter_s *cvter,
		hmk_u64_t hwcnt_data)
{
	return hmk_timehwcnt_cvter_with_reducer(&strategy->hwcnt_reducer, &cvter->hwcnt_to_unit, hwcnt_data);
}

static inline
hmk_u64_t hmk_timehwcnt_cvter_to_unit_div_add_way(
		const struct hmk_timehwcnt_cvter_strategy_s *strategy,
		const struct hmk_timehwcnt_cvter_s *cvter,
		hmk_u64_t hwcnt_data)
{
	return hmk_timehwcnt_cvter_with_reducer(&strategy->hwcnt_reducer, &cvter->hwcnt_to_unit, hwcnt_data);
}

static inline
hmk_u64_t hmk_timehwcnt_cvter_to_unit_mul_way(
		const struct hmk_timehwcnt_cvter_strategy_s *strategy,
		hmk_u64_t hwcnt_data)
{
	if (__likely(hwcnt_data < strategy->hwcnt_max)) {
		return hwcnt_data * strategy->params.multiplier;
	} else {
		return strategy->unit_max;
	}
}

static inline
hmk_u64_t hmk_timehwcnt_cvter_to_unit_left_shift_way(
		const struct hmk_timehwcnt_cvter_strategy_s *strategy,
		hmk_u64_t hwcnt_data)
{
	if (__likely(hwcnt_data < strategy->hwcnt_max)) {
		return hwcnt_data << strategy->params.shift_bits;
	} else {
		return strategy->unit_max;
	}
}

static inline
hmk_u64_t hmk_timehwcnt_cvter_to_unit_right_shift_way(
		const struct hmk_timehwcnt_cvter_strategy_s *strategy,
		hmk_u64_t hwcnt_data)
{
	return hwcnt_data >> strategy->params.shift_bits;
}

static inline
hmk_u64_t hmk_timehwcnt_cvter_to_unit_with_strategy(
		const struct hmk_timehwcnt_cvter_strategy_s *strategy,
		const struct hmk_timehwcnt_cvter_s *cvter,
		hmk_u64_t hwcnt_data)
{
	hmk_u64_t timeunit_data = 0;
	switch(strategy->way) {
	case CVTER_IDENTITY_WAY:
		timeunit_data = hmk_timehwcnt_cvter_indentity_way(hwcnt_data);
		break;
	case CVTER_MUL_ADD_WAY:
		timeunit_data = hmk_timehwcnt_cvter_to_unit_mul_add_way(strategy, cvter, hwcnt_data);
		break;
	case CVTER_DIV_WAY:
		timeunit_data = hmk_timehwcnt_cvter_to_unit_div_way(strategy, cvter, hwcnt_data);
		break;
	case CVTER_DIV_ADD_WAY:
		timeunit_data = hmk_timehwcnt_cvter_to_unit_div_add_way(strategy, cvter, hwcnt_data);
		break;
	case CVTER_MUL_WAY:
		timeunit_data = hmk_timehwcnt_cvter_to_unit_mul_way(strategy, hwcnt_data);
		break;
	case CVTER_LEFT_SHIFT_WAY:
		timeunit_data = hmk_timehwcnt_cvter_to_unit_left_shift_way(strategy, hwcnt_data);
		break;
	case CVTER_RIGHT_SHIFT_WAY:
		timeunit_data = hmk_timehwcnt_cvter_to_unit_right_shift_way(strategy, hwcnt_data);
		break;
	default:
		break;
	}
	return timeunit_data;
}

static inline
hmk_u64_t hmk_timehwcnt_cvter_to_hwcnt_mul_add_way(
		const struct hmk_timehwcnt_cvter_strategy_s *strategy,
		const struct hmk_timehwcnt_cvter_s *cvter,
		hmk_u64_t unit_data)
{
	return hmk_timehwcnt_cvter_with_reducer(&strategy->unit_reducer, &cvter->unit_to_hwcnt, unit_data);
}

static inline
hmk_u64_t hmk_timehwcnt_cvter_to_hwcnt_div_way(
		const struct hmk_timehwcnt_cvter_strategy_s *strategy,
		hmk_u64_t unit_data)
{
	if (__likely(unit_data < strategy->unit_max)) {
		return unit_data * strategy->params.divisor;
	} else {
		return strategy->hwcnt_max;
	}
}

static inline
hmk_u64_t hmk_timehwcnt_cvter_to_hwcnt_div_add_way(
		const struct hmk_timehwcnt_cvter_strategy_s *strategy,
		const struct hmk_timehwcnt_cvter_s *cvter,
		hmk_u64_t unit_data)
{
	if (__likely(unit_data < strategy->unit_max)) {
		return hmk_timehwcnt_cvter_with_reducer(&strategy->unit_reducer, &cvter->unit_to_hwcnt, unit_data);
	} else {
		return strategy->hwcnt_max;
	}
}

static inline
hmk_u64_t hmk_timehwcnt_cvter_to_hwcnt_mul_way(
		const struct hmk_timehwcnt_cvter_strategy_s *strategy,
		const struct hmk_timehwcnt_cvter_s *cvter,
		hmk_u64_t unit_data)
{
	return hmk_timehwcnt_cvter_with_reducer(&strategy->unit_reducer, &cvter->unit_to_hwcnt, unit_data);
}

static inline
hmk_u64_t hmk_timehwcnt_cvter_to_hwcnt_left_shift_way(
		const struct hmk_timehwcnt_cvter_strategy_s *strategy,
		hmk_u64_t unit_data)
{
	return unit_data >> strategy->params.shift_bits;
}

static inline
hmk_u64_t hmk_timehwcnt_cvter_to_hwcnt_right_shift_way(
		const struct hmk_timehwcnt_cvter_strategy_s *strategy,
		hmk_u64_t unit_data)
{
	if (__likely(unit_data < strategy->unit_max)) {
		return unit_data << strategy->params.shift_bits;
	} else {
		return strategy->hwcnt_max;
	}
}

static inline
hmk_u64_t hmk_timehwcnt_cvter_to_hwcnt_with_strategy(
		const struct hmk_timehwcnt_cvter_strategy_s *strategy,
		const struct hmk_timehwcnt_cvter_s *cvter,
		hmk_u64_t unit_data)
{
	hmk_u64_t timehwcnt_data = 0;
	switch(strategy->way) {
	case CVTER_IDENTITY_WAY:
		timehwcnt_data = hmk_timehwcnt_cvter_indentity_way(unit_data);
		break;
	case CVTER_DIV_ADD_WAY:
		timehwcnt_data = hmk_timehwcnt_cvter_to_hwcnt_div_add_way(strategy, cvter, unit_data);
		break;
	case CVTER_MUL_WAY:
		timehwcnt_data = hmk_timehwcnt_cvter_to_hwcnt_mul_way(strategy, cvter, unit_data);
		break;
	case CVTER_MUL_ADD_WAY:
		timehwcnt_data = hmk_timehwcnt_cvter_to_hwcnt_mul_add_way(strategy, cvter, unit_data);
		break;
	case CVTER_DIV_WAY:
		timehwcnt_data = hmk_timehwcnt_cvter_to_hwcnt_div_way(strategy, unit_data);
		break;
	case CVTER_LEFT_SHIFT_WAY:
		timehwcnt_data = hmk_timehwcnt_cvter_to_hwcnt_left_shift_way(strategy, unit_data);
		break;
	case CVTER_RIGHT_SHIFT_WAY:
		timehwcnt_data = hmk_timehwcnt_cvter_to_hwcnt_right_shift_way(strategy, unit_data);
		break;
	default:
		break;
	}
	return timehwcnt_data;
}

static inline
struct hmk_timeunit_s hmk_timehwcnt_cvter_to_unit_noerr(
		const struct hmk_timehwcnt_cvter_s *cvter,
		struct hmk_timehwcnt_s hwcnt)
{
	hmk_u64_t hwcnt_data = hmk_timehwcnt_of(hwcnt);
	struct hmk_math_div_s unit_quo_rem = hmk_math_div_amp_noerr(&cvter->hwcnt_to_unit, hwcnt_data);
	struct hmk_timeunit_s unit = hmk_timeunit(unit_quo_rem.quotient);
	return unit;
}

static inline
struct hmk_timespec_s hmk_timehwcnt_cvter_to_spec(
		const struct hmk_timehwcnt_cvter_s *cvter,
		struct hmk_timehwcnt_s hwcnt)
{
	hmk_u64_t hwcnt_data = hmk_timehwcnt_of(hwcnt);
	hmk_u64_t spec_sec = hwcnt_data / cvter->freq;
	hmk_u64_t spec_nsec = (hwcnt_data % cvter->freq) * HMK_TIMEUNIT_NSEC_PER_SEC / cvter->freq;
	struct hmk_timespec_s spec = hmk_timespec(spec_sec, spec_nsec);
	return spec;
}

static inline
struct hmk_timehwcnt_s hmk_timehwcnt_cvter_to_unit_limit(
		const struct hmk_timehwcnt_cvter_s *cvter)
{
	hmk_u64_t hwcnt_data = hmk_math_div_amp_limit(&cvter->hwcnt_to_unit);
	return hmk_timehwcnt(hwcnt_data);
}

static inline
struct hmk_timeunit_s hmk_timehwcnt_cvter_refresh(
		const struct hmk_timehwcnt_cvter_s *cvter,
		struct hmk_timehwcnt_s diff_hwcnt,
		struct hmk_timehwcnt_calib_s *calib)
{
	hmk_u64_t hwcnt_data = hmk_timehwcnt_of(diff_hwcnt);
	hmk_u64_t unit_data = hmk_math_div_amp_calib(&cvter->hwcnt_to_unit, hwcnt_data, calib->keep, &calib->keep);
	struct hmk_timeunit_s diff_unit = hmk_timeunit(unit_data);
	return diff_unit;
}

#endif

/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2024. All rights reserved.
 * Description: Definition of time unit
 * Author: Huawei OS Kernel Lab
 * Create: Mon Mar 18 14:04:30 2024
 */
#ifndef HMK_TIMER_TIME_TIMEUNIT_H
#define HMK_TIMER_TIME_TIMEUNIT_H

#include <hmkernel/attributes/hmattributes.h>
#include <hmkernel/compiler.h>
#include <hmkernel/hmkit/types.h>

#define HMK_TIMEUNIT_MSEC_PER_SEC			1000ULL
#define HMK_TIMEUNIT_USEC_PER_MSEC			1000ULL
#define HMK_TIMEUNIT_USEC_PER_SEC			(HMK_TIMEUNIT_USEC_PER_MSEC * HMK_TIMEUNIT_MSEC_PER_SEC)
#define HMK_TIMEUNIT_NSEC_PER_USEC			1000ULL
#define HMK_TIMEUNIT_NSEC_PER_MSEC			(HMK_TIMEUNIT_NSEC_PER_USEC * HMK_TIMEUNIT_USEC_PER_MSEC)
#define HMK_TIMEUNIT_NSEC_PER_SEC			(HMK_TIMEUNIT_NSEC_PER_USEC * HMK_TIMEUNIT_USEC_PER_SEC)

struct hmk_timeunit_s {
	hmk_u64_t nsec;
};

hmk_state(hmk_timeunit_s);

#define HMK_TIMEUNIT_MAX				(struct hmk_timeunit_s) { .nsec = (hmk_u64_t)(~0) }
#define HMK_TIMEUNIT_ZERO				(struct hmk_timeunit_s) { .nsec = 0 }

static inline
hmk_u64_t hmk_timeunit_of(struct hmk_timeunit_s val_unit)
{
	return val_unit.nsec;
}

static inline
hmk_u64_t hmk_timeunit_sec_of(struct hmk_timeunit_s val_unit)
{
	return val_unit.nsec / HMK_TIMEUNIT_NSEC_PER_SEC;
}

static inline
hmk_u64_t hmk_timeunit_nsec_of(struct hmk_timeunit_s val_unit)
{
	return val_unit.nsec % HMK_TIMEUNIT_NSEC_PER_SEC;
}

static inline
hmk_u64_t hmk_timeunit_usec_of(struct hmk_timeunit_s val_unit)
{
	return hmk_timeunit_nsec_of(val_unit) / HMK_TIMEUNIT_NSEC_PER_USEC;
}

static inline
struct hmk_timeunit_s hmk_timeunit(hmk_u64_t nsec)
{
	return (struct hmk_timeunit_s){ .nsec = nsec };
}

static inline
struct hmk_timeunit_s hmk_timeunit_sns(hmk_u64_t sec, hmk_u64_t nsec)
{
	struct hmk_timeunit_s ret_unit = hmk_timeunit(sec * HMK_TIMEUNIT_NSEC_PER_SEC + nsec);
	if (hmk_timeunit_sec_of(ret_unit) != sec) {
		ret_unit = HMK_TIMEUNIT_MAX;
	}
	return ret_unit;
}

static inline
hmk_bool_t hmk_timeunit_eq(struct hmk_timeunit_s lhs_unit, struct hmk_timeunit_s rhs_unit)
{
	hmk_bool_t ret = lhs_unit.nsec == rhs_unit.nsec;
	return ret;
}

static inline
hmk_bool_t hmk_timeunit_is_max(struct hmk_timeunit_s val_unit)
{
	hmk_bool_t ret = hmk_timeunit_eq(val_unit, HMK_TIMEUNIT_MAX);
	return ret;
}

static inline
hmk_bool_t hmk_timeunit_lt(struct hmk_timeunit_s lhs_unit,  struct hmk_timeunit_s rhs_unit)
{
	hmk_bool_t ret = lhs_unit.nsec < rhs_unit.nsec;
	return ret;
}

static inline
hmk_bool_t hmk_timeunit_le(struct hmk_timeunit_s lhs_unit, struct hmk_timeunit_s rhs_unit)
{
	hmk_bool_t ret = lhs_unit.nsec <= rhs_unit.nsec;
	return ret;
}

static inline
struct hmk_timeunit_s hmk_timeunit_add(struct hmk_timeunit_s lhs_unit, struct hmk_timeunit_s rhs_unit)
{
	struct hmk_timeunit_s ret_unit = hmk_timeunit(lhs_unit.nsec + rhs_unit.nsec);
	return ret_unit;
}

static inline
struct hmk_timeunit_s hmk_timeunit_add_saturation(struct hmk_timeunit_s lhs_unit, struct hmk_timeunit_s rhs_unit)
{
	struct hmk_timeunit_s ret_unit = hmk_timeunit(lhs_unit.nsec + rhs_unit.nsec);
	if (__unlikely(ret_unit.nsec < lhs_unit.nsec || ret_unit.nsec < rhs_unit.nsec)) {
		ret_unit = HMK_TIMEUNIT_MAX;
	}
	return ret_unit;
}

static inline
struct hmk_timeunit_s hmk_timeunit_sub(struct hmk_timeunit_s lhs_unit, struct hmk_timeunit_s rhs_unit)
{
	struct hmk_timeunit_s ret_unit = hmk_timeunit(lhs_unit.nsec - rhs_unit.nsec);
	return ret_unit;
}

static inline
struct hmk_timeunit_s hmk_timeunit_sub_saturation(struct hmk_timeunit_s lhs_unit, struct hmk_timeunit_s rhs_unit)
{
	struct hmk_timeunit_s ret_unit = HMK_TIMEUNIT_ZERO;
	if (lhs_unit.nsec > rhs_unit.nsec) {
		ret_unit.nsec = lhs_unit.nsec - rhs_unit.nsec;
	}
	return ret_unit;
}

static inline
hmk_u64_t hmk_timeunit_divcnt(struct hmk_timeunit_s total_unit, struct hmk_timeunit_s slice_unit)
{
	hmk_u64_t ret = hmk_timeunit_of(total_unit) / hmk_timeunit_of(slice_unit);
	return ret;
}

static inline
struct hmk_timeunit_s hmk_timeunit_mul(struct hmk_timeunit_s lhs_unit, hmk_u64_t scale)
{
	struct hmk_timeunit_s ret = hmk_timeunit(hmk_timeunit_of(lhs_unit) * scale);
	return ret;
}

static inline
struct hmk_timeunit_s hmk_timeunit_div(struct hmk_timeunit_s lhs_unit, hmk_u64_t rato)
{
	struct hmk_timeunit_s ret = hmk_timeunit(hmk_timeunit_of(lhs_unit) / rato);
	return ret;
}

static inline
struct hmk_timeunit_s hmk_timeunit_min(struct hmk_timeunit_s lhs, struct hmk_timeunit_s rhs)
{
	struct hmk_timeunit_s ret = hmk_timeunit_le(lhs, rhs) ? lhs : rhs;
	return ret;
}

static inline
struct hmk_timeunit_s hmk_timeunit_max(struct hmk_timeunit_s lhs, struct hmk_timeunit_s rhs)
{
	struct hmk_timeunit_s ret = hmk_timeunit_le(lhs, rhs) ? rhs : lhs;
	return ret;
}

#define HMK_TIMESPECUNIT_ZERO			(struct hmk_timespec_s) { .sec = 0, .nsec = 0, }
struct hmk_timespec_s {
	hmk_u64_t sec;
	hmk_u32_t nsec;
};

static inline
struct hmk_timeunit_s hmk_timeunit_spec(struct hmk_timespec_s spec)
{
	struct hmk_timeunit_s ret = hmk_timeunit_sns(spec.sec, spec.nsec);
	return ret;
}

static inline
hmk_u64_t hmk_timespec_sec_of(struct hmk_timespec_s spec)
{
	return spec.sec;
}

static inline
hmk_u64_t hmk_timespec_nsec_of(struct hmk_timespec_s spec)
{
	return spec.nsec;
}

static inline
struct hmk_timespec_s hmk_timespec(hmk_u64_t sec, hmk_u32_t nsec)
{
	struct hmk_timespec_s ret = {
		.sec = sec,
		.nsec = nsec,
	};
	return ret;
}

static inline
struct hmk_timespec_s hmk_timespec_unit(struct hmk_timeunit_s unit)
{
	struct hmk_timespec_s ret = hmk_timespec(
			hmk_timeunit_sec_of(unit),
			hmk_timeunit_nsec_of(unit));
	return ret;
}

static inline
hmk_bool_t hmk_timespec_eq(struct hmk_timespec_s lhs, struct hmk_timespec_s rhs)
{
	return lhs.sec == rhs.sec && lhs.nsec == rhs.nsec;
}

static inline
hmk_bool_t hmk_timespec_le(struct hmk_timespec_s lhs, struct hmk_timespec_s rhs)
{
	return lhs.sec < rhs.sec || ((lhs.sec == rhs.sec) && (lhs.nsec <= rhs.nsec));
}

static inline
hmk_bool_t hmk_timespec_lt(struct hmk_timespec_s lhs, struct hmk_timespec_s rhs)
{
	return lhs.sec < rhs.sec || ((lhs.sec == rhs.sec) && (lhs.nsec < rhs.nsec));
}

static inline
struct hmk_timespec_s hmk_timespec_norm(hmk_u64_t sec, hmk_u64_t nsec)
{
	hmk_u64_t ret_sec = sec;
	hmk_u64_t ret_nsec = nsec;
	while (ret_nsec >= HMK_TIMEUNIT_NSEC_PER_SEC) {
		ret_sec += 1;
		ret_nsec -= HMK_TIMEUNIT_NSEC_PER_SEC;
	}
	struct hmk_timespec_s ret = {
		.sec = ret_sec,
		.nsec = ret_nsec,
	};
	return ret;
}

static inline
struct hmk_timespec_s hmk_timespec_add(
		struct hmk_timespec_s src, struct hmk_timeunit_s diff)
{
	struct hmk_timeunit_s src_unit = hmk_timeunit_spec(src);
	struct hmk_timespec_s ret = hmk_timespec_unit(hmk_timeunit_add_saturation(src_unit, diff));
	return ret;
}

static inline
struct hmk_timespec_s hmk_timespec_add_nsec(
		struct hmk_timespec_s src, hmk_u64_t diff)
{
	hmk_u64_t sec_sum = src.sec;
	hmk_u64_t nsec_sum = src.nsec + diff;
	struct hmk_timespec_s ret = hmk_timespec_norm(sec_sum, nsec_sum);
	return ret;
}

static inline
struct hmk_timespec_s hmk_timespec_sum_no_norm(
		struct hmk_timespec_s lhs, struct hmk_timespec_s rhs)
{
	struct hmk_timespec_s ret = {
		.sec = lhs.sec + rhs.sec,
		.nsec = lhs.nsec + rhs.nsec,
	};
	return ret;
}

static inline
struct hmk_timespec_s hmk_timespec_sum(
		struct hmk_timespec_s lhs, struct hmk_timespec_s rhs)
{
	hmk_u64_t ret_sec = lhs.sec + rhs.sec;
	hmk_u64_t ret_nsec = lhs.nsec + rhs.nsec;
	struct hmk_timespec_s ret = hmk_timespec_norm(ret_sec, ret_nsec);
	return ret;
}


static inline
struct hmk_timespec_s hmk_timespec_sub_saturation(
		struct hmk_timespec_s src, struct hmk_timeunit_s diff_unit)
{
	struct hmk_timeunit_s src_unit = hmk_timeunit_sns(src.sec, src.nsec);
	struct hmk_timeunit_s ret_unit = hmk_timeunit_sub_saturation(src_unit, diff_unit);
	struct hmk_timespec_s ret = {
		.sec = hmk_timeunit_sec_of(ret_unit),
		.nsec = hmk_timeunit_nsec_of(ret_unit),
	};
	return ret;
}

static inline
struct hmk_timeunit_s hmk_timespec_diff_saturation(
		struct hmk_timespec_s dst, struct hmk_timespec_s src)
{
	struct hmk_timeunit_s dst_unit = hmk_timeunit_sns(dst.sec, dst.nsec);
	struct hmk_timeunit_s src_unit = hmk_timeunit_sns(src.sec, src.nsec);
	struct hmk_timeunit_s ret = hmk_timeunit_sub_saturation(dst_unit, src_unit);
	return ret;
}

#define hmk_timeunit_define(name) \
	struct hmk_time##name##_s { \
		struct hmk_timeunit_s data_unit; \
	}; \
	hmk_state(hmk_time##name##_s); \
	static inline \
	struct hmk_time##name##_s hmk_time##name(struct hmk_timeunit_s data_unit) \
	{ \
		struct hmk_time##name##_s name##_unit = { .data_unit = data_unit }; \
		return name##_unit; \
	} \
	static inline \
	struct hmk_time##name##_s hmk_time##name##_spec(struct hmk_timespec_s data_spec) \
	{ \
		struct hmk_timeunit_s data_unit = hmk_timeunit_spec(data_spec); \
		struct hmk_time##name##_s ret = hmk_time##name(data_unit); \
		return ret; \
	} \
	static inline \
	struct hmk_timeunit_s hmk_time##name##_of(struct hmk_time##name##_s name##_unit) \
	{ \
		struct hmk_timeunit_s unit = name##_unit.data_unit; \
		return unit; \
	} \
	static inline \
	struct hmk_time##name##_s hmk_time##name##_add(struct hmk_time##name##_s src, struct hmk_timeunit_s diff) \
	{ \
		struct hmk_time##name##_s name##_unit = { .data_unit = hmk_timeunit_add(src.data_unit, diff) }; \
		return name##_unit; \
	} \
	static inline \
	struct hmk_time##name##_s hmk_time##name##_add_saturation(struct hmk_time##name##_s src, struct hmk_timeunit_s diff) \
	{ \
		struct hmk_time##name##_s name##_unit = { .data_unit = hmk_timeunit_add_saturation(src.data_unit, diff) }; \
		return name##_unit; \
	} \
	static inline \
	struct hmk_time##name##_s hmk_time##name##_sub(struct hmk_time##name##_s src, struct hmk_timeunit_s diff) \
	{ \
		struct hmk_time##name##_s name##_unit = { .data_unit = hmk_timeunit_sub(src.data_unit, diff) }; \
		return name##_unit; \
	} \
	static inline \
	struct hmk_time##name##_s hmk_time##name##_sub_saturation(struct hmk_time##name##_s src, struct hmk_timeunit_s diff) \
	{ \
		struct hmk_time##name##_s name##_unit = { .data_unit = hmk_timeunit_sub_saturation(src.data_unit, diff) }; \
		return name##_unit; \
	} \
	static inline \
	struct hmk_timeunit_s hmk_time##name##_diff(struct hmk_time##name##_s dst, struct hmk_time##name##_s src) \
	{ \
		struct hmk_timeunit_s diff_unit = hmk_timeunit_sub(dst.data_unit, src.data_unit); \
		return diff_unit; \
	} \
	static inline \
	struct hmk_timeunit_s hmk_time##name##_diff_saturation(struct hmk_time##name##_s dst, struct hmk_time##name##_s src) \
	{ \
		struct hmk_timeunit_s diff_unit = hmk_timeunit_sub_saturation(dst.data_unit, src.data_unit); \
		return diff_unit; \
	} \
	static inline \
	hmk_bool_t hmk_time##name##_eq(struct hmk_time##name##_s lhs, struct hmk_time##name##_s rhs) \
	{ \
		hmk_bool_t ret = hmk_timeunit_eq(lhs.data_unit, rhs.data_unit); \
		return ret; \
	} \
	static inline \
	hmk_bool_t hmk_time##name##_lt(struct hmk_time##name##_s lhs, struct hmk_time##name##_s rhs) \
	{ \
		hmk_bool_t ret = hmk_timeunit_lt(lhs.data_unit, rhs.data_unit); \
		return ret; \
	} \
	static inline \
	hmk_bool_t hmk_time##name##_le(struct hmk_time##name##_s lhs, struct hmk_time##name##_s rhs) \
	{ \
		hmk_bool_t ret = hmk_timeunit_le(lhs.data_unit, rhs.data_unit); \
		return ret; \
	}

enum hmk_timeunit_clockid_e {
	HMK_TIMEUNIT_CLOCKID_MONOTONIC,
	HMK_TIMEUNIT_CLOCKID_REALTIME,
	HMK_TIMEUNIT_CLOCKID_BOOTTIME,
	HMK_TIMEUNIT_CLOCKID_MAX,
};

hmk_timeunit_define(mono);
hmk_timeunit_define(real);
hmk_timeunit_define(boot);

struct hmk_timereal_offset_s {
	hmk_s64_t sec;
	hmk_s64_t nsec;
};

static inline
struct hmk_timespec_s hmk_timespec_add_offset(
		struct hmk_timespec_s real_specunt,
		struct hmk_timereal_offset_s offset)
{
	struct hmk_timeunit_s ret_real_unit = {0};
	struct hmk_timeunit_s real_unit = hmk_timeunit_spec(real_specunt);
	hmk_s64_t offset_nsec = offset.sec * HMK_TIMEUNIT_NSEC_PER_SEC + offset.nsec;
	if (offset_nsec < 0) {
		ret_real_unit = hmk_timeunit_sub_saturation(real_unit, hmk_timeunit(-offset_nsec));
	} else {
		ret_real_unit = hmk_timeunit_add_saturation(real_unit, hmk_timeunit(offset_nsec));
	}
	struct hmk_timespec_s ret_real_spec = hmk_timespec_unit(ret_real_unit);
	return ret_real_spec;
}

#endif

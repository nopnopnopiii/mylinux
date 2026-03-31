/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: div
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr  1 15:33:45 2024
 */
#ifndef HMK_MATH_DIV_H
#define HMK_MATH_DIV_H

#include <hmkernel/hmkit/types.h>

#define MATH_DIV_AMP_MAX			0xffffffffffffffffull

struct hmk_math_div_s {
	hmk_u64_t quotient;
	hmk_u64_t remainder;
};

static inline
struct hmk_math_div_s hmk_math_div(hmk_u64_t quotient, hmk_u64_t remainder)
{
	struct hmk_math_div_s ret = { quotient, remainder };
	return ret;
}

struct hmk_math_div_amp_s {
	hmk_u32_t raw_div;
	hmk_u32_t raw_amp;
	hmk_u32_t raw_gcd;

	hmk_u32_t div;
	hmk_u32_t amp;

	hmk_u32_t ms32_m0;
	hmk_u32_t ms32_p0;
	hmk_u32_t ms32_p0bit;

	hmk_u32_t mams32_a0;
	hmk_u32_t mams32_n0;

	hmk_u64_t max_noof;		/* non-overflow calculation limit */
	hmk_u64_t max_part;		/* partitioned calculation limit */
};

static inline
hmk_u32_t hmk_math_div_amp_ms32_mul(const struct hmk_math_div_amp_s *div_amp)
{
	return div_amp->ms32_m0;
}

static inline
hmk_u32_t hmk_math_div_amp_ms32_shr(const struct hmk_math_div_amp_s *div_amp)
{
	return div_amp->ms32_p0;
}

struct hmk_math_div_amp_s hmk_math_div_amp_init(hmk_u32_t raw_div, hmk_u32_t raw_amp);

static inline
struct hmk_math_div_s hmk_math_div_amp_ms32(
		const struct hmk_math_div_amp_s *div_amp, hmk_u32_t dividend, hmk_u64_t calib)
{
	hmk_u64_t x = dividend;
	hmk_u64_t total = (x * (hmk_u64_t)div_amp->ms32_m0 + calib);
	struct hmk_math_div_s ret = hmk_math_div(total >> div_amp->ms32_p0, total & div_amp->ms32_p0bit);
	return ret;
}

static inline
struct hmk_math_div_s hmk_math_div_amp_mams32(const struct hmk_math_div_amp_s *div_amp, hmk_u32_t dividend)
{
	hmk_u64_t y = dividend;
	hmk_u64_t r0 = (y * (hmk_u64_t)div_amp->mams32_a0) + ((y * (hmk_u64_t)div_amp->mams32_n0) >> 32);
	hmk_u64_t r1 = y * div_amp->amp - r0 * div_amp->div;
	hmk_u64_t r0err = r1 >= div_amp->div;
	struct hmk_math_div_s ret = hmk_math_div(r0 + r0err, (r1 - r0err * div_amp->div) * div_amp->raw_gcd);
	return ret;
}

#define hmk_math_div_amp_slow_noof_const(div, amp, gcd, dividend) \
	({ \
		hmk_u64_t mul = (hmk_u64_t)(dividend) * (hmk_u64_t)(amp); \
		struct hmk_math_div_s _ret_snc = hmk_math_div( \
				mul / (hmk_u64_t)(div), (mul % (hmk_u64_t)(div)) * (hmk_u64_t)(gcd)); \
		_ret_snc; \
	})
/*
 * Assume the following:
 *
 *	x = D * x0 + x1				(1)
 *
 * Then we have:
 *
 *	x * A
 *	-----
 *	D
 *	  (D * x0 + x1) * A
 *	= -----------------			by equ.(1)
 *	  D
 *	  D * x0 * A + x1 * A
 *	= -------------------
 *	  D
 *		   x1 * A
 *	= x0 * A + ------
 *		   D
 */
#define hmk_math_div_amp_slow_part_const(div, amp, gcd, dividend) \
	({ \
		hmk_u64_t x = (hmk_u64_t)(dividend); \
		hmk_u64_t x0 = x / (hmk_u64_t)(div); \
		hmk_u64_t x1 = x - x0 * (hmk_u64_t)(div); \
		hmk_u64_t mul = x1 * (hmk_u64_t)(amp); \
		struct hmk_math_div_s _ret_spc = hmk_math_div(x0 * (hmk_u64_t)(amp) + mul / (hmk_u64_t)(div), \
						(mul % (hmk_u64_t)(div)) * (hmk_u64_t)(gcd)); \
		_ret_spc; \
	})

#define hmk_math_div_amp_slow_const(div, amp, gcd, max_noof, max_part, dividend) \
	({ \
		struct hmk_math_div_s _ret_sc = hmk_math_div(MATH_DIV_AMP_MAX, 0); \
		if ((hmk_u64_t)(dividend) <= (hmk_u64_t)(max_noof)) { \
			_ret_sc = hmk_math_div_amp_slow_noof_const(div, amp, gcd, dividend); \
		} else if ((hmk_u64_t)(dividend) <= (hmk_u64_t)(max_part)) { \
			_ret_sc = hmk_math_div_amp_slow_part_const(div, amp, gcd, dividend); \
		} \
		_ret_sc; \
	})

#define hmk_math_div_amp_slow(div_amp, dividend) \
	hmk_math_div_amp_slow_const( \
			(div_amp)->div, (div_amp)->amp, (div_amp)->raw_gcd, \
			(div_amp)->max_noof, (div_amp)->max_part, \
			(dividend))

static inline
hmk_u64_t hmk_math_div_amp(const struct hmk_math_div_amp_s *div_amp, hmk_u64_t dividend, hmk_u64_t calib)
{
	hmk_u64_t ret = 0;
	if (dividend <= (hmk_u64_t)(hmk_u32_t)MATH_DIV_AMP_MAX) {
		ret = hmk_math_div_amp_ms32(div_amp, (hmk_u32_t)dividend, calib).quotient;
	} else {
		ret = hmk_math_div_amp_slow(div_amp, dividend).quotient;
	}
	return ret;
}

static inline
struct hmk_math_div_s hmk_math_div_amp_noerr(const struct hmk_math_div_amp_s *div_amp, hmk_u64_t dividend)
{
	struct hmk_math_div_s ret = {0};
	if (dividend <= (hmk_u64_t)(hmk_u32_t)MATH_DIV_AMP_MAX) {
		ret = hmk_math_div_amp_mams32(div_amp, (hmk_u32_t)dividend);
	} else {
		ret = hmk_math_div_amp_slow(div_amp, dividend);
	}
	return ret;
}

static inline
hmk_u64_t hmk_math_div_amp_limit(const struct hmk_math_div_amp_s *div_amp)
{
	hmk_u64_t A = div_amp->amp, D = div_amp->div, p0 = div_amp->ms32_p0, m0 = div_amp->ms32_m0;
	hmk_u64_t m1 = (A << p0) - (D * m0);
	hmk_u64_t limit = m1 != 0 ? (D << p0) / m1 : (hmk_u64_t)(hmk_u32_t)MATH_DIV_AMP_MAX;
	return limit;
}

struct hmk_math_div_amp_calib_s {
	hmk_u64_t data;
};

/*
 * Assume that:
 *
 *	x * A = D * x0 + x1			equ.(1), 0 <= x1 < D
 *	y * A = D * y0 + y1			equ.(2), 0 <= y1 < D
 *	x + y = z				equ.(3)
 *	z * A = D * (x0 + z0) + z1		equ.(4)
 *	x1 + y1 = D * w0 + w1			equ.(5), 0 <= w0 <= 1, 0 <= w1 < D
 *
 * Then we have
 *	D * (x0 + z0) + z1
 *	= z * A					by equ.(4)
 *	= (x + y) * A				by equ.(3)
 *	= x * A + y * A
 *	= D * x0 + x1 + D * y0 + y1		by equ.(1), equ.(2)
 *	= D * (x0 + y0) + (x1 + y1)
 *	= D * (x0 + y0) + D * w0 + w1		by equ.(5)
 *	= D * (x0 + (y0 + w0)) + w1		equ.(6)
 *
 * From equ.(6), we have
 *	z0 = y0 + w0				equ.(7)
 *	z1 = w1					equ.(8)
 *
 * The calibur algorithm:
 *	Prepare: A, D
 *	Input: y, x1
 *	Output: z0, z1
 *	Step:
 *		S1: by equ.(2), given y, find y0, y1.
 *		S2: by equ.(5), given x1, y1, find w0, w1
 *		S3: by equ.(7), given y0, w0, find z0
 *		S4: by equ.(8), given w1, find z1
 */
static inline
struct hmk_math_div_amp_calib_s hmk_math_div_amp_calib_init(hmk_u64_t data)
{
	struct hmk_math_div_amp_calib_s ret = {data};
	return ret;
}

static inline
hmk_u64_t hmk_math_div_amp_calib(
		const struct hmk_math_div_amp_s *div_amp,
		hmk_u64_t dividend,
		struct hmk_math_div_amp_calib_s curr_calib,
		struct hmk_math_div_amp_calib_s *next_calib_rp)
{
	struct hmk_math_div_s div = hmk_math_div_amp_ms32(div_amp, dividend, curr_calib.data);
	hmk_u64_t ret = div.quotient;
	*next_calib_rp = hmk_math_div_amp_calib_init(div.remainder);
	return ret;
}

struct hmk_math_divconst_amp_s {
	hmk_u32_t raw_divconst;
	hmk_u32_t raw_amp;

	hmk_u64_t max_noof;	/* non-overflow calculation limit */
	hmk_u64_t max_part;	/* partitioned calculation limit */
};

struct hmk_math_divconst_amp_s hmk_math_divconst_amp_init(hmk_u32_t raw_divconst, hmk_u32_t raw_amp);

#define hmk_math_divconst_amp(divconst_amp, divconst, dividend) \
	({ \
		hmk_u64_t _ret = hmk_math_div_amp_slow_const( \
			divconst, (divconst_amp)->raw_amp, 1, \
			(divconst_amp)->max_noof, (divconst_amp)->max_part, (dividend)).quotient; \
		_ret; \
	})

#endif // HMK_MATH_DIV_H

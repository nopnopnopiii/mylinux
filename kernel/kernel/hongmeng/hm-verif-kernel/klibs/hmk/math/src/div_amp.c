/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: div
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr  1 15:51:20 2024
 */

#include <hmk/math.h>

#include <hmkernel/panic.h>

#ifndef HMKIT_BUG_ON
#define HMKIT_BUG_ON(...)			BUG_ON(__VA_ARGS__)
#else
#define HMKIT_BUG_ON(...)
#endif

#define MATH_DIV_AMP_INIT_BIT			32u

/*
 * The following is for computing the integral part of (x * A / D) where
 * 	x: is the input argument
 *	A: the amplification (amp)
 *	D: the divisor (div)
 *
 * As dividing is slow, we want to optimize it to (x * m0 >> p0), so that the computation don't
 * need division.
 *
 * For certain p0, we let e(p0)=1<<p0. Then we have the following equation:
 *
 *	A * e(p0) = D * m0 + m1			equ.(1), 0 <= m1 < D, and m0 < e(32).
 *	x * m0 = e(p0) * x0 + x1		equ.(2), 0 <= x1 < e(p0).
 *
 * Then, we have the following formula
 *
 *	x * A
 *	-----
 *	D
 *	  x * A * e(p0)
 *	= -----------
 *	  D * e(p0)
 * 	  x * (A * e(p0))
 *	= -------------
 *	  D * e(p0)
 *	  x * (D * m0 + m1)
 *	= -----------------			// by equ.(1)
 *	  D * e(p0)
 *	  x * D * m0 + x * m1
 *	= -------------------
 *	  D * e(p0)
 *	  D * (x * m0) + x * m1
 *	= ---------------------
 *	  D * e(p0)
 *	  D * (e(p0) * x0 + x1) + x * m1
 *	= ------------------------------	// by equ.(2)
 *	  D * e(p0)
 *	  D * e(p0) * x0 + D * x1 + x * m1
 *	= ------------------------------
 *	  D * e(p0)
 *		D * x1 + x * m1
 *	= x0 +	---------------			equ.(3)
 *		D * e(p0)
 *				  D * x1 + x * m1
 * So the error is Err(x; A, D) = ------------------.
 *				  D * e(p0)
 *
 * From the above, we could see that:
 *
 * 1. If A < D, then A * e(32) / D < e(32), hence, p0 could be 32.
 * 2. If p0=32, then
 *		      D * x1 + x * m1
 *	Err(x; A,D) = ---------------
 *		      D * e(32)
 *	  D * e(32) + e(32) * D
 *	< --------------------- = 2		// x1 < e(32), x < e(32) and m1 < D
 *	  D * e(32)
 *
 * 3. If A >= D, the we have the following equation:
 *
 *	A = a0 * D + a1				equ.(4), a1 < D.
 *	a1 * e(32) = D * n0 + n1		equ.(5), n0 < e(32), n1 < D.
 *	y * n0 = y0 * e(32) + y1		equ.(6), y1 < e(32).
 *
 * Then we have the following:
 *	y * A
 *	-----
 *	D
 *	  y * ((a0 * D) + a1)
 *	= -------------------
 *	  D
 *	  y * (a0 * D) + y * a1
 *	= ---------------------
 *	  D
 *		   y * a1
 *	= y * a0 + ------
 *		   D
 *			D * y1 + y * n1
 *	= y * a0 + y0 + ---------------		equ.(7)
 *			D * e(32)
 *
 * Based on the above inference, we have
 *
 * 1. Algorithm ms32 (multiply-shift-32):
 *	Prepare-Input: A, D
 *	Prepare-Output: p0, m0, m1
 *	Prepare-Step:
 *		PS1: by equ.(1), given A, D, find p0, m0, m1
 *	Input: x
 *	Output: x0
 *	Step:
 *		S1: by equ.(2), given x, find x0. The error Err(x; A, D) might be >= 2.
 *	Example1:
 *		On Mate60(charlotte platform), the syscnt frequency is 1920000, then when we want to
 *		get time, we must cast it to nanosecond, then
 *		* A = 1000000000
 *		* D = 1920000
 *		* m0 = 2184533333
 *		* p0 = 22
 *		* we have the following error
 *			* Err(1) = (1 * A / D) - ((1 * m0) >> p0) = 0
 *			* Err(7680) = 1.0
 *			* Err(1920000) = 1.0, which means there is 1 nanosecond error per second
 *			* Err(7 * 1920000) = 2.0, which is 2ns per 7s.
 *			* Err(3600 * 1920000) = 550.0, which is ~0.5us per hour.
 *			* Err(86400 * 1920000) = 13184.0, which is 13us per day.
 *			* Err(365 * 86400 * 1920000) = 4812012.0, which is ~5ms per year.
 * 2. Algorithm mams32 (multiply-add-multiply-shift-32):
 *	Prepare-Input: A, D
 *	Prepare-Output: a0, n0, n1
 *	Prepare-Step:
 *		PS1: by equ.(4), given A, D, find a0, a1
 *		PS2: by equ.(5), given a1, find n0, n1
 *	Input: y
 *	Output: y0
 *	Step:
 *		S1: by equ.(6), given y, find y0.
 *		S2: find r0 = y * a0 + y0. the error Err(x; a1, D) < 2.
 *		S3: given r1 = y * A - r0 * D, Since r1 < 2 * D, then
 *			if r1 < D, result is r1
 *			if r1 >= D, result is r1 + 1
 *	    	the result has no error.
 *
 * Note that if always Err(x) < 1, then base on the following equation, we could extend the
 * range to 64 bit without using div.
 *	x = y * e(32) + z					(10)
 *	y * A = y0 * D + y1					(11)
 *	z * A = z0 * D + z1					(12)
 *	e(32) = e0 * D + e1					(13)
 *	y1 * e1 = f0 * D + f1					(14)
 *
 *	x * A
 *	-----
 *	D
 *					   f1 + z1
 *	= y0 * e(32) + z0 + y1 * e0 + f0 + -------		where f1<D, and z1<D.
 *					   D
 */
static
void hmk_math_div_amp_init_ms32(hmk_u32_t div, hmk_u32_t amp, hmk_u32_t *mul_rp, hmk_u32_t *shr_rp)
{
	hmk_u64_t mul_tmp;
	hmk_u32_t shr_tmp = MATH_DIV_AMP_INIT_BIT;
	while (shr_tmp > 0) {
		mul_tmp = (hmk_u64_t)amp << shr_tmp;
		mul_tmp /= div;
		/* Ensure m0 < 2^32, so that x * m0 < 2^64. */
		if ((mul_tmp >> MATH_DIV_AMP_INIT_BIT) == 0) {
			break;
		}
		shr_tmp--;
	}
	*mul_rp = (hmk_u32_t)mul_tmp;
	*shr_rp = shr_tmp;
}

struct hmk_math_div_amp_s hmk_math_div_amp_init(hmk_u32_t raw_div, hmk_u32_t raw_amp)
{
	hmk_u32_t raw_gcd = hmk_math_gcd32(raw_div, raw_amp);
	hmk_u32_t div = raw_div / raw_gcd;
	hmk_u32_t amp = raw_amp / raw_gcd;

	hmk_u32_t ms32_m0 = 0;
	hmk_u32_t ms32_p0 = 0;

	hmk_u32_t mams32_a0 = 0;
	hmk_u32_t mams32_n0 = 0;

	if (div == 1) {
		ms32_m0 = amp;
		ms32_p0 = 0;

		mams32_a0 = amp;
		mams32_n0 = 0;
	} else {
		hmk_math_div_amp_init_ms32(div, amp, &ms32_m0, &ms32_p0);

		mams32_a0 = amp / div;
		hmk_u32_t mams32_a1 = amp % div;
		hmk_u32_t mams32_j = 0;
		hmk_math_div_amp_init_ms32(div, mams32_a1, &mams32_n0, &mams32_j);
		/* if mams32_j == 32 then div failed */
		HMKIT_BUG_ON(mams32_j != 32);
	}

	/* max_noof is a strict bound */
	hmk_u64_t max_noof = MATH_DIV_AMP_MAX / (hmk_u64_t)amp;

	/* max_part is an approximate bound */
	hmk_u64_t max_part = MATH_DIV_AMP_MAX;
	if (amp > div) {
		max_part = max_noof * (hmk_u64_t)div;
	}

	struct hmk_math_div_amp_s ret = {
		.raw_div = raw_div,
		.raw_amp = raw_amp,
		.raw_gcd = raw_gcd,
		.div = div,
		.amp = amp,
		.ms32_m0 = ms32_m0,
		.ms32_p0 = ms32_p0,
		.ms32_p0bit = (hmk_u32_t)((1 << (hmk_u64_t)ms32_p0) - 1),
		.mams32_a0 = mams32_a0,
		.mams32_n0 = mams32_n0,
		.max_noof = max_noof,
		.max_part = max_part,
	};
	return ret;
}

struct hmk_math_divconst_amp_s hmk_math_divconst_amp_init(hmk_u32_t raw_divconst, hmk_u32_t raw_amp)
{
	/* max_noof is a strict bound */
	hmk_u64_t max_noof = MATH_DIV_AMP_MAX / (hmk_u64_t)raw_amp;

	/* max_part is an approximate bound */
	hmk_u64_t max_part = MATH_DIV_AMP_MAX;
	if (raw_amp > raw_divconst) {
		max_part = max_noof * (hmk_u64_t)raw_divconst;
	}

	struct hmk_math_divconst_amp_s ret = {
		.raw_divconst = raw_divconst,
		.raw_amp = raw_amp,
		.max_noof = max_noof,
		.max_part = max_part,
	};
	return ret;
}

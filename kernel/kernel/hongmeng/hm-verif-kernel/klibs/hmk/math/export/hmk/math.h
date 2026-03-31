/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: math calculate
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr  1 15:33:27 2024
 */
#ifndef HMK_MATH_H
#define HMK_MATH_H

#include <hmk/math/div_amp.h>

static inline
hmk_u32_t hmk_math_gcd32(hmk_u32_t x, hmk_u32_t y)
{
	int z = x % y;
	while (z != 0) {
		x = y;
		y = z;
		z = x % y;
	}
	return(y);
}

#endif // HMK_MATH_H

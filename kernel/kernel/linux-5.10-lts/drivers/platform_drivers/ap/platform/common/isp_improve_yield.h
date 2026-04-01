/*
 * isp_improve_yield.h
 *
 * This is for isp improve_yield
 *
 * Copyright (c) 2025-2025 Huawei Technologies CO., Ltd.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */

#ifndef ISP_IMPROVE_YIELD
#define ISP_IMPROVE_YIELD
#include "improve_yield_info.h"
#define ISP_IY_NV_INFO_MAX_LENGTH 125

typedef union {
	unsigned char value;
} improve_yield_isp_fail_level;

typedef union {
	unsigned char value;
	struct {
		unsigned char fail_level : 2; /* bit[0-1] fail level */
		unsigned char reserved : 4;   /* bit[2-5] reserved */
		unsigned char pv_flag : 1;    /* bit[6] is pv flag, 1:enable 0:disable*/
		unsigned char reserved1 : 1;  /* bit[7] reserved */
	} bits;
} improve_yield_isp_nv_flag;

typedef struct {
	improve_yield_isp_fail_level fail_level;
	improve_yield_isp_nv_flag nv_flag;
} improve_yield_isp_info;



typedef union {
	unsigned char value;
} improve_yield_nv_reserved;

typedef union {
	unsigned char value;
	struct {
		unsigned char fail_level : 4; /* bit[0-3] fail level */
		unsigned char err_code : 4;   /* bit[4-7] error code */
	} bits;
} improve_yield_isp_fail_info;

typedef struct {
	improve_yield_nv_reserved reserved[14];
	improve_yield_isp_fail_info fail_info[5];
} improve_yield_nv_reserved2;
#endif

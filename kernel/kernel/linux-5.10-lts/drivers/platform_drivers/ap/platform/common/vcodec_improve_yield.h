/*
 * vcodec_improve_yield.h
 *
 * This is for vcodec improve_yield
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
 
#ifndef VCODEC_IMPROVE_YIELD
#define VCODEC_IMPROVE_YIELD

typedef struct {
    unsigned char enabale_flag;
    unsigned char pv_flag;
	unsigned char test_case_number;
} RtbIyParam;

typedef union {
	unsigned char value;
	struct {
		unsigned char reserved : 6;       /* bit[0-5] reerved */
		unsigned char pv_flag : 1;        /* bit[6] is pv flag, 1:enable 0:disable */
		unsigned char enable_flag : 1;   /* bit[7] is enabale flag, 1:enable 0:disable */
	} bits;
} improve_yield_vdec_nv_flag;

typedef union {
	unsigned char value;
} improve_yield_vdec_error_flag;

typedef union {
	unsigned char value;
} improve_yield_vdec_reserved;

typedef struct {
    improve_yield_vdec_nv_flag nv_flag;
    improve_yield_vdec_error_flag error_flag;
	improve_yield_vdec_reserved reserved;
} improve_yield_vdec_info;
#endif
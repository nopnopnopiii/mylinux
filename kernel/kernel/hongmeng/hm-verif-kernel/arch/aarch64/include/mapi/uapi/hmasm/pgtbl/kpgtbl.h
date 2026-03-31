/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024. All rights reserved.
 * Description: Define kernel pte related operations - uapi
 * Author: Huawei OS Kernel Lab
 * Create: Thu Aug 01 11:05:55 2024
 */

#ifndef A64_MAPI_UAPI_HMASM_PGTBL_KPGTBL_H
#define A64_MAPI_UAPI_HMASM_PGTBL_KPGTBL_H

#include <hmasm/types.h>

#define __PGTBLHDLR_KPGTBL_PTEV_MARK			((__u64)0xffcUL)
#define __PGTBLHDLR_KPGTBL_PTEV_MARK_UNSET		((__u64)0x3UL)
#define __pgtblhdlr_kpgtbl_ptev_set_mark(v, bits)	(((__u64)(v) | ((__u64)(bits) << 2U)) & \
							 ~(__PGTBLHDLR_KPGTBL_PTEV_MARK_UNSET))
#define __pgtblhdlr_kpgtbl_ptev_extract_mark(v)		(((__u64)(v) & __PGTBLHDLR_KPGTBL_PTEV_MARK) >> 2U)

#endif

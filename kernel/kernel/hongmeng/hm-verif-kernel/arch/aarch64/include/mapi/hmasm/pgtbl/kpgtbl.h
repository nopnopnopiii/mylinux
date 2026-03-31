/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024. All rights reserved.
 * Description: Define kernel pte related operations - mapi
 * Author: Huawei OS Kernel Lab
 * Create: Thu Aug 01 11:06:54 2024
 */

#ifndef A64_MAPI_HMASM_PGTBL_KPGTBL_H
#define A64_MAPI_HMASM_PGTBL_KPGTBL_H

#include <uapi/hmasm/pgtbl/kpgtbl.h>

#define PGTBLHDLR_KPGTBL_PTEV_MARK		__PGTBLHDLR_KPGTBL_PTEV_MARK
#define pgtblhdlr_kpgtbl_ptev_mkmark(x)		__pgtblhdlr_kpgtbl_ptev_mkmark(x)
#define pgtblhdlr_kpgtbl_ptev_extract_mark(v)	__pgtblhdlr_kpgtbl_ptev_extract_mark(v)

#endif

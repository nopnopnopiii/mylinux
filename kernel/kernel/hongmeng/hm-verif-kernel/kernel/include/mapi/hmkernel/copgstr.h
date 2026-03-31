/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024. All rights reserved.
 * Description: Kernel and sysmgr comanage page descriptor - mapi
 * Author: Huawei OS Kernel Lab
 * Create: Mon Jul 29 08:26:22 2024
 */

#ifndef MAPI_HMKERNEL_COPGSTR_H
#define MAPI_HMKERNEL_COPGSTR_H

#include <uapi/hmkernel/copgstr.h>
#include <hmkernel/compiler.h>

#define COPGSTR_STRUCT_SIZE	__COPGSTR_STRUCT_SIZE
#define COPGSTR_STRUCT_ALIGN	__COPGSTR_STRUCT_ALIGN

#define COPGSTR_SPARSE_PA_BITS	__COPGSTR_SPARSE_PA_BITS
#define COPGSTR_TWOLVS_PA_BITS	__COPGSTR_TWOLVS_PA_BITS

struct copgstr_s {
	union {
		struct __copgstr_s __padding;
		struct {
			vatomic32_t flags;
			vatomic32_t __padding_flags;
			vatomic32_t refcnt;
			vatomic32_t mapcnt;
			u8 __padding[COPGSTR_STRUCT_SIZE -
					sizeof(vatomic32_t) -
					sizeof(vatomic32_t) -
					sizeof(vatomic32_t) -
					sizeof(vatomic32_t)];
		} page;
	} u;
} __aligned(COPGSTR_STRUCT_ALIGN);


struct copgstrpg_s {
	struct copgstr_s copgstr_array[PAGE_SIZE / COPGSTR_STRUCT_SIZE];
} __aligned(PAGE_SIZE);

#define COPGSTR_TWOLVS_TBLENT_MARK		__COPGSTR_TWOLVS_TBLENT_MARK
#define COPGSTR_TWOLVS_TBLENT_NOASSIGNED	__COPGSTR_TWOLVS_TBLENT_NOASSIGNED
#define COPGSTR_TWOLVS_TBLENT_NOMEM		__COPGSTR_TWOLVS_TBLENT_NOMEM

struct copgstr_twolvs_tblent_s {
	union {
		u64 copgstrpg_pa;
		vatomic64_t copgstrpg_pa_atomic;
	} u;
};

struct copgstr_twolvs_tblpg_s {
	struct copgstr_twolvs_tblent_s entries[PAGE_SIZE / sizeof(struct copgstr_twolvs_tblent_s)];
} __aligned(PAGE_SIZE);

#define COPGSTR_REFCNT_DENY_RECLAIM_REFCNT	__COPGSTR_REFCNT_DENY_RECLAIM_REFCNT
#define COPGSTR_TYPE_MASK			__COPGSTR_TYPE_MASK
#define COPGSTR_TYPE_ANON			__COPGSTR_TYPE_ANON
#define COPGSTR_TYPE_FILE			__COPGSTR_TYPE_FILE

#endif

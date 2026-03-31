/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024. All rights reserved.
 * Description: Kernel and sysmgr comanage page descriptor
 * Author: Huawei OS Kernel Lab
 * Create: Mon Jul 29 08:17:00 2024
 */

#ifndef MAPI_UAPI_HMKERNEL_COPGSTR_H
#define MAPI_UAPI_HMKERNEL_COPGSTR_H

#include <hmasm/page.h>
#include <hmkernel/types.h>
#include <hmkernel/compiler.h>
#include <hmkernel/copgstr_base.h>

#ifndef __uatomic64
# ifndef __KERNEL__
struct __ctrlmem_copgstr_uatomic64_s {
	__u64 donttouch;
};
struct __ctrlmem_copgstr_uatomic32_s {
	__u32 donttouch;
};
typedef struct __ctrlmem_copgstr_uatomic64_s __ctrlmem_copgstr_uatomic64_t;
typedef struct __ctrlmem_copgstr_uatomic32_s __ctrlmem_copgstr_uatomic32_t;
#  define __uatomic64 __ctrlmem_copgstr_uatomic64_t
#  define __uatomic32 __ctrlmem_copgstr_uatomic32_t
# else
#  include <lib/atomic.h>
#  define __uatomic64 vatomic64_t
#  define __uatomic32 vatomic32_t
# endif
#endif

struct __copgstr_s {
	union {
		__uatomic32 flags;
		__uatomic32 __padding_flags;
		__uatomic32 refcnt;
		__uatomic32 mapcnt;
		struct {
			__u8 __padding[__COPGSTR_STRUCT_SIZE -
					sizeof(__uatomic32) -
					sizeof(__uatomic32) -
					sizeof(__uatomic32) -
					sizeof(__uatomic32)];
		} __padding;
	};
} __aligned(__COPGSTR_STRUCT_ALIGN);

struct __copgstrpg_s {
	struct __copgstr_s copgstr_array[__PAGE_SIZE / __COPGSTR_STRUCT_SIZE];
} __aligned(__PAGE_SIZE);

#define __COPGSTR_TWOLVS_TBLENT_MARK		0xfff
#define __COPGSTR_TWOLVS_TBLENT_NOASSIGNED	0x1
#define __COPGSTR_TWOLVS_TBLENT_NOMEM		0x2

struct __copgstr_twolvs_tblent_s {
	__u64 copgstrpg_pa;
};

struct __copgstr_twolvs_tblpg_s {
	struct __copgstr_twolvs_tblent_s entries[__PAGE_SIZE /
						  sizeof(struct __copgstr_twolvs_tblent_s)];
} __aligned(__PAGE_SIZE);

#define __COPGSTR_REFCNT_DENY_RECLAIM_REFCNT	1024
#define __COPGSTR_TYPE_MASK			0xf
#define __COPGSTR_TYPE_ANON			2
#define __COPGSTR_TYPE_FILE			3

#endif

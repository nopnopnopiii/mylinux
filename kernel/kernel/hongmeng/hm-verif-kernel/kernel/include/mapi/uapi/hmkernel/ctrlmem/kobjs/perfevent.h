/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: UAPI of internal structure of kobj vspace
 * Author: Huawei OS Kernel Lab
 * Create: Wed Jan 08 10:28:25 2025
 */

#ifndef MAPI_UAPI_HMKERNEL_CTRLMEM_KOBJS_PERFEVENT_H
#define MAPI_UAPI_HMKERNEL_CTRLMEM_KOBJS_PERFEVENT_H

#include <hmkernel/types.h>
#include <hmkernel/ctrlmem/kobjs/syspa.h>

#define __CTRLMEM_KOBJ_PERFEVENT_SIZE	32UL

struct __ctrlmem_kobj_perfevent_s {
	union {
		struct {
			__u64 page_pa;
			__u32 kobj_refcnt;
			__u64 ctx_cref;
		};
		__u8 padding[__CTRLMEM_KOBJ_PERFEVENT_SIZE];
	};
};

#endif

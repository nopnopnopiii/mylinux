/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: UAPI of internal structure of kobj vspace
 * Author: Huawei OS Kernel Lab
 * Create: Wed Jan 08 10:28:25 2025
 */

#ifndef HMKERNEL_CTRLMEM_KOBJS_PERFEVENT_H
#define HMKERNEL_CTRLMEM_KOBJS_PERFEVENT_H

#include <mapi/hmkernel/ctrlmem/kobjs/perfevent.h>
#include <hmkernel/types.h>

struct ctrlmem_kobj_perfevent_s {
	union {
		struct {
			u64 page_pa;
			vatomic32_t kobj_refcnt;
			cref_t ctx_cref;
		};
		unsigned char padding[__CTRLMEM_KOBJ_PERFEVENT_SIZE];
	};
};

#endif

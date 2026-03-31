/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024. All rights reserved.
 * Description: kvspace in uapi
 * Author: Huawei OS Kernel Lab
 * Create: Thu Aug 01 11:01:05 2024
 */

#ifndef MAPI_UAPI_HMKERNEL_MM_KVSPACE_H
#define MAPI_UAPI_HMKERNEL_MM_KVSPACE_H

#include <hmasm/pgtbl/kpgtbl.h>

/*
 * When ptev is COPGSTR, page part of ptev is physical
 * memory expected to be filled into this slot.
 */
#define __KPGTBL_PTEV_MARK_COPGSTR	1UL

#endif

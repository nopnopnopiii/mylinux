/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024. All rights reserved.
 * Description: Kernel and sysmgr comanage page descriptor
 * Author: Huawei OS Kernel Lab
 * Create: Mon Jul 29 08:17:00 2024
 */

#ifndef MAPI_UAPI_HMKERNEL_COPGSTR_BASE_H
#define MAPI_UAPI_HMKERNEL_COPGSTR_BASE_H

#define __COPGSTR_STRUCT_SIZE	64U
#define __COPGSTR_STRUCT_ALIGN	__COPGSTR_STRUCT_SIZE

/*
 * Should be same as ARCH_PA_BITS, which is configurable but usually
 * set as 40 (1T), which means all physical address should less than
 * than 1 << 40. If it doesn't held, sparse setting is not possible.
 */
#define __COPGSTR_SPARSE_PA_BITS	40
#define __COPGSTR_TWOLVS_PA_BITS	48

#endif

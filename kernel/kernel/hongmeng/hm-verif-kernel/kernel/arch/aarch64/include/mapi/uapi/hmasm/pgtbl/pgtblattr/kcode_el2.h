/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Page table attribute for EL2 kcode
 * Author: Huawei OS Kernel Lab
 * Created: Tue Apri 1 20:00:13 2025
 */

#ifndef AARCH64_MAPI_UAPI_ASM_PGTBL_PGTBLATTR_KCODE_EL2_H
#define AARCH64_MAPI_UAPI_ASM_PGTBL_PGTBLATTR_KCODE_EL2_H

#include <hmasm/pgtbl/pgtblattr.h>
/*
 * Set AP21 to 2 to make it readonly at privilege exception level.
 * See table D5-33 (Stage 1 access permissions for instruction execution for
 * a translation regime that applies to EL0 and a higher Exception level) in ARM64 manual,
 * when XN = 0, AP21 = 2, access permission is RX in EL2. the PXN in EL2 is reserved.
 */
#define __A64_PGTBLATTR_KCODE_EL2_BLK1G (__PGTBLATTR_A64BLK1G(0, 0, 0, 0, 0, 0, 0, 0, 1, \
					 __PGTBLATTR_A64LOWERBLKATTR_SH_INNER_SHAREABLE, 2, 0, \
					 __PGTBLATTR_A64LOWERBLKATTR_ATTRIDX_NORMAL, 0))
#define __A64_PGTBLATTR_KCODE_EL2_BLK2M (__PGTBLATTR_A64BLK2M(0, 0, 0, 0, 0, 0, 0, 0, 1, \
					 __PGTBLATTR_A64LOWERBLKATTR_SH_INNER_SHAREABLE, 2, 0, \
					 __PGTBLATTR_A64LOWERBLKATTR_ATTRIDX_NORMAL, 0))
#define __A64_PGTBLATTR_KCODE_EL2_PAGE4K (__PGTBLATTR_A64PAGE4K(0, 0, 0, 0, 0, 0, 0, 1, \
					 __PGTBLATTR_A64LOWERBLKATTR_SH_INNER_SHAREABLE, 2, 0, \
					 __PGTBLATTR_A64LOWERBLKATTR_ATTRIDX_NORMAL, 0))

#endif

#ifndef __PGTBLATTR_MODEL
#define __PGTBLATTR_MODEL(name)
#endif

__PGTBLATTR_MODEL(KCODE_EL2)

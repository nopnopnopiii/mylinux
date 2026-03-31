/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Page table attribute for EL2 kcode
 * Author: Huawei OS Kernel Lab
 * Created: Tue Apri 1 20:00:13 2025
 */

#ifndef AARCH64_MAPI_ASM_PGTBL_PGTBLATTR_KCODE_EL2_H
#define AARCH64_MAPI_ASM_PGTBL_PGTBLATTR_KCODE_EL2_H

#include <uapi/hmasm/pgtbl/pgtblattr/kcode_el2.h>

#define A64_PGATTR_KCODE_EL2_MAPPING A64_PGTBLATTR ( \
	__PGTBLHDLR_HLATTR_A64_SETTING_KERNEL, \
	__PGTBLATTR_DEFAULT_A64TTBRREG, \
	__PGTBLATTR_DEFAULT_A64TBL512G, \
	__PGTBLATTR_DEFAULT_A64TBL1G, \
	__PGTBLATTR_DEFAULT_A64TBL2M, \
	__A64_PGTBLATTR_KCODE_EL2_BLK1G, \
	__A64_PGTBLATTR_KCODE_EL2_BLK2M, \
	__A64_PGTBLATTR_KCODE_EL2_PAGE4K)

#define PGATTR_KCODE_EL2_MAPPING { \
	.a = A64_PGATTR_KCODE_EL2_MAPPING \
}

#endif

#include <uapi/hmasm/pgtbl/pgtblattr/kcode_el2.h>

#ifndef __PGTBLATTR_MODEL_PROPERTY
#define __PGTBLATTR_MODEL_PROPERTY(name, stage2, kread, kwrite, kexec, uread, uwrite, uexec, device)
#endif

/* property format:        (model, stage2, kread, kwrite, kexec, uread, uwrite, uexec, device) */
__PGTBLATTR_MODEL_PROPERTY(KCODE_EL2, false, true, false, true, true, false, true, false)

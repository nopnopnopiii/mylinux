/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024. All rights reserved.
 * Description: kvspace related code in sysmgr
 * Author: Huawei OS Kernel Lab
 * Create: Fri Aug 02 06:27:44 2024
 */

#ifndef INTAPI_CTRLMEM_KVSPACE_H
#define INTAPI_CTRLMEM_KVSPACE_H

#include <pgtbl/pgtable.h>
#include <hmasm/memory.h>

void kvspace_init(void);

/*
 * Return value: When return NULL, there is no pte for this kva.
 * When return not NULL, return value points to corresponding PTE.
 * In this case, *p_valid_pa is set.
 *   If *pte is a valid pte entry, *p_valid_pa points to the page it pointing.
 *   If *pte is not a valid pte entry, *p_valid_pa is set to __PADDR_T_MAX.
 */
__pgtblhdlr_rawfmt_base_t *kvspace_kva_to_kpte(__vaddr_t kva, __paddr_t *p_valid_pa);

#endif

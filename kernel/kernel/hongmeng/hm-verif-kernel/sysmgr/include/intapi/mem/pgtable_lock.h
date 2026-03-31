/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Pagetable lock api
 * Author: Huawei OS Kernel Lab
 * Create: Thu Apr 24 12:53:08 2025
 */

#ifndef __SYSMGR_INTAPI_MEM_PGTABLE_LOCK_H__
#define __SYSMGR_INTAPI_MEM_PGTABLE_LOCK_H__

void pgtable_lock_disable(void);
void pgtable_lock_enable(void);

#endif /* __SYSMGR_INTAPI_MEM_PGTABLE_LOCK_H__ */

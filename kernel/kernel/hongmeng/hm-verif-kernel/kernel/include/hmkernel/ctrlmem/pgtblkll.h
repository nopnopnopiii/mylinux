/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024. All rights reserved.
 * Description: pgtblkll ctrl memory - for kernel vspace operation
 * Author: Huawei OS Kernel Lab
 * Create: Tue Aug 06 12:55:38 2024
 */

#ifndef HMKERNEL_CTRLMEM_PGTBLKLL_H
#define HMKERNEL_CTRLMEM_PGTBLKLL_H

#include <mapi/hmkernel/ctrlmem/pgtblkll.h>
#include <hmkernel/ctrlmem/syscall.h>
#include <hmkernel/ctrlmem/syscall/dispatch.h>

#define CTRLMEM_SYSCALL_PGTBLKLL_VAL_OP_MASK		__CTRLMEM_SYSCALL_PGTBLKLL_VAL_OP_MASK
#define CTRLMEM_SYSCALL_PGTBLKLL_VAL_OP_COPGSTR		__CTRLMEM_SYSCALL_PGTBLKLL_VAL_OP_COPGSTR

extern long ctrlmem_pgtblkll_dispatch_write(const struct ctrlmem_write_callinfo_s *callinfo,
					    struct ctrlmem_dispatch_ap_s *aps);

#endif

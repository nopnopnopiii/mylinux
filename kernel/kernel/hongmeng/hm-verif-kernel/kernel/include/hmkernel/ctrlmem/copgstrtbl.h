/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024. All rights reserved.
 * Description: copgstrtbl ctrl - kernel
 * Author: Huawei OS Kernel Lab
 * Create: Wed Aug 07 07:16:33 2024
 */

#ifndef HMKERNEL_CTRLMEM_COPGSTRTBL_H
#define HMKERNEL_CTRLMEM_COPGSTRTBL_H

#include <mapi/hmkernel/ctrlmem/copgstrtbl.h>
#include <hmkernel/ctrlmem/syscall/dispatch.h>

#define CTRLMEM_SYSCALL_COPGSTRTBL_VAL_OP_MASK			__CTRLMEM_SYSCALL_COPGSTRTBL_VAL_OP_MASK
#define CTRLMEM_SYSCALL_COPGSTRTBL_VAL_OP_REGISTER		__CTRLMEM_SYSCALL_COPGSTRTBL_VAL_OP_REGISTER
#define CTRLMEM_SYSCALL_COPGSTRTBL_VAL_OP_UNREGISTER		__CTRLMEM_SYSCALL_COPGSTRTBL_VAL_OP_UNREGISTER

extern long ctrlmem_copgstrtbl_dispatch_write(const struct ctrlmem_write_callinfo_s *callinfo,
					      struct ctrlmem_dispatch_ap_s *aps);

#endif

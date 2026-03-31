/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: unwind functions
 * Author: Huawei OS Kernel Lab
 * Create: Tue May 20 09:57:03 2025
 */

#ifndef ULIBS_LIBHMUNWIND_BT_H
#define ULIBS_LIBHMUNWIND_BT_H

#include <stdint.h>
#include <libhmelf/symbol.h>
#include <hmasm/registers.h>
#include <hmkernel/errno.h>

unsigned long hm_unwind_out_of_block_text(void);
#endif

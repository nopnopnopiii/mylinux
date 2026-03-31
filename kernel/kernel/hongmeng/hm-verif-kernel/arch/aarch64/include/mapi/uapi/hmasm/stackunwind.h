/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: unwind functions
 * Author: Huawei OS Kernel Lab
 * Create: Tue May 20 09:57:03 2025
 */

#ifndef ARCH_AARCH64_ASM_LIBHMUNWIND_BT_H
#define ARCH_AARCH64_ASM_LIBHMUNWIND_BT_H

#include <lib/unwind/unwind.h>

extern void arch_unwind_stack(struct stack_frame_s *frame);
extern struct stack_frame_s arch_stack_current_frame(void);
#endif

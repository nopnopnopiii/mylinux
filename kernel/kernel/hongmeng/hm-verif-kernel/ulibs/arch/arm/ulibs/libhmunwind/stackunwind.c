/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: unwind functions
 * Author: Huawei OS Kernel Lab
 * Create: Tue May 20 09:57:03 2025
 */
#include <hmasm/arch_insn.h>
#include <hmasm/registers.h>
#include <hmkernel/compiler.h>
#include <hmkernel/errno.h>
#include <libhmelf/symbol.h>
#include <hmasm/stackunwind.h>
#include <libstrict/strict.h>

struct stack_frame_s arch_stack_current_frame(void)
{
	struct stack_frame_s frame = {0};
	return frame;
}

void arch_unwind_stack(const struct stack_frame_s *frame)
{
	UNUSED(frame);
}

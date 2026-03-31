/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: unwind functions
 * Author: Huawei OS Kernel Lab
 * Create: Tue May 20 09:57:03 2025
 */
#include <stdint.h>
#include <hmasm/arch_insn.h>
#include <hmasm/registers.h>
#include <hmkernel/compiler.h>
#include <hmkernel/errno.h>
#include <libhmelf/symbol.h>
#include <hmasm/stackunwind.h>
#include <lib/pac.h>

struct stack_frame_s arch_stack_current_frame(void)
{
	struct stack_frame_s frame = {0};
	asm volatile ("mov %0, x29" : "=r"(frame.fp));
	return frame;
}

void arch_unwind_stack(struct stack_frame_s *frame)
{
	uintptr_t lr = 0U;
	uintptr_t fp = 0U;

	lr = *(uintptr_t *)(frame->fp + sizeof(uintptr_t));
	fp = *(uintptr_t *)(frame->fp);

#ifdef CONFIG_PAC
	/* lr in stack is pac signed */
	lr = pa_inst_xpaci(lr);
#endif

	frame->pc = lr;
	frame->fp = fp;
}

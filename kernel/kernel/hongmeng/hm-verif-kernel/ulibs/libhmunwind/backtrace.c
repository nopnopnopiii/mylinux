/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: unwind functions
 * Author: Huawei OS Kernel Lab
 * Create: Tue May 20 09:57:03 2025
 */
#include <stdint.h>
#include <hmasm/arch_insn.h>
#include <hmkernel/compiler.h>
#include <hmkernel/errno.h>
#include <libhmunwind/backtrace.h>
#include <libhmelf/symbol.h>
#include <hmasm/stackunwind.h>
#include <libhwsecurec/securec.h>

extern char __start_block_text[], __stop_block_text[];

static __maybe_unused bool is_out_of_block_text(unsigned long addr)
{
       return (addr < (unsigned long)__start_block_text) || (addr > (unsigned long)__stop_block_text);
}

#define MAX_DEPTH 15
/* unwind to calling position not in block_text section
 * to get useful block reason */
__section(block_text) unsigned long hm_unwind_out_of_block_text(void)
{
	int idx = 0;
	unsigned long pc = ptr_to_ulong(__builtin_return_address(0U));
	struct stack_frame_s fm = arch_stack_current_frame();

	while ((fm.fp != 0UL) && (idx < MAX_DEPTH)) {
		arch_unwind_stack(&fm);
		if (is_out_of_block_text(fm.pc)) {
			break;
		}
		idx++;
	}

	if (fm.pc != 0UL) {
		pc = fm.pc - ARCH_INSN_SIZE;
	}

	return pc;
}

/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Definition for stack unwind
 * Author: Huawei OS Kernel Lab
 * Create: Wed Feb 19 11:58:46 2025
 */

#ifndef KLIBS_UNWIND_UNWIND_UNWIND_H
#define KLIBS_UNWIND_UNWIND_UNWIND_H

#include <hmasm/types.h>

struct stack_frame_s {
	__uptr_t fp;
	__uptr_t pc;
	__uptr_t lr;
};

struct unwind_mem_range_s {
	__uptr_t start;
	__uptr_t end;
};

#define UNWIND_FRAME_EMPTY {.fp = 0, .pc = 0, .lr = 0}
#define unwind_frame_is_empty(frame) (((frame) == NULL) || \
		(((frame)->fp == 0) && ((frame)->pc == 0)))
#define unwind_frame_build(__fp, __pc, __lr) {.fp = (__fp), .pc = (__pc), .lr = (__lr)}

#endif

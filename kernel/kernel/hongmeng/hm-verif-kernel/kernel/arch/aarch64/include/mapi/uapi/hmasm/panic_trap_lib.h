/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024. All rights reserved.
 * Description: arch trap implementation
 * Author: Huawei OS Kernel Lab
 * Create: Oct 25 09:00:20 2024
 */
#ifndef AARCH64_ULIBS_ASM_PANIC_TRAP_H
#define AARCH64_ULIBS_ASM_PANIC_TRAP_H

#include <hmasm/debug.h>
#include "kern_syscall.h"

static inline void arch_panic_trap_preproc(void)
{
	/* do nothing for early stage panic or llt */
#if (!defined(__EARLY__)) && (!defined(__HOST_LLT__)) && \
    (!defined(__HMVIRT__)) && (!defined(__PARTITIONER__)) && (!defined(__ELFLOADER_NG__))
	__asm__ volatile("svc %[svc_num]\n" : : [svc_num]"i"(__FAST_SYSCALL_PANIC_DUMP) : "memory");
#endif
}

#endif

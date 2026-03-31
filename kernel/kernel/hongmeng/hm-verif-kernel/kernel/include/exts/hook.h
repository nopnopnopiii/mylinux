/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Hooks for 
 * Author: Huawei OS Kernel Lab
 * Create: Tue May 27 21:24:26 2025
 */
#ifndef KERNEL_EXTS_HOOK_H
#define KERNEL_EXTS_HOOK_H

#include <hmasm/bootargs.h>
#include <hmkernel/types.h>
#include <hmkernel/lite_hook.h>

__HM_LITE_HOOK_DECLARE(CONFIG_HM_LITE_HOOK,
		       register_nodeinfo, const u64 *, NULL,
		       __HM_LITE_HOOK_PROTO(void),
		       __HM_LITE_HOOK_ARGS())

__HM_LITE_HOOK_DECLARE(CONFIG_HM_LITE_HOOK,
		       size_of_nodeinfo, size_t, 0,
		       __HM_LITE_HOOK_PROTO(void),
		       __HM_LITE_HOOK_ARGS())

#endif /* !KERNEL_EXTS_HOOK_H */

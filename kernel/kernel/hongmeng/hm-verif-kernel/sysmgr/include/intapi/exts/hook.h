/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: exts hooks
 * Author: Huawei OS Kernel Lab
 * Create: Sat May 24 17:30:33 2025
 */

#ifndef SYSMGR_INTAPI_EXTS_HOOK_H
#define SYSMGR_INTAPI_EXTS_HOOK_H

#include <hmkernel/lite_hook.h>

__HM_LITE_HOOK_DECLARE(CONFIG_HM_LITE_HOOK,
		       max_node_num, uint32_t, 1,
		       __HM_LITE_HOOK_PROTO(void),
		       __HM_LITE_HOOK_ARGS())

__HM_LITE_HOOK_DECLARE(CONFIG_HM_LITE_HOOK,
		       reclaim_policy_assigned_node, uint32_t, 0,
		       __HM_LITE_HOOK_PROTO(void),
		       __HM_LITE_HOOK_ARGS())

__HM_LITE_HOOK_DECLARE(CONFIG_HM_LITE_HOOK,
		       vendor_migrate_info_read, int, E_HM_OK,
		       __HM_LITE_HOOK_PROTO(char *data, size_t data_len),
		       __HM_LITE_HOOK_ARGS(data, data_len))

__HM_LITE_HOOK_DECLARE(CONFIG_HM_LITE_HOOK,
		       ddr_intr_handler, int, E_HM_NOSYS,
		       __HM_LITE_HOOK_PROTO(unsigned int flow_type, unsigned int ch),
		       __HM_LITE_HOOK_ARGS(flow_type, ch))
#endif /* !SYSMGR_INTAPI_EXTS_HOOK_H */

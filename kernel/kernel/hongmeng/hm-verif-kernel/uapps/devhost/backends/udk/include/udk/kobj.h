/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Support HongMeng ctrlmem kobj APIs
 * Author: Huawei OS Kernel Lab
 * Create: Mon Feb 10 16:53:45 2025
 */

#ifndef UDK_PLUGINS_UDMI_KOBJ_H
#define UDK_PLUGINS_UDMI_KOBJ_H

#include <hmkernel/ctrlmem/kobjs/polllist.h>

struct udk_ctrlmem_page_grant_info {
	uint64_t fsmgr_shm_key;
};

struct __ctrlmem_kobj_polllist_s *udk_ctrlmem_spawn_polllist(unsigned long file,
					__u32 listener_cnt, unsigned long *offset,
					struct udk_ctrlmem_page_grant_info *grant_info);
int udk_ctrlmem_kobj_destroy(void *kobj);

#endif /* UDK_PLUGINS_UDMI_KOBJ_H */

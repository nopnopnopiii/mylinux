/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: header for ro_seal
 * Author: Huawei
 * Create: Mon Mar 31 07:27:40 2025
 */
#ifndef SYSMGR_MEM_RO_SEAL_H
#define SYSMGR_MEM_RO_SEAL_H

/* ro mem protect options */
#define RO_SEAL_SET_RANGE			0
#define RO_SEAL_SET_ENFORCE 		1
#define RO_SEAL_SET_PERMISSIVE		2

/* for debug purpose */
#ifndef CONFIG_RO_SEAL_ENFORCE
void ro_seal_set_enforce(void);
void ro_seal_set_permissive(void);
#else
static inline void ro_seal_set_enforce(void)
{}

static inline void ro_seal_set_permissive(void)
{}
#endif

#ifdef CONFIG_SUPPORT_RO_SEAL
int ro_seal_set_range(struct vspace_s *vspace, uintptr_t start, size_t len);
#else
static inline int ro_seal_set_range(struct vspace_s *vspace, uintptr_t start, size_t len)
{
	UNUSED(vspace, start, len);
	return E_HM_OK;
}
#endif

#endif

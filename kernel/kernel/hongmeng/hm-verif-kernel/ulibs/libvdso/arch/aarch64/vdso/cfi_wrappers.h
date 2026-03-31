/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Author: Huawei OS Kernel Lab
 * Create: Mon May 19 09:49:33 2025
 */
#ifndef VDSO_CFI_WRAPPERS_H
#define VDSO_CFI_WRAPPERS_H
#include <hmkernel/mm/udata.h>

int safe_copy(void *dest, void *src, size_t len);
int safe_copy_align(void *dest, void *src, size_t len);
int safe_copy_nopf(void *dest, void *src, size_t len);

struct kshare_udata_s *vdso_get_data(void);

#endif
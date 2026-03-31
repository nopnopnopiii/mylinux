/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Author: Huawei OS Kernel Lab
 * Create: Mon May 19 09:49:33 2025
 */

#include <time.h>
#include <stddef.h>
#include <sys/time.h>
#include <hmkernel/mm/udata.h>
#include "cfi_wrappers.h"

/* Note: asm functions need be wrappered by C if it is used out of vdso when clang cfi is enabled */
int __safe_copy(void *dest, void *src, size_t len);
int safe_copy(void *dest, void *src, size_t len)
{
	return __safe_copy(dest, src, len);
}

int __safe_copy_align(void *dest, void *src, size_t len);
int safe_copy_align(void *dest, void *src, size_t len)
{
	return __safe_copy_align(dest, src, len);
}

int __safe_copy_nopf(void *dest, void *src, size_t len);
int safe_copy_nopf(void *dest, void *src, size_t len)
{
	return __safe_copy_nopf(dest, src, len);
}

struct kshare_udata_s *__vdso_get_data(void);
struct kshare_udata_s *vdso_get_data(void)
{
	return __vdso_get_data();
}

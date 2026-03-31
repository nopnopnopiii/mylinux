/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Interface of lperf used internally
 * Author: Huawei OS Kernel Lab
 * Create: Sat Mar 22 10:07:10 2025
 */
#ifndef SYSMGR_INTAPI_INSPECTOR_HMPERF_NG_LPERF_H
#define SYSMGR_INTAPI_INSPECTOR_HMPERF_NG_LPERF_H

#include <hongmeng/errno.h>
#include <hongmeng/types.h>

#ifdef CONFIG_LIGHT_PERF
int sysmgr_lperf_open(__u32 cnode_idx, uintptr_t file_ptr, void **ret_ctx);
int sysmgr_lperf_close(void *ctx);
int sysmgr_lperf_ioctl(void *ctx, unsigned int cmd, unsigned long arg);
int sysmgr_lperf_set_fdconfig(void *ctx, struct sysarg_fdtable_fd_install *config);
#else
static inline int sysmgr_lperf_open(__maybe_unused __u32 cnode_idx, __maybe_unused uintptr_t file_ptr,
				    __maybe_unused void **ret_ctx)
{
	return E_HM_NOSYS;
}
static inline int sysmgr_lperf_close(__maybe_unused void *ctx)
{
	return E_HM_NOSYS;
}
static inline int sysmgr_lperf_ioctl(__maybe_unused void *ctx,
				     __maybe_unused unsigned int cmd, __maybe_unused unsigned long arg)
{
	return E_HM_NOSYS;
}
static inline int sysmgr_lperf_set_fdconfig(__maybe_unused void *ctx,
				 	    __maybe_unused struct sysarg_fdtable_fd_install *config)
{
	return E_HM_NOSYS;
}
#endif

#endif

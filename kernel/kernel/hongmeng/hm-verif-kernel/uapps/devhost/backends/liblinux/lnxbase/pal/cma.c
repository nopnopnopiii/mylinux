/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description: CMA pal APIs
 * Author: Huawei OS Kernel Lab
 * Create: Wed Sep 21 21:22:27 2022
 */
#include <liblinux/pal.h>

#include <hongmeng/errno.h>
#include <hongmeng/types.h>
#include <hongmeng/syscall.h>
#include <libmem/flags.h>
#include <libmem/utils.h>
#include <libhmsrv_sys/hm_mem.h>
#include <libsysif/sysmgr/api.h>
#include <libhwsecurec/securec.h>

#include <devhost/cma.h>
#include <devhost/log.h>
#include <devhost/memory.h>
#include "../../../../devhost_backend.h"

int liblinux_pal_cma_area_init(unsigned long paddr, unsigned long vaddr, unsigned long size,
			       unsigned int cma_id, const char *name)
{
	UNUSED(vaddr, size);
	int ret;
	struct __actvret_hmcall_mem_cma_id_fetch fetch_ret;

	if (name == NULL) {
		return -EINVAL;
	}

	mem_zero_s(fetch_ret);
	ret = actvcall_hmcall_mem_cma_id_fetch(paddr, (void *)name, strlen(name) + 1U,
					       &fetch_ret);
	if ((ret < 0) || (fetch_ret.cma_id != cma_id))
		dh_panic("liblinux fetch cma_id%u failed, fetch_id=%u ret=%s\n",
			 cma_id, fetch_ret.cma_id, hmstrerror(ret));

	return 0;
}

int liblinux_pal_cma_alloc(unsigned int cma_id, unsigned long size, unsigned int align_order,
			   unsigned long *paddr)
{
	int ret;
	void *vaddr;
	struct __actvret_hmcall_mem_cma_alloc actv_ret;

	mem_zero_s(actv_ret);
	ret = actvcall_hmcall_mem_cma_alloc(cma_id, size, align_order, &actv_ret);
	if (ret < 0) {
		dh_error("liblinux cma alloc failed, ret=%s\n", hmstrerror(ret));
		return -hmerrno2posix(ret);
	}
	*paddr = actv_ret.paddr;
	vaddr = devhost_backend_prepare_map(*paddr, size);
	if ((vaddr == NULL) || (vaddr == MAP_FAILED)) {
		dh_error("liblinux cma prepare map failed\n");
		(void)actvcall_hmcall_mem_cma_free(cma_id, *paddr, size);
		return -EINVAL;
	}

	return 0;
}

int liblinux_pal_cma_release(unsigned int cma_id, unsigned long vaddr,
			     unsigned long paddr, unsigned long size)
{
	int ret;

	devhost_backend_prepare_unmap((void *)vaddr, size);
	ret = actvcall_hmcall_mem_cma_free(cma_id, paddr, size);
	if (ret < 0) {
		dh_error("liblinux cma free failed, ret=%s\n", hmstrerror(ret));
		return -hmerrno2posix(ret);
	}
	return 0;
}

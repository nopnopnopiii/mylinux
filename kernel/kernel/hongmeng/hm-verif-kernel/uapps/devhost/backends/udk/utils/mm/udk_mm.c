/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2019-2022. All rights reserved.
 * Description: Memory manager interfaces of UDK
 * Author: Huawei OS Kernel Lab
 * Create: Wed Jul 03 09:35:13 2019
 */
#include <udk/mm.h>
#include <udk/iolib.h>

#include <limits.h>

#include <libmem/umem.h>
#include <libmem/utils.h>
#include <libalgo/rbtree.h>
#include <hongmeng/errno.h>
#include <hongmeng/types.h>
#include <hmkernel/mm/pgtable.h>
#include <libhmsrv_sys/hm_mem.h>
#include <libhmsrv_sys/hm_ashm.h>
#include <libhwsecurec/securec.h>
#include <libsysif/sysmgr/api.h>
#include <libdevhost/mm.h>

#include <devhost/memory.h>

#include <udk/log.h>
#include <udk/cache.h>
#include <udk/mutex.h>
#include <udk/bitops.h>
#include <udk/rwlock.h>
#include <udk/mempool.h>
#include <udk/mm_fusion.h>
#include <udk/dfx.h>
#include <internal/init.h>

#ifdef UDK_FUSION
#include <intapi/mem/paf.h>
#include <intapi/mem/sysmem.h>
raw_static_assert(UDK_PAF_CTX_DEV == PAF_CTX_DEV, sysmgr_PAF_CTX_DEV_NOTEQUAL_UDK_PAF_CTX_DEV);
raw_static_assert(UDK_PAF_NO_FAIL == PAF_NO_FAIL, sysmgr_PAF_NO_FAIL_NOTEQUAL_UDK_PAF_NO_FAIL);
raw_static_assert(UDK_PAF_NO_IO == PAF_NO_IO, sysmgr_PAF_NO_IO_NOTEQUAL_UDK_PAF_NO_IO);
#endif

int udk_copy_from_caller(void *dst, const void *src, unsigned long n)
{
	int ret;

	if (dst == NULL) {
		return -EINVAL;
	}
	mem_zero_b(dst, (size_t)n);

	ret = hm_copy_from_caller(dst, src, n);
	if (ret < 0) {
		udk_error("copy from caller failed, err=%s\n", hmstrerror(ret));
	}

	return -hmerrno2posix(ret);
}

int udk_copy_to_caller(void *dst, const void *src, unsigned long n)
{
	int ret;

	ret = hm_copy_to_caller(dst, src, n);
	if (ret < 0) {
		udk_error("copy to caller failed, err=%s\n", hmstrerror(ret));
	}

	return -hmerrno2posix(ret);
}

int udk_copy_from_user(void *dst, const void *src, unsigned long n)
{
	/*
	 * We have to touch the pages in dst to populate physical pages first,
	 * because kernel do not support page fault during hm_actv_read_xact_vm
	 * in current implementation. Remove this after page fault is supported
	 * in hm_actv_read_xact_vm.
	 */
	int ret;

	if (dst == NULL) {
		return -EINVAL;
	}
	mem_zero_b(dst, (size_t)n);

	ret = hm_copy_from_user(dst, src, n);
	if (ret < 0) {
		udk_error("copy from user failed, err=%s\n", hmstrerror(ret));
	}

	return -hmerrno2posix(ret);
}

int udk_copy_to_user(void *dst, const void *src, unsigned long n)
{
	int ret;

	ret = hm_copy_to_user(dst, src, n);
	if (ret < 0) {
		udk_error("copy to user failed, err=%s\n", hmstrerror(ret));
	}

	return -hmerrno2posix(ret);
}

void *__udk_malloc_ex(size_t size, uint32_t paf, const char *module_name)
{
	void *ptr = NULL;

	if (size == 0) {
		return NULL;
	}

#ifdef UDK_FUSION
	ptr = sysmgr_internal_malloc(size, paf);
	if (ptr != NULL) {
		udk_dfx_collect_malloc(module_name, udk_malloc_usable_size(ptr));
	}
#else
	ptr = malloc(size);
#endif

	return ptr;
}

void *__udk_malloc(size_t size, const char *module_name)
{
	return __udk_malloc_ex(size, UDK_PAF_NO_IO | UDK_PAF_CTX_DEV, module_name);
}

void *__udk_zalloc(size_t size, const char *module_name)
{
	void *ptr = __udk_malloc(size, module_name);

	if (ptr != NULL) {
		mem_zero_b(ptr, size);
	}

	return ptr;
}

void *__udk_calloc(size_t nmemb, size_t size, const char *module_name)
{
	if ((size != 0UL) && (nmemb > (SIZE_MAX / size))) {
		return NULL;
	}

	return __udk_zalloc(nmemb * size, module_name);
}

void __udk_free(void *ptr, const char *module_name)
{
#ifdef UDK_FUSION
	udk_dfx_collect_free(module_name, udk_malloc_usable_size(ptr));
#endif
	free(ptr);
}

uint64_t udk_mem_size_total(void)
{
	struct __actvret_hmcall_sysctrl_sysinfo_native info_ret;
	int ret = actvcall_hmcall_sysctrl_sysinfo_native(&info_ret);
	if (ret != E_HM_OK) {
		udk_error("sysctrl sysinfo failed, err=%s\n", hmstrerror(ret));
		return 0;
	}

	return info_ret.info.total_ram;
}

void udk_pal_change_secpage_range(unsigned long long phys_addr, unsigned long vaddr,
				  unsigned long size, unsigned int flags)
{
	uint64_t hint = libdh_iomem_map_hint(0, flags);
	int ret = actvcall_hmcall_mem_change_secmem_linmap_attr(vaddr, phys_addr, size, hint, 0);
	if (ret < 0) {
		udk_error("change secpage attr failed, size=%lu, flags=%x err=%s\n",
			  size, flags, hmstrerror(ret));
	}
}

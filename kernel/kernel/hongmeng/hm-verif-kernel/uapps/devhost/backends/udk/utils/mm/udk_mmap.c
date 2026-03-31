/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2019-2022. All rights reserved.
 * Description: Memory mapping routines of UDK
 * Author: Huawei OS Kernel Lab
 * Create: Wed Jul 03 09:35:13 2019
 */
#include <udk/mm.h>

#include <limits.h>

#include <libmem/utils.h>
#include <hongmeng/errno.h>
#include <hongmeng/types.h>
#include <libalgo/radix_tree.h>
#include <hmkernel/mm/pgtable.h>
#include <libdevhost/mm.h>
#include <libhmsrv_sys/hm_mem.h>
#include <libhmsrv_sys/hm_ashm.h>
#include <libhwsecurec/securec.h>
#include <libhmsrv_sys/hm_timer.h>

#include <devhost/memory.h>

#include <udk/dfx.h>
#include <udk/log.h>
#include <udk/cache.h>
#include <udk/iolib.h>
#include <udk/mutex.h>
#include <udk/bitops.h>
#include <internal/init.h>

#define UDK_MMAP_SLEEP_TIME	10000U

struct udk_mmap_arg_s {
	const void *addr;
	unsigned long len;
	int fd;
	uint32_t prot;
	uint32_t flags;
	unsigned long offset;
};

struct map_radix_tree {
	struct radix_tree_root root;
	struct udk_mutex lock;
};

struct map_entry {
	unsigned long vaddr;
	unsigned long long paddr;
	unsigned long size;
};

static struct map_radix_tree map_root = {
	.root = RADIX_TREE_INIT,
	.lock = UDK_MUTEX_INIT,
};

static void map_tree_lock()
{
	udk_mutex_lock(&map_root.lock);
}

static void map_tree_unlock()
{
	udk_mutex_unlock(&map_root.lock);
}

static int map_tree_insert(unsigned long vaddr, unsigned long long paddr, unsigned long size)
{
	int ret;
	struct map_entry *entry = udk_malloc(sizeof(struct map_entry));

	if (entry == NULL) {
		return -ENOMEM;
	}
	entry->vaddr = vaddr;
	entry->paddr = paddr;
	entry->size = size;

	map_tree_lock();
	ret = radix_tree_insert_item(&map_root.root, vaddr, (void *)entry);
	if (ret < 0) {
		udk_free(entry);
	}
	map_tree_unlock();

	return ret;
}

static unsigned long map_tree_delete(unsigned long vaddr)
{
	struct map_entry *entry = NULL;
	unsigned long size = 0UL;

	map_tree_lock();
	entry = (struct map_entry *)radix_tree_delete_item(&map_root.root, vaddr);
	if (entry != NULL) {
		size = entry->size;
		udk_free(entry);
	}
	map_tree_unlock();

	return size;
}

int __udk_iomem_mmap(unsigned long vaddr,
		     unsigned long long paddr,
		     unsigned long size,
		     unsigned long prot,
		     unsigned int flags,
		     const char *module_name)
{
	int ret;

	if (vaddr == 0UL) {
		return -EINVAL;
	}
	ret = libdh_iomem_map(ulong_to_ptr(vaddr, void), paddr, size,
			      (unsigned int)prot, flags);
	if (ret < 0) {
		return -hmerrno2posix(ret);
	}
	udk_dfx_collect_malloc(module_name, size);

	return 0;
}

int __udk_iomem_mmap_batch(unsigned long vaddr,
			const struct mem_raw_ranges *pa_array,
			unsigned int pa_array_size,
			unsigned int prot,
			unsigned int flags,
			const char *module_name)
{
	int ret;

	if (vaddr == 0UL) {
		return -EINVAL;
	}
	ret = libdh_iomem_map_batch(ulong_to_ptr(vaddr, void), pa_array, pa_array_size,
			      (unsigned int)prot, flags);
	if (ret < 0) {
		return -hmerrno2posix(ret);
	}

	udk_dfx_collect_malloc(module_name, pa_array_size * sizeof(struct mem_raw_ranges));

	return 0;
}

void __udk_iomem_munmap(unsigned long vaddr, unsigned long size, const char *module_name)
{
	if (vaddr == 0UL) {
		udk_error("udk_iomem_munmap vaddr is 0 UL\n");
		return;
	}
	udk_dfx_collect_free(module_name, size);
	libdh_iounmap((void *)vaddr, size);
}

static void *__ioremap(unsigned long long paddr, unsigned long size, unsigned int flags, const char *module_name)
{
	void *vaddr = NULL;
	int ret;

	vaddr = libdh_ioremap_ex(paddr, size, PROT_READ | PROT_WRITE, flags);
	if (vaddr != NULL) {
		ret = map_tree_insert((uintptr_t)vaddr, paddr, size);
		if (ret < 0) {
			libdh_iounmap(vaddr, size);
			vaddr = NULL;
		} else {
			udk_dfx_collect_malloc(module_name, size);
		}
	}

	return vaddr;
}

void* __udk_ioremap(unsigned long long paddr, unsigned long size, const char *module_name)
{
	return __ioremap(paddr, size, LIBDH_REMAP_DEVICE, module_name);
}

void* __udk_ioremap_cache(unsigned long long paddr, unsigned long size, const char *module_name)
{
	return __ioremap(paddr, size, LIBDH_REMAP_CACHE, module_name);
}

void* __udk_ioremap_nocache(unsigned long long paddr, unsigned long size, const char *module_name)
{
	return __ioremap(paddr, size, LIBDH_REMAP_NORMAL_NC, module_name);
}

void __udk_iounmap2(const void *vaddr, const char *module_name)
{
	unsigned long size = 0UL;

	if (vaddr == NULL) {
		return;
	}
	size = map_tree_delete((uintptr_t)vaddr);
	if (size == 0) {
		udk_debug("query iomap size failed\n");
		return;
	}
	libdh_iounmap(vaddr, size);
	udk_dfx_collect_free(module_name, size);
}

static int __try_mmap(uintptr_t *rvaddr, struct udk_mmap_arg_s *args)
{
	struct __actvret_hmcall_mem_mmap actv_ret;
	int ret;

	mem_zero_s(actv_ret);
	ret = actvxactcall_hmcall_mem_mmap(true, /* is_fwd */
					   true, /* allow_refwd */
					   args->addr, args->len, args->prot,
					   args->flags,
					   args->fd, args->offset,
					   &actv_ret);
	if (ret == E_HM_OK) {
		*rvaddr = (uintptr_t)actv_ret.rvaddr;
	}

	return ret;
}

int __udk_mmap(unsigned long addr, unsigned long length,
	       unsigned long prot, unsigned int flags,
	       int fd, unsigned long offset, uintptr_t *rvaddr,
	       const char *module_name)
{
	int ret;
	struct udk_mmap_arg_s args = {
		.addr = ulong_to_ptr(addr, void),
		.len = length,
		.fd = fd,
		.prot = (uint32_t)prot,
		.flags = flags,
		.offset = offset,
	};
	ret = __try_mmap(rvaddr, &args);
	if (ret != E_HM_OK) {
		*rvaddr = ptr_to_type(NULL, uintptr_t);
	} else {
		udk_dfx_collect_malloc(module_name, length);
	}

	return ret;
}

#ifndef UDK_FUSION
unsigned long udk_usermap_prepare(unsigned long addr, unsigned long len, unsigned long prot,
				  unsigned long flags, void **priv)
{
	int ret;
	unsigned int hm_flags = (unsigned int)flags;

	/* flags will not exceed 32bit */
	BUG_ON(flags != (unsigned long)hm_flags);

	ret = devhost_pal_usermap_prepare(addr, len, prot, hm_flags, false,
					  (struct devhost_vma_info **)priv);
	ret = -hmerrno2posix(ret);
	if (ret < 0) {
		udk_info("udk usermap prepare failed: %d \n", ret);
		return 0;
	}

	return (*(struct devhost_vma_info **)priv)->start;
}

void udk_usermap_finish(const void *priv, int success)
{
	devhost_pal_usermap_finish((const struct devhost_vma_info *)priv, false, success, 0);
}

int udk_usermap_munmap(unsigned long addr, unsigned long len)
{
	int ret;

	ret = devhost_pal_usermap_munmap(addr, len);

	return -hmerrno2posix(ret);
}
#else
unsigned long udk_usermap_prepare(unsigned long addr, unsigned long len, unsigned long prot,
				  unsigned long flags, void **priv)
{
	UNUSED(addr, len, prot, flags, priv);
	return 0;
}
void udk_usermap_finish(const void *priv, int success)
{
	UNUSED(priv, success);
	return;
}
int udk_usermap_munmap(unsigned long addr, unsigned long len)
{
	UNUSED(addr, len);
	return E_HM_INVAL;
}
#endif

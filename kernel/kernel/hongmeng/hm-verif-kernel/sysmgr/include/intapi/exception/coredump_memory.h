/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: Definition for coredump memory operations
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr 15 11:11:33 2024
 */

#ifndef SYSMGR_INTAPI_EXCEPTION_COREDUMP_MEMORY_H
#define SYSMGR_INTAPI_EXCEPTION_COREDUMP_MEMORY_H
#include <stdbool.h>

#ifdef CONFIG_COREDUMP_MEMORY_KDUMP
bool coredump_memory_kdump_resize_read(void);
int coredump_memory_kdump_resize_write(bool kdump_resize);
#ifdef CONFIG_SLAB_VIRTUAL
static inline int coredump_memory_kdump_trav_page(__maybe_unused int (*callback)(uint64_t _va,
						  size_t _sz, void *_data),
						  __maybe_unused void *data)
{
	return E_HM_NOSYS;
}
static inline int coredump_memory_kdump_trav_mcache(__maybe_unused int (*callback)(uint64_t _va,
						    size_t _sz, void *_data),
						    __maybe_unused void *data,
						    __maybe_unused size_t trav_mcache_cnt,
						    __maybe_unused const char * const *trav_mcache_type_name)
{
	return E_HM_NOSYS;
}
#else
int coredump_memory_kdump_trav_page(int (*callback)(uint64_t _va, size_t _sz, void *_data), void *data);
int coredump_memory_kdump_trav_mcache(int (*callback)(uint64_t _va, size_t _sz, void *_data), void *data,
				      size_t trav_mcache_cnt, const char * const *trav_mcache_type_name);
#endif
size_t coredump_memory_kdump_free_size_of(const struct elf_context *ctx);
#endif

#endif

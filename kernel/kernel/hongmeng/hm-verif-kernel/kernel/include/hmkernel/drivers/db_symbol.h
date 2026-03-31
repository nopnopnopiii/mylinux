/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Definition for loading symbols from database
 * Author: Huawei OS Kernel Lab
 * Create: Mon May 12 14:42:46 2025
 */

#ifndef DRIVERS_DB_SYMBOL_H
#define DRIVERS_DB_SYMBOL_H

#include <hmasm/memory.h>
#include <hmkernel/compiler.h>
#include <hmkernel/types.h>
#include <hmkernel/errno.h>
#include <lib/unwind/symbol.h>

#ifdef CONFIG_DB_SYMBOL
void kernel_db_symbol_load(vaddr_t uapps_cpio_start, vaddr_t uapps_cpio_end);
int kernel_db_symbol_lookup(struct symbol_entry *entry, const char *target_file,
			    u64 load_offset, uptr_t target_addr);
#else
static inline void
kernel_db_symbol_load(__maybe_unused vaddr_t uapps_cpio_start, __maybe_unused vaddr_t uapps_cpio_end)
{
}
static inline int kernel_db_symbol_lookup(__maybe_unused struct symbol_entry *entry,
					  __maybe_unused const char *target_file,
					  __maybe_unused u64 load_offset,
					  __maybe_unused uptr_t target_addr)
{
	return E_HM_NOSYS;
}
#endif

#endif

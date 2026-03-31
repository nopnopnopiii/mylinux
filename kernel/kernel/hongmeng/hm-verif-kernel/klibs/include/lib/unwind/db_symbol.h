/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Common declarations for db_symbol used by unwind modules
 * Author: Huawei OS Kernel Lab
 * Create: Tue May 13 21:42:52 2025
 */

#ifndef KLIBS_UNWIND_DB_SYMBOL_H
#define KLIBS_UNWIND_DB_SYMBOL_H

#include <hmkernel/types.h>
#include <hmkernel/errno.h>
#include <lib/unwind/symbol.h>
#include <hmkernel/compiler.h>

#ifdef CONFIG_DB_SYMBOL
int db_symbol_load_from_cpio(void *cpio_start, void *cpio_end);
__bool db_symbol_loaded(void);
int db_symbol_lookup(const char *target_file, unsigned long load_offset,
		     unsigned long target_addr, struct symbol_entry *entry);
#else
static inline int db_symbol_load_from_cpio(__maybe_unused void *cpio_start, __maybe_unused void *cpio_end)
{
	return E_HM_NOSYS;
}
static inline __bool db_symbol_loaded(void)
{
	return __false;
}
static inline int db_symbol_lookup(__maybe_unused const char *target_file,
				   __maybe_unused unsigned long load_offset,
				   __maybe_unused unsigned long target_addr,
				   __maybe_unused struct symbol_entry *entry)
{
	return E_HM_NOSYS;
}
#endif
#endif

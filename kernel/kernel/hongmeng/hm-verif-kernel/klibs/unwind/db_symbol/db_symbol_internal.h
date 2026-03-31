/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: Declare interface of db_symbol
 * Author: Huawei OS Kernel Lab
 * Create: Thu Dec 19 09:37:33 2024
 */

#ifndef SYSMGR_PROCESS_DB_SYMBOL_INTERNAL_H
#define SYSMGR_PROCESS_DB_SYMBOL_INTERNAL_H

#include <hmkernel/types.h>
#include <hmkernel/errno.h>
#include <lib/unwind/symbol.h>

#ifdef __KERNEL__
#define log_error	klog_error
#define log_debug	klog_debug
#else
#define log_error	hm_error
#define log_debug	hm_debug
#endif /* __KERNEL__ */

#define SYMS_DB_SIZE_MAX (10 * 1024 * 1024)
#define MAX_SYMBOL_FNAME_LEN (64)
#define MAX_SYMB_BLOCK_NUM (64)

struct db_file_s;
struct db_file_ops_s {
	int (*check_db_file)(struct db_file_s *db_file);
	void *(*search_symb_block)(struct db_file_s *db_file, const char *file_name);
	int (*search_and_fill_symbol)(struct db_file_s *db_file, void *blk, struct symbol_entry *entry, __u64 rel_addr);
};
struct db_file_s {
	void *symb_data;
	unsigned long symb_data_size;
	struct db_file_ops_s ops;
};

bool db_symbol_file_matched(const char *file_name, const char *blk_info_file_name);
int db_symbol_select_compressed_ops(struct db_file_ops_s *ops);
int db_symbol_select_uncompressed_ops(struct db_file_ops_s *ops);

#endif

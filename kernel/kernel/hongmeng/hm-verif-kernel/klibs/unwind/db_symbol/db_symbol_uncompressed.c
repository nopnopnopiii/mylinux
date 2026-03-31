/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024. All rights reserved.
 * Description: Implementations of uncompressed db_symbol lookup
 * Author: Huawei OS Kernel Lab
 * Create: Thu Dec 19 19:30:32 2024
 */
#include "db_symbol_internal.h"

/*
 *   layout of uncompressed kallsymbs.db
 * +---------------------------+
 * | struct symb_file_s {      |
 * |   u64 symb_block_num      |
 * |   symbol_name_pool_s {    |
 * |     pool_start            |
 * |     pool_end              |
 * |   }                       |
 * |   symb_block_s[0] {       |
 * |     filename              |
 * |     block_start           | --+
 * |     block_end             |   |
 * |   }                       |   |
 * |   symb_block_s[1] {       |   |
 * |     filename              |   |
 * |     block_start           | --+---+
 * |     block_end             |   |   |
 * |   }                       |   |   |
 * |   ...                     |   |   |
 * |   symb_block_s[n-1]       |   |   |
 * | }                         |   |   |
 * +---------------------------+ <-+   |
 * | addr - func_name_off      | ------+---+
 * | addr - func_name_off      |       |   |
 * | addr - func_name_off      |       |   |
 * | ...                       |       |   |
 * | addr - func_name_off      |       |   |
 * +---------------------------+ <-----+   |
 * | addr - func_name_off      |           |
 * | addr - func_name_off      |           |
 * | addr - func_name_off      |           |
 * | ...                       |           |
 * | addr - func_name_off      |           |
 * +---------------------------+           |
 * | ...     ...               |           |
 * +-------pool_start----------+           |
 * |                  <--------+-----------+
 * | symbol_name_pool_s...name |
 * | 1\0name2\0name3\0..       |
 * | ...                       |
 * | ...namex\0                |
 * +--------pool_end-----------+
 */

struct symb_block_uncompressed_s {
	char filename[MAX_SYMBOL_FNAME_LEN];
	__u32 block_start;
	__u32 block_end;
};

struct symbol_name_pool_uncompressed_s {
	__u32 pool_start;
	__u32 pool_end;
};

struct symb_file_uncompressed_s {
	/* file head */
	__u32 magic;
	__u64 symb_block_num;
	struct symbol_name_pool_uncompressed_s pool_info;
	struct symb_block_uncompressed_s symb_info[];
	/* file body reserved */
};

struct symb_node_s {
	__u32 addr;
	__u32 func_name_offset;
};

static bool check_pool_info(struct db_file_s *db_file)
{
	struct symb_file_uncompressed_s *symb_file = (struct symb_file_uncompressed_s *)(db_file->symb_data);
	return symb_file->pool_info.pool_start >= symb_file->pool_info.pool_end ||
	       symb_file->pool_info.pool_end > db_file->symb_data_size;
}

static int check_uncompressed_db_file(struct db_file_s *db_file)
{
	int ret = E_HM_OK;
	struct symb_file_uncompressed_s *symb_file = (struct symb_file_uncompressed_s *)(db_file->symb_data);

	if (db_file->symb_data_size < sizeof(struct symb_file_uncompressed_s) ||
	    db_file->symb_data_size > SYMS_DB_SIZE_MAX) {
		log_error("load symbol db failed: illegal file size: %lu\n", db_file->symb_data_size);
		ret = E_HM_INVAL;
	}

	if (ret == E_HM_OK && symb_file->symb_block_num > MAX_SYMB_BLOCK_NUM) {
		log_error("load symbol db failed: illegal symb_block_num: %llu\n",
			symb_file->symb_block_num);
		ret = E_HM_INVAL;
	}

	if (ret == E_HM_OK && check_pool_info(db_file)) {
		log_error("load symbol db failed: wrong function name pool\n");
		ret = E_HM_INVAL;
	}

	if (ret == E_HM_OK) {
		for (__u64 i = 0; i < symb_file->symb_block_num; i++) {
			if (symb_file->symb_info[i].filename[MAX_SYMBOL_FNAME_LEN - 1] != '\0') {
				log_error("load symbol db failed: bad filename in symbol_block_info\n");
				ret = E_HM_INVAL;
				break;
			}

			if (symb_file->symb_info[i].block_start > symb_file->symb_info[i].block_end) {
				log_error("load symbol db failed: bad block start and end in symbol_block_info\n");
				ret = E_HM_INVAL;
				break;
			}
		}
	}

	return ret;
}

static void *search_uncompressed_symb_block(struct db_file_s *db_file, const char *file_name)
{
	struct symb_block_uncompressed_s *blk_info = NULL;
	struct symb_file_uncompressed_s *symb_file = (struct symb_file_uncompressed_s *)(db_file->symb_data);

	for (__u64 i = 0; i < symb_file->symb_block_num; i++) {
		if (db_symbol_file_matched(file_name, symb_file->symb_info[i].filename)) {
			blk_info = &symb_file->symb_info[i];
			break;
		}
	}

	return (void *)blk_info;
}

static struct symb_node_s *search_symbol(struct db_file_s *db_file, __u32 *symb_size,
					 __u64 target, __u32 symb_blk_start, __u32 symb_blk_end)
{
	unsigned int max_idx = (symb_blk_end - symb_blk_start) / sizeof(struct symb_node_s);
	int left = 0;
	int mid = left;
	int right = (int)max_idx;

	struct symb_node_s *nodes = (struct symb_node_s *)ptr_add(db_file->symb_data, symb_blk_start);
	struct symb_node_s *res_symb_node = NULL;

	while (left < right) {
		mid = left + (int)((unsigned int)(right - left) >> 1);

		if (target >= nodes[mid].addr) {
			left = mid + 1;
		} else {
			right = mid;
		}
	}

	left = (left > 0) ? left - 1 : 0;
	/*
	 * In symbol db, we insert a fake func at the last of each symbol node, so we can get
	 * the size of last symbol by subtracting the addr of last func from addr of fake func.
	 * And we do not need to record any info of this fake func.
	 */
	if (left + 1 < (int)max_idx) {
		if (target >= nodes[left].addr &&
		target < nodes[left + 1].addr) {
			res_symb_node = &nodes[left];
			*symb_size = nodes[left + 1].addr - nodes[left].addr;
		}
	}
	return res_symb_node;
}

static const char *symbol_name_of(struct db_file_s *db_file, struct symb_node_s *sym_node, __u32 pool_start)
{
	const char *res = NULL;
	if (sym_node->func_name_offset + pool_start < db_file->symb_data_size) {
		res = ptr_add(db_file->symb_data, sym_node->func_name_offset + pool_start);
	}
	return res;
}

static int fill_symbol_result(struct db_file_s *db_file, struct symb_node_s *sym_node,
			      __u64 addr, struct symbol_entry *entry, __u32 symb_size)
{
	struct symb_file_uncompressed_s *symb_file = (struct symb_file_uncompressed_s *)(db_file->symb_data);
	__u32 pool_start = symb_file->pool_info.pool_start;
	__u32 pool_end = symb_file->pool_info.pool_end;
	int ret = E_HM_OK;

	if (entry != NULL && sym_node != NULL &&
	    sym_node->func_name_offset + pool_start < pool_end) {
		const char *sym_name = symbol_name_of(db_file, sym_node, pool_start);
#ifdef __KERNEL__
		str_cpy_p_to_p(entry->name, SYMBOL_NAME_MAX_LEN, sym_name, SYMBOL_NAME_MAX_LEN - 1);
#else
		int err = strncpy_s(entry->name, SYMBOL_NAME_MAX_LEN, sym_name, SYMBOL_NAME_MAX_LEN - 1);
		if (err != 0) {
			hm_warn("failed to get symbol name. err:%d\n", err);
		}
#endif
		entry->offset = addr - sym_node->addr;
		entry->value = sym_node->addr;
		entry->size = symb_size;
	} else {
		ret = E_HM_INVAL;
	}
	return ret;
}

static int search_and_fill_uncompressed_symbol(struct db_file_s *db_file, void *blk,
					        struct symbol_entry *entry, __u64 rel_addr)
{
	struct symb_block_uncompressed_s *blk_info = (struct symb_block_uncompressed_s *)blk;
	struct symb_node_s *symb_res = NULL;
	int ret = E_HM_OK;
	__u32 symb_size = 0;

	symb_res = search_symbol(db_file, &symb_size, rel_addr, blk_info->block_start, blk_info->block_end);
	if (symb_res == NULL) {
		ret = E_HM_INVAL;
	}

	if (ret == E_HM_OK) {
		ret = fill_symbol_result(db_file, symb_res, rel_addr, entry, symb_size);
	}

	return ret;
}

int db_symbol_select_uncompressed_ops(struct db_file_ops_s *ops)
{
	int ret = E_HM_OK;

	if (ops == NULL) {
		ret = E_HM_INVAL;
	} else {
		ops->check_db_file = check_uncompressed_db_file;
		ops->search_symb_block = search_uncompressed_symb_block;
		ops->search_and_fill_symbol = search_and_fill_uncompressed_symbol;
	}

	return ret;
}

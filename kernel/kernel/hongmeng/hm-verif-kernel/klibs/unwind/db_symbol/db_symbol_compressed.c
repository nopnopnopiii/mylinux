/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024. All rights reserved.
 * Description: Implementations of compressed db_symbol lookup
 * Author: Huawei OS Kernel Lab
 * Create: Thu Dec 19 09:35:30 2024
 */
#include "db_symbol_internal.h"

/*
 *   layout of compressed kallsymbs.db
 * +------------------------------+
 * | struct symb_file_s {         |
 * |   u64 symb_block_num         |
 * |   symbol_name_pool_s {       |
 * |     token_table_start        |──────────────────────┐
 * |     token_table_end          |                      │
 * |     token_table_index_start  |──────────────────┐   │
 * |     token_table_index_end    |                  │   │
 * |     pool_start               |─────────────┐    │   │
 * |     pool_end                 |             │    │   │
 * |   }                          |             │    │   │
 * |   symb_block_s[0] {          |────────┐    │    │   │
 * |     filename                 |        │    │    │   │
 * |     func_markers_start       |        │    │    │   │
 * |     func_markers_end         |        │    │    │   │
 * |     block_start              |        │    │    │   │
 * |     block_end                |        │    │    │   │
 * |   }                          |        │    │    │   │
 * |   symb_block_s[1] {          |────┐   │    │    │   │
 * |     filename                 |    │   │    │    │   │
 * |     func_markers_start       |    │   │    │    │   │
 * |     func_markers_end         |    │   │    │    │   │
 * |     block_start              |    │   │    │    │   │
 * |     block_end                |    │   │    │    │   │
 * |   }                          |    │   │    │    │   │
 * |   ...                        |    │   │    │    │   │
 * |   symb_block_s[n-1]          |    │   │    │    │   │
 * | }                            |    │   │    │    │   │
 * +------------------------------+    │   │    │    │   │
 * | [func_markers]:              | ◄──┼───┘    │    │   │
 * | offset[0]                    |    │        │    │   │
 * | offset[256]                  |    │        │    │   │
 * | offset[512]                  |    │        │    │   │
 * | ...                          |    │        │    │   │
 * | [func_addr]:                 |    │        │    │   │
 * | addr                         |    │        │    │   │
 * | addr                         |    │        │    │   │
 * | ...                          |    │        │    │   │
 * | addr                         |    │        │    │   │
 * +------------------------------+ ◄──┘        │    │   │
 * | [func_markers]:              |             │    │   │
 * | offset[0]                    |             │    │   │
 * | offset[256]                  |             │    │   │
 * | offset[512]                  |             │    │   │
 * | ...                          |             │    │   │
 * | [func_addr]:                 |             │    │   │
 * | addr                         |             │    │   │
 * | addr                         |             │    │   │
 * | ...                          |             │    │   │
 * | addr                         |             │    │   │
 * +------------------------------+             │    │   │
 * | ...     ...                  |             │    │   │
 * +-------pool_start-------------+ ◄───────────┘    │   │
 * |                              |                  │   │
 * |                              |                  │   │
 * | [func_name_token_index]:     |◄─────────────────┘   │
 * | token_index[0]               |                      │
 * | ...                          |                      │
 * | token_index[255]             |                      │
 * |                              |                      │
 * | [func_name_token_table]:     | ◄────────────────────┘
 * | token[0]token[1]...'a''b'    |
 * | ...ascii[n]...token[255]     |
 * |                              |
 * | [compressed_symbol_pool]:    |
 * | name0name1name2...namex      |──────────────────┐
 * +--------pool_end--------------+                  |
 *  for each compressed symbol name:                 |
 * .byte 0x04, 0x01, 0xbc, 0xe8, 0x19 ◄──────────────┘
 * .byte 0x06, 0x12, 0x01, 0x5c, 0xbc, 0xd9, 0x70
 * .byte 0x05, 0x78, 0xa4, 0xbc, 0x89, 0x74
 *  The first byte indicates the count of compressed tokens of each symbol name
 */

#define MARKERS_SYMB_NUM (256)
#define MARKERS_SYMB_NUM_SHIFT (8)
#define MARKERS_SYMB_NUM_MASK (0xFF)

struct symb_block_compressed_s {
	char filename[MAX_SYMBOL_FNAME_LEN];
	__u32 func_markers_start;
	__u32 func_markers_end;
	__u32 block_start;
	__u32 block_end;
};

struct symbol_name_pool_compressed_s {
	__u32 token_table_start;
	__u32 token_table_end;
	__u32 token_index_start;
	__u32 token_index_end;
	__u32 pool_start;
	__u32 pool_end;
};

struct symb_file_compressed_s {
	/* file head */
	__u32 magic;
	__u64 symb_block_num;
	struct symbol_name_pool_compressed_s pool_info;
	struct symb_block_compressed_s symb_info[];
	/* file body reserved */
};

struct sym_info_s {
	__u32 name_index;
	__u32 sym_addr;
	__u32 sym_size;
};

static bool check_pool_info(struct db_file_s *db_file)
{
	struct symb_file_compressed_s *symb_file = (struct symb_file_compressed_s *)(db_file->symb_data);
	return symb_file->pool_info.pool_start >= symb_file->pool_info.pool_end ||
	       symb_file->pool_info.pool_end > db_file->symb_data_size ||
	       symb_file->pool_info.token_index_start >= symb_file->pool_info.token_index_end ||
	       symb_file->pool_info.token_index_end > db_file->symb_data_size ||
	       symb_file->pool_info.token_table_start >= symb_file->pool_info.token_table_end ||
	       symb_file->pool_info.token_table_end > db_file->symb_data_size;
}

static int check_compressed_db_file(struct db_file_s *db_file)
{
	int ret = E_HM_OK;
	struct symb_file_compressed_s *symb_file = (struct symb_file_compressed_s *)(db_file->symb_data);

	if (db_file->symb_data_size < sizeof(struct symb_file_compressed_s) ||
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

static void *search_compressed_symb_block(struct db_file_s *db_file, const char *file_name)
{
	struct symb_block_compressed_s *blk_info = NULL;
	struct symb_file_compressed_s *symb_file = (struct symb_file_compressed_s *)(db_file->symb_data);

	for (__u64 i = 0; i < symb_file->symb_block_num; i++) {
		if (db_symbol_file_matched(file_name, symb_file->symb_info[i].filename)) {
			blk_info = &symb_file->symb_info[i];
			break;
		}
	}

	return (void *)blk_info;
}

static int calc_compressed_name_offset(struct db_file_s *db_file, struct symb_block_compressed_s *blk_info,
				        struct sym_info_s *ret_sym, __u32 *ret_name_offset)
{
	int ret = E_HM_OK;
	__u32 name_count = ret_sym->name_index & MARKERS_SYMB_NUM_MASK;
	__u32 name_offset = 0;
	struct symb_file_compressed_s *symb_file = (struct symb_file_compressed_s *)(db_file->symb_data);
	__u32 *func_markers = (__u32 *)ptr_add(symb_file, blk_info->func_markers_start);
	__u8 *name_array = (__u8 *)ptr_add(symb_file, symb_file->pool_info.pool_start);
	__u32 name_group = ret_sym->name_index >> MARKERS_SYMB_NUM_SHIFT;
	if (name_group > (blk_info->func_markers_end - blk_info->func_markers_start) / sizeof(__u32)) {
		ret = E_HM_INVAL;
	}

	if (ret == E_HM_OK) {
		name_offset = func_markers[name_group];
		while (name_count > 0) {
			if (name_offset < symb_file->pool_info.pool_end) {
				name_offset += name_array[name_offset / sizeof(__u8)] + sizeof(__u8);
			} else {
				log_error("Invalid name offset %u, exceeds max offset %u.\n", name_offset,
					symb_file->pool_info.pool_end);
				ret = E_HM_INVAL;
				break;
			}
			name_count--;
		}
	}
	if (ret == E_HM_OK) {
		*ret_name_offset = name_offset;
	}
	return ret;
}

static int search_symbol(struct db_file_s *db_file, __u64 target,
			 __u32 symb_blk_start, __u32 symb_blk_end,
			 struct sym_info_s *ret_sym)
{
	unsigned int max_idx = (symb_blk_end - symb_blk_start) / sizeof(__u32);
	int left = 0;
	int mid = left;
	int right = (int)max_idx;
	__u32 *symbs_addr = (__u32 *)ptr_add(db_file->symb_data, symb_blk_start);
	int ret = E_HM_OK;

	while (left < right) {
		mid = left + (int)((unsigned int)(right - left) >> 1);

		if (target >= symbs_addr[mid]) {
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
	if (left + 1 < (int)max_idx &&
		target >= symbs_addr[left] && target < symbs_addr[left + 1]) {
			ret_sym->name_index = (__u32)left;
			ret_sym->sym_addr = symbs_addr[left];
			ret_sym->sym_size = symbs_addr[left + 1] - symbs_addr[left];
	} else {
		ret = E_HM_INVAL;
	}

	return ret;
}

static int uncompressed_symbol_name(struct db_file_s *db_file, __u32 pool_start, __u32 compressed_symb_offset,
				    char *name_buf, __u32 name_buf_len)
{
	int ret = E_HM_OK;
	__u8 *sym_array = NULL;
	__u8 count = 0;
	__u32 name_len = 0;
	struct symb_file_compressed_s *symb_file = (struct symb_file_compressed_s *)(db_file->symb_data);

	if (compressed_symb_offset + pool_start >= db_file->symb_data_size) {
		log_debug("Verifing pool_start failed: %u %u %lu\n",
			compressed_symb_offset, pool_start, db_file->symb_data_size);
		ret = E_HM_INVAL;
	}
	if (ret == E_HM_OK) {
		sym_array = (__u8 *)ptr_add(symb_file, compressed_symb_offset + pool_start);
		count = sym_array[0];
		if (compressed_symb_offset + pool_start + count + 1 > db_file->symb_data_size) {
			log_debug("Verifing pool_start failed: %u %u %u %lu\n",
				compressed_symb_offset, pool_start, count, db_file->symb_data_size);
			ret = E_HM_INVAL;
		}
	}
	if (ret == E_HM_OK) {
		__u32 *token_index = (__u32 *)ptr_add(symb_file, symb_file->pool_info.token_index_start);
		char *token_table = (char *)ptr_add(symb_file, symb_file->pool_info.token_table_start);
		for (__u8 index = 1; index <= count; index++) {
			__u16 token_idx = (__u16)sym_array[index];
			if (token_idx * sizeof(__u32) > symb_file->pool_info.token_index_end) {
				ret = E_HM_INVAL;
				break;
			}
			/*
			 * In symbol db, type of token_idx is uint8, so it must smaller than 256.
			 * But the value of here may be greater than the max value of u8, because we add
			 * a fake token offset at the last of token index array, for calculating each token length.
			 */
			__u32 token_table_offset = (__u32)token_index[token_idx];
			if (token_table_offset >= symb_file->pool_info.token_table_end) {
				ret = E_HM_INVAL;
				break;
			}
			char *uncompressed_token = (char *)ptr_add(token_table, token_table_offset);
			__u32 token_len = (__u32)token_index[token_idx + 1] - token_table_offset;
			if (uncompressed_token[token_len - 1] == '\0') {
				token_len--;
			}
			if (name_buf_len - name_len - 1 >= token_len) {
#ifdef __KERNEL__
				mem_cpy_p_to_p(name_buf + name_len, name_buf_len - name_len - 1,
					       uncompressed_token, token_len);
#else
				NOFAIL(memcpy_s(name_buf + name_len, name_buf_len - name_len - 1,
						uncompressed_token, token_len));
#endif
				name_len += token_len;
			} else {
				/* In this case, the symbol name is composed of each token, we do not return errno
				 * when memcpy_s failed, since we want to save tokens successfully copied.
				 */
				log_debug("failed to copy uncompressed token to symbol name.\n");
				break;
			}
		}
	}
	if (ret == E_HM_OK) {
		name_buf[name_len] = '\0';
	}
	return ret;
}

static int fill_symbol_result(struct db_file_s *db_file, __u64 addr, __u32 name_offset,
			      struct sym_info_s *sym_info, struct symbol_entry *entry)
{
	struct symb_file_compressed_s *symb_file = (struct symb_file_compressed_s *)(db_file->symb_data);
	__u32 pool_start = symb_file->pool_info.pool_start;
	__u32 pool_end = symb_file->pool_info.pool_end;
	int ret = E_HM_OK;
	char sym_name[SYMBOL_NAME_MAX_LEN] = {0};

	if (entry != NULL && name_offset + pool_start < pool_end) {
		ret = uncompressed_symbol_name(db_file, pool_start, name_offset, sym_name, SYMBOL_NAME_MAX_LEN);
		if (ret == E_HM_OK) {
#ifdef __KERNEL__
			str_cpy_p_to_p(entry->name, SYMBOL_NAME_MAX_LEN, sym_name, SYMBOL_NAME_MAX_LEN - 1);
#else
			int err = strncpy_s(entry->name, SYMBOL_NAME_MAX_LEN, sym_name, SYMBOL_NAME_MAX_LEN - 1);
			if (err != 0) {
				hm_warn("failed to get symbol name. err:%d\n", err);
			}
#endif
			entry->offset = addr - sym_info->sym_addr;
			entry->value = sym_info->sym_addr;
			entry->size = sym_info->sym_size;
		}
	} else {
		ret = E_HM_INVAL;
	}
	return ret;
}

static int search_and_fill_compressed_symbol(struct db_file_s *db_file, void *blk,
					      struct symbol_entry *entry, __u64 rel_addr)
{
	int ret;
	struct sym_info_s ret_sym = { 0 };
	__u32 name_offset = 0;
	struct symb_block_compressed_s *blk_info = (struct symb_block_compressed_s *)blk;

	ret = search_symbol(db_file, rel_addr, blk_info->block_start, blk_info->block_end, &ret_sym);
	/*
	 * We introduce a compression method, using an array to record start addr of compressed
	 * string of each 256 symbols. First we find out the addr of symbol, according to the addr,
	 * we find out which section this addr in, and in each section, we only need to look up 256
	 * times at most to find the compressed name.
	 */
	if (ret == E_HM_OK) {
		ret = calc_compressed_name_offset(db_file, blk_info, &ret_sym, &name_offset);
	}

	if (ret == E_HM_OK) {
		ret = fill_symbol_result(db_file, rel_addr, name_offset, &ret_sym, entry);
	}

	return ret;
}

int db_symbol_select_compressed_ops(struct db_file_ops_s *ops)
{
	int ret = E_HM_OK;

	if (ops == NULL) {
		ret = E_HM_INVAL;
	} else {
	    ops->check_db_file = check_compressed_db_file;
	    ops->search_symb_block = search_compressed_symb_block;
	    ops->search_and_fill_symbol = search_and_fill_compressed_symbol;
	}

	return ret;
}

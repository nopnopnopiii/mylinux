/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024. All rights reserved.
 * Description: Implementations of kallsymbs db lookup
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apri 22 20:33:34 2024
 */

#include "db_symbol_internal.h"
#ifdef __KERNEL__
#include <lib/atomic.h>
#else
#include <vsync/atomic.h>
#endif

#include <lib/cpio.h>
#include <lib/string.h>
#include <lib/unwind/db_symbol.h>
#include <hmkernel/errno.h>

#define SYMS_DB_NAME "kallsymbs.db"
#define MAGIC_COMPRESSED	(0x434F4D50U) /* compressed magic value is "COMP" */
#define MAGIC_UNCOMPRESSED	(0x554E434DU) /* uncompressed magic value is "UNCM" */

enum db_load_state {
	DB_NOT_LOAD = 0,
	DB_IN_LOADING,
	DB_LOADED,
	DB_LOAD_FAILED
};

static struct db_file_s g_db_file = {0};
static vatomic32_t g_load_state = VATOMIC_INIT(0U);

static int init_db_file_ops(__u32 magic_value, struct db_file_s *db_file)
{
	int ret;
	if (magic_value == MAGIC_COMPRESSED) {
		ret = db_symbol_select_compressed_ops(&(db_file->ops));
	} else if (magic_value == MAGIC_UNCOMPRESSED) {
		ret = db_symbol_select_uncompressed_ops(&(db_file->ops));
	} else {
		log_error("unrecognized kallsymbs db file fomat: %x\n", magic_value);
		ret = E_HM_FORMAT;
	}
	return ret;
}

static int do_load_kallsymbs_db(const struct cpio_fileinfo_s *fileinfo, struct db_file_s *db_file)
{
	int ret = E_HM_OK;
	__u32 magic_value;

	if (fileinfo->filesize < sizeof(__u32)) {
		log_error("load magic_value failed: illegal file size: %lu\n", fileinfo->filesize);
		ret = E_HM_INVAL;
	} else {
		magic_value = *(__u32 *)(fileinfo->filedata);
		ret = init_db_file_ops(magic_value, db_file);
		if (ret == E_HM_OK) {
			db_file->symb_data = fileinfo->filedata;
			db_file->symb_data_size = fileinfo->filesize;

			ret = db_file->ops.check_db_file(db_file);
			if (ret != E_HM_OK) {
				mem_zero_s(*db_file);
			}
		}
	}
	return ret;
}

static int do_load_from_cpio(void *__cpio_start, void *__cpio_end, struct db_file_s *db_file)
{
	struct cpio_fileinfo_s file_info = {0};
	struct cpio_header *cpio_start = ptr_cast(__cpio_start, struct cpio_header);
	void *cpio_end = __cpio_end;
	struct cpio_header *entry = cpio_start;
	int rc = 0;

	do {
		rc = cpio_parse_entry(entry, cpio_end, &file_info, &entry);
		if (rc != 0) {
			break;
		}
	} while (strncmp(file_info.filename, SYMS_DB_NAME, sizeof(SYMS_DB_NAME) - 1) != 0);

	if (rc != 0) {
		rc = E_HM_POSIX_NOENT;
		log_error("symbol db file not found\n");
	} else {
		rc = do_load_kallsymbs_db(&file_info, db_file);
	}

	return rc;
}

int db_symbol_load_from_cpio(void *cpio_start, void *cpio_end)
{
	int err = E_HM_OK;
	unsigned int state;

	state = vatomic32_cmpxchg(&g_load_state, DB_NOT_LOAD, DB_IN_LOADING);
	if (state == DB_IN_LOADING) {
		err = E_HM_BUSY;
	} else if (state == DB_LOADED) {
		/* already loaded */
		err = E_HM_OK;
	} else if (state == DB_NOT_LOAD) {
		err = do_load_from_cpio(cpio_start, cpio_end, &g_db_file);
		if (err == E_HM_OK) {
			vatomic32_write(&g_load_state, DB_LOADED);
		} else {
			vatomic32_write(&g_load_state, DB_LOAD_FAILED);
		}
	} else {
		err = E_HM_INVAL;
	}
	return err;
}

__bool db_symbol_loaded(void)
{
	__bool loaded = false;
	unsigned int state = vatomic32_read_rlx(&g_load_state);
	if (state == DB_LOADED && g_db_file.symb_data != NULL) {
		loaded = true;
	}
	return loaded;
}

__bool db_symbol_file_matched(const char *file_name, const char *blk_info_file_name)
{
	size_t offset;
	__bool result = false;
	const char *file_suffix;

	if (strcmp(file_name, blk_info_file_name) == 0) {
		result = true;
	}

	if (!result) {
		/*
		 * the case of so file:
		 * the so file name obtained from symb_desc is in the format of
		 * "xxx.so.<major>.<minor>-<prerelease>", we ignore the version
		 * when comparing.
		 */
		file_suffix = strstr(file_name, ".so.");
		if (file_suffix != NULL) {
			offset = ptr_diff(file_suffix, file_name) + sizeof(".so") - 1;
			if (strncmp(file_name, blk_info_file_name, offset) == 0) {
				result = true;
			}
		}
	}

	if (!result) {
		/*
		 * the case of ko file:
		 * the module name obtained from symb_desc does not contain the ".ko" suffix
		 */
		offset = strlen(file_name);
		if (strncmp(file_name, blk_info_file_name, offset) == 0 &&
		    strncmp(ptr_add(blk_info_file_name, offset), ".ko", sizeof(".ko") - 1) == 0) {
			result = true;
		}
	}

	return result;
}

static const char *base_filename_of(const char *path)
{
	const char *file_name = strrchr(path, '/');
	if (file_name != NULL) {
		file_name++;
	} else {
		file_name = path;
	}

	return file_name;
}

static int do_lookup_symbol_from_db(const char *target_file, unsigned long load_offset,
		unsigned long target_addr, struct symbol_entry *entry)
{
	int ret = E_HM_OK;
	__u64 rel_addr = 0;
	const char *file_name;
	void *blk_info;

	if (load_offset >= target_addr) {
		ret = E_HM_INVAL;
	} else {
		rel_addr = target_addr - load_offset;
	}

	if (ret == E_HM_OK) {
		file_name = base_filename_of(target_file);
		if (file_name == NULL) {
			ret = E_HM_INVAL;
		}
	}

	if (ret == E_HM_OK) {
		blk_info = g_db_file.ops.search_symb_block(&g_db_file, file_name);
		if (blk_info == NULL) {
			ret = E_HM_INVAL;
		}
	}

	if (ret == E_HM_OK) {
		ret = g_db_file.ops.search_and_fill_symbol(&g_db_file, blk_info, entry, rel_addr);
	}

	return ret;
}

int db_symbol_lookup(const char *target_file, unsigned long load_offset,
		unsigned long target_addr, struct symbol_entry *entry)
{
	int ret = E_HM_OK;

	if (target_file == NULL || entry == NULL) {
		ret = E_HM_INVAL;
	}

	if (ret == E_HM_OK && db_symbol_loaded()) {
		ret = do_lookup_symbol_from_db(target_file, load_offset, target_addr, entry);
	}
	return ret;
}

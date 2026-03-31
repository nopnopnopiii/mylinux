/*
 * Copyright (c) 2025-2025 Huawei Device Co., Ltd.
 * Get account memory information
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 */
#include "log_store.h"
#include <linux/fs.h>
#include <linux/statfs.h>
#include <linux/syscalls.h>
#include "common_core.h"
#include "sysload_detector_interface.h"

static char *update_file_name(struct log_store *p)
{
	int ret = -1;
	struct rtc_time tm;

	tm = get_new_time();
	(void)memset_s(p->current_file_path, sizeof(p->current_file_path), 0, sizeof(p->current_file_path));
	ret = snprintf_s(p->current_file_path, sizeof(p->current_file_path), sizeof(p->current_file_path) - 1,
			"%s/%s_%s_%04d%02d%02d_%02d%02d%02d.log",
			p->path, p->file_name_perfix, get_fault_level(p->fault_level),
			tm.tm_year + YEAR_BASE_1900, tm.tm_mon + 1,
			tm.tm_mday, tm.tm_hour, tm.tm_min, tm.tm_sec);
	if (ret <= 0) {
		print_err("Failed to generate new file name, error code: %d\n", ret);
		return NULL;
	}
        print_info("Success to update filename: %s\n", p->current_file_path);
	return p->current_file_path;
}

struct log_store *create_log_store(const char *path, const char *file_perfix, unsigned long single_file_size)
{
	int ret = 0;
	struct log_store *p = NULL;

	p = kmalloc(sizeof(struct log_store), GFP_KERNEL);
	if (!p)
		return NULL;

	ret = strcpy_s(p->path, sizeof(p->path), path);
	if (ret) {
		print_err("Failed to copy path, error code: %d\n", ret);
		goto error;
	}

	ret = create_log_dir(p->path);
	if (ret) {
		print_err("Failed to create log dir %s\n", p->path);
		goto error;
	}

	ret = strcpy_s(p->file_name_perfix, sizeof(p->file_name_perfix), file_perfix);
	if (ret) {
		print_err("Failed to copy file prefix, error code: %d\n", ret);
		goto error;
	}

	p->single_file_size = single_file_size;
	p->fault_level = LEVEL_UNKNOWN;
	return p;

error:
	if (p)
		kfree(p);
	return NULL;
}

void destroy_log_store(struct log_store *ptr)
{
	if (!ptr)
		return;
	kfree(ptr);
}

static bool check_file_space(const char *file_path, off_t current_size, unsigned long long write_size,
			     unsigned long long max_size)
{
	if (current_size < 0 || current_size >= max_size) {
		print_err("Invalid file size %llu for %s", (unsigned long long)current_size, file_path);
		return false;
	}

	if (write_size > max_size - current_size) {
		print_err("File %s is full (current=%llu, need=%llu, max=%llu)", file_path,
			  (unsigned long long)current_size, write_size, max_size);
		return false;
	}

	return true;
}

static off_t get_file_size(const char *file_path)
{
	struct stat statbuf = {0};

#ifdef CONFIG_BOOT_DETECTOR
	long ret = ksys_newlstat(file_path, &statbuf);
	if (ret != 0) {
		print_err("lstat failed for %s (ret=%ld), assuming size 0", file_path, ret);
		return 0;
	}
	return statbuf.st_size;
#else
	return 0;
#endif
}

int write_content_to_file(struct log_store *p, const char *content, unsigned long long write_size,
			  enum fault_level_t fault_level)
{
	int ret = -1;

	if (!p || !content || write_size == 0 || write_size > p->single_file_size) {
		print_err("param invalid, size: %llu\n", write_size);
		return ret;
	}
	int fd = -1;
	int max_attempts = 2;
	off_t file_size = 0;
	bool is_valid_file = false;
	mm_segment_t old_fs = get_fs();

	if (fault_level != p->fault_level) {
		p->fault_level = fault_level;
		if (!update_file_name(p)) {
			print_err("update_file_name failed\n");
			return ret;
		}
	}

	set_fs(KERNEL_DS);
	for (int attempt_cnt = 1; attempt_cnt <= max_attempts; attempt_cnt++) {
		file_size = get_file_size(p->current_file_path);
		is_valid_file = check_file_space(p->current_file_path, file_size, write_size, p->single_file_size);

		/* File is not full and has enough space for writing, exit loop to proceed*/
		if (is_valid_file) 
			break;

		/* File is full,first write attempt failed; trying a new filename.*/
		if (attempt_cnt < max_attempts ) {
			if (!update_file_name(p))
				goto failed;
			continue;
		}

		/*Second write attempt failed. goto failed.*/
		print_info("Failed to write after two attempts %s, size: %llu)\n", p->current_file_path, write_size);
		goto failed;
	}

	fd = ksys_open(p->current_file_path, O_CREAT | O_WRONLY | O_APPEND, 0664);
	if (fd < 0) {
		print_err("Failed to open file %s: %d\n", p->current_file_path, fd);
		goto failed;
	}

	ssize_t write_ret = ksys_write((unsigned int)fd, content, write_size);
	if (write_ret < 0) {
		print_err("Failed to write %llu bytes to %s: %d\n",write_size, p->current_file_path, ret);
		ret = -1;
	} else
		ret = EOK;

	ksys_close(fd);
	change_own(p->current_file_path, ROOT_ID, SYSTEM_ID);

failed:
	set_fs(old_fs);
	return ret;
}

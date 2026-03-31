/*
 * Copyright (c) 2025-2025 Huawei Device Co., Ltd.
 * Get account memory infomation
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
#ifndef DFX_SYSLOAD_DETECTOR_LOG_STORE_H
#define DFX_SYSLOAD_DETECTOR_LOG_STORE_H

#include <sysload_detector_interface.h>

#define FILE_PATH_SIZE 128
#define DIR_PATH_SIZE 64
#define PERFIX_SIZE 16

struct log_store {
	char path[DIR_PATH_SIZE];
	char file_name_perfix[PERFIX_SIZE];
	char current_file_path[FILE_PATH_SIZE];
	unsigned long single_file_size;
	enum fault_level_t fault_level;
	char reserved[36];
};

struct log_store *create_log_store(const char *path, const char *file_perfix, unsigned long single_file_size);
void destroy_log_store(struct log_store *ptr);
int write_content_to_file(struct log_store *p, const char *content, unsigned long long write_size,
			  enum fault_level_t fault_level);

#endif /* DFX_SYSLOAD_DETECTOR_LOG_STORE_H */

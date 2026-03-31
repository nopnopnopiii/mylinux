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

#ifndef _CORE_DFX_SYSLOAD_DETECTOR_H
#define _CORE_DFX_SYSLOAD_DETECTOR_H

#include <linux/blackbox_common.h>
#include <linux/ctype.h>
#include <linux/delay.h>
#include <linux/err.h>
#include <linux/fs.h>
#include <linux/jiffies.h>
#include <linux/kernel.h>
#include <linux/list.h>
#include <linux/module.h>
#include <linux/namei.h>
#include <linux/rtc.h>
#include <linux/semaphore.h>
#include <linux/slab.h>
#include <linux/syscalls.h>
#include <linux/time.h>
#include <linux/timex.h>
#include <linux/vmalloc.h>
#include <linux/wait.h>
#include <linux/workqueue.h>
#include "sysload_detector_interface.h"

#define ROOT_ID    0
#define SYSTEM_ID  1000
#define DIR_LIMIT  0775
#define FILE_MODE  0664

#define UTC_8 (8 * 3600)
#define LINE_MAX_SIZE   130
#define FILE_PATH_SIZE  128
#define LINE_BUFF_COUNT 8192
#define DATA_PART_WAIT_TIME 1000

#define MODULE_PARAMS_MAGIC 0xE7E3A150

struct line_log_content {
	int64_t tv_sec;
	char buffer[LINE_BUFF_SIZE];
};

struct ringbuff_store {
	char current_file_path[FILE_PATH_SIZE];
	int max_count;
	int save_count;
	int index_begin;
	int index;
	struct semaphore ringbuff_sem;
	struct line_log_content line_content[LINE_BUFF_COUNT];
};

// common
int copy_file_init(const char *src_path, const char *dst_path);
int sysload_detector_common_init(void);
void sysload_detector_common_exit(void);
int handle_ioctl_set_monitor_params(struct module_params_t __user *user_params);

// ringbuff
struct ringbuff_store *create_log_ringbuff(const char *path, int max_count_to_save);
void destroy_log_ringbuff(struct ringbuff_store *ptr);
int ringbuff_log_backup(struct ringbuff_store *ringbuff);
int save_ringbuff_log(struct ringbuff_store *ringbuff);
int write_ringbuff_log(struct ringbuff_store *ringbuff, const char *content, int size);
int find_ringbuff_log(struct ringbuff_store *ringbuff, struct ringbuff_log_info *info);

//main_work
void run_main_work(void);

// driver
int __init sysload_dev_init(void);
void __exit sysload_dev_exit(void);
#endif /* _CORE_DFX_SYSLOAD_DETECTOR_H */

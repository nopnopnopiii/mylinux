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
#include "common_core.h"
#include "sysload_detector_interface.h"
#include "log_store.h"
#define ACQUISITION_INTERVAL (60 * 30)

int find_ringbuff_log(struct ringbuff_store *ringbuff, struct ringbuff_log_info *info)
{
	if (unlikely(!info)) {
		print_err("info is NULL!\n");
		return -EINVAL;
	}

	if (unlikely(!ringbuff)) {
		print_err("ringbuff is NULL!\n");
		return -EINVAL;
	}
	int ret = 0;
	int i, end;
	int need_idx = 0;
	int64_t need_log_time = info->needed_sec_timestamp;
	struct line_log_content *line_content = NULL;
	struct summary_log_line_info *line = NULL;
	unsigned long long start_time = ktime_get_ns();

	down(&ringbuff->ringbuff_sem);
	i = ringbuff->index - 1 < 0 ? LINE_BUFF_COUNT - 1 : ringbuff->index - 1;
	end = ringbuff->index_begin - 1 < 0 ? LINE_BUFF_COUNT - 1 : ringbuff->index_begin - 1;
	while (i != end) {
		line_content = &ringbuff->line_content[i];
		line = &info->line[need_idx];

		if (line_content->tv_sec < need_log_time &&
			line_content->tv_sec >= need_log_time - ACQUISITION_INTERVAL) {
			line->sec_timestamp = line_content->tv_sec;
			ret = strcpy_s(line->buffer, sizeof(line->buffer), line_content->buffer);
			if (ret != EOK) {
				line->buffer[0] = '\0';
				print_err("line content strcpy_s failed\n");
			}
			line->buffer[sizeof(line->buffer) - 1] = '\0';
			print_info("find_ringbuff_log %lld, %s\n", line_content->tv_sec, line_content->buffer);
			if (++need_idx >= SUMMARY_LOG_INFO_MAX_SIZE)
				break;
		}

		i = (i + LINE_BUFF_COUNT - 1) % LINE_BUFF_COUNT;

		if (is_timeout(start_time, TIME_OUT_LIMIT)) {
			print_err("find ringbuff log timeout!\n");
			ret = -ETIMEDOUT;
			break;
		}
	}

	up(&ringbuff->ringbuff_sem);
	return ret;
}

int write_ringbuff_log(struct ringbuff_store *ringbuff, const char *content, int size)
{
	if (unlikely(!content)) {
		print_err("content is NULL\n");
		return -EINVAL;
	}

	if (unlikely(size > LINE_BUFF_SIZE)) {
		print_err("size is : %d, over LINE_BUFF_SIZE\n", size);
		size = LINE_BUFF_SIZE;
	}

	if (unlikely(!ringbuff)) {
		print_err("ringbuff is NULL!\n");
		return -EINVAL;
	}
	int ret = 0;
	struct timespec64 ts;

	down(&ringbuff->ringbuff_sem);
	ktime_get_real_ts64(&ts);
	ringbuff->line_content[ringbuff->index].tv_sec = ts.tv_sec;
	ret = strncpy_s(ringbuff->line_content[ringbuff->index].buffer, LINE_BUFF_SIZE, content, size);
	if (unlikely(ret != EOK)) {
		print_err("line content strncpy_s failed\n");
		up(&ringbuff->ringbuff_sem);
		return -ret;
	}

	ringbuff->index = (ringbuff->index + 1 + LINE_BUFF_COUNT) % LINE_BUFF_COUNT;
	if (ringbuff->index <= ringbuff->index_begin)
		ringbuff->index_begin = (ringbuff->index + 1 + LINE_BUFF_COUNT) % LINE_BUFF_COUNT;

	if (++ringbuff->save_count >= ringbuff->max_count) {
		ringbuff->save_count = 0;
		save_ringbuff_log(ringbuff);
	}
	up(&ringbuff->ringbuff_sem);
	
	return 0;
}

static int assembly_line_log(const struct line_log_content *entry, char *buffer, size_t out_size)
{
	struct rtc_time tm;
	(void)memset_s(&tm, sizeof(tm), 0, sizeof(tm));

	rtc_time64_to_tm(entry->tv_sec + UTC_8, &tm);
	return snprintf_s(buffer, out_size, out_size - 1, "%02d-%02d %02d:%02d:%02d %s\n",
		tm.tm_mon + 1, tm.tm_mday, tm.tm_hour, tm.tm_min, tm.tm_sec, entry->buffer);
}

int save_ringbuff_log(struct ringbuff_store *ringbuff)
{
	if (unlikely(!ringbuff)) {
		print_err("ringbuff error!\n");
		return 0;
	}
	int fd = -1;
	int ret = -1;
	int res = -1;
	int i = 0;
	char buffer[LINE_MAX_SIZE];
	unsigned long long start_time = ktime_get_ns();	

	fd = ksys_open(ringbuff->current_file_path, O_CREAT | O_WRONLY | O_TRUNC, FILE_MODE);
	if (fd < 0) {
		print_err("sysload_info open failed\n");
		return ERR_PTR(fd);
	}

	i = ringbuff->index_begin;
	while (i != ringbuff->index) {
		(void)memset_s(buffer, sizeof(buffer), 0, sizeof(buffer));
		ret = assembly_line_log(&ringbuff->line_content[i], buffer, sizeof(buffer));
		if (likely(ret > 0)) {
			res = ksys_write(fd, buffer, ret);
			if (res < 0)
				print_err("write is error ret %d!\n", res);
		} else
			print_err("assembly_line_log failed\n");

		if (++i >= LINE_BUFF_COUNT)
			i = 0;

		if (is_timeout(start_time, TIME_OUT_LIMIT)) {
			print_err("save ringbuff log timeout!\n");
			break;
		}
	}
	ksys_close(fd);
	ksys_sync();
	change_own(ringbuff->current_file_path, ROOT_ID, SYSTEM_ID);
	return 0;
}

int ringbuff_log_backup(struct ringbuff_store *ringbuff)
{
	if (unlikely(!ringbuff)) {
		print_err("ringbuff error!\n");
		return 0;
	}
	int ret = 0;
	char backup_file_path[FILE_PATH_SIZE];

	ret = snprintf_s(backup_file_path, FILE_PATH_SIZE, FILE_PATH_SIZE - 1, "%s.last", ringbuff->current_file_path);
	if (ret <= 0)
		print_err("snprintf_s failed %d\n", ret);
	ksys_rename(ringbuff->current_file_path, backup_file_path);
	return 0;
}

struct ringbuff_store *create_log_ringbuff(const char *path, int max_count_to_save)
{
	int ret = 0;
	struct ringbuff_store *p = NULL;

	p = vzalloc(sizeof(struct ringbuff_store));
	if (!p)
		return NULL;
	ret = strcpy_s(p->current_file_path, sizeof(p->current_file_path), path);
	if (ret) {
		print_err("path strcpy_s failed %d\n", ret);
		vfree(p);
		return NULL;
	}
	sema_init(&p->ringbuff_sem, 1);
	p->save_count = 0;
	p->max_count = max_count_to_save;
	p->index_begin = 0;
	p->index = 0;
	return p;
}

void destroy_log_ringbuff(struct ringbuff_store *ptr)
{
	if (!ptr)
		return;
	vfree(ptr);
}

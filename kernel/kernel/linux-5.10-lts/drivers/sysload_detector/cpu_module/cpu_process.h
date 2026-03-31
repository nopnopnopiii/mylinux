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
#ifndef DFX_SYSLOAD_DETECTOR_CPU_PROCESS_H
#define DFX_SYSLOAD_DETECTOR_CPU_PROCESS_H

#include <linux/list.h>
#include <linux/kthread.h>
#include "sysload_detector_interface.h"

#define IOCTRL_COLLECT_CPU_MAGIC 0
#define COLLECT_PROC_COUNT	 4
#define COLLECT_ALL_PROC	 1
#define COLLECT_THREAD_COUNT	 5
#define COLLECT_THE_THREAD	 7

#define IOCTRL_COLLECT_PROC_COUNT _IOR(IOCTRL_COLLECT_CPU_MAGIC, COLLECT_PROC_COUNT, unsigned int)
#define IOCTRL_COLLECT_ALL_PROC _IOR(IOCTRL_COLLECT_CPU_MAGIC,	\
		COLLECT_ALL_PROC, struct collection_process_cpu_entry)
#define IOCTRL_COLLECT_THREAD_COUNT _IOR(IOCTRL_COLLECT_CPU_MAGIC, \
		COLLECT_THREAD_COUNT, struct collection_thread_count)
#define IOCTRL_COLLECT_THE_THREAD _IOR(IOCTRL_COLLECT_CPU_MAGIC, \
		COLLECT_THE_THREAD, struct collection_thread_cpu_entry)

struct collection_process_cpu_item {
	int pid;
	unsigned int thread_total;
	unsigned long long min_flt;
	unsigned long long maj_flt;
	unsigned long long cpu_usage_utime;
	unsigned long long cpu_usage_stime;
	unsigned long long cpu_load_time;
};

struct collection_process_filter {
	int uid;
	int pid;
	int tid;
};

struct collection_process_cpu_entry {
	int magic;
	unsigned int total_count;
	unsigned int cur_count;
	struct collection_process_filter filter;
	struct collection_process_cpu_item datas[];
};


struct collection_thread_count {
	int pid;
	unsigned int thread_count;
};

struct collection_thread_cpu_item {
	int tid;
	char name[HMCAP_THREAD_NAME_SIZE];
	unsigned long long cpu_usage_utime;
	unsigned long long cpu_usage_stime;
	unsigned long long cpu_load_time;
};

struct collection_thread_filter {
	int uid;
	int pid;
	int tid;
};

struct collection_thread_cpu_entry {
	int magic;
	unsigned int total_count;
	unsigned int cur_count;
	struct collection_thread_filter filter;
	struct collection_thread_cpu_item datas[];
};

enum proc_state {
	DIED = 0,
	ALIVE
};

struct process_cpu_item {
	int pid;
	char name[HMCAP_THREAD_NAME_SIZE];
	unsigned int thread_total;
	unsigned long long curr_running_time_ms;
	unsigned long long prev_running_time_ms;
	int now_usage;
	enum proc_state pstate;
	struct list_head list;
};

struct thread_cpu_item {
	int pid;
	int tid;
	char name[HMCAP_THREAD_NAME_SIZE];
	unsigned long long curr_running_time_ms;
	unsigned long long prev_running_time_ms;
	int now_usage;
	enum proc_state tstate;
	struct list_head list;
};

bool collect_proc_thread_info(int top_n);
void stop_collect_proc_thread_info(void);
struct process_cpu_item **obtain_process_info(int *pro_count);
struct thread_cpu_item **obtain_thread_info(int *thread_count);
#endif /* DFX_SYSLOAD_DETECTOR_CPU_COMMON_H */

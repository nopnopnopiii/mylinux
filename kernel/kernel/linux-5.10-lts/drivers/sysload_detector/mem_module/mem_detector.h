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
#ifndef DFX_SYSLOAD_DETECTOR_MEM_COMMON_H
#define DFX_SYSLOAD_DETECTOR_MEM_COMMON_H

#include "sysload_detector_interface.h"

#define MEM_THRESHOLD_NORMAL  800
#define MEM_THRESHOLD_WARNING 400
#define MEM_THRESHOLD_FAULTY  200

#define PERCENT_FLUCTUATE_120(x) (((x) * 120) / 100)

#define AVAILABLE_MEM_INDEX  2
#define MEMVIEW_SIZE  (64 * BF_SIZE_1K)
#define MEMTRACK_SIZE (64 * BF_SIZE_1K)
#define GPUINFO_SIZE  (64 * BF_SIZE_1K)
#define KB_TO_MB(kb) ((kb) / BF_SIZE_1K)
#define BYTES_TO_KB(bytes) ((bytes) / (BF_SIZE_1K))
#define BYTES_TO_MB(bytes) ((bytes) / (BF_SIZE_1K * BF_SIZE_1K))

#define MAGIC_PROC_CPUTIME 6
#define PROCESS_STATE_ACTIVE 1

#define MAX_HIGH_LIST_COUNT 10

struct meminfo_entry {
	const char *key;
	unsigned long val;
};

struct proc_mem_item {
	unsigned int pid;
	char name[HMCAP_THREAD_NAME_SIZE];
	unsigned long long rss;
	unsigned long long drv;
	unsigned long long kmem;
	unsigned long long vm;
	unsigned long long swap;
	unsigned long long total_mem;  // rss + drv + swap
};

struct proc_prio_info {
	char proc_name[HMCAP_THREAD_NAME_SIZE];
	int high_count;
	struct proc_prio_info *high_list[MAX_HIGH_LIST_COUNT];
	struct hlist_node hash_node;
};

struct proc_dma_info {
	int  pid;
	char proc_name[HMCAP_THREAD_NAME_SIZE];
	unsigned long long size_bytes;
	int  magic;
};

int collect_sys_meminfo(void);
bool obtain_mem_available(uint64_t *mem_available);
unsigned int obtain_sys_meminfo(struct meminfo_entry **meminfo);
int collect_proc_meminfo(u64 timestamp);
int obtain_proc_meminfo(struct proc_mem_item **info);
int obtain_proc_dma_info(struct proc_dma_agg_map **info);
int obtain_gpumem_proc_info(char *content, int max_len);
int dmaheap_memtrack_show(struct seq_file *s, void *d);
int dubai_proc_mem_request(void *stat, int *count, size_t size);
int dubai_proc_mem_reclaim_request(void *reclaim_info, size_t size);
bool collect_proc_dma_info(void);
void destroy_dma_prio_hash(void);
#endif /* DFX_SYSLOAD_DETECTOR_MEM_COMMON_H */

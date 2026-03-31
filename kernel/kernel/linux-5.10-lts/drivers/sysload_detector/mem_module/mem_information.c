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
#include <linux/syscalls.h>
#include <linux/sched/task.h>
#include <linux/sched/signal.h>
#include <linux/sort.h>
#include "mem_detector.h"

/* active process count */
#define MAX_STAT_ENTRY_COUNT	2524

struct memstat_process_entry {
	uint64_t swap;
	uint64_t drv;
	uint64_t kmem;
	uint64_t vm;
	uint64_t rss;
	char name[HMCAP_THREAD_NAME_SIZE];
};

struct mem_transmit_data {
	unsigned long long timestamp;
	int type;
	int count;
	struct memstat_process_entry entries[0];
};

struct mem_info {
	int length;
	int magic;
	struct mem_transmit_data transmit[0];
};

struct proc_pid {
	char name[HMCAP_THREAD_NAME_SIZE];
	int pid;
};

struct memstat_reclaim_entry {
	uint64_t watermark;
	uint64_t avail_buf;
	uint64_t async_requested;
	uint64_t async_reclaimed;
	uint64_t sync_requested;
	uint64_t sync_reclaimed;
	uint64_t hyperhold_stat;
};
#define DUBAI_MEM_RECLAIM_INFO_SIZE (sizeof(struct memstat_reclaim_entry))

#define MEM_INFO_SIZE(count)	(sizeof(struct mem_info) \
					+ sizeof(struct mem_transmit_data) \
					+ (count) * sizeof(struct memstat_process_entry))
static unsigned char g_mem_info[MEM_INFO_SIZE(MAX_STAT_ENTRY_COUNT)];
static struct proc_mem_item g_proc_meminfo[MAX_STAT_ENTRY_COUNT];
static unsigned int g_proc_count;

static bool fill_proc_mem_entry(struct memstat_process_entry *entries)
{
	int ret = 0;
	struct proc_mem_item *procs_mem = NULL;
	struct proc_mem_item *proc_mem = NULL;

	procs_mem = (struct proc_mem_item *)g_proc_meminfo;
	if (g_proc_count >= MAX_STAT_ENTRY_COUNT) {
		print_err("exceeded max stat entry count: %u\n", g_proc_count);
		return false;
	}
	proc_mem = &procs_mem[g_proc_count];
	proc_mem->pid = 0;
	proc_mem->rss = entries->rss;
	proc_mem->drv = entries->drv;
	proc_mem->kmem = entries->kmem;
	proc_mem->vm = entries->vm;
	proc_mem->swap = entries->swap;
	proc_mem->total_mem = proc_mem->rss + proc_mem->drv + proc_mem->swap;
	ret = strncpy_s(proc_mem->name, sizeof(proc_mem->name), entries->name, sizeof(entries->name));
	if (unlikely(ret != EOK)) {
		print_err("proc_mem name get failed\n");
		return false;
	}
	g_proc_count++;

	return true;
}

static void mem_info_init(struct mem_info *stat, long long timestamp)
{
	struct mem_transmit_data *transmit = stat->transmit;

	(void)memset_s(transmit->entries, transmit->count * sizeof(struct memstat_process_entry),
		       0, transmit->count * sizeof(struct memstat_process_entry));
	stat->length = 0;
	stat->magic = MAGIC_PROC_CPUTIME;
	transmit->timestamp = timestamp;
	transmit->type = PROCESS_STATE_ACTIVE;
	transmit->count = 0;
}

static int compare_processes(const void *a, const void *b)
{
	struct proc_mem_item *p1 = (struct proc_mem_item *)a;
	struct proc_mem_item *p2 = (struct proc_mem_item *)b;

	return (p1->total_mem > p2->total_mem) ? -1 : (p1->total_mem < p2->total_mem ? 1 : 0);
}

int collect_proc_meminfo(u64 timestamp)
{
	unsigned int i;
	int rc = 0;

	g_proc_count = 0;
	struct mem_info *stat = (struct mem_info *)g_mem_info;

	mem_info_init(stat, timestamp);
	rc = dubai_proc_mem_request((void *)(&stat->transmit->entries[0]),
					&stat->transmit->count,
					MEM_INFO_SIZE(MAX_STAT_ENTRY_COUNT));
	int count = stat->transmit->count;

	for (i = 0; i < count; ++i)
		fill_proc_mem_entry(&stat->transmit->entries[i]);

	sort(g_proc_meminfo, g_proc_count, sizeof(struct proc_mem_item), compare_processes, NULL);
	return rc;
}

int obtain_proc_meminfo(struct proc_mem_item **info)
{
	*info = g_proc_meminfo;
	return g_proc_count;
}

struct meminfo_entry g_meminfo[] = {
	{"MemTotal", 0},
	{"MemFree", 0},
	{"MemAvailable", 0},
	{"Active(anon)", 0},
	{"Inactive(anon)", 0},
	{"Active(file)", 0},
	{"Inactive(file)", 0},
	{"AshmemUsed", 0},
	{"CmaTotal", 0},
	{"CmaUsed", 0},
	{"KernZoneFree", 0},
	{"KernZoneTotal", 0},
	{"LDKVmallocUsed", 0},
	{"LDKSlab", 0},
	{"IonTotalCache", 0},
	{"IonTotalUsed", 0},
	{"GpuTotalUsed", 0},
	{"ReclaimAvailBuffer", 0},
	{"PAGE-anon", 0},
	{"PAGE-file", 0},
	{"PAGE-slab", 0},
	{"PAGE-pgtable", 0},
	{"PAGE-iomem", 0},
	{"SwapTotal", 0},
	{"SwapFree", 0},
};

static const unsigned int meminfo_size = sizeof(g_meminfo) / sizeof(struct meminfo_entry);

static bool match_meminfo_name(const char *str, size_t len, int *index)
{
	int i;
	bool is_find = false;

	for (i = *index; i < meminfo_size; ++i) {
		if (strlen(g_meminfo[i].key) == len && strncmp(g_meminfo[i].key, str, len) == 0) {
			is_find = true;
			*index = i;
			break;
		}
	}
	for (i = 0; !is_find && i < *index; ++i) {
		if (strlen(g_meminfo[i].key) == len && strncmp(g_meminfo[i].key, str, len) == 0) {
			is_find = true;
			*index = i;
			break;
		}
	}
	return is_find;
}

static int parse_meminfo(char *input)
{
	char *per_line = NULL;
	char *save_ptr = NULL;
	int count = 0, index = 0;
	const char *str_delimit = "\n\r";

	for (per_line = strtok_s(input, str_delimit, &save_ptr); per_line; per_line = strtok_s(NULL, str_delimit, &save_ptr)) {
		char *key_end = strchr(per_line, ':');

		if (!key_end)
			continue;
		// extract key
		size_t key_len = key_end - per_line;

		if (!match_meminfo_name(per_line, key_len, &index)) {
			continue;
		}

		char *num_start = NULL;
		unsigned int start = 0;
		unsigned int end = 0;

		if (!find_digit_string(key_end, &start, &end))
			continue;

		num_start = key_end + start;
		if ((int)end < (int)strlen(key_end) - 1)
			key_end[end + 1] = '\0';
		// extract numeric part
		unsigned long num;

		if (index < meminfo_size) {
			if (!kstrtoul(num_start, 0, &num)) {
				g_meminfo[index].val = num;
				count++;
			}
		} else {
			index = 0;
		}
	}
	return count;
}

int collect_sys_meminfo(void)
{
	int i;
	int ret = 0;
	char *buff = NULL;
	for (i = 0; i < meminfo_size; i++)
		g_meminfo[i].val = 0;

	buff = vzalloc(MEMVIEW_SIZE);
	if (!buff)
		return -ENOMEM;

	(void)memset_s(buff, MEMVIEW_SIZE, 0, MEMVIEW_SIZE);
	read_file("/proc/memview", buff, MEMVIEW_SIZE);
	buff[MEMVIEW_SIZE - 1] = '\0';
	ret = parse_meminfo(buff);

	vfree(buff);
	return ret;
}

unsigned int obtain_sys_meminfo(struct meminfo_entry **meminfo)
{
	*meminfo = g_meminfo;
	return meminfo_size;
}

bool obtain_mem_available(uint64_t *mem_available)
{
	int rc = 0;
	struct memstat_reclaim_entry reclaim_info;

	rc = dubai_proc_mem_reclaim_request(&reclaim_info, DUBAI_MEM_RECLAIM_INFO_SIZE);
	if (rc == 0)
		*mem_available = reclaim_info.avail_buf;

	return rc == 0;
}

int obtain_gpumem_proc_info(char *content, int max_len)
{
	int ret = 0;

	ret = read_file("/proc/gpumem_process_info", content, max_len);
	if (ret <= 0) {
		print_err("read /proc/gpumem_process_info failed.\n");
		return -1;
	}

	return ret;
}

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
#include <linux/hashtable.h>
#include <linux/jhash.h>
#include "mem_detector.h"

#define MAX_DMA_ENTRY_COUNT 2524
#define MAX_DMA_AGG_COUNT 256
#define DMA_TABLE_SIZE 6 /* bits: 64 entries */
#define EXPECTED_FIELD_COUNT  4
#define SKIP_LINE_PREFIX      "Total"
#define SKIP_PREFIX_LEN       5
#define PROC_NAME_MAX_LEN     HMCAP_THREAD_NAME_SIZE

DEFINE_HASHTABLE(proc_rule_hash_table, DMA_TABLE_SIZE);

static DEFINE_MUTEX(g_proc_dma_lock);

static int g_dma_dedup_count;
static int g_dma_agg_count;
static struct proc_dma_info g_proc_dma_dedup[MAX_DMA_ENTRY_COUNT];
static struct proc_dma_agg_map g_proc_dma_agg[MAX_DMA_AGG_COUNT];

static struct file_handler g_proc_dma_handler;
static bool parse_dma_line(char *line, void *data);

enum prio_level {
	PRIO_UNKNOWN = 0,
	PRIO_LOW,
	PRIO_EQUAL,
	PRIO_HIGH,
};

static const char *g_prio_rules[] = {
	"surfaceflinger", "composer@2.1-se", "anco_service_br", "render_service", "composer_host", NULL,
	"CameraDaemon", "hiaiserver", NULL,  //  end of the rule group
	"media_service", "av_codec_servic", NULL,
	"codec_host", "allocator_host", NULL,
	"mediaswcodec", NULL,
	"media_analysis", "app.hiai.vision", "hiaiserver", NULL,
	"camera_service", NULL,
	NULL  // end of the entire rule list 
};

static u32 calc_process_hash(const char *name)
{
	if (!name) {
		print_err("Invalid process name\n");
		return 0;
	}

	return jhash(name, strlen(name), 0);
}

static int cmp_by_dma_magic(const void *a, const void *b)
{
	struct proc_dma_info *p1 = (struct proc_dma_info *)a;
	struct proc_dma_info *p2 = (struct proc_dma_info *)b;

	if (p1->magic > p2->magic)
		return -1;
	if (p1->magic < p2->magic)
		return 1;

	return (p1->pid > p2->pid) ? -1 : (p1->pid < p2->pid ? 1 : 0);
}

static int cmp_by_pid_keep_valid(const void *a, const void *b)
{
	struct proc_dma_info *p1 = (struct proc_dma_info *)a;
	struct proc_dma_info *p2 = (struct proc_dma_info *)b;

	if (p1->size_bytes == 0 && p2->size_bytes != 0)
		return 1;
	if (p1->size_bytes != 0 && p2->size_bytes == 0)
		return -1;

	return (p1->pid > p2->pid) ? -1 : (p1->pid < p2->pid ? 1 : 0);
}

static int cmp_by_dma_size(const void *a, const void *b)
{
	struct proc_dma_agg_map *p1 = (struct proc_dma_agg_map *)a;
	struct proc_dma_agg_map *p2 = (struct proc_dma_agg_map *)b;

	return (p1->total_size > p2->total_size) ? -1 : (p1->total_size < p2->total_size ? 1 : 0);
}

static struct proc_prio_info *find_proc_in_hash_table(const char *name)
{
	struct proc_prio_info *info;
	u32 hash = calc_process_hash(name);

	hash_for_each_possible(proc_rule_hash_table, info, hash_node, hash) {
		if (str_equal(info->proc_name, name)) {
			return info;
		}
	}

	return NULL;
}

static struct proc_prio_info *add_proc_to_hash_table(const char *name)
{
	u32 hash;
	struct proc_prio_info *info = NULL;

	info = kmalloc(sizeof(struct proc_prio_info), GFP_KERNEL);
	if (!info) {
		print_err("Failed to allocate memory for %s\n", name);
		return NULL;
	}

	if (strcpy_s(info->proc_name, PROC_NAME_MAX_LEN, name) != EOK) {
		print_err("strcpy_s failed, name: %s\n", name);
		kfree(info);
		return NULL;
	}

	info->high_count = 0;
	(void)memset_s(info->high_list, sizeof(info->high_list), 0, sizeof(info->high_list));

	hash = calc_process_hash(name);
	hash_add(proc_rule_hash_table, &info->hash_node, hash);

	return info;
}

static void establish_prio_link(struct proc_prio_info *prev, struct proc_prio_info *curr)
{
	int i, copy_count;

	copy_count = min(prev->high_count, MAX_HIGH_LIST_COUNT - curr->high_count);
	for (i = 0; i < copy_count; ++i)
		curr->high_list[curr->high_count++] = prev->high_list[i];

	if (curr->high_count < MAX_HIGH_LIST_COUNT)
		curr->high_list[curr->high_count++] = prev;
	else
		print_err(KERN_WARNING "high_list full for %s\n", curr->proc_name);

}

static void init_process_priorities(void)
{
	int group_count = 0;
	const char **rule_ptr = g_prio_rules;
	struct proc_prio_info *prev_info = NULL;
	struct proc_prio_info *curr_info = NULL;

	hash_init(proc_rule_hash_table);
	while (*rule_ptr != NULL) {
		curr_info = find_proc_in_hash_table(*rule_ptr);
		if (!curr_info) {
			curr_info = add_proc_to_hash_table(*rule_ptr);
			if (!curr_info) {
				rule_ptr++;
				continue;
			}
		}

		if (prev_info)
			establish_prio_link(prev_info, curr_info);

		prev_info = curr_info;
		rule_ptr++;

		/* skip group separator (NULL) and move to next rule group */
		if (*rule_ptr == NULL && *(rule_ptr + 1) != NULL) {
			prev_info = NULL;
			group_count++;
			rule_ptr++;
		}
	}

}

static bool is_proc_in_high_list(const struct proc_prio_info *proc_info, const char *proc_name) {
	if (!proc_info || !proc_name) {
		print_err("param is error\n");
		return false;
	}

	for (int i = 0; i < proc_info->high_count; ++i) {
		if (str_equal(proc_info->high_list[i]->proc_name, proc_name))
			return true;
	}

	return false;
}

static enum prio_level get_proc_prio_level(const struct proc_dma_info *cur, const struct proc_dma_info *old)
{
	if (!cur || !old)
		return PRIO_UNKNOWN;

	struct proc_prio_info *cur_info = find_proc_in_hash_table(cur->proc_name);
	struct proc_prio_info *old_info = find_proc_in_hash_table(old->proc_name);

	if (!cur_info)
		return PRIO_HIGH;
	if (!old_info)
		return PRIO_LOW;

	bool cur_in_old_high = is_proc_in_high_list(old_info, cur->proc_name);
	bool old_in_cur_high = is_proc_in_high_list(cur_info, old->proc_name);
	if (cur_in_old_high && !old_in_cur_high)
		return PRIO_HIGH;

	if (old_in_cur_high && !cur_in_old_high)
		return PRIO_LOW;

	return PRIO_EQUAL;
}

static void process_magic_group(struct proc_dma_info *arr, int group_start, int group_end)
{	

	if (group_end - group_start <= 1)
		return;
	int i, highest_prio_index;
	enum prio_level res;

	highest_prio_index = group_start;
	for (i = group_start + 1; i < group_end; i++) {
		if (arr[i].pid == arr[i - 1].pid) {
			arr[i].size_bytes = 0;
			continue;
		}

		res = get_proc_prio_level(&arr[i], &arr[highest_prio_index]);
		if (res == PRIO_HIGH) {
			arr[i].size_bytes = arr[highest_prio_index].size_bytes;
			arr[highest_prio_index].size_bytes = 0;
			highest_prio_index = i;
		} else if (res == PRIO_LOW) {
			arr[i].size_bytes = 0;
		} else if (res == PRIO_EQUAL && arr[i].size_bytes == arr[highest_prio_index].size_bytes) {
			arr[i].size_bytes /= 2;
			arr[highest_prio_index].size_bytes /= 2;
		}
	}

}

static void filter_dma_info_by_priority(struct proc_dma_info *arr, const int count)
{
	if (!arr || count == 0) {
		print_err("some param is invalid\n");
		return;
	}
	int group_start, group_end;

	sort(arr, count, sizeof(struct proc_dma_info), cmp_by_dma_magic, NULL);

	group_start = 0;
	while (group_start < count) {
		int current_magic = arr[group_start].magic;
		group_end = group_start;

		while (group_end < count && arr[group_end].magic == current_magic) {
			group_end++;
		}

		process_magic_group(arr, group_start, group_end);

		group_start = group_end;

	}
}

static int agg_dma_size_by_pid(struct proc_dma_info *arr, int *dma_count, struct proc_dma_agg_map *agg_buf)
{
	if (!arr || !dma_count || !agg_buf || *dma_count == 0) {
		print_err("some param is invaild\n");
		return 0;
	}
	int i;
	int valid_count = 0;
	int agg_count = 0;

	sort(arr, *dma_count, sizeof(struct proc_dma_info), cmp_by_pid_keep_valid, NULL);
	while (valid_count < *dma_count && arr[valid_count].size_bytes > 0)
		valid_count++;

	if (valid_count == 0)
		return 0;

	*dma_count = valid_count;
	for (i = 0; i < valid_count; i++) {
		if (i == 0 || arr[i].pid != arr[i-1].pid)  {
			if (agg_count >= MAX_DMA_AGG_COUNT) {
				print_err("agg_buf buffer overflow\n");
				break;
			}

			agg_buf[agg_count].pid = arr[i].pid;
			agg_buf[agg_count].total_size = arr[i].size_bytes;
			agg_buf[agg_count].start_idx = i;
			agg_buf[agg_count].end_idx = i;
			agg_buf[agg_count].entry_cnt = 1;
			if (strcpy_s(agg_buf[agg_count].proc_name, PROC_NAME_MAX_LEN, arr[i].proc_name) != EOK)
				print_err("strcpy_s failed, name: %s\n", arr[i].proc_name);
			agg_count++;
		} else {
			agg_buf[agg_count - 1].entry_cnt += 1;
			agg_buf[agg_count - 1].end_idx = i;
			agg_buf[agg_count - 1].total_size += arr[i].size_bytes;
		}

	}

	return agg_count;
}

static bool parse_dma_line(char *line, void *data)
{
	if (!line || !data)
		return false;

	if (strncmp(line, SKIP_LINE_PREFIX, SKIP_PREFIX_LEN) == 0)
		return false;

	int match_cnt = 0;
	struct proc_dma_info *item = NULL;
	struct proc_dma_info *dma_items = NULL;

	dma_items = (struct proc_dma_info *)data;
	item = &dma_items[g_dma_dedup_count];
	match_cnt = sscanf_s(line, "%s %d %*d %llu %d %*d %*s %*s %*s %*d %*d %*s %*s", 
			     item->proc_name, sizeof(item->proc_name), &item->pid, &item->size_bytes, &item->magic);
	if (match_cnt != EXPECTED_FIELD_COUNT) {
		print_err("Failed to parse DMA line: \"%s\". sscanf returned %d\n", line, match_cnt);
		return false;
	}

	g_dma_dedup_count++;
	return true;
}

static void init_dma_handler(void)
{
	g_proc_dma_handler.filename = "/proc/process_dmabuf_info";
	g_proc_dma_handler.parse_line = parse_dma_line;
	g_proc_dma_handler.data = g_proc_dma_dedup;
	g_proc_dma_handler.max_count = MAX_DMA_ENTRY_COUNT;
	g_proc_dma_handler.current_count = 0;
}

bool collect_proc_dma_info(void)
{
	static bool is_initialized = false;

	if (!is_initialized) {
		init_dma_handler();
		init_process_priorities();
		is_initialized = true;
	}

	mutex_lock(&g_proc_dma_lock);
	g_dma_dedup_count = 0;
	g_dma_agg_count = 0;
	(void)memset_s(g_proc_dma_agg, sizeof(g_proc_dma_agg), 0, sizeof(g_proc_dma_agg));

	/* read /proc/process_dmabuf_info */
	if (parse_proc_file(&g_proc_dma_handler) <= 0) {
		print_err("collect proc dma info failed\n");
		mutex_unlock(&g_proc_dma_lock);
		return false;
	}

	/* deduplicate DMA information based on priority rules */
	filter_dma_info_by_priority(g_proc_dma_dedup, g_dma_dedup_count);

	/* aggregate DMA information by pid */
	g_dma_agg_count = agg_dma_size_by_pid(g_proc_dma_dedup, &g_dma_dedup_count, g_proc_dma_agg);

	sort(g_proc_dma_agg, g_dma_agg_count, sizeof(struct proc_dma_agg_map), cmp_by_dma_size, NULL);		

	mutex_unlock(&g_proc_dma_lock);
	return true;
}

void destroy_dma_prio_hash(void)
{
	struct proc_prio_info *info;
	struct hlist_node *tmp;
	int bkt;

	hash_for_each_safe(proc_rule_hash_table, bkt, tmp, info, hash_node) {
		hash_del(&info->hash_node);
		kfree(info);
	}
}

int obtain_proc_dma_info(struct proc_dma_agg_map **info)
{
	int cnt = 0;

	mutex_lock(&g_proc_dma_lock);
	*info = g_proc_dma_agg;
	cnt = g_dma_agg_count;

	mutex_unlock(&g_proc_dma_lock);
	return cnt;
}

static int find_pid(int pid, struct proc_dma_agg_map *dma_info_array, int count)
{
	if (!dma_info_array || count <= 0) {
		return -ENOENT;
	}
	int i;

	for (i = 0; i < count; i++) {
		if (dma_info_array[i].pid == pid) {
			return i;
		}
	}

	return -ENOENT;
}

int find_dma_size_by_pid(int pid, unsigned long long *total_size)
{
	if (!total_size)
		return -EINVAL;
	int idx = -1;
	if (!collect_proc_dma_info()) {
		print_err("PID: %d collect proc dma info failed\n", pid);
		return -EIO;
	}

	mutex_lock(&g_proc_dma_lock);
	idx = find_pid(pid, g_proc_dma_agg, g_dma_agg_count);
	if (idx < 0) {
		print_err("can't find pid %d\n", pid);
		mutex_unlock(&g_proc_dma_lock);
		return -ENOENT;
	}

	*total_size = BYTES_TO_KB(g_proc_dma_agg[idx].total_size);
	mutex_unlock(&g_proc_dma_lock);
	return EOK;
}

int find_dma_all_pid(struct dma_req_detail_info *dma_info)
{
	if (!dma_info)
		return -EINVAL;

	int i;
	int offset = 0;
	int ret = 0;
	char *content = dma_info->all_pid_dma_info;

	if (!collect_proc_dma_info()) {
		print_err("collect proc dma info failed\n");
		return -EIO;
	}

	mutex_lock(&g_proc_dma_lock);

	for (i = 0; i < g_dma_agg_count; ++i) {
		if (i > 0) {
			ret = snprintf_s(content + offset, REQ_DMA_INFO_SIZE - offset,
					  REQ_DMA_INFO_SIZE - offset - 1, ",");
			if (ret <= 0) {
				print_err("snprintf_s failed\n");
				goto exit;
			}
			offset += ret;
		}
		ret = snprintf_s(content + offset, REQ_DMA_INFO_SIZE - offset, REQ_DMA_INFO_SIZE - offset - 1,
				"%d:%d", g_proc_dma_agg[i].pid, BYTES_TO_KB(g_proc_dma_agg[i].total_size));
		if (ret <= 0) {
			print_err("snprintf_s failed %s\n", content);
			goto exit;
		}
		offset += ret;

		if (offset >= REQ_DMA_INFO_SIZE - 1) {
			print_err("Content buffer too small, truncation likely\n");
			goto exit;;
		}
	}

	print_info("ioctl res:%s\n", content);
	mutex_unlock(&g_proc_dma_lock);
	return 0;
exit:
	mutex_unlock(&g_proc_dma_lock);
	return -ENOBUFS;
}

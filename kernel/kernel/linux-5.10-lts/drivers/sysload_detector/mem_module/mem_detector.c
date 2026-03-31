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
#include "mem_detector.h"
#include <linux/printk.h>
#include <linux/kernel.h>
#include <linux/random.h>
#include <linux/mm.h>
#include <linux/sched.h>
#include <linux/rcupdate.h>
#include <linux/page-flags.h>
#include <linux/dma-buf.h>
#include <linux/vmstat.h>
#include <linux/swap.h>
#include <linux/syscalls.h>
#include <linux/string.h>
#include <linux/slab.h>
#include <linux/ctype.h>
#include <log/log_usertype.h>
#include <linux/time.h>
#include <linux/timex.h>
#include <linux/ktime.h>
#include <linux/rtc.h>
#include "log_store.h"

#define UTC_8 (8 * 3600)
#define DEFAULT_MONITOR_INTERVAL (100 * 1000)
#define BETA_MONITOR_INTERVAL_S 10
#define SEND_EVENT_INTERVAL (10 * 60 * 1000)
#define FILE_LIMIT_SIZE (512 * BF_SIZE_1K)
#define NEWLINE_SIZE 2

static void mem_detector_handle(void);
static int running_init(unsigned long args);
static int running_exit(unsigned long args);
static int sysload_detector_set_mem_params(struct module_params_t *params, int count);

static struct hisysevent_info g_event_info = {
	.fault_type = "mem"
};

struct log_store *g_mem_log_store;
static enum fault_level_t g_last_level = LEVEL_NORMAL;
static struct sysload_module_list_node mem_moudle = {
	.data = {
		.module_name = "mem_moudle",
		.handle_time = 0,
		.time_period = DEFAULT_MONITOR_INTERVAL,
		.handle = mem_detector_handle,
		.running_init = running_init,
		.running_exit = running_exit,
		.set_monitor_params = sysload_detector_set_mem_params,
	},
};

static struct monitor_params_t g_mem_monitor_level[LEVEL_SUM_COUNT] = {
	[LEVEL_NORMAL]  = {
		.top_n = 3, .check_interval = 100, 
		.is_save = false,
		.upper_threshold = LONG_MAX, 
		.lower_threshold = MEM_THRESHOLD_NORMAL},
	[LEVEL_WARNING] = {
		.top_n = 3, .check_interval = 10,
		.is_save = true,
		.upper_threshold = PERCENT_FLUCTUATE_120(MEM_THRESHOLD_NORMAL),
		.lower_threshold = MEM_THRESHOLD_WARNING},
	[LEVEL_FAULTY] = {
		.top_n = 3, .check_interval = 2,
		.is_save = true,
		.upper_threshold = PERCENT_FLUCTUATE_120(MEM_THRESHOLD_WARNING),
		.lower_threshold = MEM_THRESHOLD_FAULTY},
	[LEVEL_CRITICAL] = {
		.top_n = 3, .check_interval = 2, .is_save = true,
		.upper_threshold = PERCENT_FLUCTUATE_120(MEM_THRESHOLD_FAULTY),
		.lower_threshold = 0},
};

static int format_process_info(char *buffer, int buffer_size, struct proc_mem_item *process)
{
	if (!buffer || !process || buffer_size <= 0)
		return -1;

	return snprintf_s(buffer, buffer_size, buffer_size - 1,
			  "{\\\"pid\\\": %d,\\\"name\\\": \\\"%s\\\",\\\"rss\\\": %d,\\\"pss\\\": %d,\\\"swapPss\\\": %d}",
			  process->pid, process->name, BYTES_TO_MB(process->rss), 0, 0);
}

static int generate_event_id(char *event_id, int event_id_size)
{
	if (!event_id || event_id_size <= 0)
		return -1;
	struct rtc_time tm;
	struct timespec64 ts;
	(void)memset_s(&tm, sizeof(tm), 0, sizeof(tm));

	ktime_get_real_ts64(&ts);
	ts.tv_sec += UTC_8;
	rtc_time64_to_tm(ts.tv_sec, &tm);

	return snprintf_s(event_id, event_id_size, event_id_size - 1, "sysload_detector_id_%04d%02d%02d%02d%02d%02d",
			  tm.tm_year + YEAR_BASE_1900, tm.tm_mon + 1, tm.tm_mday,
			  tm.tm_hour, tm.tm_min, tm.tm_sec);
}

static int format_process_list(char *output, struct proc_mem_item *processes, int top_n)
{
	if (!output || !processes || top_n <= 0)
		return -1;
	int i;
	int ret = 0;
	int offset = 0;
	char event_id[BF_SIZE_128] = {0};

	ret = generate_event_id(event_id, BF_SIZE_128);
	if (ret < 0 || ret >= BF_SIZE_128) {
		print_err("snprintf_s failed %d", ret);
		return -1;
	}

	ret = snprintf_s(output, BF_SIZE_512, BF_SIZE_512 - 1,
			 "{\\\"faultEventId\\\": \\\"%s\\\", \\\"processList\\\":[", event_id);
	offset = ret;

	for (i = 0; i < top_n; ++i) {
		if (i > 0) {
			ret = snprintf_s(output + offset, BF_SIZE_512 - offset, BF_SIZE_512 - offset - 1, ",");
			offset += ret;
		}

		ret = format_process_info(output + offset, BF_SIZE_512 - offset, &processes[i]);
		if (ret < 0 || ret >= BF_SIZE_512 - offset) {
			print_err("snprintf_s failed %d", ret);
			return -1;
		}
		offset += ret;
	}
	ret = snprintf_s(output + offset, BF_SIZE_512 - offset, BF_SIZE_512 - offset - 1, "]}");
	if (ret < 0 || ret >= BF_SIZE_512 - offset) {
		print_err("snprintf_s failed %d", ret);
		return -1;
	}

	return 0;
}

static int save_current_time_to_log(enum fault_level_t level)
{
	int ret = 0;
	struct rtc_time tm;
	struct timespec64 ts;
	char content[BF_SIZE_1K] = { 0 };

	ktime_get_real_ts64(&ts);
	tm = get_new_time();
	ret = snprintf_s(content, BF_SIZE_1K, BF_SIZE_1K - 1, "%02d-%02d %02d:%02d:%02d.%03d <%llu>\n",
			 tm.tm_mon + 1, tm.tm_mday, tm.tm_hour, tm.tm_min, tm.tm_sec,
			 (int)(ts.tv_nsec / NS_TO_MS), ktime_get_ns() / NS_TO_MS);
	if (write_content_to_file(g_mem_log_store, content, ret, level) < 0) {
		print_err("Failed to write header to file");
		return -1;
	}
	return ret;
}

static int save_system_meminfo(struct meminfo_entry *meminfo, int size, enum fault_level_t level)
{
	int i;
	int ret_sum = 0;
	int res = 0;
	char content[BF_SIZE_1K] = { 0 };

	save_current_time_to_log(level);
	res = snprintf_s(content + ret_sum, BF_SIZE_1K - ret_sum, BF_SIZE_1K - ret_sum - 1,
			 "Some System Memory Information:\n");
	ret_sum += res;
	for (i = 0; i < size; ++i) {
		res = snprintf_s(content + ret_sum, BF_SIZE_1K - ret_sum, BF_SIZE_1K - ret_sum - 1,
				 "%-18s: %5lu MB\n", meminfo[i].key, KB_TO_MB(meminfo[i].val));
		if (res <= 0) {
			print_err("snprintf_s failed %d", res);
			return -1;
		}
		ret_sum += res;
	}

	if (write_content_to_file(g_mem_log_store, content, ret_sum, level) < 0) {
		print_err("Failed to write to file");
		return -1;
	}

	return 0;
}

static int save_proc_header_to_log(enum fault_level_t level)
{
	char content[BF_SIZE_1K] = {0};
	int ret = 0;

	ret += snprintf_s(content + ret, BF_SIZE_1K - ret, BF_SIZE_1K - ret - 1,
			  "All Process Memory Information (MB):\n");
	ret += snprintf_s(content + ret, BF_SIZE_1K - ret, BF_SIZE_1K - ret - 1,
			  "%16s %9s %5s %5s %5s %6s %5s\n",
			  "Name", "MEM_USAGE", "RSS", "DRV", "KMEM", "VM", "SWAP");
	if (write_content_to_file(g_mem_log_store, content, ret, level) < 0) {
		print_err("Failed to write header to file");
		return -1;
	}
	return 0;
}

static int save_process_meminfo(struct proc_mem_item *processes, int size, enum fault_level_t level)
{
	int batch, i;
	int ret = 0;
	int batch_size = 10;
	char content[BF_SIZE_1K] = {0};
	int total_batches = (size + batch_size - 1) / batch_size;

	save_proc_header_to_log(level);

	for (batch = 0; batch < total_batches; batch++) {
		int start_idx = batch * batch_size;
		int end_idx = (start_idx + batch_size > size) ? size : start_idx + batch_size;

		(void)memset_s(content, BF_SIZE_1K, 0, BF_SIZE_1K);
		int offset = 0;

		for (i = start_idx; i < end_idx; ++i) {
			ret = snprintf_s(content + offset, BF_SIZE_1K - offset, BF_SIZE_1K - offset - 1,
					"%16s %9llu %5llu %5llu %5llu %6llu %5llu\n",
					processes[i].name, BYTES_TO_MB(processes[i].total_mem),
					BYTES_TO_MB(processes[i].rss), BYTES_TO_MB(processes[i].drv),
					BYTES_TO_MB(processes[i].kmem), BYTES_TO_MB(processes[i].vm),
					BYTES_TO_MB(processes[i].swap));
			if (ret < 0 || ret >= BF_SIZE_1K - offset) {
				print_err("Buffer overflow in sprintf at index %d", i);
				return -1;
			}
			offset += ret;
		}
		if (write_content_to_file(g_mem_log_store, content, offset, level) < 0) {
			print_err("Failed to write batch %d to file", batch);
			return -1;
		}
	}

	if (write_content_to_file(g_mem_log_store, "\n", 1, level) < 0) {
		print_err("Failed to write to file");
		return -1;
	}
	return 0;
}

static int save_dma_header(enum fault_level_t level)
{
	char content[BF_SIZE_512] = {0};
	int ret = 0;

	ret += snprintf_s(content + ret, BF_SIZE_512 - ret, BF_SIZE_512 - ret - 1,
			  "All Process DMA Information (KB):\n");
	ret += snprintf_s(content + ret, BF_SIZE_512 - ret, BF_SIZE_512 - ret - 1,
			  "%6s %16s %9s\n", "PID", "Name", "ION");
	if (write_content_to_file(g_mem_log_store, content, ret, level) < 0) {
		print_err("Failed to write header to file");
		return -1;
	}
	return 0;
}

static int save_process_dma(struct proc_dma_agg_map *processes, int size, enum fault_level_t level)
{
	if (!processes || size <= 0)
		return -ENAVAIL;
	int batch, i;
	int ret = 0;
	int batch_size = 10;
	char content[BF_SIZE_1K] = { 0 };
	int total_batches = (size + batch_size - 1) / batch_size;

	if (save_dma_header(level) < 0)
		return -1;

	for (batch = 0; batch < total_batches; batch++) {
		int start_idx = batch * batch_size;
		int end_idx = (start_idx + batch_size > size) ? size : start_idx + batch_size;

		(void)memset_s(content, BF_SIZE_1K, 0, BF_SIZE_1K);
		int offset = 0;

		for (i = start_idx; i < end_idx; ++i) {
			if (processes[i].pid <= 0)
				break;
			ret = snprintf_s(content + offset, BF_SIZE_1K - offset, BF_SIZE_1K - offset - 1,
					 "%6d %16s %9llu\n",processes[i].pid,
					 processes[i].proc_name, BYTES_TO_KB(processes[i].total_size));
			if (ret < 0 || ret >= BF_SIZE_1K - offset) {
				print_err("Buffer overflow in sprintf at index %d", i);
				return -1;
			}
			offset += ret;
		}
		if (write_content_to_file(g_mem_log_store, content, offset, level) < 0) {
			print_err("Failed to write batch %d to file", batch);
			return -1;
		}
	}

	if (write_content_to_file(g_mem_log_store, "\n", 1, level) < 0) {
		print_err("Failed to write to file");
		return -1;
	}
	return 0;
}

static int save_dmaheap_meminfo(enum fault_level_t level)
{
	char *buf = NULL;
	struct seq_file s;
	int ret = 0;
	int content_len = 0;

	(void)memset_s(&s, sizeof(struct seq_file), 0, sizeof(struct seq_file));
	buf = (char *)kmalloc(MEMTRACK_SIZE, GFP_KERNEL);
	if (!buf) {
		ret = -ENOMEM;
		goto free_buf;
	}
	s.buf = buf;
	s.size = MEMTRACK_SIZE;
	s.count = 0;

	seq_printf(&s, "Memtrack Info (byte):\n");
	ret = dmaheap_memtrack_show(&s, NULL);
	if (ret < 0) {
		print_err("dmaheap_memtrack_show failed: %d\n", ret);
		goto free_buf;
	}

	content_len = s.count;
	if (content_len <= 0) {
		print_err("No dmaheap data to log\n");
		ret = -ENODATA;
		goto free_buf;
	}

        if (content_len > MEMTRACK_SIZE) {
                print_info("content_len (%d) exceeds MEMTRACK_SIZE\n", content_len);
                content_len = MEMTRACK_SIZE;
        }

	s.buf[content_len - 1] = '\0';
	ret = write_content_to_file(g_mem_log_store, s.buf, content_len - 1, level);
	if (ret < 0) {
		print_err("Failed to write to file\n");
		ret = -EIO;
		goto free_buf;
	}
	ret = write_content_to_file(g_mem_log_store, "\n\n", NEWLINE_SIZE, level); // Add blank line
	if (ret < 0)
		print_err("Failed to write to file");

free_buf:
        if (buf)
	        kfree(buf);
	return ret;
}

static int save_gpumem_proc_info(enum fault_level_t level)
{
	int ret = 0;
	int offset = 0;
	char *buf = NULL;

	buf = vzalloc(GPUINFO_SIZE);
	if (!buf)
		return -ENOMEM;

	offset = snprintf_s(buf, GPUINFO_SIZE, GPUINFO_SIZE - 1, "GPU Memory Process Details:\n");
        if (offset <= 0) {
                print_err("gpumem proc info failed\n");
                goto free_buf;
        }

	ret = obtain_gpumem_proc_info(buf + offset, GPUINFO_SIZE - offset);
	if (ret <= 0)
		goto free_buf;
 
	offset += ret;
	ret = write_content_to_file(g_mem_log_store, buf, offset, level);
	if (ret < 0) {
		print_err("Failed to write to file\n");
		ret = -EIO;
		goto free_buf;
	}
	ret = write_content_to_file(g_mem_log_store, "\n\n", NEWLINE_SIZE, level);  // Add blank line
	if (ret < 0)
		print_err("Failed to write to file");

free_buf:
	vfree(buf);
	return ret;
}

static int save_mem_summary_log(struct meminfo_entry *sys_meminfo, struct proc_mem_item *proc_meminfo, int top_n)
{
	int i;
	int ret_sum = 0;
	int res = 0;
	char content[LINE_BUFF_SIZE] = { 0 };

	res = snprintf_s(content, LINE_BUFF_SIZE, LINE_BUFF_SIZE - 1, "MemAvailable: %luM",
			KB_TO_MB(sys_meminfo[AVAILABLE_MEM_INDEX].val));
	if (res <= 0) {
		print_err(" Failed to write available memory info");
		return -1;
	}
	ret_sum += res;
	for (i = 0; i < top_n; ++i) {
		res = snprintf_s(content + ret_sum, LINE_BUFF_SIZE - ret_sum, LINE_BUFF_SIZE - ret_sum - 1,
				"[%s: %dM]", proc_meminfo[i].name, BYTES_TO_MB(proc_meminfo[i].total_mem));
		if (res <= 0) {
			print_err("snprintf_s failed %s\n", content);
			return -1;
		}
		ret_sum += res;
	}
	return write_summary_log(content, ret_sum);
}

static void write_log_with_level(enum fault_level_t level, struct meminfo_entry *meminfo, int meminfo_size,
				 struct proc_mem_item *processes, int proc_count, 
				 struct proc_dma_agg_map *proc_dma_mem, int proc_dma_count)
{
	static unsigned long long last_save_time;
	if (!meminfo || !processes || proc_count <= 0) {
		print_err("Invalid parameters for write log with level\n");
		return;
	}
	if (level < LEVEL_NORMAL || level > LEVEL_CRITICAL) {
		print_err("Invalid log level: %d\n", level);
		return;
	}
	if (level == LEVEL_NORMAL)
		return;

	bool is_new_level = false;
	unsigned long long current_time, save_interval_time;

	save_system_meminfo(meminfo, meminfo_size, level);
	save_process_meminfo(processes, proc_count, level);
	save_process_dma(proc_dma_mem, proc_dma_count, level);
	save_dmaheap_meminfo(level);
	save_gpumem_proc_info(level);

	current_time = ktime_get_ns() / NS_TO_MS;
	save_interval_time = current_time - last_save_time;
	is_new_level = (level != g_last_level);
	if (is_new_level) {
		print_info("Status changed, sending event and saving kmsg\n");

		save_kmsg_to_file(g_event_info.kmsg_path, sizeof(g_event_info.kmsg_path));
		send_sysload_event(g_event_info);
		last_save_time = current_time;
	} else if (save_interval_time >= SEND_EVENT_INTERVAL) {
		print_info("The time interval has elapsed, sending event\n");

		send_sysload_event(g_event_info);
		last_save_time = current_time;
	}
}

static void mem_detector_handle(void)
{
	uint64_t mem_available = 0;

	if (!obtain_mem_available(&mem_available)) {
		print_err("get available memory failed\n");
		return;
	}

	struct meminfo_entry *sys_meminfo = NULL;
	struct proc_mem_item *proc_meminfo = NULL;
	struct proc_dma_agg_map *proc_dma_mem = NULL;
	enum fault_level_t level = determine_fault_level(g_mem_monitor_level, KB_TO_MB(mem_available), g_last_level);
	print_info("mem detector mem_available %llu, level %d\n", mem_available, level);

	struct monitor_params_t item = g_mem_monitor_level[level];
	if (item.is_save) {
		struct timespec64 ts;
		unsigned int sys_cnt;
		int top_proc, proc_cnt, proc_dma_cnt = 0;

		collect_sys_meminfo();
		sys_cnt = obtain_sys_meminfo(&sys_meminfo);

		ktime_get_real_ts64(&ts);
		collect_proc_meminfo(ts.tv_sec);
		proc_cnt = obtain_proc_meminfo(&proc_meminfo);

		if (level != LEVEL_NORMAL && collect_proc_dma_info())
			proc_dma_cnt = obtain_proc_dma_info(&proc_dma_mem);

		g_event_info.fault_level = get_fault_level(level);
		top_proc = min(proc_cnt, item.top_n);

		format_process_list(g_event_info.pid_list, proc_meminfo, top_proc);
		save_mem_summary_log(sys_meminfo, proc_meminfo, top_proc);
		write_log_with_level(level, sys_meminfo, sys_cnt, proc_meminfo, proc_cnt, proc_dma_mem, proc_dma_cnt);
	}

	g_last_level = level;
	mem_moudle.data.time_period = item.check_interval * S_TO_MS;
}

int sysload_detector_set_mem_params(struct module_params_t *params, int count)
{
	int i;
	int num = sizeof(g_mem_monitor_level) / sizeof(g_mem_monitor_level[0]);

	num = num - 1;
	if(count != num)
		return -1;

	for (i = 1; i <= count; ++i)
		g_mem_monitor_level[i] = params->params[i - 1];
	print_info("mem info has changed\n");
	return 0;
}

int running_init(unsigned long args)
{
	print_info("mem detector init\n");
	g_mem_log_store = create_log_store(ROOT_LOG_PATH "/mem", "MEM", FILE_LIMIT_SIZE);
	if (!g_mem_log_store) {
		print_err("create_log_store failed\n");
		return -1;
	}

	if (get_logusertype_flag() == BETA_USER) {
		g_mem_monitor_level[LEVEL_NORMAL].check_interval = BETA_MONITOR_INTERVAL_S;
		g_mem_monitor_level[LEVEL_NORMAL].is_save = true;
		mem_moudle.data.time_period = BETA_MONITOR_INTERVAL_S * S_TO_MS;
	}
	return 0;
}

int running_exit(unsigned long args)
{
	print_info("mem detector exit\n");
	destroy_log_store(g_mem_log_store);
	g_mem_log_store = NULL;
	destroy_dma_prio_hash();
	return 0;
}

static int __init mem_moudle_init(void)
{
	if (sysload_detector_register_module(&mem_moudle))
		print_err("register mem_moudle failed\n");
	return 0;
}

pure_initcall(mem_moudle_init);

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
#include "cpu_detector.h"
#include <linux/printk.h>
#include <linux/kernel.h>
#include <linux/random.h>
#include <linux/ctype.h>
#include <linux/time.h>
#include <linux/timex.h>
#include <linux/ktime.h>
#include <linux/rtc.h>
#include <dfx/hiview_hisysevent.h>
#include "log_store.h"
#include "cpu_process.h"
#include "cpu_core.h"
#include "linux/threads.h"
#include <linux/slab.h>
#include <log/log_usertype.h>

#define UTC_8 (8 * 3600)
#define SEND_EVENT_INTERVAL (10 * 60 * 1000)
#define BETA_MONITOR_INTERVAL_S 10
#define DEFAULT_MONITOR_INTERVAL (2 * 60 * 1000)
#define FILE_LIMIT_SIZE (512 * BF_SIZE_1K)

static void cpu_detector_handle(void);
static int running_init(unsigned long args);
static int running_exit(unsigned long args);
static int sysload_detector_set_cpu_params(struct module_params_t *params, int count);

static unsigned long long g_curr_mono_tm;
static unsigned long long g_last_mono_tm;
static struct rtc_time g_curr_detector_tm;
static struct rtc_time g_last_detector_tm;
static bool first_collect_cpu_info = true;

static struct hisysevent_info g_event_info = {
	.fault_type = "cpu"
};

struct log_store *g_cpu_log_store;
static struct monitor_params_t g_moniter_item;
static enum fault_level_t g_last_level = LEVEL_NORMAL;
static struct sysload_module_list_node cpu_moudle = {
	.data = {
		.module_name = "cpu_moudle",
		.handle_time = 0,
		.time_period = DEFAULT_MONITOR_INTERVAL,
		.handle = cpu_detector_handle,
		.running_init = running_init,
		.running_exit = running_exit,
		.set_monitor_params = sysload_detector_set_cpu_params,
	},
};

static struct monitor_params_t g_cpu_monitor_level[LEVEL_SUM_COUNT] = {
	[LEVEL_NORMAL] = {
		.top_n = 3, .top_m = 3, .check_interval = 10,
		.is_save = false,
		.upper_threshold = CPU_THRESHOLD_NORMAL,
		.lower_threshold = 0},
	[LEVEL_WARNING] = {
		.top_n = 3, .top_m = 3, .check_interval = 30,
		.is_save = true,
		.upper_threshold = CPU_THRESHOLD_WARNING,
		.lower_threshold = CPU_THRESHOLD_NORMAL},
	[LEVEL_FAULTY] = {
		.top_n = 3, .top_m = 3, .check_interval = 30,
		.is_save = true,
		.upper_threshold = CPU_THRESHOLD_FAULTY,
		.lower_threshold = CPU_THRESHOLD_WARNING},
	[LEVEL_CRITICAL] = {
		.top_n = 3, .top_m = 3, .check_interval = 30,
		.is_save = true,
		.upper_threshold = 100,
		.lower_threshold = CPU_THRESHOLD_FAULTY},
};

static int format_process_info(char *buffer, int buffer_size, struct process_cpu_item *process)
{
	if (!buffer || !process || buffer_size <= 0)
		return -1;

	return snprintf_s(buffer, buffer_size, buffer_size - 1, "{\\\"pid\\\": %d}", process->pid);
}

static int generate_event_id(char *event_id, int event_id_size)
{
	if (!event_id || event_id_size <= 0)
		return -1;
	struct rtc_time tm = get_new_time();

	return snprintf_s(event_id, event_id_size, event_id_size - 1, "sysload_detector_id_%04d%02d%02d%02d%02d%02d",
			  tm.tm_year + YEAR_BASE_1900, tm.tm_mon + 1, tm.tm_mday,
			  tm.tm_hour, tm.tm_min, tm.tm_sec);
}

static int format_process_list(char *output, struct process_cpu_item **processes, int top_n)
{
	if (!output || !processes || top_n <= 0)
		return -1;
	int i;
	int ret = 0;
	int offset = 0;
	char event_id[BF_SIZE_128] = {0};

	ret = generate_event_id(event_id, BF_SIZE_128);
	if (ret < 0 || ret >= BF_SIZE_128) {
		print_err("snprintf_s failed %d\n", ret);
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

		ret = format_process_info(output + offset, BF_SIZE_512 - offset, processes[i]);
		if (ret < 0 || ret >= BF_SIZE_512 - offset) {
			print_err("snprintf_s failed %d\n", ret);
			return -1;
		}
		offset += ret;
	}
	ret = snprintf_s(output + offset, BF_SIZE_512 - offset, BF_SIZE_512 - offset - 1, "]}");
	if (ret < 0 || ret >= BF_SIZE_512 - offset) {
		print_err("snprintf_s failed %d\n", ret);
		return -1;
	}

	return 0;
}

static int save_sys_cpuinfo_header(struct log_store *log_store, enum fault_level_t level)
{
	int ret = 0;
	char content[BF_SIZE_1K] = {0};

	ret = snprintf_s(content, BF_SIZE_1K, BF_SIZE_1K - 1,
			 "CPU usage from %02d-%02d %02d:%02d:%02d <%llu> to %02d-%02d %02d:%02d:%02d <%llu>\n",
			 g_last_detector_tm.tm_mon + 1, g_last_detector_tm.tm_mday, g_last_detector_tm.tm_hour,
			 g_last_detector_tm.tm_min, g_last_detector_tm.tm_sec, g_last_mono_tm,
			 g_curr_detector_tm.tm_mon + 1, g_curr_detector_tm.tm_mday, g_curr_detector_tm.tm_hour,
			 g_curr_detector_tm.tm_min, g_curr_detector_tm.tm_sec, g_curr_mono_tm);
	if (ret <= 0) {
		print_err("snprintf_s failed %d\n", ret);
		return -1;
	}
	if (write_content_to_file(log_store, content, ret, level) < 0) {
		print_err("Failed to write header to file\n");
		return -1;
	}
	return ret;
}

static int save_cpu_cores_info(struct cpu_core_info *cpu_cores, int core_count, enum fault_level_t level, int total_cpu_utilization)
{
	if (!cpu_cores || core_count <= 0) {
		print_err("Invalid parameters for save cpu cores info\n");
		return -1;
	}
	int i;
	int res = 0;
	int offset = 0;
	char content[BF_SIZE_1K] = { 0 };

	save_sys_cpuinfo_header(g_cpu_log_store, level);
	res = snprintf_s(content, BF_SIZE_1K, BF_SIZE_1K - 1,
			"CPU Cores Information:\n"
			"Total  : %5d%%\n", total_cpu_utilization);
	offset += res;
	for (i = 0; i < core_count; ++i) {
		res = snprintf_s(content + offset, BF_SIZE_1K - offset, BF_SIZE_1K - offset - 1,
				"%-7s: %5d%%\n", cpu_cores[i].cpu_name, cpu_cores[i].utilization);
		if (res <= 0) {
			print_err("sprintf_s failed %d\n", res);
			return -1;
		}
		offset += res;
	}

	if (write_content_to_file(g_cpu_log_store, content, offset, level) < 0) {
		print_err("Failed to write to file\n");
		return -1;
	}

	return 0;
}

static int save_process_header(enum fault_level_t level)
{
	int ret = 0;
	char content[BF_SIZE_1K] = {0};

	ret += snprintf_s(content + ret, BF_SIZE_1K - ret, BF_SIZE_1K - ret - 1,
			  "Details of Processes Information :\n");
	ret += snprintf_s(content + ret, BF_SIZE_1K - ret, BF_SIZE_1K - ret - 1,
			  "%6s %9s\n", "PID", "Total Usage");
	if (ret < 0 || ret >= BF_SIZE_1K) {
		print_err("snprintf_s failed %d\n", ret);
		return -1;
	}
	if (write_content_to_file(g_cpu_log_store, content, ret, level) < 0) {
		print_err("Failed to write header to file\n");
		return -1;
	}
	return 0;
}

static int save_process_cpu_info(struct process_cpu_item **processes, int size, enum fault_level_t level)
{
	if (!processes || size <= 0) {
		print_err("Invalid parameters for save process cpu info\n");
		return -1;
	}
	int i, batch;
	int ret = 0;
	int batch_size = 10;
	int total_batches = (size + batch_size - 1) / batch_size;
	char content[BF_SIZE_1K] = {0};

	save_process_header(level);
	for (batch = 0; batch < total_batches; batch++) {
		int start_idx = batch * batch_size;
		int end_idx = (start_idx + batch_size > size) ? size : start_idx + batch_size;

		(void)memset_s(content, BF_SIZE_1K, 0, BF_SIZE_1K);
		int offset = 0;

		for (i = start_idx; i < end_idx; ++i) {
			if (!processes[i]) {
				print_err("Error: processes[%d] is null at iteration %d\n", i, i);
				break;
			}
			ret = snprintf_s(content + offset, BF_SIZE_1K - offset, BF_SIZE_1K - offset - 1,
					 "%6d %5d%%\n", processes[i]->pid, processes[i]->now_usage);
			if (ret < 0 || ret >= BF_SIZE_1K - offset) {
				print_err("Buffer overflow in sprintf at index %d\n", i);
				return -1;
			}
			offset += ret;
		}
		if (write_content_to_file(g_cpu_log_store, content, offset, level) < 0) {
			print_err("Failed to write batch %d to file\n", batch);
			return -1;
		}
	}
	return 0;
}

static int save_thread_header(enum fault_level_t level)
{
	int ret = 0;
	char content[BF_SIZE_1K] = {0};

	ret += sprintf_s(content + ret, BF_SIZE_1K - ret, "TOP Thread CPU Information :\n");
	ret += sprintf_s(content + ret, BF_SIZE_1K - ret, "%6s %6s %16s %9s\n", "Pid", "Tid", "Name", "Cpu_Usage");
	if (write_content_to_file(g_cpu_log_store, content, ret, level) < 0) {
		print_err("Failed to write header to file\n");
		return -1;
	}
	return 0;
}

static int save_thread_cpu_info(struct thread_cpu_item **thread, int size, enum fault_level_t level)
{
	if (!thread || size <= 0) {
		print_err("Invalid parameters for save thread cpu info\n");
		return -1;
	}
	int i;
	int ret = 0;
	int offset = 0;
	char content[BF_SIZE_1K] = {0};

	save_thread_header(level);
	for (i = 0; i < size; ++i) {
		if (!thread[i]) {
			print_err("Error: thread[%d] is null at iteration %d\n", i, i);
			break;
		}
		ret = snprintf_s(content + offset, BF_SIZE_1K - offset, BF_SIZE_1K - offset - 1,
				 "%6d %6d %16s %5d%%\n", thread[i]->pid, thread[i]->tid, thread[i]->name,
				 thread[i]->now_usage);
		if (ret < 0 || ret >= BF_SIZE_1K - offset) {
			print_err("Buffer overflow in sprintf at index %d\n", i);
			return -1;
		}
		offset += ret;
	}

	if (write_content_to_file(g_cpu_log_store, content, offset, level) < 0) {
		print_err("Failed to write content to file\n");
		return -1;
	}
	write_content_to_file(g_cpu_log_store, "\n", 1, level);
	return 0;
}

static int save_loadavg_info(struct loadavg_info *load, enum fault_level_t level)
{
	if (!load) {
		print_err("Invalid parameters for save loadavg info\n");
		return -1;
	}
	int ret = 0;
	char content[BF_SIZE_256] = {0};

	ret = snprintf_s(content, BF_SIZE_256, BF_SIZE_256 - 1,
			 "Load average: %d.%s / %d.%s / %d.%s; the cpu load average in 1 min, 5 min and 15 min\n",
			 load->load_1min, load->load_1min_frac,
			 load->load_5min, load->load_5min_frac,
			 load->load_15min, load->load_15min_frac);
	if (ret <= 0) {
		print_err("failed to snprintf_s loadavg info\n");
		return -1;
	}
	if (write_content_to_file(g_cpu_log_store, content, ret, level) < 0) {
		print_err("failed to write loadavg info to file\n");
		return -1;
	}
	return 0;
}

static int save_cpu_summary_log(unsigned int cpu_usage, struct process_cpu_item **proc_cpu_info, int top_n)
{
	int i;
	int res = 0;
	int offset = 0;
	char content[LINE_BUFF_SIZE] = {0};

	res = snprintf_s(content, LINE_BUFF_SIZE, LINE_BUFF_SIZE - 1, "CPU Usage: %d%%", cpu_usage);
	if (res <= 0) {
		print_err(" failed to write cpu avalidable info\n");
		return -1;
	}
	offset += res;
	for (i = 0; i < top_n; ++i) {
		res = snprintf_s(content + offset, LINE_BUFF_SIZE - offset, LINE_BUFF_SIZE - offset - 1,
				 "[pid:%d : %d%%]", proc_cpu_info[i]->pid, (proc_cpu_info[i]->now_usage));
		if (res <= 0) {
			print_err("snprintf_s failed %s\n", content);
			return -1;
		}
		offset += res;
	}
	return write_summary_log(content, offset);
}

static void write_log_with_level(enum fault_level_t level, struct cpu_core_info *cpu_cores, int cpu_count,
				 struct loadavg_info *loadavg, struct thread_cpu_item **top_thread_info,
				 int thread_count, struct process_cpu_item **processes, int proc_count, int total_cpu_utilization)
{
	static unsigned long long last_save_time;

	if (!processes || proc_count <= 0) {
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

	save_loadavg_info(loadavg, level);
	save_cpu_cores_info(cpu_cores, cpu_count, level, total_cpu_utilization);
	save_process_cpu_info(processes, proc_count, level);

	if (level == LEVEL_WARNING)
		save_thread_cpu_info(top_thread_info, thread_count, level);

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

static void cpu_detector_handle(void)
{
	g_curr_detector_tm = get_new_time();
	g_curr_mono_tm = ktime_get_ns() / NS_TO_MS;
	struct cpu_core_info *cpu_info = kzalloc(NR_CPUS * sizeof(*cpu_info), GFP_KERNEL);
	if (!cpu_info) {
		print_err("Failed to allocate memory for cpu_info\n");
		return;
	}
	int cpu_count = collect_cpu_usage(cpu_info);

	if (first_collect_cpu_info) {
		first_collect_cpu_info = false;
		return;
	}
	struct process_cpu_item **poc_info = NULL;
	struct thread_cpu_item **thread_info = NULL;
	struct loadavg_info loadavg;
	unsigned int total_cpu_utilization = get_total_cpu_utilization();
	enum fault_level_t level = determine_fault_level(g_cpu_monitor_level, total_cpu_utilization, g_last_level);

	print_info("cpu detector total_cpu_utilization %u%%, level %d\n", total_cpu_utilization, level);
	g_moniter_item = g_cpu_monitor_level[level];
	if (g_moniter_item.is_save) {
		int top_proc = 0;
		int top_thread = 0;
		int proc_count = 0;
		int thread_count = 0;
		bool ret = collect_proc_thread_info(g_moniter_item.top_n);

		if (!ret) {
			print_err("collect process and thread info failed\n");
			return;
		}
		ret = collect_loadavg_info(&loadavg);
		if (!ret)
			print_err("get loadavg info failed\n");
		poc_info = obtain_process_info(&proc_count);
		thread_info = obtain_thread_info(&thread_count);
		top_proc = min(g_moniter_item.top_n, proc_count);
		top_thread = min(g_moniter_item.top_m, thread_count);
		g_event_info.fault_level = get_fault_level(level);
		format_process_list(g_event_info.pid_list, poc_info, top_proc);
		save_cpu_summary_log(total_cpu_utilization, poc_info, top_proc);
		write_log_with_level(level, cpu_info, cpu_count, &loadavg, thread_info,
					top_thread, poc_info, proc_count, total_cpu_utilization);
	}
change_info:
	kfree(cpu_info);
	g_last_level = level;
	g_last_mono_tm = g_curr_mono_tm;
	g_last_detector_tm = g_curr_detector_tm;
	cpu_moudle.data.time_period = g_moniter_item.check_interval * S_TO_MS;
}

int sysload_detector_set_cpu_params(struct module_params_t *params, int count)
{
	int i;
	int num = sizeof(g_cpu_monitor_level) / sizeof(g_cpu_monitor_level[0]);

	num = num - 1;
	if(count != num)
		return -1;

	for (i = 1; i <= count; ++i) 
		g_cpu_monitor_level[i] = params->params[i - 1];
	print_info("cpu info has changed\n");
	return 0;
}

int running_init(unsigned long args)
{
	print_info("cpu detector init\n");
	g_cpu_log_store = create_log_store(ROOT_LOG_PATH "/cpu", "CPU", FILE_LIMIT_SIZE);
	if (!g_cpu_log_store) {
		print_err("create_log_store failed\n");
		return -1;
	}

	if (get_logusertype_flag() == BETA_USER) {
		g_cpu_monitor_level[LEVEL_NORMAL].is_save = true;
		cpu_moudle.data.time_period = BETA_MONITOR_INTERVAL_S * S_TO_MS;
	}
	return 0;
}

int running_exit(unsigned long args)
{
	print_info("cpu detector exit\n");
	destroy_log_store(g_cpu_log_store);
	g_cpu_log_store = NULL;
	stop_collect_proc_thread_info();
	return 0;
}

static int __init cpu_moudle_init(void)
{
	if (sysload_detector_register_module(&cpu_moudle))
		print_err("register cpu_moudle failed\n");
	return 0;
}
pure_initcall(cpu_moudle_init);

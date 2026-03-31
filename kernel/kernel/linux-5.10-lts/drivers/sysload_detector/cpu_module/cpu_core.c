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
#include "cpu_core.h"
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/slab.h>
#include <linux/delay.h>
#include <securec.h>
#include <linux/errno.h>
#include <linux/sort.h>
#include "log_store.h"
#include "sysload_detector_interface.h"
#include "linux/threads.h"

#define LOADAVG_STATS_COUNT  9

static struct loadavg_info g_loadavg;
static u64 per_idle[NR_CPUS] = {0};
static u64 per_time[NR_CPUS] = {0};
static int g_total_cpu_utilization = 0;
static struct file_handler loadavg_handler;

static bool parse_loadavg_line(char *line, void *data);

int collect_cpu_usage(struct cpu_core_info *cores)
{
	u64 now;
	u64 now_idle;
	u64 delta_idle;
	u64 delta_time;
	u32 utilization;
	int cpu_count = 0;

	for (int i = 0; i < NR_CPUS; i++) {
		if (!cpu_online(i)) {
			continue;
		}

		now_idle = get_cpu_idle_time(i, &now, 0);

		delta_idle = now_idle - per_idle[i];
		delta_time = now - per_time[i];

		u64 delta = delta_time - delta_idle;
		if (now <= per_time[i] || delta_time <= delta_idle) {
			utilization = 0;
		} else {
			utilization = div64_u64(100 * delta, delta_time);
		}

		per_idle[i] = now_idle;
		per_time[i] = now;

		int ret = snprintf_s(cores[cpu_count].cpu_name, CPU_NAME_SIZE, CPU_NAME_SIZE - 1, "CPU%d", i);
		if (ret < 0) {
			print_err("get CPU%d name failed", i);
			continue;
		}
		cores[cpu_count].now_idle = now_idle;
		cores[cpu_count].utilization = utilization;
		cpu_count++;
	}
	g_total_cpu_utilization = 0;

	if (cpu_count != 0) {
		for (int i = 0; i < NR_CPUS; i++) {
			g_total_cpu_utilization += cores[i].utilization;
		}
		g_total_cpu_utilization = g_total_cpu_utilization / cpu_count;
	}

	return cpu_count;
}

int get_total_cpu_utilization(void)
{
	return g_total_cpu_utilization;
}

static bool parse_loadavg_line(char *line, void *data)
{
	struct loadavg_info *load = (struct loadavg_info *)data;
	int count = 0;

	count = sscanf_s(line, "%u.%s %u.%s %u.%s %u/%u %u",
			 &load->load_1min, load->load_1min_frac, sizeof(load->load_1min_frac),
			 &load->load_5min, load->load_5min_frac, sizeof(load->load_5min_frac),
			 &load->load_15min, load->load_15min_frac, sizeof(load->load_15min_frac),
			 &load->running, &load->total, &load->last_pid);
	if (count != LOADAVG_STATS_COUNT) {
		print_err("Failed to parse loadavg line: \"%s\". sscanf returned %d\n", line, count);
		return false;
	}
	return true;
}

static void init_loadavg_handler(void)
{
	loadavg_handler.filename = "/proc/loadavg";
	loadavg_handler.parse_line = parse_loadavg_line;
	loadavg_handler.data = &g_loadavg;
	loadavg_handler.max_count = 1;
	loadavg_handler.current_count = 0;
}

bool collect_loadavg_info(struct loadavg_info *info)
{
	static bool is_initialized = false;

	if (!is_initialized) {
		init_loadavg_handler();
		is_initialized = true;
	}

	if (parse_proc_file(&loadavg_handler) <= 0) {
		print_err("collect loadavg info failed\n");
		return false;
	}
	*info = g_loadavg;
	return true;
}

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
#include "cpu_process.h"
#include <linux/cpumask.h>
#include <linux/delay.h>
#include <linux/jiffies.h>
#include <linux/kernel_stat.h>
#include <linux/list.h>
#include <linux/mm.h>
#include <linux/page-flags.h>
#include <linux/proc_fs.h>
#include <linux/rcupdate.h>
#include <linux/sched.h>
#include <linux/sched/cputime.h>
#include <linux/sched/signal.h>
#include <linux/sched/stat.h>
#include <linux/sort.h>
#include <linux/time.h>
#include <linux/time64.h>
#include <linux/timer.h>
#include <linux/vmalloc.h>
#include <linux/syscalls.h>
#include <linux/sched/task.h>
#include "sysload_detector_interface.h"

#define ADD_COUNT 30
#define MAX_STAT_ENTRY_COUNT 2524
static LIST_HEAD(g_process_stats_list);
static LIST_HEAD(g_thread_stats_list);

static struct process_cpu_item *g_all_process_info[MAX_STAT_ENTRY_COUNT];
static struct thread_cpu_item *g_need_thread_info[MAX_STAT_ENTRY_COUNT];

static int g_proc_count;
static int g_need_top_proc;
static int g_need_thread_count;
static unsigned long long g_proc_curr_time;
static unsigned long long g_proc_prev_time;
static unsigned long long g_thread_curr_time;
static unsigned long long g_thread_prev_time;

int get_proc_count(void)
{
	int fd = -1;
	int ret = -1;
	int total_proc_count = 0;

	fd = liblinux_vfs_open("/dev/ucollection", O_RDONLY, 0);
	if (fd < 0) {
		print_err("open ucollection failed, ret: %d\n", fd);
		return -1;
	}
	ret = liblinux_vfs_ioctl(fd, IOCTRL_COLLECT_PROC_COUNT, &total_proc_count, sizeof(total_proc_count));
	if (ret < 0)
		print_err("ioctl failed, ret: %d\n", ret);
	(void)liblinux_vfs_close(fd);
	return total_proc_count;
}

static bool add_process_entry(struct collection_process_cpu_item *process)
{
	struct process_cpu_item *pinfo;

	pinfo = kmalloc(sizeof(struct process_cpu_item), GFP_KERNEL);
	if (!pinfo) {
		print_err("Memory allocation failed for process info\n");
		return false;
	}

	pinfo->pstate = ALIVE;
	pinfo->pid = process->pid;
	pinfo->thread_total = process->thread_total;
	pinfo->prev_running_time_ms = 0;
	pinfo->curr_running_time_ms = process->cpu_usage_stime + process->cpu_usage_utime;
	pinfo->now_usage = 0;

	list_add_tail(&pinfo->list, &g_process_stats_list);
	return true;
}

static void update_process_entry(struct process_cpu_item *pinfo, struct collection_process_cpu_item *process_item)
{
	pinfo->pstate = ALIVE;
	pinfo->thread_total = process_item->thread_total;
	pinfo->prev_running_time_ms = pinfo->curr_running_time_ms;
	pinfo->curr_running_time_ms = process_item->cpu_usage_stime + process_item->cpu_usage_utime;
}

static void delete_process_entry(struct process_cpu_item *pinfo)
{
	list_del(&pinfo->list);
	kfree(pinfo);
}

static void update_process_list_entry(struct collection_process_cpu_item *process_item)
{
	struct process_cpu_item *pinfo;

	list_for_each_entry(pinfo, &g_process_stats_list, list) {
		if (pinfo->pid == process_item->pid) {
			update_process_entry(pinfo, process_item);
			return;
		}
	}

	if (!add_process_entry(process_item))
		print_err("Failed to add new process entry\n");
}

static int cal_cpu_usage(unsigned long long delta_total_time, unsigned long long curr_running_time,
			 unsigned long long prev_running_time)
{
	if (curr_running_time < prev_running_time) {
		print_err("process running time regression\n");
		return -1;
	}
	unsigned long long delta_running_time = curr_running_time - prev_running_time;

	return (delta_running_time * 100) / delta_total_time;
}

static void update_process_usage(void)
{
	struct process_cpu_item *pinfo, *tmp;
	unsigned long long delta_time;

	if (g_proc_curr_time <= g_proc_prev_time) {
		print_err("system time error\n");
		return;
	}
	delta_time = g_proc_curr_time - g_proc_prev_time;
	list_for_each_entry_safe(pinfo, tmp, &g_process_stats_list, list) {
		if (pinfo->pstate == DIED)
			delete_process_entry(pinfo);
		else
			pinfo->now_usage =
				cal_cpu_usage(delta_time, pinfo->curr_running_time_ms, pinfo->prev_running_time_ms);
	}
}

static int cmp_process_usage(const void *a, const void *b)
{
	struct process_cpu_item *pinfo_a = *(struct process_cpu_item **)a;
	struct process_cpu_item *pinfo_b = *(struct process_cpu_item **)b;

	return (pinfo_a->now_usage > pinfo_b->now_usage) ? -1 : (pinfo_a->now_usage < pinfo_b->now_usage ? 1 : 0);
}

static void sort_process_by_usage(void)
{
	int process_nums = 0;
	struct process_cpu_item *pinfo;

	list_for_each_entry(pinfo, &g_process_stats_list, list) {
		process_nums++;
	}
	if (process_nums == 0) {
		print_info("No processes found in the g_process_stats_list\n");
		return;
	}

	process_nums = 0;
	(void)memset_s(g_all_process_info, sizeof(g_all_process_info), 0, sizeof(g_all_process_info));

	list_for_each_entry(pinfo, &g_process_stats_list, list) {
		if (process_nums >= MAX_STAT_ENTRY_COUNT) {
			print_err("process list entry nums beyond MAX_STAT_ENTRY_COUNT: %d\n", MAX_STAT_ENTRY_COUNT);
			break;
		}
		g_all_process_info[process_nums++] = pinfo;
	}

	g_proc_count = min(g_proc_count, process_nums);
	sort(g_all_process_info, g_proc_count, sizeof(struct process_cpu_item *), cmp_process_usage, NULL);
}

static void flash_proc_state(void)
{
	struct process_cpu_item *pinfo;

	list_for_each_entry(pinfo, &g_process_stats_list, list) {
		pinfo->pstate = DIED;
		pinfo->now_usage = 0;
	}
}

static bool collect_process_info(void)
{
	int total_count = get_proc_count();
	if (total_count < 0)
		return false;

	total_count += ADD_COUNT;
	int i;
	int fd = -1;
	int ret = -1;
	struct collection_process_cpu_entry *proc_entry_set = NULL;
	unsigned int total_size =
		sizeof(struct collection_process_cpu_entry) + sizeof(struct collection_process_cpu_item) * total_count;

	proc_entry_set = kmalloc(total_size, GFP_KERNEL);
	if (!proc_entry_set)
		return false;
	(void)memset_s(proc_entry_set, total_size, 0, total_size);

	proc_entry_set->total_count = total_count;
	fd = liblinux_vfs_open("/dev/ucollection", O_RDONLY, 0);
	if (fd < 0) {
		print_err("open dev ucollection failed, ret: %d\n", fd);
		kfree(proc_entry_set);
		return false;
	}
	ret = liblinux_vfs_ioctl(fd, IOCTRL_COLLECT_ALL_PROC, proc_entry_set, total_size);
	if (ret < 0)
		print_err("ioctl failed, ret: %d\n", ret);

	g_proc_count = proc_entry_set->cur_count;
	for (i = 0; i < proc_entry_set->cur_count; ++i)
		update_process_list_entry(&proc_entry_set->datas[i]);

	g_proc_curr_time = ktime_get_ns() / NS_TO_MS;
	update_process_usage();
	g_proc_prev_time = g_proc_curr_time;

	(void)liblinux_vfs_close(fd);
	kfree(proc_entry_set);
	return true;
}

void flash_thread_state(void)
{
	struct thread_cpu_item *tinfo;

	list_for_each_entry(tinfo, &g_thread_stats_list, list) {
		tinfo->tstate = DIED;
		tinfo->now_usage = 0;
	}
}

int get_thread_count(int pid)
{
	int fd;
	int ret;
	struct collection_thread_count thread_count = {pid, 0};

	fd = liblinux_vfs_open("/dev/ucollection", O_RDONLY, 0);
	if (fd < 0) {
		print_err("open dev ucollection failed, ret: %d\n", fd);
		return -1;
	}
	ret = liblinux_vfs_ioctl(fd, IOCTRL_COLLECT_THREAD_COUNT, &thread_count, sizeof(struct collection_thread_count));
	if (ret < 0)
		print_err("ioctl IOCTRL_COLLECT_THREAD_COUNT failed, ret: %d\n", ret);

	(void)liblinux_vfs_close(fd);
	return thread_count.thread_count;
}

static bool add_thread_entry(int pid, struct collection_thread_cpu_item *thread_item, bool is_need_thread)
{
	int ret = 0;
	struct thread_cpu_item *tinfo;

	tinfo = kmalloc(sizeof(struct thread_cpu_item), GFP_KERNEL);
	if (!tinfo) {
		print_err("Memory allocation failed for thread info\n");
		return false;
	}

	tinfo->tstate = ALIVE;
	tinfo->pid = pid;
	tinfo->tid = thread_item->tid;
	tinfo->prev_running_time_ms = 0;
	tinfo->curr_running_time_ms = thread_item->cpu_usage_stime + thread_item->cpu_usage_utime;
	tinfo->now_usage = 0;
	ret = strcpy_s(tinfo->name, sizeof(tinfo->name), thread_item->name);
	if (ret != EOK)
		print_err("thread name strncpy_s failed, tid %d\n", tinfo->tid);

	list_add_tail(&tinfo->list, &g_thread_stats_list);
	if (is_need_thread && g_need_thread_count < MAX_STAT_ENTRY_COUNT)
		g_need_thread_info[g_need_thread_count++] = tinfo;

	return true;
}

static void update_thread_entry(struct thread_cpu_item *tinfo,
				struct collection_thread_cpu_item *thread_item, bool is_need_thread)
{
	tinfo->tstate = ALIVE;
	tinfo->prev_running_time_ms = tinfo->curr_running_time_ms;
	tinfo->curr_running_time_ms = thread_item->cpu_usage_stime + thread_item->cpu_usage_utime;
	if (is_need_thread && g_need_thread_count < MAX_STAT_ENTRY_COUNT)
		g_need_thread_info[g_need_thread_count++] = tinfo;
}

static void delete_thread_entry(struct thread_cpu_item *tinfo)
{
	list_del(&tinfo->list);
	kfree(tinfo);
}

static void update_thread_list_entry(int pid, struct collection_thread_cpu_item *thread_item, bool is_need_thread)
{
	struct thread_cpu_item *tinfo;

	list_for_each_entry(tinfo, &g_thread_stats_list, list) {
		if (tinfo->tid == thread_item->tid) {
			update_thread_entry(tinfo, thread_item, is_need_thread);
			return;
		}
	}

	if (!add_thread_entry(pid, thread_item, is_need_thread))
		print_err("Failed to add new thread entry\n");
}

static void update_thread_usage(void)
{
	struct thread_cpu_item *tinfo, *tmp;
	unsigned long long delta_time;

	if (g_thread_curr_time <= g_thread_prev_time) {
		print_err("system time error\n");
		return;
	}

	delta_time = g_thread_curr_time - g_thread_prev_time;
	list_for_each_entry_safe(tinfo, tmp, &g_thread_stats_list, list) {
		if (tinfo->tstate == DIED) {
			delete_thread_entry(tinfo);
		} else {
			tinfo->now_usage =
				cal_cpu_usage(delta_time, tinfo->curr_running_time_ms, tinfo->prev_running_time_ms);
		}
	}
}

static int cmp_thread_usage(const void *a, const void *b)
{
	struct thread_cpu_item *pinfo_a = *(struct thread_cpu_item **)a;
	struct thread_cpu_item *pinfo_b = *(struct thread_cpu_item **)b;

	return (pinfo_a->now_usage > pinfo_b->now_usage) ? -1 : (pinfo_a->now_usage < pinfo_b->now_usage ? 1 : 0);
}

static void sort_thread_by_usage(void)
{
	if (g_need_thread_count <= 0) {
		print_info("No threads found in the g_thread_stats_list\n");
		return;
	}
	sort(g_need_thread_info, g_need_thread_count, sizeof(struct thread_cpu_item *), cmp_thread_usage, NULL);
}

static int open_ucollection_device(void)
{
	int fd = -1;

	fd = liblinux_vfs_open("/dev/ucollection", O_RDONLY, 0);
	if (fd < 0) {
		print_err("open dev ucollection failed, ret: %d\n", fd);
		return -1;
	}
	return fd;
}

static int get_thread_count_by_pid(int fd, pid_t pid)
{
	int ret = -1;
	struct collection_thread_count thread = {pid, 0};

	ret = liblinux_vfs_ioctl(fd, IOCTRL_COLLECT_THREAD_COUNT, &thread, sizeof(struct collection_thread_count));
	if (ret < 0)
		print_err("ioctl IOCTRL_COLLECT_THREAD_COUNT failed, ret: %d\n", ret);

	return ret < 0 ? -1 : thread.thread_count;
}

static bool get_thread_info_by_pid(int fd, pid_t pid, int thread_nums)
{
	int i;
	int ret = -1;
	thread_nums += ADD_COUNT;
	struct collection_thread_cpu_entry *thread_entry_set = NULL;
	unsigned int total_size =
		sizeof(struct collection_thread_cpu_entry) + sizeof(struct collection_thread_cpu_item) * thread_nums;

	thread_entry_set = kmalloc(total_size, GFP_KERNEL);
	if (!thread_entry_set)
		return false;

	(void)memset_s(thread_entry_set, total_size, 0, total_size);
	thread_entry_set->total_count = thread_nums;
	thread_entry_set->filter.pid = pid;

	ret = liblinux_vfs_ioctl(fd, IOCTRL_COLLECT_THE_THREAD, thread_entry_set, total_size);
	if (ret < 0) {
		print_err("ioctl IOCTRL_COLLECT_THE_THREAD failed, ret: %d\n", ret);
		kfree(thread_entry_set);
		return false;
	}

	if (g_need_top_proc != 0) {
		g_need_top_proc--;
		for (i = 0; i < thread_entry_set->cur_count; ++i)
			update_thread_list_entry(thread_entry_set->filter.pid, &thread_entry_set->datas[i], true);
	} else {
		for (i = 0; i < thread_entry_set->cur_count; ++i)
			update_thread_list_entry(thread_entry_set->filter.pid, &thread_entry_set->datas[i], false);
	}

	kfree(thread_entry_set);
	return true;
}

static bool collect_all_pid_threads(void)
{
	int i;
	int fd = -1;
	pid_t pid = 0;
	int thread_count = 0;

	fd = open_ucollection_device();
	if (fd < 0) {
		print_err("open dev ucollection failed, ret: %d\n", fd);
		return false;
	}
	for (i = 0; i < g_proc_count && i < MAX_STAT_ENTRY_COUNT; i++) {
		if (g_all_process_info[i] == NULL) {
			print_err("process info is NULL\n");
			goto error;
		}

		pid = g_all_process_info[i]->pid;
		thread_count = get_thread_count_by_pid(fd, pid);
		if (thread_count <= 0) {
			print_err("PID %d has no threads or error\n", pid);
			continue;
		}
		if (!get_thread_info_by_pid(fd, pid, thread_count))
			print_err("PID %d get thread info  failed\n", pid);
	}

	g_thread_curr_time = ktime_get_ns() / NS_TO_MS;
	update_thread_usage();
	g_thread_prev_time = g_thread_curr_time;

	(void)liblinux_vfs_close(fd);
	return true;
error:
	(void)liblinux_vfs_close(fd);
	return false;
}

static bool start_collect_process(void)
{
	bool ret = false;

	g_proc_count = 0;
	flash_proc_state();
	ret = collect_process_info();
	if (!ret) {
		print_err("collect process info failed\n");
		return false;
	}
	sort_process_by_usage();
	return ret;
}

static bool start_collect_thread(void)
{
	g_need_thread_count = 0;
	(void)memset_s(g_need_thread_info, sizeof(g_need_thread_info), 0, sizeof(g_need_thread_info));

	flash_thread_state();
	if (!collect_all_pid_threads()) {
		print_err("collect thread info failed\n");
		return false;
	}
	sort_thread_by_usage();
	return true;
}

struct process_cpu_item **obtain_process_info(int *pro_count)
{
	if (pro_count)
		*pro_count = g_proc_count;
	return g_all_process_info;
}

struct thread_cpu_item **obtain_thread_info(int *thread_count)
{
	if (thread_count)
		*thread_count = g_need_thread_count;
	return g_need_thread_info;
}

static void stop_collect_thread(void)
{
	struct list_head *pos, *q;
	struct thread_cpu_item *tinfo;

	list_for_each_safe(pos, q, &g_thread_stats_list) {
		tinfo = list_entry(pos, struct thread_cpu_item, list);
		list_del(pos);
		kfree(tinfo);
	}
}

static void stop_collect_proc(void)
{
	struct list_head *pos, *q;
	struct process_cpu_item *pinfo;

	list_for_each_safe(pos, q, &g_process_stats_list) {
		pinfo = list_entry(pos, struct process_cpu_item, list);
		list_del(pos);
		kfree(pinfo);
	}
}

bool collect_proc_thread_info(int top_n)
{
	bool ret = false;

	if (top_n <= 0)
		return false;
	g_need_top_proc = top_n;
	ret = start_collect_process();
	if (!ret)
		return false;
	ret = start_collect_thread();
	if (!ret)
		return false;
	return true;
}

void stop_collect_proc_thread_info(void)
{
	print_err("Exiting process and thread times module...\n");
	stop_collect_thread();
	stop_collect_proc();
}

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
#ifndef DFX_SYSLOAD_DETECTOR_COMMON_H
#define DFX_SYSLOAD_DETECTOR_COMMON_H

#include <linux/printk.h>
#include <securec.h>

#define print_err(format, ...) pr_err("sysload_detector: func: %s line: %d, " \
	format, __func__, __LINE__, ##__VA_ARGS__)
#define print_info(format, ...) pr_info("sysload_detector: func: %s line: %d, " \
	format, __func__, __LINE__, ##__VA_ARGS__)

#define S_TO_MS 1000
#define NS_TO_MS 1000000
#define YEAR_BASE_1900 1900

#define BF_SIZE_128 128
#define BF_SIZE_256 256
#define BF_SIZE_512 512
#define BF_SIZE_1K  1024
#define BF_SIZE_2k  2048

#define HMCAP_THREAD_NAME_SIZE    16
#define LINE_BUFF_SIZE		  120
#define SUMMARY_LOG_INFO_MAX_SIZE 10
#define MAX_SAVE_LINE_COUNT       10
#define TIME_OUT_LIMIT            (5 * 1000)

#define REQ_DMA_INFO_SIZE  4096

#define ROOT_LOG_PATH "/data/log/sysres"

#define MODULE_PARAMS_MAGIC 0xE7E3A150
#define SYSLOAD_DETECTOR_MAGIC 0xE5AC01

enum fault_level_t {
	LEVEL_UNKNOWN = 0,
	LEVEL_NORMAL,
	LEVEL_WARNING,
	LEVEL_FAULTY,
	LEVEL_CRITICAL,
	LEVEL_SUM_COUNT
};

enum res_type{
	RES_UNKNOWN,
	RES_DMA,
	RES_GPU,
	RES_MAX
};

enum data_type{
	TYPE_UNKNOWN,
	TYPE_PER_PID_SIZE,
	TYPE_ALL_PID_INFO,
	TYPE_MAX
};

struct monitor_params_t {
	int top_n;
	int top_m;
	int check_interval;
	int is_save;
	long upper_threshold;
	long lower_threshold;
};

struct module_params_t {
	unsigned int magics;
	char name[32];
	struct monitor_params_t params[LEVEL_SUM_COUNT - 1];
	unsigned int magics_size;
};

struct sysload_module_info {
	const char *module_name;
	unsigned int id;
	unsigned int time_period;
	ktime_t handle_time;
	void (*handle)(void);
	int (*running_init)(unsigned long args);
	int (*running_exit)(unsigned long args);
	int (*ioctl)(unsigned int cmd, unsigned long arg, bool is_used);
	int (*set_monitor_params)(struct module_params_t *params, int count);
};

struct sysload_module_list_node {
	struct sysload_module_info data;
	struct list_head list;
};

struct summary_log_line_info {
	int64_t sec_timestamp;
	char buffer[LINE_BUFF_SIZE];
};

struct ringbuff_log_info {
	unsigned int magic;
	int64_t needed_sec_timestamp;
	struct summary_log_line_info line[SUMMARY_LOG_INFO_MAX_SIZE];
	unsigned int struct_size; // size of the structure for validation
};

struct proc_dma_agg_map {
	int pid;
	char proc_name[HMCAP_THREAD_NAME_SIZE]; 
	int start_idx;
	int end_idx;
	int entry_cnt;
	unsigned long long total_size;
};

struct dma_req_detail_info {
	unsigned int magic;
	enum res_type sys_res;
	enum data_type type;
	unsigned int req_mem_size;
	struct proc_dma_agg_map pid_entry;
	char all_pid_dma_info[REQ_DMA_INFO_SIZE];
};

struct file_handler {
	const char *filename;
	bool (*parse_line)(char *line, void *data);
	void *data;
	int max_count;
	int current_count;
};

struct hisysevent_info {
	char *fault_type;
	const char *fault_level;
	char kmsg_path[BF_SIZE_128];
	char pid_list[BF_SIZE_512];
};

bool is_timeout(unsigned long long start_ns, unsigned long long timeout_ms);
struct rtc_time get_new_time(void);
int sysload_detector_register_module(struct sysload_module_list_node *new_node);
int write_summary_log(const char *content, int size);
int read_file(const char *log_path, char *content, size_t size);
bool find_digit_string(const char *src, unsigned int *start, unsigned int *end);
bool inline str_equal(const char *str_a, const char *str_b);
int save_kmsg_to_file(char *file_name, unsigned int file_name_size);
const char *get_fault_level(enum fault_level_t fault_level);
int parse_proc_file(struct file_handler *handler);
enum fault_level_t determine_fault_level(struct monitor_params_t *monitor_params, unsigned long arg,
	enum fault_level_t last_level);
int send_sysload_event(struct hisysevent_info event_info);
int find_dma_all_pid(struct dma_req_detail_info *dma_info);
int find_dma_size_by_pid(int pid, unsigned long long *total_size);
#endif /* DFX_SYSLOAD_DETECTOR_COMMON_H */

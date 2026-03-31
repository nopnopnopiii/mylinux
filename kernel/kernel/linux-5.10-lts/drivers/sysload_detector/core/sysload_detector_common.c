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
#ifdef CONFIG_LIBLINUX
#include <liblinux/pal.h>
#endif
#include <linux/vmalloc.h>
#include <mntn_public_interface.h>
#include <dfx/hiview_hisysevent.h>
#include <platform_include/basicplatform/linux/dfx_bootup_keypoint.h>
#include "common_core.h"
#include "sysload_detector_interface.h"
#include <log/log_usertype.h>

static struct ringbuff_store *g_summary_log;
static DEFINE_SEMAPHORE(g_summary_sem);

#define KMSG_DIR_PATH ROOT_LOG_PATH "/kmsg"
#define BUFF_SIZE_1M (1024 * 1024)
#define KMSG_SIZE BUFF_SIZE_1M

#define DOMAIN_KERNEL_VNEDOR "KERNEL_VENDOR"
#define EVENT_NAME_SYSLOAD_DETECTOR_INFO "SYSLOAD_DETECTOR_INFO"

static const char *fault_level_strings[LEVEL_SUM_COUNT] = {
		[LEVEL_UNKNOWN]  = "UNKNOWN",
		[LEVEL_NORMAL]   = "NORMAL",
		[LEVEL_WARNING]  = "WARNING",
		[LEVEL_FAULTY]	 = "FAULTY",
		[LEVEL_CRITICAL] = "CRITICAL",
};

bool is_timeout(unsigned long long start_ns, unsigned long long timeout_ms)
{
    return ((ktime_get_ns() - start_ns) / NS_TO_MS) > timeout_ms;
}

struct rtc_time get_new_time(void)
{
	struct timespec64 times;
	struct rtc_time tm;
	(void)memset_s(&tm, sizeof(tm), 0, sizeof(tm));

	ktime_get_real_ts64(&times);
	times.tv_sec += UTC_8;
	rtc_time64_to_tm(times.tv_sec, &tm);
	return tm;
}

int read_file(const char *log_path, char *content, size_t size)
{
	int ret = -1;
	int fd = -1;

	fd = ksys_open(log_path, O_RDONLY, 0);
	if (fd < 0) {
		print_err("ksys_open %s failed!\n", log_path);
		return -1;
	}

	ret = ksys_read(fd, content, size);
	ksys_close(fd);
	return ret;
}

bool find_digit_string(const char *src, unsigned int *start, unsigned int *end)
{
	if (!src || !start || !end)
		return false;

	int len = strlen(src);
	int left = 0, right = len - 1;
	int first = -1, last = -1;
	unsigned long long start_time = ktime_get_ns();		

	while (left <= right) {
		if (first == -1 && isdigit((unsigned char)src[left]))
			first = left;

		if (last == -1 && isdigit((unsigned char)src[right]))
			last = right;

		if (first != -1 && last != -1)
			break;
		if (first == -1)
			left++;
		if (last == -1)
			right--;

		if (is_timeout(start_time, TIME_OUT_LIMIT)) {
			print_err("find digit string timeout!\n");
			break;
		}
	}

	if (first != -1 && last != -1) {
		*start = (unsigned int)first;
		*end = (unsigned int)last;
		return true;
	}
	return false;

}

bool inline str_equal(const char *str_a, const char *str_b)
{
	if (!str_a || !str_b)
		return false;

	size_t len_a = strlen(str_a);
	size_t len_b = strlen(str_b);

	if (len_a != len_b)
		return false;

	return strncmp(str_a, str_b, len_a) == 0;
}

const char *get_fault_level(enum fault_level_t fault_level)
{
	if (fault_level < LEVEL_NORMAL || fault_level > LEVEL_CRITICAL)
		return "UNKNOWN";

	return fault_level_strings[fault_level];
}

static inline bool judge_monitor_item(struct monitor_params_t *monitor_params, enum fault_level_t level,
				      unsigned long arg)
{
	return arg >= monitor_params[level].lower_threshold && arg <= monitor_params[level].upper_threshold;
}

enum fault_level_t determine_fault_level(struct monitor_params_t *monitor_params, unsigned long arg,
	enum fault_level_t last_level)
{
	if (judge_monitor_item(monitor_params, last_level, arg))
		return last_level;

	for (unsigned int i = (unsigned int)LEVEL_NORMAL; (enum fault_level_t)i < LEVEL_SUM_COUNT; ++i) {
		if (judge_monitor_item(monitor_params, (enum fault_level_t)i, arg))
			return (enum fault_level_t)i;
	}
	return LEVEL_NORMAL;
}

static int summary_log_init(void)
{
	print_info("ringbuff_log_init\n");
	int ret = 0;

	down(&g_summary_sem);
	g_summary_log = create_log_ringbuff(ROOT_LOG_PATH "/sysload_info.log", MAX_SAVE_LINE_COUNT);
	if (unlikely(!g_summary_log)) {
		g_summary_log = NULL;
		print_err("create_log_ringbuff failed!\n");
		ret = -ENOMEM;
	}

	up(&g_summary_sem);
	return ret;
}

static int summary_log_exit(void)
{
	print_info("ringbuff_log_exit\n");
	down(&g_summary_sem);
	if (unlikely(!g_summary_log)) {
		up(&g_summary_sem);
		return 0;
	}
	destroy_log_ringbuff(g_summary_log);
	g_summary_log = NULL;
	up(&g_summary_sem);
	return 0;
}

int write_summary_log(const char *content, int size)
{
	down(&g_summary_sem);
	if (unlikely(!g_summary_log)) {
		up(&g_summary_sem);
		return 0;
	}
	
	int ret = write_ringbuff_log(g_summary_log, content, size);

	up(&g_summary_sem);
	return ret;
}

int read_summary_log(unsigned long arg)
{
	print_info("get summary log.\n");
	int ret = -1;
	struct ringbuff_log_info tmp_info;
	(void)memset_s(&tmp_info, sizeof(tmp_info), 0, sizeof(tmp_info));
	if (copy_from_user(&tmp_info, ((struct ringbuff_log_info *)(uintptr_t)arg), sizeof(tmp_info)) != 0) {
		print_err("copy_from_user failed!\n");
		return -EFAULT;
	}

	if (tmp_info.magic != SYSLOAD_DETECTOR_MAGIC) {
		print_err("magic failed 0x%x!\n", tmp_info.magic);
		return -EFAULT;
	}

	if (tmp_info.struct_size != sizeof(struct ringbuff_log_info)) {
		print_err("struct_size failed %u!\n", tmp_info.struct_size);
		return -EFAULT;
	}

	down(&g_summary_sem);
	if (unlikely(!g_summary_log)) {
		ret = -ENODEV;
		goto exit;
	}

	ret = find_ringbuff_log(g_summary_log, &tmp_info);
	if (ret)
		goto exit;

	if (copy_to_user(((struct ringbuff_log_info *)(uintptr_t)arg), &tmp_info, sizeof(struct ringbuff_log_info)) != 0) {
		print_err("copy_to_user failed!\n");
		ret = -EFAULT;
	}

exit:
	up(&g_summary_sem);
	return ret;
}

int read_dma_size_by_pid(unsigned long arg)
{
	int err = EOK;
	unsigned int excp_size;
	struct dma_req_detail_info info;
	struct proc_dma_agg_map *temp_pid_entry;

	(void)memset_s(&info, sizeof(info), 0, sizeof(info));
	err = copy_from_user(&info, ((struct dma_req_detail_info *)(uintptr_t)arg), sizeof(info));
	if (err != EOK) {
		print_err("copy_from_user failed!\n");
		return -EFAULT;
	}

	excp_size = sizeof(struct dma_req_detail_info);
	if (info.req_mem_size != excp_size) {
		print_err("check req_mem_size failed, got: %lu, expect: %lu!\n", info.req_mem_size, excp_size);
		return -EINVAL;
	}

	temp_pid_entry = &info.pid_entry;
	err = find_dma_size_by_pid(temp_pid_entry->pid, &temp_pid_entry->total_size);
	if (err < 0)
		return -ENOENT;

	print_info("read dma total size pid %d, size: %d\n",temp_pid_entry->pid, temp_pid_entry->total_size);
	err = copy_to_user(((struct dma_req_detail_info *)(uintptr_t)arg), &info, excp_size);
	if (err != EOK) {
		print_err("copy_to_user failed!\n");
		err = -EFAULT;
	}

	return err;
}

int read_dma_all_pid(unsigned long arg)
{
	int err = EOK;
	size_t excp_size = 0;
	struct dma_req_detail_info tmp_info;

	(void)memset_s(&tmp_info, sizeof(tmp_info), 0, sizeof(tmp_info));
	err = copy_from_user(&tmp_info, ((struct dma_req_detail_info *)(uintptr_t)arg), sizeof(tmp_info));
	if (err != EOK) {
		print_err("copy_from_user failed!\n");
		return -EFAULT;
	}

	excp_size = sizeof(struct dma_req_detail_info);
	if (tmp_info.req_mem_size != excp_size) {
		print_err("check req_mem_size failed, got: %lu, expect: %lu!\n", tmp_info.req_mem_size, excp_size);
		return -EINVAL;
	}

	err = find_dma_all_pid(&tmp_info);
	if (err) {
		print_err("find all pid dma info failed\n");
		return -ENOENT;
	}

	err = copy_to_user(((struct dma_req_detail_info *)(uintptr_t)arg), &tmp_info, excp_size);
	if (err != EOK) {
		print_err("copy_to_user failed!\n");
		err = -EFAULT;
	}

	return err;
}

int read_dma_info(unsigned long arg)
{
	print_info("get proc mda info\n");
	struct dma_req_detail_info tmp_info;
	(void)memset_s(&tmp_info, sizeof(tmp_info), 0, sizeof(tmp_info));
	int err = EOK;

	err = copy_from_user(&tmp_info, ((struct dma_req_detail_info *)(uintptr_t)arg), sizeof(tmp_info));
	if (err != EOK) {
		print_err("copy_from_user failed!\n");
		return -EFAULT;
	}

	if (tmp_info.magic != SYSLOAD_DETECTOR_MAGIC) {
		print_err("magic failed 0x%x!\n", tmp_info.magic);
		return -EINVAL;
	}

	if (tmp_info.sys_res != RES_DMA) {
		print_err("check sys_res failed %d!\n", tmp_info.sys_res);
		return -EINVAL;
	}

	switch (tmp_info.type) {
		case TYPE_PER_PID_SIZE:
			return read_dma_size_by_pid(arg);
		case TYPE_ALL_PID_INFO:
			return read_dma_all_pid(arg);
		default:
			return -EINVAL;
	}
}

int save_kmsg_to_file(char *file_name, unsigned int file_name_size)
{
#ifdef CONFIG_LIBLINUX
	if (get_logusertype_flag() != BETA_USER) {
		print_err("not BETA_USER");
		return -1;
	}

	if (file_exists(KMSG_DIR_PATH) != 0)
		create_log_dir(KMSG_DIR_PATH);

	int fd = -1;
	size_t retlen = 0;
	bool err = false;
	char *content = NULL;
	struct rtc_time tm = get_new_time();

	int ret = snprintf_s(file_name, file_name_size, file_name_size - 1, "%s/%s_%04d%02d%02d_%02d%02d%02d.log",
			     KMSG_DIR_PATH, "kmsg", tm.tm_year + YEAR_BASE_1900,
			     tm.tm_mon + 1, tm.tm_mday, tm.tm_hour, tm.tm_min, tm.tm_sec);
	if (ret <= 0) {
		print_err("file_name snprintf_s failed %d\n", ret);
		return -1;
	}

	content = (char *)vzalloc(KMSG_SIZE);
	if (!content)
		goto error;

	err = liblinux_get_hm_log_buffer(content, KMSG_SIZE, &retlen);
	if (!err) {
		print_err("get kmsg log failed \n");
		goto error;
	}

	fd = ksys_open(file_name, O_CREAT | O_WRONLY | O_APPEND, 0664);
	if (fd < 0) {
		print_err("ksys_open %s failed!\n", file_name);
		goto error;
	}

	ret = ksys_write(fd, content, KMSG_SIZE);
	if (ret < 0)
		print_err("Failed to write, error: %d\n", ret);

	ksys_close(fd);
	vfree(content);
	change_own(file_name, ROOT_ID, SYSTEM_ID);
	return ret;
error:
	if (content)
		vfree(content);

	return -1;
#else
	return 0;
#endif
}

int send_sysload_event(struct hisysevent_info event_info)
{
	int ret = 0;
	struct hiview_hisysevent *event = NULL;

	event = hisysevent_create(DOMAIN_KERNEL_VNEDOR, EVENT_NAME_SYSLOAD_DETECTOR_INFO, FAULT);
	if (!event) {
		print_err("failed to create event.\n");
		return -EINVAL;
	}

	ret = hisysevent_put_string(event, "FAULT_TYPE", event_info.fault_type);
	ret += hisysevent_put_string(event, "FAULT_LEVEL", event_info.fault_level);
	ret += hisysevent_put_string(event, "KMSG_PATH", event_info.kmsg_path);
	ret += hisysevent_put_string(event, "TOP_PID_LIST", event_info.pid_list);

	if (ret != 0) {
		print_err("failed to put sting to event, ret=%d.\n", ret);
		goto hisysevent_end;
	}
	ret = hisysevent_write(event);
	if (ret < 0)
		print_err("send hisysevent fail");

hisysevent_end:
	hisysevent_destroy(&event);
	return ret;
}

static int process_buffer(char *buf, size_t total_len, struct file_handler *handler, size_t *remaining)
{
	char *line = buf;
	char *next_line;
	int count = 0;
	int error  = -1;
	unsigned long long start_time = ktime_get_ns();	

	buf[total_len] = '\0';
	while ((next_line = strchr(line, '\n')) != NULL && handler->current_count < handler->max_count) {
		*next_line = '\0';
		if (handler->parse_line(line, handler->data)) {
			handler->current_count++;
			count++;
		}
		line = next_line + 1;

		if (is_timeout(start_time, TIME_OUT_LIMIT)) {
			print_err("process buffer timeout!\n");
			break;
		}
	}

	*remaining = total_len - (line - buf);
	if (*remaining > 0 && line != buf) {
		error = memcpy_s(buf, BF_SIZE_1K, line, *remaining);
		if (error != EOK) {
			print_err("Failed to memcpy_s buf, ret %d\n", error);
			return -ENOMEM;
		}
	}
	return 0;
}

int parse_proc_file(struct file_handler *handler)
{
	if (!handler || !handler->filename || !handler->parse_line)
		return -EINVAL;
	struct file *fp = NULL;
	char *buf = NULL;
	loff_t pos = 0;
	size_t remaining = 0;
	int ret = 0, error = 0;
	unsigned long long start_time = ktime_get_ns();	

	fp = filp_open(handler->filename, O_RDONLY, 0);
	if (IS_ERR(fp)) {
		print_err("Failed to open %s\n", handler->filename);
		return PTR_ERR(fp);
	}
	buf = kmalloc(BF_SIZE_1K, GFP_KERNEL);
	if (!buf) {
		filp_close(fp, NULL);
		return -ENOMEM;
	}

	(void)memset_s(buf, BF_SIZE_1K, 0, BF_SIZE_1K);
	handler->current_count = 0;
	while ((ret = kernel_read(fp, buf + remaining, BF_SIZE_1K - remaining - 1, &pos)) > 0) {
		int total_len = remaining + ret;

		error = process_buffer(buf, total_len, handler, &remaining);
		if (error)
			goto clean_up;

		if (is_timeout(start_time, TIME_OUT_LIMIT)) {
			print_err("process buffer timeout!\n");
			goto clean_up;
		}
	}
	if (remaining > 0 && handler->current_count < handler->max_count) {
		buf[remaining] = '\0';
		if (handler->parse_line(buf, handler->data))
			handler->current_count++;
	}

clean_up:
	kfree(buf);
	filp_close(fp, NULL);
	return error ? error : handler->current_count;
}

int sysload_detector_common_init(void)
{
	summary_log_init();
	return 0;
}

void sysload_detector_common_exit(void)
{
	summary_log_exit();
}

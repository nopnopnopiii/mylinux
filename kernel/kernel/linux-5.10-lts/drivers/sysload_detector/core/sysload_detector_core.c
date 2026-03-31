/*
 * Copyright (c) 2025-2025 Huawei Device Co., Ltd.
 * Get account memory information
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
#include "common_core.h"
#include "sysload_detector_interface.h"
#include <log/log_usertype.h>

#define INIT_TIMER_PERIOD_MS (10 * 1000)

LIST_HEAD(g_sysload_module_list);
static unsigned int g_sysload_module_list_size;

static struct work_struct g_main_work;
static bool g_main_work_enable;
static DECLARE_WAIT_QUEUE_HEAD(wq_main_work);

static unsigned int g_timer_periods = INIT_TIMER_PERIOD_MS;

#define MODULE_PARAMS_SIZE (sizeof(struct module_params_t))

int sysload_detector_register_module(struct sysload_module_list_node *new_node)
{
	if (unlikely(!new_node)) {
		print_err("Failed to allocate memory for new node.\n");
		return -EINVAL;
	}

	if (unlikely(!new_node->data.module_name)) {
		print_err("module_name is null.\n");
		return -EINVAL;
	}

	if (unlikely(!new_node->data.handle)) {
		print_err("module_name %s, handle function is null.\n", new_node->data.module_name);
		return -EINVAL;
	}

	INIT_LIST_HEAD(&new_node->list);
	list_add_tail(&new_node->list, &g_sysload_module_list);
	new_node->data.id = g_sysload_module_list_size;
	print_info("module_name %s list_add successful\n", new_node->data.module_name);
	g_sysload_module_list_size++;
	return 0;
}

static void handle_work(bool is_update_time)
{
	ktime_t update_time = LLONG_MAX;
	ktime_t now = ktime_get();
	struct sysload_module_list_node *c_node;

	list_for_each_entry(c_node, &g_sysload_module_list, list) {
		if (unlikely(is_update_time)) {
			c_node->data.handle_time = now;
			if (c_node->data.running_init)
				c_node->data.running_init(0);
		}
		if (!ktime_after(ktime_add_ms(c_node->data.handle_time, c_node->data.time_period), now)) {
			if (c_node->data.handle)
				c_node->data.handle();
			c_node->data.handle_time = now;
		}
		ktime_t remaining_time = ktime_sub(ktime_add_ms(c_node->data.handle_time, c_node->data.time_period), now);

		update_time = min(update_time, remaining_time);
	}
	g_timer_periods = ktime_to_ms(update_time);
}

static void main_work(struct work_struct *work)
{
	sysload_detector_common_init();
	handle_work(true);
	while (likely(g_main_work_enable)) {
		(void) wait_event_timeout(wq_main_work, false, msecs_to_jiffies(g_timer_periods));
		handle_work(false);
	}
	struct sysload_module_list_node *c_node;

	list_for_each_entry(c_node, &g_sysload_module_list, list) {
		c_node->data.running_exit(0);
	}
	sysload_detector_common_exit();
}

int handle_ioctl_set_monitor_params(struct module_params_t __user *user_params)
{
	print_info("set params\n");
	struct module_params_t *moudle_params;
 
	moudle_params = kmalloc(MODULE_PARAMS_SIZE, GFP_KERNEL);
	if (!moudle_params)
		return -ENOMEM;

	if (copy_from_user(moudle_params, user_params, MODULE_PARAMS_SIZE)) {
		print_err("Failed to read params from user space\n");
		goto err_free;
	}

	if(moudle_params->magics_size != sizeof(struct module_params_t)) {
		print_err("magics_size error\n");
		goto err_free;
	}
	if(moudle_params->magics != MODULE_PARAMS_MAGIC) {
		print_err("magics error\n");
		goto err_free;
	}
	struct sysload_module_list_node *c_node;
	list_for_each_entry(c_node, &g_sysload_module_list, list) {
		if (strcmp(c_node->data.module_name, moudle_params->name) == 0)
			c_node->data.set_monitor_params(moudle_params, LEVEL_SUM_COUNT - 1);
	}

	kfree(moudle_params);
	return 0;
 
err_free:
	kfree(moudle_params);
	return -EINVAL;
}
 
void run_main_work(void)
{
	if (get_logusertype_flag() == BETA_USER) {
		print_info("work start\n");
		g_main_work_enable = true;
		INIT_WORK(&g_main_work, main_work);
		schedule_work(&g_main_work);
	} else {
		print_info("work can not start\n");
		return;
	}
}

static int __init detector_module_init(void)
{
	print_info("detector module init\n");
	sysload_dev_init();
	return 0;
}

static void __exit detector_module_exit(void)
{
	g_main_work_enable = false;
	sysload_dev_exit();
	wake_up(&wq_main_work);
	cancel_work_sync(&g_main_work);
	struct sysload_module_list_node *c = NULL;
	struct sysload_module_list_node *next = NULL;

	list_for_each_entry_safe(c, next, &g_sysload_module_list, list) {
		list_del(&c->list);
	}
	g_sysload_module_list_size = 0;
}

module_init(detector_module_init);
module_exit(detector_module_exit);
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("sysload detector");
MODULE_AUTHOR("OHOS");

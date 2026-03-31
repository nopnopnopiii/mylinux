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
#include <linux/device.h>
#include "common_core.h"
#include "sysload_detector_interface.h"
#include "ioctl_common.h"

#define SYSLOAD_DRIVER "/dev/sysload"
#define SYSLOAD_DEV_NAME "sysload"
#define SYSLOAD_DEV_NR 1

static struct class *sysload_class;
static dev_t g_sysload_devno;

struct sysload_char_device {
	struct cdev devm;
	struct ringbuff_store *flowing_log;
	struct mutex mtx; /* lock to protect read/write buffer */
	wait_queue_head_t wq;
};

static struct sysload_char_device g_sysload_dev;
static bool g_is_run_main_work_done;

static ssize_t sysload_read(struct file *file, char __user *user_buf,
	size_t count, loff_t *ppos)
{
	print_info("sysload read\n");
	return 0;
}

static ssize_t sysload_write(struct file *file, const char __user *user_buf, size_t count, loff_t *ppos)
{
	int ret = -1;
	int len = 0;
	char buf[LINE_BUFF_SIZE] = {0};

	(void)mutex_lock(&g_sysload_dev.mtx);
	if (unlikely(!g_sysload_dev.flowing_log)) {
		print_err("g_sysload_dev.flowing_log is null\n");
		(void)mutex_unlock(&g_sysload_dev.mtx);
		return -ENXIO;
	}
	len = min(LINE_BUFF_SIZE, count);
	if (!copy_from_user(buf, user_buf, len))
		return -EFAULT;
	ret = write_ringbuff_log(g_sysload_dev.flowing_log, buf, len);
	(void)mutex_unlock(&g_sysload_dev.mtx);
	return ret;
}

static long sysload_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
	int ret = -1;

	if (mutex_lock_interruptible(&g_sysload_dev.mtx))
		return -ERESTARTSYS;

	if (cmd == IOCTL_START_RUN_MAIN_WORK && g_is_run_main_work_done) {
		print_err("Main work has already started; cannot run again.\n");
		goto unlock_and_return;
	}

	if (cmd == IOCTL_SET_MONITOR_PARAMS && g_is_run_main_work_done) {
		print_err("Main work has already started; cannot set params.\n");
		goto unlock_and_return;
	}
	if (cmd == GET_SUMMARY_LOG && !g_is_run_main_work_done) {
		print_err("Main work not started yet; cannot read summary log.\n");
		goto unlock_and_return;
	}

	switch (cmd) {
	case GET_SUMMARY_LOG:
	{
		ret = read_summary_log(arg);
		goto unlock_and_return;
	}
	case GET_PROC_DMA_INFO:
	{
		if (!g_is_run_main_work_done) {
			print_err("sysload module not work, cannot get dma info.\n");
			goto unlock_and_return;
		}

		ret = read_dma_info(arg);
		goto unlock_and_return;
	}
	case IOCTL_SET_MONITOR_PARAMS:
	{
		ret = handle_ioctl_set_monitor_params((struct module_params_t __user *)arg);
		goto unlock_and_return;
	}
	case IOCTL_START_RUN_MAIN_WORK:
	{
		run_main_work();
		g_is_run_main_work_done = true;
		ret = 0;
		goto unlock_and_return;
	}
	default:
		goto unlock_and_return;
	}

unlock_and_return:
	(void)mutex_unlock(&g_sysload_dev.mtx);
	return ret;
}

static int sysload_release(struct inode *inodep, struct file *filep)
{
	print_info("sysload release\n");
	return 0;
}

static const struct file_operations sysload_fops = {
	.release = sysload_release,
	.read = sysload_read,
	.poll = NULL,
	.write = sysload_write,
	.unlocked_ioctl = sysload_ioctl,
#ifdef CONFIG_COMPAT
	.compat_ioctl = sysload_ioctl,
#endif
};

static int sysload_device_init(void)
{
	init_waitqueue_head(&g_sysload_dev.wq);
	mutex_init(&g_sysload_dev.mtx);
	return 0;
}

int __init sysload_dev_init(void)
{
	print_err("sysload dev init %s start", SYSLOAD_DRIVER);
	int result;
	struct device *dev_ret = NULL;
	g_sysload_dev.flowing_log = NULL;

	result = alloc_chrdev_region(&g_sysload_devno, 0, SYSLOAD_DEV_NR, SYSLOAD_DEV_NAME);
	if (result < 0) {
		print_err("register %s failed", SYSLOAD_DRIVER);
		return -ENODEV;
	}
	cdev_init(&g_sysload_dev.devm, &sysload_fops);
	g_sysload_dev.devm.owner = THIS_MODULE;

	result = cdev_add(&g_sysload_dev.devm, g_sysload_devno, SYSLOAD_DEV_NR);
	if (result < 0) {
		print_err("cdev_add failed");
		goto unreg_dev;
	}
	result = sysload_device_init();
	if (result < 0) {
		print_err("sysload_device_init failed");
		goto del_dev;
	}

	sysload_class = class_create(THIS_MODULE, SYSLOAD_DEV_NAME);
	if (IS_ERR(sysload_class)) {
		print_err("class_create failed");
		goto del_dev;
	}

	dev_ret = device_create(sysload_class, 0, g_sysload_devno, 0, SYSLOAD_DEV_NAME);
	if (IS_ERR(dev_ret)) {
		print_err("device_create failed");
		goto del_class;
	}

	return 0;

del_class:
	class_destroy(sysload_class);
del_dev:
	cdev_del(&g_sysload_dev.devm);
unreg_dev:
	unregister_chrdev_region(g_sysload_devno, SYSLOAD_DEV_NR);

	return -ENODEV;
}

void __exit sysload_dev_exit(void)
{
	device_destroy(sysload_class, g_sysload_devno);
	class_destroy(sysload_class);
	cdev_del(&g_sysload_dev.devm);
	unregister_chrdev_region(g_sysload_devno, SYSLOAD_DEV_NR);
}

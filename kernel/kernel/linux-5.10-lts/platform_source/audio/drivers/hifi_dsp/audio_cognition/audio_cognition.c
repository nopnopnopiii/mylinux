/*
 * audio_cognition.c
 *
 * audio cognition result notify lpc
 *
 * Copyright (c) 2024-2025 Huawei Technologies CO., Ltd.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */

#include "audio_cognition.h"

#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/device.h>
#include <linux/string.h>
#include <linux/cdev.h>
#include <linux/wait.h>
#include <linux/errno.h>
#include <linux/uaccess.h>
#include <linux/ioctl.h>
#include <linux/poll.h>
#include <linux/slab.h>
#include <linux/kthread.h>
#ifdef CONFIG_COMPAT
#include <linux/compat.h>
#endif
#include "securec.h"
#include "dsp_om.h"
#include "audio_log.h"
#include "audio_common_msg.h"
#include "dsp_misc.h"
#include <platform_include/basicplatform/linux/rdr_pub.h>
#include "audio_file.h"
#include "comm_file.h"

#define AUDIO_COGNITION_NODE_NAME "audio_cognition"
#define DUMP_DATA_FILE_NAME_LEN 128
#define DUMP_DATA_FILE_MAX_NUM 7

enum cognition_state {
	COGNITION_NOTIFY_OFF,
	COGNITION_NOTIFY_ON,
};

struct audio_cognition_node_info {
	char *name;
	dev_t devt;
	struct cdev cog_cdev;
	struct class *class;
	unsigned int flag;
	wait_queue_head_t wait;
	struct audio_cog_data *cog_data;
};

struct audio_cognition_node_info g_audio_cognition_node;

static ssize_t audio_cognition_read(struct file *filp, char __user *buf, size_t count, loff_t *pos)
{
	size_t len;
	struct audio_cognition_node_info *node = NULL;

	if (!filp || !buf || !pos)
		return -ENOENT;

	node = (struct audio_cognition_node_info *)filp->private_data;
	if (!node) {
		loge("node is null");
		return -EIO;
	}

	if (wait_event_interruptible(node->wait, (node->flag == COGNITION_NOTIFY_ON))) {
		logw("audio cognition wait event is interrupted");
		return -ERESTARTSYS;
	}

	node->flag = COGNITION_NOTIFY_OFF;
	len = sizeof(struct audio_cog_data) + node->cog_data->size;
	logi("read audio cognition data, pos %lld, count %zu, len %zu", *pos, count, len);
	if (count < len) {
		loge("audio cognition usr count need larger, count %zu", count);
		return -EFAULT;
	}
	if (copy_to_user(buf, node->cog_data, len)) {
		loge("audio cognition data copy to user fail");
		return -EFAULT;
	}

	return (ssize_t)len;
}

static int audio_cognition_release(struct inode *inode, struct file *filp)
{
	if (!inode)
		return -EIO;

	if (!filp)
		return -ENOENT;

	if (MINOR(g_audio_cognition_node.devt) == iminor(inode)) {
		filp->private_data = NULL;
		g_audio_cognition_node.flag = COGNITION_NOTIFY_OFF;
		logi("audio cognition release success, devt %d", g_audio_cognition_node.devt);
		return 0;
	}

	loge("audio cognition have no device to release");

	return -EBUSY;
}

static int audio_cognition_open(struct inode *inode, struct file *filp)
{
	if (!inode)
		return -EIO;

	if (!filp)
		return -ENOENT;

	if (MINOR(g_audio_cognition_node.devt) == iminor(inode)) {
		g_audio_cognition_node.flag = COGNITION_NOTIFY_OFF;
		filp->private_data = &g_audio_cognition_node;
		logi("audio cognition open success devt %d", g_audio_cognition_node.devt);
		return 0;
	}

	loge("audio cognition have no device can be opened");

	return -EBUSY;
}

static unsigned int audio_cognition_poll(struct file *filp, poll_table *wait)
{
	struct audio_cognition_node_info *node = NULL;
	unsigned int mask = 0;

	if (!filp)
		return -ENOENT;

	if (!wait)
		return -EINVAL;

	node = (struct audio_cognition_node_info *)filp->private_data;
	if (!node) {
		loge("node is null");
		return -EIO;
	}

	poll_wait(filp, &node->wait, wait);

	if (node->flag == COGNITION_NOTIFY_ON) {
		mask = POLLIN | POLLRDNORM | EPOLLIN | EPOLLRDNORM;
	}

	return mask;
}

void audio_cognition_notify_data(enum audio_cognition_type type, char *data, unsigned int size)
{
	int ret;

	if (g_audio_cognition_node.cog_data == NULL) {
		loge("audio cognition data buffer is not init");
		return;
	}

	if (size > AUDIO_COGNITION_DATA_MAX_LEN || data == NULL) {
		loge("audio cognition notify data size %u is invalid, or data is null", size);
		return;
	}

	g_audio_cognition_node.flag = COGNITION_NOTIFY_ON;
	g_audio_cognition_node.cog_data->type = type;
	g_audio_cognition_node.cog_data->size = size;
	(void)memset_s(g_audio_cognition_node.cog_data->data, AUDIO_COGNITION_DATA_MAX_LEN,
		0, AUDIO_COGNITION_DATA_MAX_LEN);
	ret = memcpy_s(g_audio_cognition_node.cog_data->data, AUDIO_COGNITION_DATA_MAX_LEN, data, size);
	if (ret != 0) {
		loge("copy audio cognition data fail ret %d\n", ret);
		return;
	}
	wake_up_interruptible(&g_audio_cognition_node.wait);
}


static const struct file_operations audio_cog_fops = {
	.owner = THIS_MODULE,
	.open = audio_cognition_open,
	.read = audio_cognition_read,
	.release = audio_cognition_release,
	.poll = audio_cognition_poll,
};

static int audio_cognition_node_init(void)
{
	int ret;
	struct audio_cognition_node_info *node = &g_audio_cognition_node;
	dev_t devt;

	logi("init %s", node->name);

	ret = alloc_chrdev_region(&devt, 0, 1, "audio_cognition_notify");
	if (ret != 0) {
		loge("alloc chrdev region fail");
		return -EFAULT;
	}

	init_waitqueue_head(&node->wait);
	node->devt = MKDEV(MAJOR(devt), 0);
	cdev_init(&node->cog_cdev, &audio_cog_fops);
	ret = cdev_add(&node->cog_cdev, node->devt, 1);
	if (ret != 0) {
		loge("cdev add fail %d", ret);
		goto cdev_add_error;
	}

	node->class = class_create(THIS_MODULE, node->name);
	if (!node->class) {
		loge("class creat fail");
		goto class_create_error;
	}

	if (IS_ERR(device_create(node->class, NULL, node->devt, &node, "%s", node->name))) {
		loge("device create fail");
		goto device_create_error;
	}

	return 0;
device_create_error:
	class_destroy(node->class);
	node->class = NULL;
class_create_error:
	cdev_del(&node->cog_cdev);
cdev_add_error:
	unregister_chrdev_region(node->devt, 1);

	return -EPERM;
}

static void audio_cognition_node_deinit(void)
{
	struct audio_cognition_node_info *node = &g_audio_cognition_node;


	device_destroy(node->class, node->devt);
	class_destroy(node->class);
	node->class = NULL;
	cdev_del(&node->cog_cdev);
	unregister_chrdev_region(node->devt, 1);
}

int audio_cogniotion_init(void)
{
	int ret;

	g_audio_cognition_node.name = AUDIO_COGNITION_NODE_NAME;
	g_audio_cognition_node.flag = COGNITION_NOTIFY_OFF;
	g_audio_cognition_node.cog_data = kzalloc(sizeof(struct audio_cog_data) + AUDIO_COGNITION_DATA_MAX_LEN, GFP_ATOMIC);
	if (g_audio_cognition_node.cog_data == NULL) {
		loge("alloc audio cognition data buffer fail");
		return -ENOMEM;
	}

	ret = audio_cognition_node_init();
	if (ret != 0) {
		loge("init dev node fail. ret %d", ret);
		kfree(g_audio_cognition_node.cog_data);
		g_audio_cognition_node.cog_data = NULL;
		return -EPERM;
	}

	logi("audio cognition init success");
	return 0;
}

void audio_cogniotion_deinit(void)
{
	kfree(g_audio_cognition_node.cog_data);
	g_audio_cognition_node.cog_data = NULL;
	audio_cognition_node_deinit();

	logi("audio cognition deinit success");
}

/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: udk io dfx interfaces
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr 21 16:55:50 2025
 */
#include <libhmsrv_sys/hm_procmgr.h>
#include <intapi/udkmgr/process.h>

#include <udk/mm.h>
#include <udk/dfx.h>
#include <udk/iolib.h>
#include <udk/errno.h>
#include <udk/sysfs.h>
#include <udk/spinlock.h>
#include <udk/block/udk_block.h>
#include <udk/block/udk_block_stats.h>

#include "dfx_internal.h"

#define UDK_DFX_IO_DISABLED false
#define UDK_DFX_IO_ENABLED	true
#define HTABLE_BUCKET_CNT	64
#define HTABLE_CELL_PER_BUCKET_MAX	4096

struct udk_dfx_io_node {
	vatomic64_t read_times;
	vatomic64_t write_times;
	vatomic64_t read_bytes_total;
	vatomic64_t write_bytes_total;
	struct rbt_hnode hash_node;
	char process_name[UDK_DFX_MAX_PROCESS_NAME];
	int pid;
};

struct udk_dfx_io {
	struct easy_htable htable;
	/* as IO is latency sensitive, we use spinlock here */
	struct udk_spinlock htable_spinlock;
	int node_cnt;
	bool enabled;
};

enum udk_dfx_io_cmd_type {
	DFX_IO_ENABLED = 0,
	DFX_IO_DISABLED,
};

struct udk_dfx_io dfx_io = {
	.htable = {
		.ht = RBT_HTABLE_INITIALIZER,
		.node_off = 0,
		.key_off = 0
	},
	.htable_spinlock = {0},
	.enabled = UDK_DFX_IO_DISABLED,
	.node_cnt = 0,
};

static void udk_dfx_io_enable(void)
{
	dfx_io.enabled = UDK_DFX_IO_ENABLED;
}

static void udk_dfx_io_disable(void)
{
	dfx_io.enabled = UDK_DFX_IO_DISABLED;
}

static bool udk_dfx_io_is_enabled(void)
{
	return dfx_io.enabled;
}

static void udk_dfx_io_send_cmd(int cmd_id)
{
	int ret;

	if (cmd_id == DFX_IO_ENABLED) {
		udk_dfx_io_enable();
	} else if(cmd_id == DFX_IO_DISABLED) {
		udk_dfx_io_disable();
	} else {
		udk_info("cmd id invalid\n");
	}
}

#define MAX_DFX_IO_ENABLED_LEN 3
static int io_dfx_enabled_ops_read(void *ctx, void *dst, size_t pos, size_t size, size_t *rsize)
{
	int ret;
	char buf[MAX_DFX_IO_ENABLED_LEN] = {0};
	size_t len;

	if (dst == NULL || size == 0 || rsize == NULL) {
		return -EINVAL;
	}

	ret = snprintf_s(buf, MAX_DFX_IO_ENABLED_LEN, MAX_DFX_IO_ENABLED_LEN - 1, "%d\n", udk_dfx_io_is_enabled());
	if (ret < 0) {
		udk_info("snprintf_s failed, ret: %d\n", ret);
	}
	
	len = strlen(buf);

	len = (len < size ? len : size);
	if (pos >= len) {
		*rsize = 0;
		return 0;
	}

	ret = udk_copy_to_user(dst, buf + pos, len - pos);
	if (ret < 0) {
		udk_info("udk copy to user failed, ret: %d\n", ret);
		return ret;
	}

	*rsize = len - pos;

	return 0;
}

static int io_dfx_enabled_ops_write(void *ctx, void *src, size_t pos, size_t size, size_t *rsize)
{
	int ret;
	char buf[MAX_DFX_IO_ENABLED_LEN];
	size_t len;

	if (src == NULL || size == 0 || rsize == NULL) {
		return -EINVAL;
	}

	if (pos != 0) {
		*rsize = 0;
		return 0;
	}

	len = (size < (MAX_DFX_IO_ENABLED_LEN - 1) ? size : (MAX_DFX_IO_ENABLED_LEN - 1));

	ret = udk_copy_from_user(buf, src, len);
	if (ret < 0) {
		udk_info("udk copy from user failed, ret: %d\n", ret);
		return ret;
	}
	buf[len] = '\0';

	if (buf[0] == '1') {
		udk_dfx_io_enable();
	} else if (buf[0] == '0') {
		udk_dfx_io_disable();
	} else {
		udk_info("input invalid\n");
		return -EINVAL;
	}

	*rsize = len;
	return 0;
}

static const struct udk_sysfs_fops io_dfx_enabled_ops = {
	.read = io_dfx_enabled_ops_read,
	.write = io_dfx_enabled_ops_write,
};

static int udk_dfx_io_add_sysfs(void)
{
	int ret;
	
	ret = udk_sysfs_module_dir_create("udk_dfx_io");
	if (ret < 0) {
		udk_info("udk sysfs create module dir failed, ret: %s\n", strerror(-ret));
		return ret;
	}

	ret = udk_sysfs_file_create("module/udk_dfx_io/parameters", "enabled", &io_dfx_enabled_ops, NULL);
	if (ret < 0) {
		udk_info("udk sysfs create file failed, ret: %s\n", strerror(-ret));
	}

	return ret;
}

struct udk_dfx_io_stats_reaper_args {
	char   *buf;
	size_t  len;
	size_t  pos;
};

static int foreach_io_stats(struct rbt_hnode *node, void *args)
{
	int ret;
	struct udk_dfx_io_stats_reaper_args *reaper = args;
	struct udk_dfx_io_node *io_node;
	struct udk_dfx_io_per_process_entry entry;
	size_t entry_size = sizeof(struct udk_dfx_io_per_process_entry);

	io_node = container_of(node, struct udk_dfx_io_node, hash_node);
	entry.pid = io_node->pid;
	strncpy(entry.process_name, io_node->process_name, sizeof(entry.process_name));
	entry.read_times = vatomic64_read(&io_node->read_times);
	entry.write_times = vatomic64_read(&io_node->write_times);
	entry.read_bytes_total = vatomic64_read(&io_node->read_bytes_total);
	entry.write_bytes_total = vatomic64_read(&io_node->write_bytes_total);

	if (reaper->pos + entry_size > reaper->len) {
		return -ENOMEM;
	}

	ret = memcpy_s(reaper->buf + reaper->pos, reaper->len - reaper->pos, &entry, entry_size);
	if (ret != 0) {
		return -EFAULT;
	}

	reaper->pos += entry_size;

	return 0;
}

static int udk_dfx_io_reaper(char *buf, size_t len)
{
	int ret;
	struct udk_dfx_io_stats_reaper_args reaper_args;

	if (buf == NULL || len == 0) {
		return -EINVAL;
	}

	reaper_args.buf = buf;
	reaper_args.len = len;
	reaper_args.pos = 0;

	udk_spinlock_lock(&dfx_io.htable_spinlock);
	ret = udk_dfx_htable_foreach(&dfx_io.htable, foreach_io_stats, &reaper_args);
	udk_spinlock_unlock(&dfx_io.htable_spinlock);

	if (ret < 0) {
		udk_info("udk dfx io node htable foreach failed, ret=%s\n", hmstrerror(ret));
		return ret;
	}

	return reaper_args.pos;
}

static struct udk_dfx_comp udk_dfx_io_comp = {
	.name = "udk_dfx_io",
	.sysfs_create = udk_dfx_io_add_sysfs,
	.stats_reaper = udk_dfx_io_reaper,
	.send_cmd = udk_dfx_io_send_cmd,
};

int udk_dfx_io_init(void)
{	
	int ret;

	ret = easy_htable_init(&dfx_io.htable, malloc, HTABLE_BUCKET_CNT, HTABLE_CELL_PER_BUCKET_MAX,
				offsetof(struct udk_dfx_io_node, pid), offsetof(struct udk_dfx_io_node, hash_node));

	if (ret != 0) {
		udk_info("udk dfx io node htable init failed,ret=%s\n", hmstrerror(ret));
		return ret;
	}

	udk_spinlock_init(&dfx_io.htable_spinlock);

	ret = udk_dfx_comp_register(&udk_dfx_io_comp);
	if (ret < 0) {
		easy_htable_destroy(&dfx_io.htable, free);
		return ret;
	}

	return 0;
}

#define MAX_DFX_IO_NODE_STATS_INFO_LEN 256
static int dfx_io_stats_read(void *ctx, void *dst, size_t pos, size_t size, size_t *rsize)
{
	int ret;
	size_t len;
	struct udk_dfx_io_node *node;
	char *max_stats;

	max_stats = (char *)udk_malloc(MAX_DFX_IO_NODE_STATS_INFO_LEN);
	if (max_stats == NULL) {
		return -ENOMEM;
	}

	if (ctx == NULL || dst == NULL || size == 0 || rsize == NULL) {
		udk_info("invalid ctx or dst or size or rsize\n");
		udk_free(max_stats);
		return -EINVAL;
	}

	node = (struct udk_dfx_io_node *)ctx;

	ret = snprintf_s(max_stats, MAX_DFX_IO_NODE_STATS_INFO_LEN, MAX_DFX_IO_NODE_STATS_INFO_LEN - 1,
	"read_times: %ld\nwrite_times: %ld\nread_bytes_total: %ld\nwrite_bytes_total: %ld\n",
	vatomic64_read(&node->read_times), vatomic64_read(&node->write_times),
	vatomic64_read(&node->read_bytes_total), vatomic64_read(&node->write_bytes_total));
	if (ret < 0) {
		udk_info("snprintf_s failed, ret: %d\n", ret);
		udk_free(max_stats);
		return ret;
	}

	len = strlen(max_stats);

	len = (len < size ? len : size);
	if (pos >= len) {
		*rsize = 0;
		udk_free(max_stats);
		return 0;
	}

	ret = udk_copy_to_user(dst, max_stats + pos, len - pos);
	if (ret < 0) {
		udk_info("udk copy to user failed, ret: %d\n", ret);
		udk_free(max_stats);
		return ret;
	}

	*rsize = len - pos;
	udk_free(max_stats);
	return 0;
}

static const struct udk_sysfs_fops dfx_io_fops = {
	.read = dfx_io_stats_read,
	.write = NULL,
};

static int udk_dfx_add_io_sysfs_node(struct udk_dfx_io_node *node)
{
	int ret;
	char pid_str[10];

	ret = snprintf_s(pid_str, sizeof(pid_str), sizeof(pid_str) - 1, "%d", node->pid);
	if (ret < 0) {
		udk_info("snprintf_s failed, ret=%d\n", ret);
		return ret;
	}

	ret = udk_sysfs_file_create("module/udk_dfx_io", pid_str, &dfx_io_fops, node);
	if (ret < 0) {
		udk_info("udk sysfs create file failed, ret: %s\n", strerror(-ret));
	}

	return 0;
}

int udk_dfx_io_register_process(int pid)
{
	int ret = 0;
	struct udk_dfx_io_node *io_node = NULL;
	struct udk_dfx_io_node *new_node = NULL;

	if (!udk_dfx_io_is_enabled() || dfx_io.node_cnt >= UDK_DFX_MAX_IO_NODE) {
		return 0;
	}

	new_node = (struct udk_dfx_io_node *)udk_malloc(sizeof(struct udk_dfx_io_node));
	if (new_node == NULL) {
		return -ENOMEM;
	}

	if (pid <= 0) {
		udk_free(new_node);
		return -EINVAL;
	}

	ret = udkmgr_process_name_of_current(new_node->process_name, sizeof(new_node->process_name));
	if (ret < 0) {
		new_node->process_name[0] = '\0';
	}

	udk_spinlock_lock(&dfx_io.htable_spinlock);

	io_node = easy_htable_lookup_u32(&dfx_io.htable, (unsigned int)pid, NULL);
	if (io_node != NULL) {
		udk_spinlock_unlock(&dfx_io.htable_spinlock);
		udk_free(new_node);
		return 0;
	}

	new_node->pid = pid;
	vatomic64_init(&new_node->read_times, 0);
	vatomic64_init(&new_node->write_times, 0);
	vatomic64_init(&new_node->read_bytes_total, 0);
	vatomic64_init(&new_node->write_bytes_total, 0);

	ret = easy_htable_insert_u32(&dfx_io.htable, new_node->pid, &new_node->hash_node);
	if (ret < 0) {
		udk_spinlock_unlock(&dfx_io.htable_spinlock);
		udk_free(new_node);
		return ret;
	}

	udk_spinlock_unlock(&dfx_io.htable_spinlock);

	udk_dfx_add_io_sysfs_node(new_node);
	dfx_io.node_cnt++;
	return 0;
}

void udk_dfx_collect_io(struct udk_bio *bio)
{
	int pid = 1;
	struct udk_dfx_io_node *io_node = NULL;

	if (!udk_dfx_io_is_enabled()) {
		return;
	}

	if (bio == NULL) {
		udk_info("bio is null\n");
		return;
	}

	pid = udk_bio_info_get_pid(bio);
	if (pid <= 0) {
		return;
	}

	udk_spinlock_lock(&dfx_io.htable_spinlock);
	io_node = easy_htable_lookup_u32(&dfx_io.htable, (unsigned int)pid, NULL);
	if (io_node == NULL) {
		udk_spinlock_unlock(&dfx_io.htable_spinlock);
		return;
	}

	if (bio->bi_rw == UDK_REQ_READ) {
		vatomic64_add(&io_node->read_times, (vuint64_t)1);
		vatomic64_add(&io_node->read_bytes_total, (vuint64_t)bio->bi_size);
	} else if(bio->bi_rw == UDK_REQ_WRITE) {
		vatomic64_add(&io_node->write_times, (vuint64_t)1);
		vatomic64_add(&io_node->write_bytes_total, (vuint64_t)bio->bi_size);
	}
	udk_spinlock_unlock(&dfx_io.htable_spinlock);
}

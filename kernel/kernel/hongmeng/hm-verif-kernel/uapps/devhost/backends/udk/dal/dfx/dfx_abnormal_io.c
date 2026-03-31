/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: udk dfx io latency interfaces
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr 21 16:55:50 2025
 */

#include <libhmsrv_sys/hm_timer.h>
#include <libhmsrv_sys/hm_procmgr.h>

#include <intapi/udkmgr/process.h>

#include <udk/mm.h>
#include <udk/dfx.h>
#include <udk/sysfs.h>
#include <udk/errno.h>
#include <udk/iolib.h>
#include <udk/atomic.h>
#include <udk/lib/priority_queue.h>
#include <udk/block/udk_block.h>
#include <udk/block/udk_block_stats.h>

#include "dfx_internal.h"

struct udk_dfx_abnormal_io_node {
    int pid;
    unsigned int io_latency; // ns
    unsigned int submit_cost; // ns
    unsigned int driver_handle_cost; // ns
    unsigned int device_handle_cost; // ns
    unsigned int irq_handle_cost; // ns
};

static struct udk_priority_queue *abnormal_io_node_pq;

static inline int io_latency_cmp(const void *a, const void *b)
{
	const struct udk_dfx_abnormal_io_node *node_a = (const struct udk_dfx_abnormal_io_node *)a;
	const struct udk_dfx_abnormal_io_node *node_b = (const struct udk_dfx_abnormal_io_node *)b;

	if (node_a->io_latency < node_b->io_latency) {
		return -1;
	}

	return 1;
}

#define IO_LATENCY_CMP_STRATEGY io_latency_cmp
#define MAX_ABNORMAL_IO_NODE_NUM 10

static int udk_dfx_abnormal_io_node_cmp(void *a, void *b)
{
	return IO_LATENCY_CMP_STRATEGY(a, b);
}

static int udk_dfx_abnormal_io_node_cmp_reverse(void *a, void *b)
{
	return IO_LATENCY_CMP_STRATEGY(b, a);
}

#define UDK_DFX_IO_TRIGGER_THRESH 10000000
void udk_dfx_collect_io_latency(struct udk_bio *bio)
{
	struct udk_dfx_abnormal_io_node *node = NULL;
	void *queue_node = NULL;
	int ret;

	if (bio == NULL) {
		return;
	}

	node = (struct udk_dfx_abnormal_io_node *)udk_malloc(sizeof(struct udk_dfx_abnormal_io_node));
	if (node == NULL) {
		udk_error("alloc dfx io node failed\n");
		return;
	}

	node->io_latency = udk_bio_info_get_duration(bio, UDK_BIO_STAGE_SUBMIT, UDK_BIO_STAGE_FINISH);
	if (node->io_latency < UDK_DFX_IO_TRIGGER_THRESH) {
		udk_free(node);
		return;
	}

	node->pid = udk_bio_info_get_pid(bio);
	node->submit_cost = udk_bio_info_get_duration(bio, UDK_BIO_STAGE_SUBMIT, UDK_BIO_STAGE_DRIVER);
	node->driver_handle_cost = udk_bio_info_get_duration(bio, UDK_BIO_STAGE_DRIVER, UDK_BIO_STAGE_DEVICE);
	node->device_handle_cost = udk_bio_info_get_duration(bio, UDK_BIO_STAGE_DEVICE, UDK_BIO_STAGE_ENDIO);
	node->irq_handle_cost = udk_bio_info_get_duration(bio, UDK_BIO_STAGE_ENDIO, UDK_BIO_STAGE_FINISH);

	queue_node = udk_priority_queue_push(abnormal_io_node_pq, node);
	if (queue_node != NULL) {
		udk_free(queue_node);
	}
}

static void udk_io_latency_pq_traverse_sorted_reversed(udk_priority_queue_visit_func visit, void *ctx)
{
	udk_priority_queue_traverse_sorted(abnormal_io_node_pq, visit, ctx, udk_dfx_abnormal_io_node_cmp_reverse);
}

struct dfx_io_latency_dump_args {
	char *buf;
	size_t len;
	size_t pos;
};

static void dfx_io_latency_revert_node_to_buf(void *node, void *ctx)
{
	struct dfx_io_latency_dump_args *args = (struct dfx_io_latency_dump_args *)ctx;
	struct udk_dfx_abnormal_io_node *io_node = (struct udk_dfx_abnormal_io_node *)node;
	struct udk_dfx_abnormal_io_entry entry;
	size_t node_size = sizeof(*io_node);
	int ret;

	entry.pid = io_node->pid;
	entry.io_latency = io_node->io_latency;
	entry.submit_cost = io_node->submit_cost;
	entry.driver_cost = io_node->driver_handle_cost;
	entry.device_cost = io_node->device_handle_cost;
	entry.irq_cost = io_node->irq_handle_cost;

	if (args->pos + sizeof(entry) > args->len) {
		return;
	}

	memcpy_s(args->buf + args->pos, args->len - args->pos, &entry, sizeof(entry));
	args->pos += sizeof(entry);
}

static void dfx_io_latency_print_node_to_buf(void *node, void *ctx)
{
	int ret;
	char *buf;
	int max_len;
	size_t head;
	size_t remain;
	struct udk_dfx_abnormal_io_node *io_node;
	struct dfx_io_latency_dump_args *args;
	
	args = (struct dfx_io_latency_dump_args *)ctx;
	buf = args->buf;
	max_len = args->len;
	io_node = (struct udk_dfx_abnormal_io_node *)node;

	head = strnlen(buf, max_len);
	remain = max_len - head;

	if (head == 0) {
		ret = snprintf_s(buf + head, remain, remain - 1,
		"pid | total_cost | submit_cost | driver_cost | hw_cost | irq_cost\n");
		if (ret < 0) {
			udk_info("snprintf_s failed, ret: %d\n", ret);
			return;
		}
	}

	ret = snprintf_s(buf + head,
					 remain,
					 remain - 1,
					 "%d %u %u %u %u %u\n",
					 io_node->pid,
					 io_node->io_latency,
					 io_node->submit_cost,
					 io_node->driver_handle_cost,
					 io_node->device_handle_cost,
					 io_node->irq_handle_cost);
	if (ret < 0) {
		udk_info("snprintf_s append failed, ret=%d\n", ret);
	}

	return;
}

#define MAX_DFX_ABNORMAL_IO_INFO_LEN 1024
static int dfx_io_latency_read(void *ctx, void *dst, size_t pos, size_t size, size_t *rsize)
{
	int ret;
	size_t len;
	struct dfx_io_latency_dump_args args;
	char *buf;

	if (dst == NULL || size == 0 || rsize == NULL) {
		return -EINVAL;
	}

	buf = (char *)udk_malloc(MAX_DFX_ABNORMAL_IO_INFO_LEN);
	if (buf == NULL) {
		return -ENOMEM;
	}

	memset_s(buf, MAX_DFX_ABNORMAL_IO_INFO_LEN, 0, MAX_DFX_ABNORMAL_IO_INFO_LEN);
	args.buf = buf;
	args.len = MAX_DFX_ABNORMAL_IO_INFO_LEN;

	udk_io_latency_pq_traverse_sorted_reversed(dfx_io_latency_print_node_to_buf, (void*)(&args));

	len = (size_t)strlen(buf);

	len = (len < size ? len : size);
	if (pos >= len) {
		*rsize = 0;
		udk_free(buf);
		return 0;
	}

	ret = udk_copy_to_user(dst, buf + pos, len - pos);
	if (ret < 0) {
		udk_info("udk copy to user failed, ret: %d\n", ret);
		udk_free(buf);
		return ret;
	}

	*rsize = len - pos;
	udk_free(buf);
	return 0;
}

static const struct udk_sysfs_fops dfx_io_latency_fops = {
	.read = dfx_io_latency_read,
	.write = NULL,
};

static int udk_dfx_io_latency_add_sysfs(void)
{
	int ret;
	
	ret = udk_sysfs_module_dir_create("udk_dfx_io_latency");
	if (ret < 0) {
		udk_info("udk sysfs create module dir failed, ret: %s\n", strerror(-ret));
		return ret;
	}

	ret = udk_sysfs_file_create("module/udk_dfx_io_latency/parameters", "io_latency", &dfx_io_latency_fops, NULL);
	if (ret < 0) {
		udk_info("udk sysfs create file failed, ret: %s\n", strerror(-ret));
	}

	return ret;
}

static int udk_dfx_io_latency_reaper(char *buf, size_t len)
{
	struct dfx_io_latency_dump_args args;

	if (buf == NULL || len <= 0) {
		return -EINVAL;
	}

	args.buf = buf;
	args.len = len;
	args.pos = 0;

	udk_io_latency_pq_traverse_sorted_reversed(dfx_io_latency_revert_node_to_buf, (void*)(&args));

	return args.pos;
}

static struct udk_dfx_comp udk_dfx_io_latency_comp = {
	.name = "udk_dfx_abnormal_io",
	.sysfs_create = udk_dfx_io_latency_add_sysfs,
	.stats_reaper = udk_dfx_io_latency_reaper,
};

int udk_dfx_abnormal_io_init(void)
{
	int ret;

	abnormal_io_node_pq = udk_priority_queue_create(MAX_ABNORMAL_IO_NODE_NUM, udk_dfx_abnormal_io_node_cmp);
	if (abnormal_io_node_pq == NULL) {
		udk_info("udk dfx io latency prority queue init failed\n");
		return -EINVAL;
	}

	ret = udk_dfx_comp_register(&udk_dfx_io_latency_comp);
	if (ret < 0) {
		udk_priority_queue_destroy(abnormal_io_node_pq);
		return ret;
	}

	return 0;
}
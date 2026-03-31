/*
 * heap-buf-reuse.c
 *
 * Copyright (C) Huawei Technologies Co., Ltd. 2025. All rights reserved.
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

#include <linux/err.h>
#include <linux/list.h>
#include <linux/mm.h>
#include <linux/mm_types.h>
#include <linux/slab.h>
#include <linux/seq_file.h>
#include <linux/tracepoint.h>
#include <linux/dma-buf.h>
#include <securec.h>
#ifdef CONFIG_LIBLINUX
#include <linux/proc_fs.h>
#endif

#include <mm_heap_helpers.h>
#include <platform_include/basicplatform/linux/dmabuf/mm_dma_heap.h>
#include "heap-buf-reuse.h"
#include "deferred-free-helper.h"

#define DMA_HEAP_BUF_REUSE_CONFIG_MAX_LEN 100
#define DMA_HEAP_BUF_REUSE_CONFIG_MAX_SIZE (20 * DMA_HEAP_BUF_REUSE_CONFIG_MAX_LEN)
#define DMA_HEAP_BUF_REUSE_HIGH_WATERMARK (400 * 1024 * 1024)

static bool reuse_debug = false;
#define dma_heap_trace_buf_reuse(fmt, args...)				\
do {									\
	if (reuse_debug)						\
		pr_info(fmt, ##args);					\
} while (0)

#define dma_heap_trace_heap_drain(fmt, args...)				\
do {									\
	if (reuse_debug)						\
		pr_info(fmt, ##args);					\
} while (0)

struct reuse_config {
	char task_comm[TASK_COMM_LEN];
};

/*
 * if buffer has too many zero orders pages
 * or relative order is a little small, just skip reuse
 */
int tunable_dma_heap_reuse_max_zero_orders = 5000;
int tunable_dma_heap_reuse_buffer_min_order = 8;

static char *reuse_service_list[] = {
	"wei.hmos.camera",
	"CameraDaemon",
	"allocator_host",
	NULL
};

static int get_reuse_order(unsigned long size)
{
	unsigned int order = get_order(size);
	if (order >= DMA_HEAP_BUF_REUSE_LIST_MAX_ORDER)
		order = DMA_HEAP_BUF_REUSE_LIST_MAX_ORDER - 1;

	return order;
}

size_t dma_heap_buf_reuse_list_size_get(struct dma_heap_buf_reuse_ctx *reuse_ctx)
{
	size_t size = 0;

	spin_lock(&reuse_ctx->reuse_lock);
	size = reuse_ctx->reuse_list_size;
	spin_unlock(&reuse_ctx->reuse_lock);

	return size;
}

static bool check_buffer_owner(struct dma_heap_buf_reuse_ctx *reuse_ctx,
		struct mm_heap_helper_buffer *buffer)
{
	int i;

	for (i = 0; i < reuse_ctx->reuse_config_len; i++) {
		if (!strncmp(reuse_ctx->reuse_config[i].task_comm,
			buffer->task_comm, TASK_COMM_LEN)) {
			return true;
		}
	}

	return false;
}

static inline void reuse_enable(struct dma_heap_buf_reuse_ctx *reuse_ctx)
{
	spin_lock(&reuse_ctx->reuse_lock);
	reuse_ctx->enabled = true;
	spin_unlock(&reuse_ctx->reuse_lock);
}

static inline bool reuse_is_enabled(struct dma_heap_buf_reuse_ctx *reuse_ctx)
{
	return reuse_ctx->enabled;
}

static bool can_reuse_buffer(struct mm_heap_helper_buffer *buffer)
{
	bool reuse = true;
	struct dma_heap_buf_reuse_ctx *reuse_ctx = buffer->reuse_ctx;

	if (buffer->drain_from_reuse) {
		reuse = false;
		goto out;
	}
#ifdef CONFIG_MM_LB
	if (buffer->plc_id || dma_buf_is_mm_lb(buffer->flags)) {
		reuse = false;
		goto out;
	}
#endif
#ifdef CONFIG_DMABUF_RECLAIM
	if (dma_buf_is_direct_reclaim(buffer->flags)) {
		reuse = false;
		goto out;
	}
#endif
	if (dma_buf_is_npuhuge(buffer->flags)) {
		reuse = false;
		goto out;
	}
	if (get_reuse_order(buffer->size) <
			tunable_dma_heap_reuse_buffer_min_order) {
		reuse = false;
		goto out;
	}

	if (tunable_dma_heap_reuse_max_zero_orders &&
			buffer->nr_zero_order >
			tunable_dma_heap_reuse_max_zero_orders) {
		reuse = false;
		goto out;
	}

	read_lock(&reuse_ctx->reuse_config_lock);
	if (!reuse_is_enabled(reuse_ctx)) {
		reuse = false;
		goto out_unlock;
	}

	if (!check_buffer_owner(reuse_ctx, buffer)) {
		reuse = false;
	}
out_unlock:
	read_unlock(&reuse_ctx->reuse_config_lock);
out:
	return reuse;
}

/*
 * DF_NORMAL: free to page pool or reuse list
 * DF_UNDER_PRESSURE: free to sysmgr by iofast
 * Here we use new DF_NORMAL mode to avoid uncessary alloc from sysmgr
 */
static inline void drain_heap_buffer(struct mm_heap_helper_buffer *buffer)
{
	struct deferred_freelist_item *item = &buffer->deferred_free;

	buffer->drain_from_reuse = true; /* free to page pool by skip expand */
	item->free(item, DF_NORMAL);
}

static inline bool is_clean_buffer_drained(struct mm_heap_helper_buffer *buffer)
{
	/* We are draining buffer from reuse list, it is already clean.
	 * This is due to every buffer is zeroed before reuse list expansion. */
	return (buffer->drain_from_reuse == true);
}

static void dma_heap_add_buffer_stats(struct mm_heap_helper_buffer *buffer)
{
	struct sg_table *table = buffer->sg_table;
	struct scatterlist *sg;
	int i;

	for_each_sg(table->sgl, sg, table->nents, i) {
		struct page *page = sg_page(sg);
		mod_node_page_state(page_pgdat(page), NR_KERNEL_MISC_RECLAIMABLE,
				1 << compound_order(page));
		zone_page_state_add(1 << compound_order(page), page_zone(page),
				NR_DMAHEAPCACHE_PAGES);
	}
}

static void dma_heap_rm_buffer_stats(struct mm_heap_helper_buffer *buffer)
{
	struct sg_table *table = buffer->sg_table;
	struct scatterlist *sg;
	int i;

	for_each_sg(table->sgl, sg, table->nents, i) {
		struct page *page = sg_page(sg);
		mod_node_page_state(page_pgdat(page), NR_KERNEL_MISC_RECLAIMABLE,
				    -(1 << compound_order(page)));
		zone_page_state_add(-(1 << compound_order(page)), page_zone(page),
				    NR_DMAHEAPCACHE_PAGES);
	}
}

/* note buffer pages have been zeroed in __system_heap_buf_free */
static bool expand_reuselist(struct mm_heap_helper_buffer *buffer)
{
	unsigned int order;
	struct mm_heap_helper_buffer *tmp;
	struct mm_heap_helper_buffer *buf;
	struct list_head pushed_out;
	unsigned long sz_pushed_out = 0;
	struct dma_heap_buf_reuse_ctx *reuse_ctx = buffer->reuse_ctx;

	if (!can_reuse_buffer(buffer))
		return false;

	order = get_reuse_order(buffer->size);
	INIT_LIST_HEAD(&pushed_out);

	dma_heap_add_buffer_stats(buffer);
	spin_lock(&reuse_ctx->reuse_lock);
	if (!reuse_is_enabled(reuse_ctx)) {
		spin_unlock(&reuse_ctx->reuse_lock);
		dma_heap_rm_buffer_stats(buffer);
		return false;
	}

	if (buffer->nr_reused == 0)
		buffer->nr_reused = reuse_ctx->nr_reuse_target[order] - DMA_HEAP_BUF_REUSE_TARGET_STEP;

	list_add(&buffer->list_node, &reuse_ctx->reuse_list[order]);
	list_add_tail(&buffer->lru, &reuse_ctx->lru_list);
	reuse_ctx->reuse_list_size += buffer->size;

	dma_heap_trace_buf_reuse("REUSE: %s: reuse_ctx->reuse_list_size=%lu, "
				"buffer->size=%lu\n", __func__,
				reuse_ctx->reuse_list_size, buffer->size);

	if (buffer->nr_reused >= reuse_ctx->nr_reuse_target[order]) {
		list_for_each_entry_safe(buf, tmp, &reuse_ctx->reuse_list[order], list_node) {
			if (buf->nr_reused >= reuse_ctx->nr_reuse_target[order] - DMA_HEAP_BUF_REUSE_TARGET_STEP)
				continue;

			list_move(&buf->list_node, &pushed_out);
			list_del(&buf->lru);

			reuse_ctx->reuse_list_size -= buf->size;
			sz_pushed_out += buf->size;
		}
		reuse_ctx->nr_reuse_target[order] += DMA_HEAP_BUF_REUSE_TARGET_STEP;
	}

	if (reuse_ctx->reuse_list_size > reuse_ctx->reuse_list_size_watermark) {
		list_for_each_entry_safe(buf, tmp, &reuse_ctx->lru_list, lru) {
			list_move(&buf->list_node, &pushed_out);
			list_del(&buf->lru);

			reuse_ctx->reuse_list_size -= buf->size;
			sz_pushed_out += buf->size;
			if (reuse_ctx->reuse_list_size <= reuse_ctx->reuse_list_size_watermark)
				break;
		}
	}
	spin_unlock(&reuse_ctx->reuse_lock);

	if (!sz_pushed_out)
		return true;

	list_for_each_entry_safe(buf, tmp, &pushed_out, list_node) {
		list_del(&buf->list_node);
		dma_heap_rm_buffer_stats(buf);
		drain_heap_buffer(buf);
	}

	return true;
}

static size_t drain_reuselist(struct dma_heap_buf_reuse_ctx *reuse_ctx, size_t size)
{
	size_t sz_drained = 0;
	struct list_head drained;
	struct mm_heap_helper_buffer *buffer = NULL;
	struct mm_heap_helper_buffer *tmp_buffer = NULL;
	size_t reuselist_size = dma_heap_buf_reuse_list_size_get(reuse_ctx);

	if (reuselist_size == 0)
		return 0;

	INIT_LIST_HEAD(&drained);

	spin_lock(&reuse_ctx->reuse_lock);
	list_for_each_entry_safe(buffer, tmp_buffer, &reuse_ctx->lru_list, lru) {
		if (sz_drained >= size)
			break;

		list_move(&buffer->list_node, &drained);
		list_del(&buffer->lru);
		sz_drained += buffer->size;
	}
	reuse_ctx->reuse_list_size -= sz_drained;
	spin_unlock(&reuse_ctx->reuse_lock);

	dma_heap_trace_heap_drain("REUSE: %s: Heap=%s, Expected=%zu, Reclaimed=%zu, Available=%zu\n",
				  __func__, reuse_ctx->heap->name, size, sz_drained,
				  reuse_ctx->reuse_list_size);

	list_for_each_entry_safe(buffer, tmp_buffer, &drained, list_node) {
		list_del(&buffer->list_node);
		dma_heap_rm_buffer_stats(buffer);
		drain_heap_buffer(buffer);
	}

	return sz_drained;
}

static void drain_reuselist_force_switch_off(struct dma_heap_buf_reuse_ctx *reuse_ctx)
{
	size_t size = 0;
	size_t sz_drained = 0;
	struct list_head drained;
	struct mm_heap_helper_buffer *buffer = NULL;
	struct mm_heap_helper_buffer *tmp_buffer = NULL;

	INIT_LIST_HEAD(&drained);

	spin_lock(&reuse_ctx->reuse_lock);
	reuse_ctx->enabled = false;
	list_for_each_entry_safe(buffer, tmp_buffer, &reuse_ctx->lru_list, lru) {
		list_move(&buffer->list_node, &drained);
		list_del(&buffer->lru);
		sz_drained += buffer->size;
		size += buffer->size;
	}
	reuse_ctx->reuse_list_size -= sz_drained;
	spin_unlock(&reuse_ctx->reuse_lock);

	dma_heap_trace_heap_drain("REUSE: %s: Heap=%s, Expected=%zu, Reclaimed=%zu, Available=%zu\n",
				  __func__, reuse_ctx->heap->name, size, sz_drained,
				  reuse_ctx->reuse_list_size);

	list_for_each_entry_safe(buffer, tmp_buffer, &drained, list_node) {
		list_del(&buffer->list_node);
		dma_heap_rm_buffer_stats(buffer);
		drain_heap_buffer(buffer);
	}
}


static struct mm_heap_helper_buffer *alloc_from_reuselist(
		struct dma_heap_buf_reuse_ctx *reuse_ctx,
		size_t size,
		unsigned long flags)
{
	unsigned int order;
	struct mm_heap_helper_buffer *tmp = NULL;
	struct mm_heap_helper_buffer *buffer = NULL;
	size_t reuselist_size;

	/* Don't bother with small buffers buffers */
	if (get_reuse_order(size) <
			tunable_dma_heap_reuse_buffer_min_order)
		return NULL;

	order = get_reuse_order(size);
	spin_lock(&reuse_ctx->reuse_lock);
	if (!reuse_is_enabled(reuse_ctx)) {
		spin_unlock(&reuse_ctx->reuse_lock);
		return NULL;
	}

	list_for_each_entry_safe(buffer, tmp, &reuse_ctx->reuse_list[order], list_node) {
		if (PAGE_ALIGN(buffer->size) != PAGE_ALIGN(size))
			continue;

		list_del(&buffer->list_node);
		list_del(&buffer->lru);

		reuse_ctx->reuse_list_size -= buffer->size;
		dma_heap_rm_buffer_stats(buffer);
		buffer->nr_reused++;
		buffer->flags = flags;
		goto unlock;
	}

	buffer = NULL;
unlock:
	reuselist_size = reuse_ctx->reuse_list_size;
	spin_unlock(&reuse_ctx->reuse_lock);
	dma_heap_trace_buf_reuse("REUSE: %s: comm=%s Heap=%s, %s size=%zu reuse_list_size=%zu\n",
				 __func__, current->group_leader->comm, reuse_ctx->heap->name,
				 buffer ? "Found" : "Not found", size, reuselist_size);

	return buffer;
}

static void setup_default_reuse_config(struct dma_heap_buf_reuse_ctx *reuse_ctx)
{
	int i = 0;

	reuse_ctx->reuse_config_len = 0;
	reuse_ctx->reuse_list_size_watermark = DMA_HEAP_BUF_REUSE_HIGH_WATERMARK;

	while (reuse_service_list[i]) {
		strcpy_s(reuse_ctx->reuse_config[i].task_comm, TASK_COMM_LEN,
			 reuse_service_list[i]);
		i++;
	}
	reuse_ctx->reuse_config_len = i;
}

static ssize_t dma_buf_heap_reuse_config_write(struct file *file, const char __user *buf,
					       size_t len, loff_t *offset)
{
	char *kbuf = NULL;
	char *token = NULL;
	char *kbuf_internal = NULL;
	int idx, bytes_read, ret = 0;
	struct dma_heap_buf_reuse_ctx *reuse_ctx = PDE_DATA(file_inode(file));

	if (len > DMA_HEAP_BUF_REUSE_CONFIG_MAX_SIZE)
		return -EINVAL;

	kbuf = kmalloc(DMA_HEAP_BUF_REUSE_CONFIG_MAX_SIZE + 1, GFP_KERNEL);
	if (!kbuf)
		return -ENOMEM;

	if (copy_from_user(kbuf, buf, len)) {
		ret = -EFAULT;
		goto free_kbuf;
	}

	idx = 0;
	kbuf[DMA_HEAP_BUF_REUSE_CONFIG_MAX_SIZE] = '\0';

	drain_reuselist_force_switch_off(reuse_ctx);
	write_lock(&reuse_ctx->reuse_config_lock);

	kbuf_internal = kbuf;
	token = strsep(&kbuf_internal, "\n");
	if (token[0] == '\0') {
		ret = -EINVAL;
		goto unlock_free_kbuf;
	}
	if (sscanf_s(token, "%lu", &reuse_ctx->reuse_list_size_watermark) != 1) {
		ret = -EINVAL;
		goto unlock_free_kbuf;
	}
	while ((token = strsep(&kbuf_internal, "\n")) != NULL &&
			idx < DMA_HEAP_BUF_REUSE_CONFIG_MAX_LEN) {
		if (token[0] == '\0')
			continue;
		strncpy(reuse_ctx->reuse_config[idx].task_comm, token, TASK_COMM_LEN);
		idx++;
	}

	reuse_ctx->reuse_config_len = idx;
	if (reuse_ctx->reuse_list_size_watermark > 0) {
		reuse_enable(reuse_ctx);
	}

unlock_free_kbuf:
	write_unlock(&reuse_ctx->reuse_config_lock);
free_kbuf:
	kfree(kbuf);
	return ret ? : len;
}

static int dma_buf_heap_reuse_config_show(struct seq_file *s, void *d)
{
	int i;
	struct dma_heap_buf_reuse_ctx *reuse_ctx = s->private;

	seq_printf(s, "Buffer reuse configuration:\n");
	read_lock(&reuse_ctx->reuse_config_lock);
	seq_printf(s, "Reuse watermark: %lu\n", reuse_ctx->reuse_list_size_watermark);
	seq_printf(s, "Group leaders list:\n");
	for (i = 0; i < reuse_ctx->reuse_config_len; i++)
		seq_printf(s, "%s\n", reuse_ctx->reuse_config[i].task_comm);
	read_unlock(&reuse_ctx->reuse_config_lock);

	return 0;
}

static int dma_buf_heap_reuse_config_open(struct inode *inode, struct file *file)
{
	return single_open(file, dma_buf_heap_reuse_config_show, PDE_DATA(inode));
}

static const struct proc_ops dma_buf_heap_reuse_config_ops = {
	.proc_open	= dma_buf_heap_reuse_config_open,
	.proc_read	= seq_read,
	.proc_write	= dma_buf_heap_reuse_config_write,
	.proc_lseek	= seq_lseek,
	.proc_release	= single_release,
};

static int dma_heap_buf_reuse_config_init(struct dma_heap_buf_reuse_ctx *reuse_ctx)
{
	char name[NAME_MAX];

	snprintf(name, NAME_MAX, "%s%s", reuse_ctx->heap->name, "_reuse_config");
	proc_create_data(name, S_IFREG | S_IRUGO | S_IWUSR,
			 NULL, &dma_buf_heap_reuse_config_ops, reuse_ctx);

	return 0;
}

static unsigned long reuselist_shrink_count(struct shrinker *shrinker,
					    struct shrink_control *sc)
{
	struct dma_heap_buf_reuse_ctx *reuse_ctx =
		container_of(shrinker, struct dma_heap_buf_reuse_ctx, shrinker);
	unsigned long reuselist_size = dma_heap_buf_reuse_list_size_get(reuse_ctx);

	return reuselist_size >> PAGE_SHIFT;
}

static unsigned long reuselist_shrink_scan(struct shrinker *shrinker,
					   struct shrink_control *sc)
{
	unsigned long drained_sz = 0;
	struct dma_heap_buf_reuse_ctx *reuse_ctx =
		container_of(shrinker, struct dma_heap_buf_reuse_ctx, shrinker);

	if (sc->nr_to_scan == 0)
		return 0;

	drained_sz = drain_reuselist(reuse_ctx,
				     sc->nr_to_scan << PAGE_SHIFT);
	return drained_sz >> PAGE_SHIFT;
}

static inline int register_reuselist_shrinker(struct shrinker *shrinker)
{
	shrinker->count_objects = reuselist_shrink_count;
	shrinker->scan_objects = reuselist_shrink_scan;
	shrinker->seeks = DEFAULT_SEEKS;
	shrinker->batch = 0;
#ifdef CONFIG_LIBLINUX
	shrinker->is_stand_alone = 1;
#endif
	return register_shrinker(shrinker);
}

static const struct dma_heap_buf_reuse_ops reuse_ops = {
	.expand = expand_reuselist,
	.alloc = alloc_from_reuselist,
	.is_clean_drained = is_clean_buffer_drained,
};

static int dma_buf_heap_reuse_stat_show(struct seq_file *s, void *d)
{
	int order;
	int order_idx;
	unsigned long sz_reuse = 0;
	struct dma_heap_buf_reuse_ctx *reuse_ctx = s->private;
	struct mm_heap_helper_buffer *buffer = NULL;

	seq_printf(s, "%-16s %-16s %-16s %-16s %-16s",
		   "heap", "task_comm", "pid", "size", "nr_reused");
	for (order_idx = 0; order_idx < reuse_ctx->nr_orders; order_idx++) {
		seq_printf(s, " %-5s %-2d", "order", reuse_ctx->orders[order_idx]);
	}
	seq_printf(s, "\n");

	spin_lock(&reuse_ctx->reuse_lock);
	for (order = 0; order < DMA_HEAP_BUF_REUSE_LIST_MAX_ORDER; order++) {
		if (!list_empty(&reuse_ctx->reuse_list[order]))
			seq_printf(s, "[REUSE_LIST][%d]:\n", order);

		list_for_each_entry(buffer, &reuse_ctx->reuse_list[order], list_node) {
			int i;
			struct scatterlist *sg = NULL;
			struct sg_table *table = NULL;

			for (order_idx = 0; order_idx < reuse_ctx->nr_orders; order_idx++) {
				reuse_ctx->page_orders_buffer[order_idx] = 0;
			}

			seq_printf(s,
				   "%-16s %-16s %-16d %-16zu %-16d",
				   buffer->heap->name,
				   buffer->task_comm,
				   buffer->pid,
				   buffer->size,
				   buffer->nr_reused);

			table = buffer->sg_table;
			for_each_sg(table->sgl, sg, table->nents, i) {
				for (order_idx = 0; order_idx < reuse_ctx->nr_orders; order_idx++) {
					if (reuse_ctx->orders[order_idx] == compound_order(sg_page(sg)))
						reuse_ctx->page_orders_buffer[order_idx]++;
				}
			}
			for (order_idx = 0; order_idx < reuse_ctx->nr_orders; order_idx++) {
				seq_printf(s, " %-8d", reuse_ctx->page_orders_buffer[order_idx]);
			}
			seq_printf(s, "\n");

			sz_reuse += buffer->size;
		}
	}
	spin_unlock(&reuse_ctx->reuse_lock);

	if (sz_reuse > SZ_1M)
		seq_printf(s, "[REUSE_LIST]Size = %lu Mb\n", sz_reuse / SZ_1M);
	else
		seq_printf(s, "[REUSE_LIST]Size = %lu Kb\n", sz_reuse / SZ_1K);

	return 0;
}

static int dma_buf_heap_reuse_stat_open(struct inode *inode, struct file *file)
{
	return single_open(file, dma_buf_heap_reuse_stat_show, PDE_DATA(inode));
}

static const struct proc_ops dma_buf_heap_reuse_stat_ops = {
	.proc_open	= dma_buf_heap_reuse_stat_open,
	.proc_read	= seq_read,
	.proc_lseek	= seq_lseek,
	.proc_release	= single_release,
};

static int dma_heap_buf_reuse_stats_init(struct dma_heap_buf_reuse_ctx *reuse_ctx)
{
	char name[NAME_MAX];

	snprintf(name, NAME_MAX, "%s%s", reuse_ctx->heap->name, "_reuse_stats");
	proc_create_data(name, S_IFREG | S_IRUGO | S_IWUSR,
			 NULL, &dma_buf_heap_reuse_stat_ops, reuse_ctx);

	return 0;
}

int dma_heap_buf_reuse_init(struct dma_heap *heap,
			    struct dma_heap_buf_reuse_ctx *reuse_ctx,
			    unsigned int nr_orders, unsigned int *orders)
{
	int ret = 0;
	int order;

	reuse_ctx->reuse_config = kmalloc(DMA_HEAP_BUF_REUSE_CONFIG_MAX_LEN *
			sizeof(struct reuse_config), GFP_KERNEL);

	if (!reuse_ctx->reuse_config) {
		ret = -ENOMEM;
		goto reuse_config_alloc_fail;
	}

	reuse_ctx->page_orders_buffer = kmalloc(nr_orders *
			sizeof(unsigned int), GFP_KERNEL);
	if (!reuse_ctx->page_orders_buffer) {
		ret = -ENOMEM;
		goto orders_buf_alloc_fail;
	}

	reuse_ctx->heap = heap;
	reuse_ctx->nr_orders = nr_orders;
	reuse_ctx->orders = orders;

	for (order = 0; order < DMA_HEAP_BUF_REUSE_LIST_MAX_ORDER; order++) {
		INIT_LIST_HEAD(&reuse_ctx->reuse_list[order]);
		reuse_ctx->nr_reuse_target[order] = DMA_HEAP_BUF_REUSE_TARGET_STEP;
	}

	INIT_LIST_HEAD(&reuse_ctx->lru_list);
	reuse_ctx->reuse_list_size_watermark = 0;
	spin_lock_init(&reuse_ctx->reuse_lock);

	setup_default_reuse_config(reuse_ctx);

	rwlock_init(&reuse_ctx->reuse_config_lock);
	ret = register_reuselist_shrinker(&reuse_ctx->shrinker);
	if (ret)
		goto register_shrinker_fail;

	dma_heap_buf_reuse_stats_init(reuse_ctx);
	dma_heap_buf_reuse_config_init(reuse_ctx);
	reuse_ctx->ops = &reuse_ops;

	reuse_enable(reuse_ctx);

	return ret;

register_shrinker_fail:
	kfree(reuse_ctx->page_orders_buffer);
orders_buf_alloc_fail:
	kfree(reuse_ctx->reuse_config);
reuse_config_alloc_fail:
	return ret;
}

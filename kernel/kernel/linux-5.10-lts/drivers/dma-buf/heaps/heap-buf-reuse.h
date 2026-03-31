#ifndef _HEAP_BUF_REUSE_H
#define _HEAP_BUF_REUSE_H

#include <linux/dma-heap.h>

/*
 * Here reuse list number of ordered buckets
 * is limited by 16. In general there is no DMA
 * buffers size that exceeds order 16, due to
 * this fact it is quite enough to efficiently
 * speedup reuse list lookup.
 */
#define DMA_HEAP_BUF_REUSE_LIST_MAX_ORDER (16)

/* step window for reuse list lru update
 * if one Buffer is reused too many times, need
 * remove some less used Buffers with such step.
 */
#define DMA_HEAP_BUF_REUSE_TARGET_STEP (5)

struct mm_heap_helper_buffer;
struct dma_heap_buf_reuse_ctx;
struct reuse_config;

struct dma_heap_buf_reuse_ops {
	struct mm_heap_helper_buffer *(*alloc)(struct dma_heap_buf_reuse_ctx *reuse_ctx, size_t size,
		unsigned long flags);
	bool (*expand)(struct mm_heap_helper_buffer *buffer);
	bool (*is_clean_drained)(struct mm_heap_helper_buffer *buffer);
};

struct dma_heap_buf_reuse_ctx {
	bool enabled;
	/* reuse_target is updated with TARGET_STEP */
	unsigned long nr_reuse_target[DMA_HEAP_BUF_REUSE_LIST_MAX_ORDER];

	struct list_head reuse_list[DMA_HEAP_BUF_REUSE_LIST_MAX_ORDER];
	struct list_head lru_list;

	size_t reuse_list_size;
	/* watermark to maintain reuse list */
	size_t reuse_list_size_watermark;

	spinlock_t reuse_lock;

	unsigned int reuse_config_len;
	/* filter key process */
	struct reuse_config *reuse_config;
	rwlock_t reuse_config_lock;

	struct dma_heap *heap;
	struct shrinker shrinker;

	unsigned int nr_orders;
	unsigned int *orders;
	/* record page count of each order for the reuse list buffer */
	unsigned int *page_orders_buffer;

	const struct dma_heap_buf_reuse_ops *ops;
};

#ifdef CONFIG_DMA_HEAP_BUF_REUSE
int dma_heap_buf_reuse_init(struct dma_heap *heap, struct dma_heap_buf_reuse_ctx *reuse_ctx,
			    unsigned int nr_orders, unsigned int *orders);
size_t dma_heap_buf_reuse_list_size_get(struct dma_heap_buf_reuse_ctx *reuse_ctx);
#else
static inline int dma_heap_buf_reuse_init(struct dma_heap *heap, struct dma_heap_buf_reuse_ctx *reuse_ctx,
					  unsigned int nr_orders, unsigned int *orders)
{
	(void)heap;
	(void)reuse_ctx;
	(void)orders;

	return 0;
}

size_t dma_heap_buf_reuse_list_size_get(struct dma_heap_buf_reuse_ctx *reuse_ctx)
{
	(void)reuse_ctx;
	return 0;
}
#endif
#endif

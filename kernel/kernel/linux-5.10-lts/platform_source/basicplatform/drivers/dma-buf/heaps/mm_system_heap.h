/*
 * drivers/dma-buf/heaps/mm_system_heap.h
 *
 * Copyright (C) 2025 Hisilicon, Inc.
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
#ifndef _MM_SYSTEM_HEAP_H
#define _MM_SYSTEM_HEAP_H

#include <linux/dma-buf.h>
#include <linux/dma-mapping.h>
#include <linux/dma-heap.h>
#include <linux/err.h>
#include <linux/highmem.h>
#include <linux/mm.h>
#include <linux/module.h>
#include <linux/scatterlist.h>
#include <linux/slab.h>
#include <linux/of.h>
#include <linux/mutex.h>
#include <securec.h>
#include <linux/vmalloc.h>
#include <linux/kthread.h>
#include <linux/dmabuf/mm_dma_heap.h>
#ifdef CONFIG_DMABUF_RECLAIM
#include <linux/dmabuf/dmabuf_map_info.h>
#include <linux/dmabuf/dmabuf_reclaim_fd.h>
#endif
#ifdef CONFIG_DMABUF_NPU_HUGE_POOL
#include <liblinux/pal.h>
#endif
#ifdef CONFIG_LIBLINUX
#include <trace/hooks/liblinux.h>
#endif
#include <linux/seq_file.h>
#include <linux/notifier.h>
#include <linux/bits.h>
#include <linux/miscdevice.h>


#include "mm_heap_helpers.h"
#include "mm_sec_alloc.h"
#include "page_pool.h"
#include "deferred-free-helper.h"
#include "mm_heap_priv.h"
#ifdef CONFIG_DMA_HEAP_BUF_REUSE
#include "heap-buf-reuse.h"
#endif

#define SYS_NUM_ORDERS	5
#define MAX_PAUSE_LIMIT  1000

struct system_heap {
	struct dma_heap heap;
	struct dmabuf_page_pool *pools[SYS_NUM_ORDERS];
#ifdef CONFIG_DMABUF_NPU_HUGE_POOL
	struct dmabuf_page_pool *huge_pools[SYS_NUM_ORDERS];
#endif
#ifdef CONFIG_DMABUF_HEAPS_SYSTEM_MULTI_WMARK
	struct dmabuf_page_pool *async_pools[SYS_NUM_ORDERS];
#endif
	const char *name;
	phys_addr_t align;
	void *priv;
	unsigned long pool_watermark; /* wakeup thread to alloc memory from system */
	struct task_struct *sys_pool_thread;
	wait_queue_head_t sys_pool_wait;
	atomic_t wait_flag;
#ifdef CONFIG_DMABUF_HEAPS_SYSTEM_MULTI_WMARK
	struct task_struct *sys_pool_alloc_task;
	wait_queue_head_t sys_pool_alloc_wait;
	atomic_t sys_pool_alloc_wait_flag;
	atomic_t sys_pool_alloc_prio;
	atomic_t sys_pool_wmark_min;
	atomic_t sys_pool_wmark_low;
	atomic_t sys_pool_wmark_high;
#endif
	struct mutex pool_lock;
#ifdef CONFIG_DMABUF_HEAPS_SYSTEM_NOTIFY
	struct blocking_notifier_head nhs[DMA_HEAP_FLAGS_USAGE_ID_MAX];
#endif /* CONFIG_DMABUF_HEAPS_SYSTEM_NOTIFY */
#ifdef CONFIG_DMA_HEAP_BUF_REUSE
	struct dma_heap_buf_reuse_ctx reuse_ctx;
#endif
	unsigned long pause_limit; /* termination condition of page pool fill thread pause */
	unsigned long mem_count; /* allocation count since page pool fill thread pause */
};

int system_heap_parse_dt(struct system_heap *system_heap, struct device_node *np);
struct dma_buf *system_heap_allocate(struct dma_heap *heap,
					    unsigned long len,
					    unsigned long fd_flags,
					    unsigned long heap_flags);
struct system_heap *get_system_heap(void);
#endif /* _MM_SYSTEM_HEAP_H */

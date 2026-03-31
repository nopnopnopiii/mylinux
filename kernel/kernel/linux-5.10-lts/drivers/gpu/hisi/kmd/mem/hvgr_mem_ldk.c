/*
 * Copyright (c) Hisilicon Technologies Co., Ltd. 2023-2023. All rights reserved.
 *
 * This program is free software and is provided to you under the terms of the
 * GNU General Public License version 2 as published by the Free Software
 * Foundation, and any use by you of this program is subject to the terms
 * of such GNU licence.
 */

#include <linux/slab.h>
#include <linux/kthread.h>
#include <linux/dma-mapping.h>
#include <linux/dma-direct.h>
#include <linux/io.h>
#include <linux/page-flags.h>
#include <linux/compiler.h>

#include "hvgr_mem_api.h"
#include "hvgr_dm_api.h"
#include "hvgr_log_api.h"
#include "hvgr_memory_page.h"
#include "hvgr_mem_pool.h"
#include "hvgr_mem_profile.h"
#include "hvgr_kmd_defs.h"

#ifdef CONFIG_HVGR_ASYNC_MEM_RECYCLE

#ifdef CONFIG_LIBLINUX_HVGR_DEBUG
struct hvgr_mem_check_param {
	unsigned long long start;
	struct page *page;
	dma_addr_t addr;
	phys_addr_t paddr;
	const char *vaddr;
	unsigned long index;
	unsigned long policy_id;
	struct list_head list;
	unsigned long long pfn;
	unsigned long pfn_is_valid;
	unsigned long long end;
};

#define HVGR_MEM_CHECK_PARAM_MAGIC 0x12345678

#define define_hvgr_check_param(name) \
	volatile struct hvgr_mem_check_param name = { \
		.start = HVGR_MEM_CHECK_PARAM_MAGIC, \
		.end = HVGR_MEM_CHECK_PARAM_MAGIC, \
	}

volatile int g_hvgr_mem_check_dma_addr = 0;

static noinline void hvgr_mem_check_dma_addr(struct device *dev, struct page *page, bool is_page_lb, void *lb_vaddr)
{
	define_hvgr_check_param(param);
	param.page = page;
	param.addr = hvgr_mem_get_page_dma_addr(page);
	param.paddr = dma_to_phys(dev, param.addr);
	param.vaddr = is_page_lb ? lb_vaddr : phys_to_virt(param.paddr);
	param.pfn = phys_to_pfn(param.paddr);
	param.pfn_is_valid = (unsigned long)pfn_valid(param.pfn);
	param.index = (unsigned long)page->index;
	param.policy_id = (unsigned long)page->private;
	param.list.next = page->lru.next;
	param.list.prev = page->lru.prev;
	g_hvgr_mem_check_dma_addr = param.vaddr[0];
}

static void hvgr_mem_check_page(struct device *dev, struct page *page)
{
#if defined(CONFIG_MM_LB) && !defined(HVGR_FEATURE_SYSTEM_CACHE)
	WARN(PageLB(page), "%s: page=0x%llx, virt=0x%llx\n", __func__,
		(unsigned long long)(uintptr_t)page, (unsigned long long)(uintptr_t)lb_page_to_virt(page));
#endif
#ifdef CONFIG_MM_LB
	if (PageLB(page)) {
		hvgr_mem_check_dma_addr(dev, page, true, lb_page_to_virt(page));
		return;
	}
#endif
	hvgr_mem_check_dma_addr(dev, page, false, NULL);
}
#endif

#define ASYNC_MEM_RECYCLE_THRESHOLD 64

static bool hvgr_mem_page_is_fine(struct hvgr_device *gdev, struct page *page, bool direct_to_sys)
{
	dma_addr_t dma_addr;
	phys_addr_t phy_addr;
	unsigned long long pfn;

	if (likely(test_bit(PG_gpu, &page->flags))) {
		/* keep PG_gpu bit for sysmgr */
		if (!direct_to_sys)
			clear_bit(PG_gpu, &page->flags);

		return true;
	}

	dma_addr = hvgr_mem_get_page_dma_addr(page);
	phy_addr = dma_to_phys(gdev->dev, dma_addr);
	pfn = phys_to_pfn(phy_addr);

	hvgr_err(gdev, HVGR_MEM, "page err 0x%llx %d %d %d",
		page->flags, (int)pfn_valid(pfn), (int)(&page->lru == page->lru.next ? 1 : 0),
		(int)(&page->lru == page->lru.prev ? 1 : 0));
	return false;
}

static void hvgr_mem_free_page_sync(struct device *dev, struct page *page,
	uint32_t order, uint32_t policy_id, bool direct_to_sys)
{
	dma_addr_t dma_addr;
	struct hvgr_device *gdev = hvgr_get_device();

	if (gdev == NULL)
		return;

#ifdef CONFIG_LIBLINUX_GPU_SYS_DIRECT_RECLAIM
	if (direct_to_sys) {
		if (liblinux_move_page_iofast_zone(page, (int)order, LIBLINUX_IOFAST_PAGE_GPU) != 0) {
			hvgr_err(gdev, HVGR_MEM, "move page to iofast failed");
			direct_to_sys = false;
		}
	}
#endif

	if (unlikely(!hvgr_mem_page_is_fine(gdev, page, direct_to_sys))) {
		hvgr_err(gdev, HVGR_MEM, "free page %u %u err, skip it", order, policy_id);
		WARN_ON(true);
		return;
	}

	dma_addr = hvgr_mem_get_page_dma_addr(page);
#ifdef CONFIG_LIBLINUX_HVGR_DEBUG
	hvgr_mem_check_page(gdev->dev, page);
#endif
	dma_unmap_page(dev, dma_addr, (PAGE_SIZE << order), DMA_BIDIRECTIONAL);

#ifdef HVGR_FEATURE_SYSTEM_CACHE
	hvgr_sc_mem_free_page(page, policy_id, order);
#ifdef CONFIG_DFX_DEBUG_FS
	if (policy_id != 0)
		atomic_add((int)(1UL << order), &gdev->mem_dev.statics.sc_free_pages);
	else
		atomic_add((int)(1UL << order), &gdev->mem_dev.statics.free_pages);
#endif
#else
	__free_pages(page, order);
#ifdef CONFIG_DFX_DEBUG_FS
	atomic_add((int)(1UL << order), &gdev->mem_dev.statics.free_pages);
#endif
#endif
	atomic_sub((int)(1U << order), &gdev->mem_dev.alloc_pages);
}

void hvgr_mem_free_page(struct device *dev, struct page **pages, uint32_t nums,
	uint32_t order, uint32_t flag)
{
	dma_addr_t dma_addr;
	uint32_t steps = nums >> order;
	uint32_t step;
	struct page *page = NULL;
	struct hvgr_device *gdev = hvgr_get_device();
	bool direct_to_sys = ((flag & HVGR_PAGE_IDX_SYS_FREE_MASK) != 0U);
	uint32_t policy_id = flag & 0xffu;

	if (gdev == NULL)
		return;

	if (steps >= ASYNC_MEM_RECYCLE_THRESHOLD) {
		mutex_lock(&gdev->mem_dev.recycle_lock);
		for (step = 0; step < steps; step++) {
			page = pages[step << order];
			pages[step << order] = NULL;
#ifdef CONFIG_LIBLINUX_HVGR_DEBUG
			hvgr_mem_check_page(gdev->dev, page);
#endif
#ifdef HVGR_FEATURE_SYSTEM_CACHE
			if (PageLB(page)) {
				hvgr_mem_free_page_sync(dev, page, order, policy_id, direct_to_sys);
				continue;
			}
#endif
			hvgr_mem_page_idx_set_order(page, order);
			hvgr_mem_page_idx_set_sysfree_flag(page, direct_to_sys);
#ifdef CONFIG_PUAFSAN
			SetPagePuafsan(page);
#endif
			list_add_tail(&page->lru, &gdev->mem_dev.recycle_list);
		}
		mutex_unlock(&gdev->mem_dev.recycle_lock);
		wake_up(&gdev->mem_dev.recycle_wq);
		return;
	}

	for (step = 0; step < steps; step++) {
		page = pages[step << order];
		pages[step << order] = NULL;
		hvgr_mem_free_page_sync(dev, page, order, policy_id, direct_to_sys);
	}
}

static int hvgr_mem_recycle(struct hvgr_device * const gdev, struct list_head *list)
{
	mutex_lock(&gdev->mem_dev.recycle_lock);
	list_splice_tail_init(&gdev->mem_dev.recycle_list, list);
	mutex_unlock(&gdev->mem_dev.recycle_lock);

	return !list_empty(list);
}

static int hvgr_mem_recycle_task(void *data)
{
	struct hvgr_device * const gdev = data;
	struct page *page = NULL;
	uint32_t order, policy_id;
	dma_addr_t addr;
	bool direct_to_sys = false;
	LIST_HEAD(list);

	while (!kthread_should_stop()) {
		wait_event(gdev->mem_dev.recycle_wq,
			hvgr_mem_recycle(gdev, &list) || kthread_should_stop());

		while (!list_empty(&list)) {
			page = list_first_entry(&list, struct page, lru);
			list_del_init(&page->lru);
			direct_to_sys = hvgr_mem_page_idx_get_sysfree_flag(page);
			order = hvgr_mem_page_idx_get_order(page);
			hvgr_mem_free_page_sync(gdev->dev, page, order, 0, direct_to_sys);
		}
	}

	return 0;
}

int hvgr_mem_recycle_init(struct hvgr_device * const gdev)
{
	mutex_init(&gdev->mem_dev.recycle_lock);
	INIT_LIST_HEAD(&gdev->mem_dev.recycle_list);
	init_waitqueue_head(&gdev->mem_dev.recycle_wq);

	gdev->mem_dev.recycle_task = kthread_run(hvgr_mem_recycle_task, (void *)gdev,
		"gpu-recycle");
	if (IS_ERR(gdev->mem_dev.recycle_task)) {
		hvgr_err(gdev, HVGR_MEM, "failed to create recycle kthread");
		gdev->mem_dev.recycle_task = NULL;
		return -1;
	}

	return 0;
}

void hvgr_mem_recycle_term(struct hvgr_device * const gdev)
{
	if (gdev->mem_dev.recycle_task != NULL) {
		kthread_stop(gdev->mem_dev.recycle_task);
		gdev->mem_dev.recycle_task = NULL;
	}
}

void hvgr_mem_free_pages_in_list(struct list_head* page_list)
{
	struct hvgr_device *gdev = hvgr_get_device();
	struct page *p = NULL;
	struct page *tmp = NULL;

	if (unlikely(gdev == NULL))
		return;

	mutex_lock(&gdev->mem_dev.recycle_lock);
	list_for_each_entry_safe(p, tmp, page_list, lru) {
		list_del_init(&p->lru);
#ifdef CONFIG_LIBLINUX_HVGR_DEBUG
		hvgr_mem_check_page(gdev->dev, p);
#endif
		p->index = 0U;
#ifdef CONFIG_PUAFSAN
		SetPagePuafsan(p);
#endif
		list_add_tail(&p->lru, &gdev->mem_dev.recycle_list);
	}
	mutex_unlock(&gdev->mem_dev.recycle_lock);

	wake_up(&gdev->mem_dev.recycle_wq);
}

#endif /* CONFIG_HVGR_ASYNC_MEM_RECYCLE */

#ifdef CONFIG_LIBLINUX_GPU_SYS_DIRECT_RECLAIM

static unsigned long hvgr_mem_shrink_count(struct shrinker *shrink,
	struct shrink_control *shrink_c)
{
	int alloc_cnt, used_cnt, pool_free_pages;
	unsigned long count;
	struct hvgr_mem_dev *mem_dev = NULL;
	struct hvgr_device *gdev = NULL;
	uint32_t reserved;

	if (shrink->is_disable)
		return 0UL;

	mem_dev = container_of(shrink, struct hvgr_mem_dev, sys_shrink);
	gdev = container_of(mem_dev, struct hvgr_device, mem_dev);
	reserved = hvgr_mem_sys_shrink_reserved(gdev);

	alloc_cnt = get_hvgr_alloc_pages_num();
	used_cnt = (int)hvgr_mem_statics_used_pages();
	pool_free_pages = (alloc_cnt - used_cnt);

	if (pool_free_pages > reserved)
		count = (uint32_t)pool_free_pages - reserved;
	else
		count = 0UL;

	hvgr_info(gdev, HVGR_MEM, "sys shrink free count %lu", count);

	return count;
}

static unsigned long hvgr_mem_dev_pool_shrink_pressure(struct hvgr_device *gdev,
	unsigned long nr_to_scan, uint64_t cur_ts_ms)
{
	uint32_t index;
	unsigned long once_free = 0UL;
	unsigned long total = 0UL;
	uint32_t step = 0U;
	unsigned long nr_to_reserved = 0UL;
	unsigned long nr_to_scan_tmp = nr_to_scan;
	struct list_head *pool_list = NULL;
	struct list_head *node = NULL;
	struct list_head *next_node = NULL;
	struct hvgr_sc_mem_pool *sc_mem_pool = NULL;

	/* normal mem pool */
	nr_to_reserved = gdev->mem_dev.dev_pool_reserved;
	for (index = 0U; index < MEM_POOL_NUM; index++) {
		step++;
		once_free = hvgr_mem_pool_free_pressure(&gdev->mem_dev.mem_pool[index],
			nr_to_reserved, nr_to_scan_tmp);
		total += once_free;
		if (once_free >= nr_to_scan_tmp)
			goto out;

		nr_to_scan_tmp -= once_free;
	}

#ifdef HVGR_FEATURE_SYSTEM_CACHE
	/* sc mem pool */
	for (index = 0U; index < SC_MEM_POOL_NUM; index++) {
		pool_list = &gdev->mem_dev.sc_data.mem_pool_list[index];
		list_for_each_safe(node, next_node, pool_list) {
			sc_mem_pool = container_of(node, struct hvgr_sc_mem_pool, node);
			step++;
			if (hvgr_mem_pool_is_need_reserved(&sc_mem_pool->pool, cur_ts_ms))
				nr_to_reserved = HVGR_SYS_SHRINK_SC_RESERVED;
			else
				nr_to_reserved = 0U;

			once_free = hvgr_mem_pool_free_pressure(&sc_mem_pool->pool,
				nr_to_reserved, nr_to_scan_tmp);
			total += once_free;
			if (once_free >= nr_to_scan_tmp)
				goto out;

			nr_to_scan_tmp -= once_free;
		}
	}
#endif

out:
	hvgr_info(gdev, HVGR_MEM, "dev pool step %u sys shrink total free pages %lu", step, total);
	return total;
}

#define RS_PROC_NAME "RSUniRenderThre"
static unsigned long hvgr_mem_per_ctx_pool_shrink(struct hvgr_ctx *ctx, unsigned long nr_to_scan,
	struct list_head* page_list, struct list_head* pt_page_list, uint64_t cur_ts_ms)
{
	uint32_t index;
	unsigned long once_free = 0UL;
	unsigned long total = 0UL;
	uint32_t step = 0U;
	struct hvgr_device *gdev = ctx->gdev;
	unsigned long nr_to_reserved = 0UL;
	unsigned long nr_to_scan_tmp = nr_to_scan;
	struct list_head *pool_list = NULL;
	struct list_head *node = NULL;
	struct list_head *next_node = NULL;
	struct hvgr_sc_mem_pool *sc_mem_pool = NULL;

	/* normal mem pool */
	if (strstr(ctx->process_name, RS_PROC_NAME))
		nr_to_reserved = gdev->mem_dev.ctx_pool_reserved;

	for (index = 0U; index < MEM_POOL_NUM; index++) {
		step++;
		once_free = hvgr_mem_pool_clear_pressure(&ctx->mem_ctx.mem_pool[index], nr_to_reserved,
			nr_to_scan_tmp, page_list);
		total += once_free;
		if (once_free >= nr_to_scan_tmp)
			goto out;

		nr_to_scan_tmp -= once_free;
	}

#ifdef HVGR_FEATURE_SYSTEM_CACHE
	/* sc mem pool */
	for (index = 0U; index < SC_MEM_POOL_NUM; index++) {
		pool_list = &ctx->mem_ctx.sc_data.mem_pool_list[index];
		list_for_each_safe(node, next_node, pool_list) {
			sc_mem_pool = container_of(node, struct hvgr_sc_mem_pool, node);
			step++;
			if (hvgr_mem_pool_is_need_reserved(&sc_mem_pool->pool, cur_ts_ms))
				nr_to_reserved = HVGR_SYS_SHRINK_SC_RESERVED;
			else
				nr_to_reserved = 0U;

			once_free = hvgr_mem_pool_clear_pressure(&sc_mem_pool->pool, nr_to_reserved,
				nr_to_scan_tmp, page_list);
			total += once_free;
			if (once_free >= nr_to_scan_tmp)
				goto out;

			nr_to_scan_tmp -= once_free;
		}
	}
#endif

#ifdef CONFIG_HVGR_MMU_HM
	/* hm tbl */
	step++;
	once_free = hvgr_hm_mmu_tbl_pool_clear(ctx, nr_to_scan_tmp, pt_page_list);
	total += once_free;
#endif

out:
	hvgr_info(gdev, HVGR_MEM, "ctx_%u sys shrink step %u free pages %lu", ctx->id, step, total);
	return total;
}

static unsigned long hvgr_mem_ctx_pool_shrink_pressure(struct hvgr_device *gdev,
	unsigned long nr_to_scan, uint64_t cur_ts_ms)
{
	unsigned long once_free = 0UL;
	unsigned long total = 0UL;
	unsigned long nr_to_scan_tmp = nr_to_scan;
	struct hvgr_ctx *tmp = NULL;
	struct hvgr_ctx *ctx_tmp = NULL;
	struct list_head free_list_head;
	struct list_head pt_free_list_head;

	INIT_LIST_HEAD(&free_list_head);
	INIT_LIST_HEAD(&pt_free_list_head);

	mutex_lock(&gdev->dm_dev.ctx_list_mutex);

	list_for_each_entry_safe(ctx_tmp, tmp, &gdev->dm_dev.ctx_list, dev_link) {
		once_free = hvgr_mem_per_ctx_pool_shrink(ctx_tmp, nr_to_scan_tmp,
			&free_list_head, &pt_free_list_head, cur_ts_ms);
		total += once_free;
		if (once_free >= nr_to_scan_tmp) {
			hvgr_info(gdev, HVGR_MEM, "ctx shrink enough %lu", once_free);
			break;
		}
		nr_to_scan_tmp -= once_free;
	}
	mutex_unlock(&gdev->dm_dev.ctx_list_mutex);

	hvgr_mem_free_list_pages_pressure(gdev, &free_list_head);
#ifdef CONFIG_HVGR_MMU_HM
	hvgr_hm_mmu_tbl_free_list_pages(gdev, &pt_free_list_head);
#endif

	hvgr_info(gdev, HVGR_MEM, "ctx pool sys shrink total free pages %lu", total);
	return total;
}

unsigned long hvgr_mem_pool_sys_shrink(struct hvgr_device *gdev, unsigned long nr_to_scan)
{
	unsigned long once_free = 0UL;
	unsigned long total = 0UL;
	unsigned long nr_to_scan_tmp = nr_to_scan;
	uint64_t cur_ts_ms = (uint64_t)hvgr_time_ns_to_ms(ktime_get_ns());

	once_free = hvgr_mem_ctx_pool_shrink_pressure(gdev, nr_to_scan_tmp, cur_ts_ms);
	total += once_free;
	if (once_free >= nr_to_scan_tmp) {
		hvgr_info(gdev, HVGR_MEM, "ctx pool sys shrink pressure enough %lu", once_free);
		return once_free;
	}
	nr_to_scan_tmp -= once_free;

	once_free = hvgr_mem_dev_pool_shrink_pressure(gdev, nr_to_scan_tmp, cur_ts_ms);
	total += once_free;

	return total;
}

#define HVGR_SYS_SHRINK_THRESHOLD 32U

static unsigned long hvgr_mem_shrink_scan(struct shrinker *shrink,
	struct shrink_control *shrink_c)
{
	unsigned long free_size;
	struct hvgr_mem_dev *mem_dev = NULL;
	struct hvgr_device *gdev = NULL;

	mem_dev = container_of(shrink, struct hvgr_mem_dev, sys_shrink);
	gdev = container_of(mem_dev, struct hvgr_device, mem_dev);

#ifdef CONFIG_DFX_DEBUG_FS
	atomic_add(1, &gdev->mem_dev.statics.pool_sys_shrink_try_cnt);
#endif

	if (shrink_c->nr_to_scan < HVGR_SYS_SHRINK_THRESHOLD) {
		hvgr_info(gdev, HVGR_MEM, "sysmgr shrinker size %lu too small", shrink_c->nr_to_scan);
		return 0UL;
	}

	hvgr_info(gdev, HVGR_MEM, "sysmgr shrinker enter, size %lu", shrink_c->nr_to_scan);
	free_size = hvgr_mem_pool_sys_shrink(gdev, shrink_c->nr_to_scan);
	hvgr_info(gdev, HVGR_MEM, "sysmgr shrinker end, size %lu", free_size);

#ifdef CONFIG_DFX_DEBUG_FS
	atomic_add((int)free_size, &gdev->mem_dev.statics.pool_sys_shrink_pages);
	atomic_add(1, &gdev->mem_dev.statics.pool_sys_shrink_cnt);
#endif

	return free_size;
}

void hvgr_mem_sys_shrinker_register(struct hvgr_device *gdev)
{
	int ret;
	struct hvgr_mem_dev *mem_dev = &gdev->mem_dev;

	if (!mem_dev->sys_shrink_en)
		return;

	mem_dev->sys_shrink.count_objects = hvgr_mem_shrink_count;
	mem_dev->sys_shrink.scan_objects = hvgr_mem_shrink_scan;
	mem_dev->sys_shrink.seeks = DEFAULT_SEEKS;
	mem_dev->sys_shrink.batch = 0;
	mem_dev->sys_shrink.is_stand_alone = true;
	mem_dev->sys_shrink.is_disable = false;

#ifdef CONFIG_MM_AMA
	ret = ama_register_shrinker(&mem_dev->sys_shrink);
#else
	ret = register_shrinker(&mem_dev->sys_shrink);
#endif
	if (ret != 0)
		hvgr_err(gdev, HVGR_MEM, "sysmgr regist shrinker fail %d", ret);
	else
		hvgr_debug(gdev, HVGR_MEM, "sysmgr regist shrinker success");
}

void hvgr_mem_sys_shrinker_unregister(struct hvgr_device *gdev)
{
	struct hvgr_mem_dev *mem_dev = &gdev->mem_dev;

	if (!mem_dev->sys_shrink_en)
		return;

#ifdef CONFIG_MM_AMA
	ama_unregister_shrinker(&mem_dev->sys_shrink);
#else
	unregister_shrinker(&mem_dev->sys_shrink);
#endif
}
#endif /* CONFIG_LIBLINUX_GPU_SYS_DIRECT_RECLAIM */


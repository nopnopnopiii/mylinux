/*
 * Copyright (c) Hisilicon Technologies Co., Ltd. 2021-2022. All rights reserved.
 *
 * This program is free software and is provided to you under the terms of the
 * GNU General Public License version 2 as published by the Free Software
 * Foundation, and any use by you of this program is subject to the terms
 * of such GNU licence.
 */
#include <securec.h>
#include <linux/dmabuf/dmabuf_swap.h>
#include <linux/kref.h>
#include <linux/ktime.h>
#include <linux/mm_lb/mm_lb.h>
#include <linux/mutex.h>

#include "hvgr_mem_context_switchover.h"
#include "hvgr_log_api.h"
#include "hvgr_mem_pool.h"
#include "hvgr_mem_api.h"
#include "hvgr_memory_page.h"
#include "hvgr_asid_api.h"
#include "hvgr_mem_sc.h"
#include "hvgr_sc_api.h"
#include "hvgr_sc_api.h"
#include "hvgr_mem_sc_hal.h"
#include "hvgr_cq.h"
#include "hvgr_mem_pool.h"
#include "hvgr_dm_api.h"
#include "hvgr_mem_debugfs.h"
#include "hvgr_mem_opts.h"
#ifdef CONFIG_DFX_OHOS
#include "hvgr_mem_quick_report.h"
#endif

#define KB_SHIFT 10
#define NS_TO_US 1000

static bool hvgr_switch_ratio_is_valid(uint32_t ratio, struct hvgr_ctx * const ctx,
	struct hvgr_switch_fs *fsinfo)
{
	if (ratio == 0U || ratio > 100U) {
		hvgr_err(ctx->gdev, HVGR_SWAP, "[ctx_sw]ctx_%u ratio is invalid, tgid:%d ratio:%d",
			ctx->id, ctx->tgid, ratio);
		hvgr_switch_update_stat_info(fsinfo, CTX_STATUS_ERROR, "ratio is invalid.");
		return false;
	}

	return true;
}

static struct hvgr_ctx *hvgr_switch_get_app_ctx(struct hvgr_ctx * const ctx,
	pid_t tgid, struct hvgr_switch_fs *fsinfo)
{
	struct hvgr_device *gdev = NULL;
	struct hvgr_ctx *tmp = NULL;
	struct hvgr_ctx *ctx_tmp = NULL;
	struct hvgr_ctx *main_ctx = NULL;
	uint32_t ctx_pages = 0;
	uint32_t tmp_pages;

	gdev = ctx->gdev;
	mutex_lock(&gdev->dm_dev.ctx_list_mutex);
	list_for_each_entry_safe(ctx_tmp, tmp, &gdev->dm_dev.ctx_list, dev_link) {
		if (ctx_tmp->tgid == tgid) {
			tmp_pages = atomic_read(&ctx_tmp->ctx_sw.same_va_total_pages);
			if (tmp_pages > ctx_pages) {
				ctx_pages = tmp_pages;
				main_ctx = ctx_tmp;
			}
		}
	}

	if (main_ctx != NULL) {
		if (kref_get_unless_zero(&main_ctx->ctx_kref) == 0) {
			hvgr_err(ctx->gdev, HVGR_SWAP, "[ctx_sw]ctx_%u ref is 0,tgid%d",
				main_ctx->id, tgid);
			mutex_unlock(&gdev->dm_dev.ctx_list_mutex);
			hvgr_switch_update_stat_info(fsinfo, CTX_STATUS_ERROR, "ref is 0.");
			return NULL;
		}
	}

	mutex_unlock(&gdev->dm_dev.ctx_list_mutex);

	if (main_ctx == NULL) {
		hvgr_err(ctx->gdev, HVGR_SWAP, "[ctx_sw] app ctx is null,tgid%d", tgid);
		hvgr_switch_update_stat_info(fsinfo, CTX_STATUS_ERROR, "get main ctx failed.");
	}
	return main_ctx;
}

static void hvgr_switch_add_ctx_to_list(struct hvgr_ctx *ctx, struct hvgr_switch_fs *fsinfo,
	ktime_t *begin)
{
	struct hvgr_device *gdev = ctx->gdev;

	mutex_lock(&gdev->dm_dev.swapped_out_list_mutex);
	list_add(&ctx->swapped_list_node, &gdev->dm_dev.swapped_out_list);
	mutex_unlock(&gdev->dm_dev.swapped_out_list_mutex);
	fsinfo->id = ctx->id;
	hvgr_switch_fill_in_used_time(fsinfo, DATA_CHECK, begin);
}

static void hvgr_switch_list_del(struct hvgr_device *gdev,
	struct hvgr_ctx *ctx)
{
	mutex_lock(&gdev->dm_dev.swapped_out_list_mutex);
	list_del_init((&ctx->swapped_list_node));
	mutex_unlock(&gdev->dm_dev.swapped_out_list_mutex);
}

static struct hvgr_ctx *hvgr_switch_get_background_ctx(struct hvgr_ctx * const ctx,
	pid_t tgid)
{
	struct hvgr_ctx *sw_ctx = NULL;
	struct hvgr_ctx *tmp = NULL;
	struct hvgr_ctx *app_ctx = NULL;

	mutex_lock(&ctx->gdev->dm_dev.swapped_out_list_mutex);
	list_for_each_entry_safe(sw_ctx, tmp, &ctx->gdev->dm_dev.swapped_out_list, swapped_list_node) {
		if (sw_ctx->tgid == tgid) {
			app_ctx = sw_ctx;
			/* ref_cnt is 0,close ctx process will complete the rest of the process */
			if (kref_get_unless_zero(&app_ctx->ctx_kref) == 0) {
				hvgr_err(ctx->gdev, HVGR_SWAP, "[ctx_sw]ctx_%u tgid_%u kref is 0.",
					ctx->id, tgid);
				mutex_unlock(&ctx->gdev->dm_dev.swapped_out_list_mutex);
				return NULL;
			}
			break;
		}
	}
	mutex_unlock(&ctx->gdev->dm_dev.swapped_out_list_mutex);

	return app_ctx;
}

enum context_swtich_status hvgr_switch_get_status(struct hvgr_ctx *ctx)
{
	return ctx->ctx_sw.status;
}

static void hvgr_switch_set_status(struct hvgr_ctx *ctx,
	enum context_swtich_status status)
{
	ctx->ctx_sw.status = status;
}

static bool hvgr_switch_ctx_in_background(struct hvgr_ctx * const ctx,
	struct hvgr_switch_fs *fsinfo)
{
	if (hvgr_switch_get_status(ctx) != CTX_IS_FORE_GROUND) {
		hvgr_switch_update_stat_info(fsinfo, CTX_STATUS_ERROR, "ctx has been reclaimed.");
		hvgr_debug(ctx->gdev, HVGR_SWAP, "[ctx_sw]ctx_%u has been reclaimed.", ctx->id);
		return false;
	}

	if (hvgr_cq_ctx_is_active(ctx)) {
		hvgr_switch_update_stat_info(fsinfo, CTX_STATUS_ERROR, "ctx is active.");
		hvgr_debug(ctx->gdev, HVGR_SWAP, "[ctx_sw]ctx_%u is active.", ctx->id);
		return false;
	}

	if (atomic_read(&ctx->ctx_sw.ctx_foreground_flag) == 1) {
		hvgr_switch_update_stat_info(fsinfo, CTX_STATUS_ERROR, "ctx sw to front.");
		hvgr_debug(ctx->gdev, HVGR_SWAP, "[ctx_sw]ctx_%u sw to front.", ctx->id);
		return false;
	}

	return true;
}


static long hvgr_switch_sw_data_init(struct hvgr_ctx *ctx, struct page ***sw_page_array,
	uint32_t ratio, struct hvgr_switch_fs *fsinfo)
{
	uint32_t background_max_pages;

	background_max_pages = (uint32_t)atomic_read(&ctx->ctx_sw.same_va_total_pages) * ratio / 100;
	if (unlikely(background_max_pages == 0U)) {
		hvgr_err(ctx->gdev, HVGR_SWAP, "[ctx_sw]ctx_%u max pages is %u %u %d error",
			ctx->id, background_max_pages, ratio,
			atomic_read(&ctx->ctx_sw.same_va_total_pages));
		*sw_page_array = NULL;
		return HVGR_SW_OPER_FAILED;
	}

	*sw_page_array = vmalloc(background_max_pages * sizeof(struct page *));
	if (unlikely(*sw_page_array == NULL)) {
		hvgr_err(ctx->gdev, HVGR_SWAP, "[ctx_sw]ctx_%u vmalloc sw page array fail %u.",
			ctx->id, background_max_pages);
		hvgr_switch_update_stat_info(fsinfo, CTX_STATUS_ERROR, "sw init failed.");
		return HVGR_SW_OPER_FAILED;
	}

	ctx->ctx_sw.extendid = vzalloc(background_max_pages * sizeof(*ctx->ctx_sw.extendid));
	if (unlikely(ctx->ctx_sw.extendid == NULL)) {
		vfree(*sw_page_array);
		*sw_page_array = NULL;
		hvgr_err(ctx->gdev, HVGR_SWAP, "[ctx_sw]ctx_%u vzalloc extendid fail %u.",
			ctx->id, background_max_pages);
		hvgr_switch_update_stat_info(fsinfo, CTX_STATUS_ERROR, "data init failed.");
		return HVGR_SW_OPER_FAILED;
	}

	ctx->ctx_sw.background_max_pages = background_max_pages;
	ctx->ctx_sw.real_swaped_pages = 0U;
	hvgr_info(ctx->gdev, HVGR_SWAP, "[ctx_sw] ctx_%u background_max_pages %u",
		ctx->id, background_max_pages);
	return 0;
}

#ifdef HVGR_FEATURE_SYSTEM_CACHE
static void hvgr_switch_free_sc_pool(struct hvgr_ctx *ctx, struct list_head *pool_list,
	uint32_t *recycle_pages)
{
	struct hvgr_sc_mem_pool *sc_pool = NULL;
	struct list_head *node = NULL;
	struct list_head *next_node = NULL;

	if (pool_list == NULL)
		return;

	list_for_each_safe(node, next_node, pool_list) {
		sc_pool = container_of(node, struct hvgr_sc_mem_pool, node);
		hvgr_mem_free_memctx_pool(ctx, &sc_pool->pool, recycle_pages);
	}
}
#endif

static void hvgr_switch_free_pool(struct hvgr_ctx *ctx, uint32_t *recycle_pages)
{
	uint32_t index;

	for (index = 0; index < MEM_POOL_NUM; index++)
		hvgr_mem_free_memctx_pool(ctx, &ctx->mem_ctx.mem_pool[index], recycle_pages);

#ifdef HVGR_FEATURE_SYSTEM_CACHE
	for (index = 0; index < SC_MEM_POOL_NUM; index++)
		hvgr_switch_free_sc_pool(ctx, &ctx->mem_ctx.sc_data.mem_pool_list[index],
			recycle_pages);
#endif
}

static void hvgr_switch_flush_cache(struct hvgr_ctx *ctx, uint32_t *recycle_pages,
	struct hvgr_switch_fs *fsinfo, ktime_t *begin)
{
#ifdef HVGR_FEATURE_SYSTEM_CACHE
	hvgr_sc_flush_gids();
#endif

	hvgr_switch_fill_in_used_time(fsinfo, CLEAN_POOL_CYCLE, begin);
	hvgr_switch_fill_in_page_info(*recycle_pages, fsinfo, ctx);
}

static long hvgr_switch_resume_area_gpu_pt(struct hvgr_ctx *ctx,
	struct hvgr_mem_area *area)
{
	uint32_t level = 0;
	struct hvgr_mmu_setup_paras setup;

	setup.flags = area->flags;
	setup.gva = area->gva;
	setup.pages = area->pages;
	setup.page_array = area->page_array;
	setup.mmu_flag = area->mmu_flag;

	if (hvgr_mmu_set_up(ctx, &setup, &level, area) != 0)
		return HVGR_SW_OPER_FAILED;

	hvgr_mem_flush_pt(ctx, setup.gva, setup.pages, WITH_FLUSH_L2, level);
	return 0;
}

static void hvgr_switch_resume_swaped_area_pt(struct hvgr_ctx *ctx)
{
	struct hvgr_mem_area *swap_area = NULL;
	struct hvgr_mem_area *tmp_area = NULL;
	long ret;

	mutex_lock(&ctx->ctx_sw.swapped_list_mutex);
	list_for_each_entry_safe(swap_area, tmp_area, &ctx->ctx_sw.swapped_list, swaped_node) {
		ret = hvgr_switch_resume_area_gpu_pt(ctx, swap_area);
		if (ret != 0) {
			hvgr_err(ctx->gdev, HVGR_SWAP, "ctx_%u 0x%lx pages %lu mmu set up fail",
				ctx->id, swap_area->gva, swap_area->pages);
		}
		list_del(&swap_area->swaped_node);
		swap_area->swap_out = false;
	}
	mutex_unlock(&ctx->ctx_sw.swapped_list_mutex);
}

static long hvgr_switch_swap_out_page(struct hvgr_ctx *ctx,
	uint32_t *arrayed_out_pages, struct page **page_array)
{
	uint32_t real_pages = ctx->ctx_sw.real_swaped_pages;
	uint32_t batchs = real_pages / BATCH_SWAP_SIZE;
	uint32_t idx;
	long ret;

	for (idx = 0; idx < batchs; idx++) {
		ret = mm_gpu_page_array_out(&page_array[idx * BATCH_SWAP_SIZE], BATCH_SWAP_SIZE,
			&ctx->ctx_sw.extendid[idx * BATCH_SWAP_SIZE]);
		if (ret != 0) {
			hvgr_err(ctx->gdev, HVGR_SWAP,
				"[ctx_sw]ctx_%u array out %u failed,ret:%ld.", ctx->id, idx, ret);
			return HVGR_SW_OPER_FAILED;
		}
		*arrayed_out_pages += BATCH_SWAP_SIZE;

		if (atomic_read(&ctx->ctx_sw.ctx_foreground_flag) == 1) {
			hvgr_err(ctx->gdev, HVGR_SWAP,
				"[ctx_sw]ctx_%u array out %u foreground.", ctx->id, idx);
			return HVGR_SW_OPER_FAILED;
		}
	}

	if ((real_pages % BATCH_SWAP_SIZE) != 0U) {
		ret = mm_gpu_page_array_out(&page_array[idx * BATCH_SWAP_SIZE],
			real_pages % BATCH_SWAP_SIZE, &ctx->ctx_sw.extendid[idx * BATCH_SWAP_SIZE]);
		if (ret != 0) {
			hvgr_err(ctx->gdev, HVGR_SWAP,
				"[ctx_sw]ctx_%u array out final failed,ret:%ld.", ctx->id, ret);
			return HVGR_SW_OPER_FAILED;
		}
	}

	*arrayed_out_pages = real_pages;
	return 0;
}

static void hvgr_switch_free_extid(uint32_t extid_base, uint32_t extid_batch_offset,
	uint32_t batch_size, uint32_t extid_num, struct hvgr_ctx * const ctx)
{
	uint32_t idx;
	uint32_t max_batches = extid_num / batch_size;

	for (idx = extid_batch_offset; idx < max_batches; idx++)
		mm_gpu_page_array_free_extid(batch_size,
			&ctx->ctx_sw.extendid[extid_base + idx * batch_size]);

	if ((extid_num % batch_size) != 0U)
		mm_gpu_page_array_free_extid(extid_num % batch_size,
			&ctx->ctx_sw.extendid[extid_base + idx * batch_size]);
}


static long hvgr_switch_swap_in_page(struct hvgr_ctx *ctx, struct page **page_array,
	struct hvgr_switch_fs *fsinfo, ktime_t *begin)
{
	uint32_t real_pages = ctx->ctx_sw.real_swaped_pages;
	uint32_t batchs = real_pages / BATCH_SWAP_SIZE;
	long ret;
	uint32_t idx;

	for (idx = 0; idx < batchs; idx++) {
		ret = mm_gpu_page_array_in(&page_array[idx * BATCH_SWAP_SIZE], (int)BATCH_SWAP_SIZE,
			&ctx->ctx_sw.extendid[idx * BATCH_SWAP_SIZE]);
		if (ret != 0) {
			hvgr_err(ctx->gdev, HVGR_SWAP,
				"[ctx_sw]ctx_%u array in fail, idx:%u ret:%ld", ctx->id, idx, ret);
			goto free_extid;
		}
	}

	if ((real_pages % BATCH_SWAP_SIZE) != 0U) {
		ret = mm_gpu_page_array_in(&page_array[idx * BATCH_SWAP_SIZE],
			(int)(real_pages % BATCH_SWAP_SIZE),
			&ctx->ctx_sw.extendid[idx * BATCH_SWAP_SIZE]);
		if (ret != 0) {
			hvgr_err(ctx->gdev, HVGR_SWAP,
				"[ctx_sw]ctx_%u array in final fail, idx:%u, ret:%ld",
				ctx->id, idx, ret);
			goto free_extid;
		}
	}
	hvgr_switch_fill_in_used_time(fsinfo, ARRAY_IN_PAGE, begin);
	return 0;

free_extid:
	if (idx < batchs)
		hvgr_switch_free_extid(0U, idx + 1U, BATCH_SWAP_SIZE, real_pages, ctx);
	hvgr_switch_update_stat_info(fsinfo, CTX_STATUS_ERROR, "array in failed.");
	return HVGR_SW_OPER_FAILED;
}

static bool hvgr_switch_area_can_reclaim(struct hvgr_mem_area *area)
{
	if (hvgr_mem_area_ref_read(area) > 2U || area->is_freed ||
		(hvgr_mem_area_ref_read(area) == 1U && area->mmap_cnt > 0U) ||
		hvgr_mem_is_discrete_grow_area(area))
		return false;
	return true;
}

static bool hvgr_switch_area_can_recycle(struct hvgr_mem_area *area)
{
	return (area->property == HVGR_MEM_PROPERTY_SAME_VA) &&
		((area->attribute & HVGR_MEM_MASK_KMD_ACCESS) == 0) &&
		((area->attribute & HVGR_MEM_ATTR_CANNOT_SWAP) == 0) &&
		(hvgr_switch_area_can_reclaim(area)) &&
		(area->order == 0) && (area->pages != 0U);
}

static long hvgr_switch_zap_ptes(struct hvgr_ctx *ctx, struct page **page_array,
	struct hvgr_switch_fs *fsinfo, ktime_t *begin)
{
	u32 idx;
	long ret;
	struct rb_root *rbtree = &ctx->mem_ctx.area_rec.root;
	struct rb_node *next = rb_first(rbtree);
	struct hvgr_kv_node *kvnode = NULL;
	struct hvgr_mem_area *area = NULL;
	uint32_t start_index = 0;
	struct hvgr_mmu_takedown_paras paras;

	while (next != NULL) {
		kvnode = rb_entry(next, struct hvgr_kv_node, node);
		area = container_of(kvnode, struct hvgr_mem_area, node);
		next = rb_next(next);
		if (hvgr_switch_area_can_recycle(area)) {
			if (unlikely(start_index + area->pages > ctx->ctx_sw.background_max_pages)) {
				hvgr_info(ctx->gdev, HVGR_SWAP, "ctx_%u area cannt relaim, %u:%u:%lu.",
					ctx->id, start_index, ctx->ctx_sw.background_max_pages, area->pages);
				continue;
			}

			hvgr_systrace_begin("%s area %llu zap pte", __func__, area->pages);
			ret = hvgr_mem_zap_ptes_no_mm_lock(ctx, area->uva, (area->pages << PAGE_SHIFT));
			if (ret != 0) {
				hvgr_err(ctx->gdev, HVGR_SWAP, "[ctx_sw]ctx_%u 0x%lx:%lu zap pte fail %ld",
					ctx->id, area->gva, area->pages, ret);
				hvgr_switch_update_stat_info(fsinfo, CTX_STATUS_ERROR, "zap pte failed.");
				hvgr_systrace_end();
				continue;
			}

			paras.va = area->gva;
			paras.pages = area->pages;
			paras.bitmap = 0U;
			INIT_LIST_HEAD(&paras.free_list);
			ret = hvgr_mmu_take_down(ctx, &paras, area);
			if (ret != 0) {
				hvgr_err(ctx->gdev, HVGR_SWAP, "[ctx_sw]ctx_%u 0x%lx:%lu take down fail %ld",
					ctx->id, area->gva, area->pages, ret);
				hvgr_switch_update_stat_info(fsinfo, CTX_STATUS_ERROR, "take down failed.");
				hvgr_systrace_end();
				return HVGR_SW_OPER_FAILED;
			}
			hvgr_mem_flush_pt(ctx, paras.va, paras.pages, WITH_FLUSH_L2, paras.bitmap);
			hvgr_mmu_free_pt_pages(ctx, &paras.free_list);

			hvgr_systrace_end();

			for (idx = 0; idx < area->pages; idx++)
				page_array[start_index++] = area->page_array[idx];

			ctx->ctx_sw.real_swaped_pages += area->pages;
			mutex_lock(&ctx->ctx_sw.swapped_list_mutex);
			list_add_tail(&area->swaped_node, &ctx->ctx_sw.swapped_list);
			area->swap_out = true;
			mutex_unlock(&ctx->ctx_sw.swapped_list_mutex);
			if (atomic_read(&ctx->ctx_sw.ctx_foreground_flag) == 1) {
				hvgr_err(ctx->gdev, HVGR_SWAP, "[ctx_sw] ctx_%u %u foreground when zap ptes.",
					ctx->id, ctx->tgid);
				return HVGR_SW_OPER_FAILED;
			}
		}
	}

	if (ctx->ctx_sw.real_swaped_pages == 0U) {
		hvgr_err(ctx->gdev, HVGR_SWAP, "[ctx_sw] ctx_%u tgid:%u no pages swaped.", ctx->id, ctx->tgid);
		return HVGR_SW_OPER_FAILED;
	}

	hvgr_info(ctx->gdev, HVGR_SWAP, "[ctx_sw] ctx_%u swaped page is %u", ctx->id, ctx->ctx_sw.real_swaped_pages);
	hvgr_switch_fill_in_used_time(fsinfo, TAKE_DOWN_PAGE, begin);
	return 0;
}
static void hvgr_switch_free_swapped_area_pages(struct hvgr_ctx *ctx)
{
	struct hvgr_mem_area *swap_area = NULL;
	struct hvgr_mem_area *tmp_area = NULL;

	mutex_lock(&ctx->ctx_sw.swapped_list_mutex);
	list_for_each_entry_safe(swap_area, tmp_area, &ctx->ctx_sw.swapped_list, swaped_node) {
		if (swap_area->page_array[swap_area->pages - 1] != NULL)
			hvgr_mem_pool_ctx_free(ctx, swap_area->pages, (void **)swap_area->page_array, 0,
				swap_area->attribute);
	}
	mutex_unlock(&ctx->ctx_sw.swapped_list_mutex);
}

static void hvgr_switch_clear_swapped_area_stat(struct hvgr_ctx *ctx)
{
	struct hvgr_mem_area *swap_area = NULL;
	struct hvgr_mem_area *tmp_area = NULL;

	if (list_empty(&ctx->ctx_sw.swapped_list) != 0)
		return;

	mutex_lock(&ctx->ctx_sw.swapped_list_mutex);
	/* when kill ctx, avoid double free memory */
	list_for_each_entry_safe(swap_area, tmp_area, &ctx->ctx_sw.swapped_list, swaped_node) {
		swap_area->pages = 0;
		list_del(&swap_area->swaped_node);
		swap_area->swap_out = false;
	}
	mutex_unlock(&ctx->ctx_sw.swapped_list_mutex);
}

static long hvgr_switch_alloc_pages(struct hvgr_ctx *ctx, struct page **page_array,
	uint32_t *set_up_pages, struct hvgr_switch_fs *fsinfo, ktime_t *begin)
{
	u32 idx;
	long ret = 0;
	struct hvgr_mem_area *swap_area = NULL;
	struct hvgr_mem_area *tmp_area = NULL;
	uint32_t alloc_pages = 0U;

	hvgr_switch_fill_in_used_time(fsinfo, DATA_CHECK_II, begin);

	if (list_empty(&ctx->ctx_sw.swapped_list) != 0)
		return HVGR_SW_OPER_FAILED;

	mutex_lock(&ctx->ctx_sw.swapped_list_mutex);
	list_for_each_entry_safe(swap_area, tmp_area, &ctx->ctx_sw.swapped_list, swaped_node) {
		if (unlikely(alloc_pages + swap_area->pages > ctx->ctx_sw.background_max_pages)) {
			hvgr_err(ctx->gdev, HVGR_SWAP, "[ctx_sw]ctx_%u start:%u add pages:%lu bigger total:%u.",
				ctx->id, alloc_pages, swap_area->pages, ctx->ctx_sw.background_max_pages);
			goto exit;
		}

		ret = hvgr_mem_pool_ctx_alloc(ctx, swap_area->pages, (void **)swap_area->page_array,
			swap_area->attribute);
		if (ret != 0) {
			hvgr_err(ctx->gdev, HVGR_SWAP, "[ctx_sw]ctx_%u alloc %lu pages failed, uva:%lx.",
				ctx->id, swap_area->pages, swap_area->uva);
			hvgr_switch_update_stat_info(fsinfo, CTX_STATUS_ERROR, "set up failed.");
			goto exit;
		}

		for (idx = 0U; idx < swap_area->pages; idx++)
			page_array[alloc_pages + idx] = swap_area->page_array[idx];
		alloc_pages += swap_area->pages;
	}
	mutex_unlock(&ctx->ctx_sw.swapped_list_mutex);
	*set_up_pages = alloc_pages;
	hvgr_switch_fill_in_used_time(fsinfo, SETUP_ALLOC_PAGE, begin);
	return 0;
exit:
	mutex_unlock(&ctx->ctx_sw.swapped_list_mutex);
	return HVGR_SW_OPER_FAILED;
}


static long hvgr_switch_mmu_set_up(struct hvgr_ctx *ctx, struct hvgr_switch_fs *fsinfo,
	ktime_t *begin)
{
	u32 idx;
	long ret = 0;
	uint32_t level = 0U;
	struct hvgr_mmu_setup_paras setup;
	struct hvgr_mem_area *swap_area = NULL;
	struct hvgr_mem_area *tmp_area = NULL;
	uint32_t setup_pages = 0U;

	hvgr_switch_fill_in_used_time(fsinfo, DATA_CHECK_II, begin);

	if (list_empty(&ctx->ctx_sw.swapped_list) != 0)
		return HVGR_SW_OPER_FAILED;

	mutex_lock(&ctx->ctx_sw.swapped_list_mutex);
	list_for_each_entry_safe(swap_area, tmp_area, &ctx->ctx_sw.swapped_list, swaped_node) {
		if (unlikely(setup_pages + swap_area->pages > ctx->ctx_sw.background_max_pages)) {
			hvgr_err(ctx->gdev, HVGR_SWAP, "ctx_%u start:%u add pages:%lu bigger total:%u.",
				ctx->id, setup_pages, swap_area->pages, ctx->ctx_sw.background_max_pages);
			goto exit;
		}

		setup.flags = swap_area->flags;
		setup.gva = swap_area->gva;
		setup.pages = swap_area->pages;
		setup.page_array = swap_area->page_array;
		setup.mmu_flag = swap_area->mmu_flag;

		ret = hvgr_mmu_set_up(ctx, &setup, &level, swap_area);
		if (ret != 0) {
			hvgr_mem_flush_pt(ctx, swap_area->gva, swap_area->pages, WITHOUT_FLUSH_L2, level);
			hvgr_err(ctx->gdev, HVGR_SWAP, "[ctx_sw] ctx_%u 0x%lx pages %lu mmu set up fail",
				ctx->id, swap_area->gva, swap_area->pages);
			hvgr_mem_pool_ctx_free(ctx, swap_area->pages, (void **)swap_area->page_array, 0,
				swap_area->attribute);
			hvgr_switch_update_stat_info(fsinfo, CTX_STATUS_ERROR, "set up failed.");
			goto exit;
		}

		hvgr_mem_flush_pt(ctx, swap_area->gva, swap_area->pages, WITHOUT_FLUSH_L2, level);

		setup_pages += swap_area->pages;
		list_del(&swap_area->swaped_node);
		swap_area->swap_out = false;
	}
	mutex_unlock(&ctx->ctx_sw.swapped_list_mutex);
	hvgr_switch_fill_in_used_time(fsinfo, SETUP_ALLOC_PAGE, begin);
	return 0;
exit:
	mutex_unlock(&ctx->ctx_sw.swapped_list_mutex);
	return HVGR_SW_OPER_FAILED;
}

static long hvgr_switch_set_up_page_table(struct hvgr_ctx *ctx, struct page **page_array, uint32_t *set_up_pages,
	struct hvgr_switch_fs *fsinfo, ktime_t *begin)
{
	u32 idx;
	long ret = 0;
	uint32_t level = 0;
	struct hvgr_mmu_setup_paras setup;
	struct hvgr_mem_area *swap_area = NULL;
	struct hvgr_mem_area *tmp_area = NULL;
	uint32_t start_idx = 0;

	hvgr_switch_fill_in_used_time(fsinfo, DATA_CHECK_II, begin);

	if (list_empty(&ctx->ctx_sw.swapped_list) != 0)
		return HVGR_SW_OPER_FAILED;

	mutex_lock(&ctx->ctx_sw.swapped_list_mutex);
	list_for_each_entry_safe(swap_area, tmp_area, &ctx->ctx_sw.swapped_list, swaped_node) {
		if (unlikely(start_idx + swap_area->pages > ctx->ctx_sw.background_max_pages)) {
			hvgr_err(ctx->gdev, HVGR_SWAP, "ctx_%u start:%u add pages:%lu bigger total:%u.",
				ctx->id, start_idx, swap_area->pages, ctx->ctx_sw.background_max_pages);
			goto exit;
		}

		hvgr_systrace_begin("%s area %llu alloc", __func__, swap_area->pages);

		ret = hvgr_mem_pool_ctx_alloc(ctx, swap_area->pages, (void **)swap_area->page_array,
			swap_area->attribute);
		if (ret != 0) {
			hvgr_err(ctx->gdev, HVGR_SWAP, "[ctx_sw], alloc %lu pages failed, uva:%lx.",
				swap_area->pages, swap_area->uva);
			hvgr_switch_update_stat_info(fsinfo, CTX_STATUS_ERROR, "set up failed.");
			hvgr_systrace_end();
			goto exit;
		}

		hvgr_systrace_end();

		setup.flags = swap_area->flags;
		setup.gva = swap_area->gva;
		setup.pages = swap_area->pages;
		setup.page_array = swap_area->page_array;
		setup.mmu_flag = swap_area->mmu_flag;

		hvgr_systrace_begin("%s area %llu setup", __func__, swap_area->pages);

		ret = hvgr_mmu_set_up(ctx, &setup, &level, swap_area);
		if (ret != 0) {
			hvgr_mem_flush_pt(ctx, swap_area->gva, swap_area->pages, WITHOUT_FLUSH_L2, level);
			hvgr_err(ctx->gdev, HVGR_SWAP, "[ctx_sw] ctx_%u 0x%lx pages %lu mmu set up fail",
				ctx->id, swap_area->gva, swap_area->pages);
			hvgr_mem_pool_ctx_free(ctx, swap_area->pages, (void **)swap_area->page_array, 0,
				swap_area->attribute);
			hvgr_switch_update_stat_info(fsinfo, CTX_STATUS_ERROR, "set up failed.");
			hvgr_systrace_end();
			goto exit;
		}

		hvgr_mem_flush_pt(ctx, swap_area->gva, swap_area->pages, WITHOUT_FLUSH_L2, level);

		hvgr_systrace_end();

		for (idx = 0; idx < swap_area->pages; idx++)
			page_array[start_idx + idx] = swap_area->page_array[idx];
		start_idx += swap_area->pages;
		list_del(&swap_area->swaped_node);
		swap_area->swap_out = false;
	}
	mutex_unlock(&ctx->ctx_sw.swapped_list_mutex);
	*set_up_pages = start_idx;
	hvgr_switch_fill_in_used_time(fsinfo, SETUP_ALLOC_PAGE, begin);
	return 0;
exit:
	mutex_unlock(&ctx->ctx_sw.swapped_list_mutex);
	return HVGR_SW_OPER_FAILED;
}

static void hvgr_switch_free_page(uint32_t swap_pages, struct hvgr_ctx *ctx,
	struct hvgr_switch_fs *fsinfo, ktime_t *begin)
{
	struct hvgr_mem_area *swap_area = NULL;
	struct hvgr_mem_area *tmp_area = NULL;
	uint32_t pool_id = 0;

	hvgr_switch_fill_in_used_time(fsinfo, ARRAY_OUT_PAGE, begin);
	mutex_lock(&ctx->ctx_sw.swapped_list_mutex);
	list_for_each_entry_safe(swap_area, tmp_area, &ctx->ctx_sw.swapped_list, swaped_node) {
#ifdef HVGR_FEATURE_SYSTEM_CACHE
		pool_id = hvgr_policy_id_to_pool_id(hvgr_get_policy_id(swap_area->attribute));
#endif
		hvgr_mem_free_page(ctx->gdev->dev, swap_area->page_array, (uint32_t)swap_area->pages,
			swap_area->order, pool_id);
		atomic_sub((int)swap_area->pages, &ctx->mem_ctx.used_pages);
		atomic_sub((int)swap_area->pages, &ctx->gdev->mem_dev.used_pages);
	}
	mutex_unlock(&ctx->ctx_sw.swapped_list_mutex);
	hvgr_switch_fill_in_used_time(fsinfo, FREE_PAGE, begin);
	fsinfo->real_swaped_pages = swap_pages;
	hvgr_switch_update_stat_info(fsinfo, CTX_IS_BACK_GROUND, "switch to background succeeded");
}

static void hvgr_switch_data_release(struct hvgr_ctx *ctx)
{
	if (ctx->ctx_sw.extendid != NULL)
		vfree(ctx->ctx_sw.extendid);

	ctx->ctx_sw.extendid = NULL;
	ctx->ctx_sw.background_max_pages = 0;
}

uint32_t hvgr_switch_get_ctx_pages(struct hvgr_ctx *ctx)
{
	struct rb_root *rbtree = NULL;
	struct rb_node *next = NULL;
	struct hvgr_kv_node *kvnode = NULL;
	struct hvgr_mem_area *area = NULL;
	uint32_t pages = 0;

	mutex_lock(&ctx->mem_ctx.area_mutex);
	rbtree = &ctx->mem_ctx.area_rec.root;
	next = rb_first(rbtree);

	while (next != NULL) {
		kvnode = rb_entry(next, struct hvgr_kv_node, node);
		area = container_of(kvnode, struct hvgr_mem_area, node);
		next = rb_next(next);
		if (hvgr_switch_area_can_recycle(area))
			pages += area->pages;
	}
	mutex_unlock(&ctx->mem_ctx.area_mutex);
	atomic_set(&ctx->ctx_sw.same_va_total_pages, pages);
	return pages;
}

static void hvgr_switch_bandwidth_log(struct hvgr_device *gdev, uint32_t real_swaped_pages,
	uint32_t tgid, uint64_t start_time, bool is_swap_out)
{
#ifdef CONFIG_DFX_DEBUG_FS
	uint64_t end_time = ktime_get_ns() / NS_TO_US;
	uint64_t duration = end_time - start_time;
	uint64_t io_bytes;

	io_bytes = (PAGE_SIZE * real_swaped_pages) >> KB_SHIFT;
	if (is_swap_out)
		hvgr_info(gdev, HVGR_MEM, "[Bandwidth]to_background: Proc-out tgid[%u] size[%llu] KB, duration[%llu] us \n",
			tgid, io_bytes, duration);
	else
		hvgr_info(gdev, HVGR_MEM, "[Bandwidth]to_frontground: Proc-in tgid[%u] size[%llu] KB, duration[%llu] us \n",
			tgid, io_bytes, duration);
#endif
}

long hvgr_switch_to_background(struct hvgr_ctx * const ctx,
	hvgr_ioctl_para_ctx_sw * const para)
{
	struct hvgr_device *gdev = ctx->gdev;
	struct hvgr_ctx *sw_ctx = NULL;
	uint32_t swap_out_pages = 0;
	uint32_t all_recycle_pages = 0;
	uint32_t ratio = para->in.ratio;
	uint32_t tgid = para->in.tgid;
	struct page **sw_page_array = NULL;
	struct hvgr_switch_fs fsinfo;
	ktime_t begin = 0;
	long ret = HVGR_SW_OPER_FAILED;
	long ret1;
	uint64_t start_time = ktime_get_ns() / NS_TO_US;

	hvgr_systrace_begin("%s begin tgid %u", __func__, tgid);

	hvgr_switch_prev_ktime_init(&begin);

	(void)memset_s(&fsinfo, sizeof(fsinfo), 0, sizeof(fsinfo));
	fsinfo.tgid = tgid;
	if (!hvgr_switch_ratio_is_valid(ratio, ctx, &fsinfo))
		goto para_invalid;

	sw_ctx = hvgr_switch_get_app_ctx(ctx, tgid, &fsinfo);
	if (unlikely(sw_ctx == NULL))
		goto para_invalid;

	hvgr_mem_mm_write_lock(sw_ctx->mem_ctx.process_mm);
	mutex_lock(&sw_ctx->mem_ctx.area_mutex);
	mutex_lock(&sw_ctx->ctx_sw.swap_mutex);
	sw_ctx->ctx_sw.is_background = true;
	if (!hvgr_switch_ctx_in_background(sw_ctx, &fsinfo))
		goto release_lock;

	hvgr_switch_add_ctx_to_list(sw_ctx, &fsinfo, &begin);

	hvgr_switch_set_status(sw_ctx, CTX_IS_SWITCHING);

	if (hvgr_switch_sw_data_init(sw_ctx, &sw_page_array, ratio, &fsinfo) != 0)
		goto release_sw_data;

	hvgr_switch_free_pool(sw_ctx, &all_recycle_pages);
	hvgr_switch_flush_cache(sw_ctx, &all_recycle_pages, &fsinfo, &begin);

	hvgr_systrace_begin("%s begin tgid %u swap out", __func__, tgid);
	ret = hvgr_switch_zap_ptes(sw_ctx, sw_page_array, &fsinfo, &begin);
	if (ret != 0) {
		hvgr_switch_update_stat_info(&fsinfo, CTX_STATUS_ERROR, "zap pte failed.");
		goto resume_pte;
	}

	hvgr_systrace_begin("%s begin tgid %u swap out %u", __func__, tgid, sw_ctx->ctx_sw.real_swaped_pages);
	if (hvgr_switch_swap_out_page(sw_ctx, &swap_out_pages, sw_page_array) != 0) {
		hvgr_switch_update_stat_info(&fsinfo, CTX_STATUS_ERROR, "array out page failed.");
		ret = HVGR_SW_OPER_FAILED;
		goto release_array_out_data;
	}
	hvgr_systrace_end();

	hvgr_switch_free_page(swap_out_pages, sw_ctx, &fsinfo, &begin);
	hvgr_systrace_end();

	vfree(sw_page_array);
	all_recycle_pages += swap_out_pages;
	para->out.background_pages = all_recycle_pages;
	hvgr_switch_set_status(sw_ctx, CTX_IS_BACK_GROUND);
	hvgr_switch_list_add_fsinfo(sw_ctx, &fsinfo);
	hvgr_switch_bandwidth_log(ctx->gdev, sw_ctx->ctx_sw.real_swaped_pages, tgid, start_time,
		true);
	mutex_unlock(&sw_ctx->ctx_sw.swap_mutex);
	mutex_unlock(&sw_ctx->mem_ctx.area_mutex);
	hvgr_mem_mm_write_unlock(sw_ctx->mem_ctx.process_mm);
	hvgr_debug(ctx->gdev, HVGR_SWAP, "ctx_%u (%d:%d) switch to background succ, pages:%u",
		sw_ctx->id, (int)sw_ctx->tgid, (int)sw_ctx->pid, sw_ctx->ctx_sw.real_swaped_pages);
	kref_put(&sw_ctx->ctx_kref, hvgr_ctx_kref_release);
	hvgr_systrace_end();
	return 0;

release_array_out_data:
	if (swap_out_pages != 0)
		hvgr_switch_free_extid(0U, 0U, (uint32_t)BATCH_SWAP_SIZE, swap_out_pages, sw_ctx);
	hvgr_systrace_end();
resume_pte:
	hvgr_switch_set_status(sw_ctx, CTX_STATUS_ERROR);
	hvgr_switch_resume_swaped_area_pt(sw_ctx);
	hvgr_systrace_end();
release_sw_data:
	if (sw_page_array != NULL)
		vfree(sw_page_array);
	hvgr_switch_data_release(sw_ctx);
del_ctx_list:
	hvgr_switch_list_del(gdev, sw_ctx);
	hvgr_switch_set_status(sw_ctx, CTX_IS_FORE_GROUND);
release_lock:
	/* The process has been switched to the background. The status cannot be set to false. */
	if (hvgr_switch_get_status(sw_ctx) != CTX_IS_BACK_GROUND)
		sw_ctx->ctx_sw.is_background = false;
	hvgr_switch_list_add_fsinfo(sw_ctx, &fsinfo);
	mutex_unlock(&sw_ctx->ctx_sw.swap_mutex);
	mutex_unlock(&sw_ctx->mem_ctx.area_mutex);
	hvgr_mem_mm_write_unlock(sw_ctx->mem_ctx.process_mm);
	kref_put(&sw_ctx->ctx_kref, hvgr_ctx_kref_release);
para_invalid:
	para->out.background_pages = 0;
	hvgr_debug(gdev, HVGR_SWAP, "[ctx_sw]switch to background failed, %u, %ld.", tgid, ret);
	hvgr_systrace_end();
	return ret;
}

static bool hvgr_switch_try_area_lock(struct hvgr_ctx * const ctx)
{
	bool ret = false;

#if (LINUX_VERSION_CODE < KERNEL_VERSION(5, 10, 0))
	if (unlikely(__mutex_owner(&ctx->mem_ctx.area_mutex) == current)) {
#else
	if (unlikely(mutex_owner(&ctx->mem_ctx.area_mutex) == current)) {
#endif
		/* do nothing */
	} else {
		ret = true;
		mutex_lock(&ctx->mem_ctx.area_mutex);
	}
	return ret;
}

long hvgr_switch_to_frontground(struct hvgr_ctx * const ctx, pid_t tgid)
{
	struct hvgr_ctx *app_context = NULL;
	struct page **sw_page_array = NULL;
	uint32_t set_up_pages = 0;
	long ret = HVGR_SW_OPER_FAILED;
	ktime_t begin = 0;
	struct hvgr_switch_fs fsinfo;
	uint64_t start_time = ktime_get_ns() / NS_TO_US;
	bool need_unlock_area = false;

	hvgr_systrace_begin("%s begin tgid %d", __func__, (int)tgid);

	hvgr_switch_prev_ktime_init(&begin);
	(void)memset_s(&fsinfo, sizeof(fsinfo), 0, sizeof(fsinfo));
	fsinfo.tgid = tgid;

	app_context = hvgr_switch_get_background_ctx(ctx, tgid);
	if (unlikely(app_context == NULL)) {
		hvgr_debug(ctx->gdev, HVGR_SWAP, "[ctx_sw]ctx is null.");
		ret = 0;
		goto para_invalid;
	}

	atomic_set(&app_context->ctx_sw.ctx_foreground_flag, 1);
	need_unlock_area = hvgr_switch_try_area_lock(app_context);
	mutex_lock(&app_context->ctx_sw.swap_mutex);
	if (hvgr_switch_get_status(app_context) != CTX_IS_BACK_GROUND ||
		list_empty(&app_context->ctx_sw.swapped_list)) {
		hvgr_switch_data_release(app_context);
		app_context->ctx_sw.is_background = false;
		hvgr_switch_set_status(app_context, CTX_IS_FORE_GROUND);
		hvgr_debug(ctx->gdev, HVGR_SWAP, "[ctx_sw]ctx_%u is not background or swap list is empty.",
			app_context->id);
		ret = 0;
		goto release_lock;
	}

	sw_page_array = vmalloc(app_context->ctx_sw.background_max_pages * sizeof(struct page *));
	if (unlikely(sw_page_array == NULL)) {
		hvgr_err(ctx->gdev, HVGR_SWAP, "[ctx_sw]ctx_%u alloc sw fail.", app_context->id);
		ret = HVGR_SW_IN_ALLOC_SW_FAIL;
		goto release_extid;
	}

	if (hvgr_switch_alloc_pages(app_context, sw_page_array, &set_up_pages,
		&fsinfo, &begin) != 0) {
		hvgr_err(ctx->gdev, HVGR_SWAP, "[ctx_sw]ctx_%u alloc pages fail.", app_context->id);
		ret = HVGR_SW_IN_ALLOC_PAGES_FAIL;
		goto release_extid;
	}

	if (set_up_pages != app_context->ctx_sw.real_swaped_pages) {
		hvgr_err(ctx->gdev, HVGR_SWAP, "[ctx_sw]ctx_%u pages unmatched,%u %u",
			app_context->id, set_up_pages, app_context->ctx_sw.real_swaped_pages);
		ret = HVGR_SW_IN_PAGE_UNMATCH_FAIL;
		goto release_extid;
	}

	if (hvgr_switch_swap_in_page(app_context, sw_page_array, &fsinfo, &begin) != 0)
		goto free_pages;

	if (hvgr_switch_mmu_set_up(app_context, &fsinfo, &begin) != 0) {
		hvgr_err(ctx->gdev, HVGR_SWAP, "[ctx_sw]ctx_%u setup fail.", app_context->id);
		ret = HVGR_SW_IN_MMU_SETUP_FAIL;
		goto free_pages;
	}
	hvgr_switch_data_release(app_context);
	vfree(sw_page_array);

	hvgr_switch_set_status(app_context, CTX_IS_FORE_GROUND);
	app_context->ctx_sw.is_background = false;
	atomic_set(&app_context->ctx_sw.ctx_foreground_flag, 0);

	hvgr_switch_update_front_info(app_context, &fsinfo);
	hvgr_switch_bandwidth_log(ctx->gdev, app_context->ctx_sw.real_swaped_pages, tgid,
		start_time, false);
	hvgr_switch_list_del(app_context->gdev, app_context);
	mutex_unlock(&app_context->ctx_sw.swap_mutex);
	if (need_unlock_area)
		mutex_unlock(&app_context->mem_ctx.area_mutex);
	hvgr_debug(ctx->gdev, HVGR_SWAP, "ctx_%u (%d:%d) switch to frontground succ, pages:%u",
		app_context->id, (int)app_context->tgid, (int)app_context->pid,
		app_context->ctx_sw.real_swaped_pages);
	kref_put(&app_context->ctx_kref, hvgr_ctx_kref_release);
	hvgr_systrace_end();
	return 0;

release_extid:
	hvgr_switch_free_extid(0U, 0U, BATCH_SWAP_SIZE, app_context->ctx_sw.real_swaped_pages,
		app_context);
free_pages:
	hvgr_switch_free_swapped_area_pages(app_context);
	hvgr_switch_clear_swapped_area_stat(app_context);
	hvgr_switch_data_release(app_context);
	if (sw_page_array != NULL)
		vfree(sw_page_array);
	hvgr_switch_set_status(app_context, CTX_IS_FORE_GROUND);
release_lock:
	atomic_set(&app_context->ctx_sw.ctx_foreground_flag, 0);
	hvgr_switch_update_front_info(app_context, &fsinfo);
	hvgr_switch_list_del(app_context->gdev, app_context);
	app_context->ctx_sw.is_background = false;
	mutex_unlock(&app_context->ctx_sw.swap_mutex);
	if (need_unlock_area)
		mutex_unlock(&app_context->mem_ctx.area_mutex);
	kref_put(&app_context->ctx_kref, hvgr_ctx_kref_release);
para_invalid:
	hvgr_debug(ctx->gdev, HVGR_SWAP,
		"[ctx_sw]switch to frontground failed, %u:%ld.", tgid, ret);
	hvgr_systrace_end();
	return ret;
}

long hvgr_switch_try_to_foreground(struct hvgr_ctx * const ctx, pid_t tgid, char *caller_api)
{
	long ret;

	if (likely(!ctx->ctx_sw.is_background))
		return 0;
	ret = hvgr_switch_to_frontground(ctx, ctx->tgid);
#ifdef CONFIG_DFX_OHOS
	report_gpu_swapin_event(caller_api, ctx, ret);
#endif
	return ret;
}

void hvgr_switch_close_ctx(struct hvgr_ctx * const sw_ctx)
{
	mutex_lock(&sw_ctx->mem_ctx.area_mutex);
	mutex_lock(&sw_ctx->ctx_sw.swap_mutex);
	if (hvgr_switch_get_status(sw_ctx) != CTX_IS_BACK_GROUND)
		goto release_lock;
	hvgr_switch_list_del(sw_ctx->gdev, sw_ctx);
	hvgr_switch_clear_swapped_area_stat(sw_ctx);
	hvgr_switch_free_extid(0U, 0U, BATCH_SWAP_SIZE, sw_ctx->ctx_sw.real_swaped_pages, sw_ctx);

	hvgr_switch_data_release(sw_ctx);
	hvgr_switch_set_status(sw_ctx, CTX_IS_FORE_GROUND);
	mutex_unlock(&sw_ctx->ctx_sw.swap_mutex);
	mutex_unlock(&sw_ctx->mem_ctx.area_mutex);
	hvgr_debug(sw_ctx->gdev, HVGR_SWAP, "%s ctx_%u succ", __func__, sw_ctx->id);
	return;

release_lock:
	mutex_unlock(&sw_ctx->ctx_sw.swap_mutex);
	mutex_unlock(&sw_ctx->mem_ctx.area_mutex);
}

long hvgr_switch_clear_pools(struct hvgr_ctx * const ctx, pid_t tgid)
{
	struct hvgr_device *gdev = ctx->gdev;
	struct hvgr_ctx *tmp = NULL;
	struct hvgr_ctx *ctx_tmp = NULL;
	struct list_head free_list_head;

	INIT_LIST_HEAD(&free_list_head);

	mutex_lock(&gdev->dm_dev.ctx_list_mutex);
	list_for_each_entry_safe(ctx_tmp, tmp, &gdev->dm_dev.ctx_list, dev_link) {
		if (ctx_tmp->tgid == tgid) {
			hvgr_ctx_clear_mem_pool(ctx_tmp, &free_list_head);
#ifdef HVGR_FEATURE_SYSTEM_CACHE
			hvgr_ctx_clear_mem_sc_pool(ctx_tmp);
#endif
		}
	}
	mutex_unlock(&gdev->dm_dev.ctx_list_mutex);

	hvgr_mem_free_pages_in_list(&free_list_head);
	return 0;
}

#ifdef HVGR_FEATURE_SWAP_PF
void hvgr_switch_free_swapped_area(struct hvgr_mem_area * const area)
{
	struct hvgr_ctx *ctx = container_of(area->zone->pmem, struct hvgr_ctx, mem_ctx);
	long ret;
	struct hvgr_mem_area *swap_area = NULL;
	struct hvgr_mem_area *tmp_area = NULL;
	uint32_t totals = 0U;
	uint32_t start_idx = 0U;
	uint32_t idx;

	mutex_lock(&ctx->ctx_sw.swap_mutex);
	mutex_lock(&ctx->ctx_sw.swapped_list_mutex);
	totals = ctx->ctx_sw.real_swaped_pages;

	if (list_empty(&ctx->ctx_sw.swapped_list)) {
		mutex_unlock(&ctx->ctx_sw.swapped_list_mutex);
		mutex_unlock(&ctx->ctx_sw.swap_mutex);
		goto exit;
	}

	list_for_each_entry_safe(swap_area, tmp_area, &ctx->ctx_sw.swapped_list, swaped_node) {
		if (swap_area == area)
			break;

		start_idx += swap_area->pages;
	}

	if (swap_area != area) {
		hvgr_err(ctx->gdev, HVGR_SWAP, "ctx_%u (%d:%d) is in bkg area 0x%llx %llu:0x%llx %llu:%llu is not swapped out",
			ctx->id, (int)ctx->tgid, (int)ctx->pid, area->gva, area->property,
			area->attribute, area->pages, area->max_pages);
		mutex_unlock(&ctx->ctx_sw.swapped_list_mutex);
		mutex_unlock(&ctx->ctx_sw.swap_mutex);
		goto exit;
	}
	list_del(&area->swaped_node);
	mutex_unlock(&ctx->ctx_sw.swapped_list_mutex);

	hvgr_switch_free_extid(start_idx, 0, BATCH_SWAP_SIZE, area->pages, ctx);

	for (idx = 0U; idx < (totals - start_idx - area->pages); idx++)
		ctx->ctx_sw.extendid[start_idx + idx] = ctx->ctx_sw.extendid[start_idx + idx + area->pages];

	if (area->page_array != NULL) {
		kvfree(area->page_array);
		area->page_array = NULL;
	}

	ctx->ctx_sw.real_swaped_pages -= area->pages;
	area->swap_out = false;
	hvgr_info(ctx->gdev, HVGR_SWAP, "ctx_%u (%d:%d) background free va:0x%llx %llu",
		ctx->id, (int)ctx->tgid, (int)ctx->pid, area->uva, area->pages);
	mutex_unlock(&ctx->ctx_sw.swap_mutex);
	return;

exit:
	hvgr_mem_unmap_gva(ctx, area);
	hvgr_mem_free_pages(area);
}

static long hvgr_switch_area_swap_in_page(struct hvgr_ctx *ctx, struct page **page_array,
	int page_num, int start)
{
	uint32_t batches = page_num / BATCH_SWAP_MAX_PAGE;
	long ret;
	uint32_t idx;

	for (idx = 0U; idx < batches; idx++) {
		ret = mm_gpu_page_array_in(&page_array[idx * BATCH_SWAP_MAX_PAGE], (int)BATCH_SWAP_MAX_PAGE,
			&ctx->ctx_sw.extendid[start + idx * BATCH_SWAP_MAX_PAGE]);
		if (ret != 0)
			goto free_extid;
	}

	if ((page_num % BATCH_SWAP_MAX_PAGE) != 0U) {
		ret = mm_gpu_page_array_in(&page_array[idx * BATCH_SWAP_MAX_PAGE],
			(int)(page_num % BATCH_SWAP_MAX_PAGE),
			&ctx->ctx_sw.extendid[start + idx * BATCH_SWAP_MAX_PAGE]);
		if (ret != 0)
			goto free_extid;
	}
	return 0;

free_extid:
	if (idx < batches)
		hvgr_switch_free_extid(start, idx + 1U, BATCH_SWAP_MAX_PAGE, page_num, ctx);
	hvgr_err(ctx->gdev, HVGR_SWAP, "ctx_%u array in fail, batches:%u, idx:%u, ret:%ld",
		ctx->id, batches, idx, ret);
	return HVGR_SW_OPER_FAILED;
}

long hvgr_switch_area_swap_in(struct hvgr_ctx *ctx, struct hvgr_mem_area *area, bool need_flush)
{
	struct hvgr_mem_area *swap_area = NULL;
	struct hvgr_mem_area *tmp_area = NULL;
	uint32_t totals = 0U;
	uint32_t start_idx = 0U;
	struct hvgr_mmu_setup_paras setup;
	uint32_t level = 0U;
	uint32_t idx;
	ktime_t begin = ktime_get();
	uint64_t diff_time = 0U;
	long ret = HVGR_SW_OPER_FAILED;

	hvgr_systrace_begin("%s begin area %llu", __func__, area->pages);
	mutex_lock(&ctx->ctx_sw.swap_mutex);
	totals = ctx->ctx_sw.real_swaped_pages;

	if (!ctx->ctx_sw.is_background) {
		hvgr_err(ctx->gdev, HVGR_SWAP, "ctx_%u is not bkg but area swapped out", ctx->id);
		goto exit;
	}

	mutex_lock(&ctx->ctx_sw.swapped_list_mutex);
	list_for_each_entry_safe(swap_area, tmp_area, &ctx->ctx_sw.swapped_list, swaped_node) {
		if (swap_area == area)
			break;

		start_idx += swap_area->pages;
	}

	if (unlikely(swap_area != area)) {
		hvgr_err(ctx->gdev, HVGR_SWAP, "ctx_%u is bkg but area not swapped out", ctx->id);
		mutex_unlock(&ctx->ctx_sw.swapped_list_mutex);
		goto exit;
	}
	mutex_unlock(&ctx->ctx_sw.swapped_list_mutex);

	hvgr_systrace_begin("%s area %llu swap in", __func__, area->pages);

	if (hvgr_mem_pool_ctx_alloc(ctx, area->pages, (void **)area->page_array, area->attribute) != 0) {
		hvgr_err(ctx->gdev, HVGR_SWAP, "ctx_%u alloc %lu page fail", ctx->id, area->pages);
		hvgr_systrace_end();
		goto exit;
	}

	if (hvgr_switch_area_swap_in_page(ctx, area->page_array, area->pages, start_idx) != 0) {
		hvgr_err(ctx->gdev, HVGR_SWAP, "ctx_%u page%lu swap in fail", ctx->id, area->pages);
		ret = HVGR_SW_OPER_FAILED_NEED_CLOSE_CTX;
		goto remove_extid;
	}

	for (idx = 0U; idx < (totals - start_idx - area->pages); idx++)
		ctx->ctx_sw.extendid[start_idx + idx] = ctx->ctx_sw.extendid[start_idx + idx + area->pages];

	hvgr_systrace_end();
	hvgr_systrace_begin("%s area %llu setup", __func__, area->pages);

	setup.flags = area->flags;
	setup.gva = area->gva;
	setup.pages = area->pages;
	setup.page_array = area->page_array;
	setup.mmu_flag = area->mmu_flag;
	if (hvgr_mmu_set_up(ctx, &setup, &level, area) != 0) {
		if (need_flush)
			hvgr_mem_flush_pt(ctx, area->gva, area->pages, WITHOUT_FLUSH_L2, level);
		hvgr_err(ctx->gdev, HVGR_SWAP, "ctx_%u setup pt failed", ctx->id);
		goto fail_exit;
	}

	if (need_flush)
		hvgr_mem_flush_pt(ctx, area->gva, area->pages, WITHOUT_FLUSH_L2, level);

	hvgr_systrace_end();
	mutex_lock(&ctx->ctx_sw.swapped_list_mutex);
	ctx->ctx_sw.real_swaped_pages -= area->pages;
	list_del(&area->swaped_node);
	area->swap_out = false;
	mutex_unlock(&ctx->ctx_sw.swapped_list_mutex);
	mutex_unlock(&ctx->ctx_sw.swap_mutex);
	hvgr_systrace_end();

	diff_time = (uint64_t)ktime_to_ns(ktime_get() - begin);
	hvgr_info(ctx->gdev, HVGR_SWAP, "ctx_%u (%d:%d) area 0x%llx %llu:0x%llx %llu:%llu swap in take %lluns",
		ctx->id, (int)ctx->tgid, (int)ctx->pid, area->gva, area->property,
		area->attribute, area->pages, area->max_pages, diff_time);
	return 0;

remove_extid:
	for (idx = 0U; idx < (totals - start_idx - area->pages); idx++)
		ctx->ctx_sw.extendid[start_idx + idx] = ctx->ctx_sw.extendid[start_idx + idx + area->pages];
fail_exit:
	hvgr_mem_pool_ctx_free(ctx, area->pages, (void **)area->page_array, 0, area->attribute);
	hvgr_systrace_end();
	mutex_lock(&ctx->ctx_sw.swapped_list_mutex);
	ctx->ctx_sw.real_swaped_pages -= area->pages;
	list_del(&area->swaped_node);
	area->swap_out = false;
	area->pages = 0U;
	mutex_unlock(&ctx->ctx_sw.swapped_list_mutex);
exit:
	hvgr_err(ctx->gdev, HVGR_SWAP, "ctx_%u (%d:%d) area 0x%lx %lu:0x%lx %lu:%lu swap in fail",
		ctx->id, (int)ctx->tgid, (int)ctx->pid, area->gva, area->property, area->attribute,
		area->pages, area->max_pages);
	mutex_unlock(&ctx->ctx_sw.swap_mutex);
	hvgr_systrace_end();
	return ret;
}

long hvgr_mem_try_swap_area_in(struct hvgr_ctx *ctx, struct hvgr_mem_area *area)
{
	if (unlikely(area->swap_out))
		return hvgr_switch_area_swap_in(ctx, area, true);

	return 0;
}
#else
void hvgr_switch_free_swapped_area(struct hvgr_mem_area * const area)
{
	struct hvgr_ctx *ctx = container_of(area->zone->pmem, struct hvgr_ctx, mem_ctx);
	long ret;

	ret = hvgr_switch_to_frontground(ctx, ctx->tgid);
	if (ret != 0) {
		hvgr_err(ctx->gdev, HVGR_MEM, "ctx_%u (%d:%d) swtich to fg fail in area 0x%llx %llu:0x%llx %llu:%llu free",
			ctx->id, (int)ctx->tgid, (int)ctx->pid, area->gva, area->property,
			area->attribute, area->pages, area->max_pages);
		WARN_ON(true);
		return;
	}

	hvgr_mem_unmap_gva(ctx, area);
	hvgr_mem_free_pages(area);
	hvgr_err(ctx->gdev, HVGR_MEM, "ctx_%u (%d:%d) area 0x%llx %llu:0x%llx %llu:%llu free in bg, trigger swap in",
		ctx->id, (int)ctx->tgid, (int)ctx->pid, area->gva, area->property,
		area->attribute, area->pages, area->max_pages);
}
#endif


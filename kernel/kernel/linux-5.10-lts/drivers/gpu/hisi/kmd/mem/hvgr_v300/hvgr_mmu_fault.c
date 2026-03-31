/*
 * Copyright (c) Hisilicon Technologies Co., Ltd. 2021-2022. All rights reserved.
 *
 * This program is free software and is provided to you under the terms of the
 * GNU General Public License version 2 as published by the Free Software
 * Foundation, and any use by you of this program is subject to the terms
 * of such GNU licence.
 */

#include "hvgr_mmu_api.h"
#include <linux/kernel.h>
#include <linux/sched.h>
#include <linux/rcupdate.h>
#include <securec.h>
#ifdef CONFIG_DMABUF_RECLAIM
#include <linux/dmabuf/dmabuf_reclaim_fd.h>
#endif

#include "hvgr_version.h"
#include "hvgr_regmap.h"
#include "hvgr_mem_zone.h"
#include "hvgr_mem_opts.h"
#include "hvgr_mem_pool.h"
#include "hvgr_memory_data.h"
#include "hvgr_mem_api.h"
#include "hvgr_memory_page.h"
#include "hvgr_dm_api.h"
#include "hvgr_pm_api.h"
#include "hvgr_asid_api.h"
#include "hvgr_log_api.h"
#include "hvgr_mmu_driver.h"
#include "hvgr_platform_api.h"
#include "hvgr_datan_api.h"
#ifdef HVGR_FEATURE_SWAP_PF
#include "hvgr_sch_api.h"
#endif
#ifdef CONFIG_LIBLINUX
#include "hvgr_mem_context_switchover.h"
#endif

#define MMU_BUS_FAULT 0x1
#define MMU_PAGE_FAULT 0x2
#define mmu_page_fault_bit(as) (uint32_t)(1U << (as))
#define MMU_DECODE_BIT_OFFSET 10

#ifdef CONFIG_HVGR_MMU_HM
static void hvgr_mmu_clear_fault(struct hvgr_device * const gdev, struct hvgr_mmu_as *mmu_as)
{
	unsigned long flags;

	/* keep read write in the same lock */
	spin_lock_irqsave(&gdev->mem_dev.mmu_hw_lock, flags);
	(void)liblinux_ext_hvgr_mmu_clear_fault(mmu_as->no, mmu_as->fault_type);
	spin_unlock_irqrestore(&gdev->mem_dev.mmu_hw_lock, flags);
}

static void hvgr_mmu_unmask_fault(struct hvgr_device * const gdev, struct hvgr_mmu_as *mmu_as)
{
	unsigned long flags;

	/*
	 * keep read and write in the same lock,
	 * between liblinux_ext_hvgr_mmu_irq_mask and in hvgr_mmu_int_process.
	 */
	spin_lock_irqsave(&gdev->mem_dev.mmu_hw_lock, flags);
	(void)liblinux_ext_hvgr_mmu_unmask_fault(mmu_as->no, mmu_as->fault_type);
	spin_unlock_irqrestore(&gdev->mem_dev.mmu_hw_lock, flags);
}
#else
static void hvgr_mmu_clear_fault(struct hvgr_device * const gdev, struct hvgr_mmu_as *mmu_as)
{
	uint32_t fault_mask;
	unsigned long flags;

	spin_lock_irqsave(&gdev->mem_dev.mmu_hw_lock, flags);
	fault_mask = mmu_page_fault_bit(mmu_as->no);
	if (mmu_as->fault_type == MMU_BUS_FAULT)
		fault_mask |= mmu_bus_fault_bit(mmu_as->no);

	hvgr_write_reg(gdev, mmu_control_reg(gdev, MMU_IRQ_CLEAR), fault_mask);
	spin_unlock_irqrestore(&gdev->mem_dev.mmu_hw_lock, flags);
}

#if hvgr_version_lt(300)
static void hvgr_mmu_unmask_fault(struct hvgr_device * const gdev, struct hvgr_mmu_as *mmu_as)
{
	uint32_t fault_mask;
	unsigned long flags;

	spin_lock_irqsave(&gdev->mem_dev.mmu_hw_lock, flags);
	fault_mask = hvgr_read_reg(gdev, mmu_control_reg(gdev, MMU_IRQ_MASK));
	fault_mask |= mmu_page_fault_bit(mmu_as->no);
	if (mmu_as->fault_type == MMU_BUS_FAULT)
		fault_mask |= mmu_bus_fault_bit(mmu_as->no);

	hvgr_write_reg(gdev, mmu_control_reg(gdev, MMU_IRQ_MASK), fault_mask);
	spin_unlock_irqrestore(&gdev->mem_dev.mmu_hw_lock, flags);
}
#endif
#endif

static const char *hvgr_mmu_get_access_type(uint32_t fault_stat)
{
	switch (fault_stat & AS_ACCESS_TYPE_MASK) {
	case AS_ACCESS_TYPE_ATOMIC:
		return "UNKNOWN";
	case AS_ACCESS_TYPE_READ:
		return "READ";
	case AS_ACCESS_TYPE_WRITE:
		return "WRITE";
	case AS_ACCESS_TYPE_EX:
		return "EXECUTE";
	default:
		WARN_ON(1);
		return NULL;
	}
}

#if defined(HVGR_VK_EXT_DEVICE_FAULT) && HVGR_VK_EXT_DEVICE_FAULT != 0
static enum hvgr_fault_addr_type hvgr_mmu_get_fault_type(uint32_t fault_stat)
{
	switch (fault_stat & AS_ACCESS_TYPE_MASK) {
	case AS_ACCESS_TYPE_ATOMIC:
		return HVGR_FAULT_ADDR_INVALID;
	case AS_ACCESS_TYPE_EX:
		return HVGR_FAULT_ADDR_EXE;
	case AS_ACCESS_TYPE_READ:
		return HVGR_FAULT_ADDR_READ;
	case AS_ACCESS_TYPE_WRITE:
		return HVGR_FAULT_ADDR_WRITE;
	default:
		return HVGR_FAULT_ADDR_UNKNOW;
	}
}
#endif

#define PAGE_FAULT_INFO_LEN  512
static void hvgr_mmu_show_fault_info(struct hvgr_device * const gdev, struct hvgr_ctx *ctx,
	struct hvgr_mmu_as *mmu_as, char *reason)
{
	uint32_t source_id = (mmu_as->fault_stat >> AS_SOURCE_ID_OFFSET) & AS_SOURCE_ID_MASK;
	uint32_t exception_type = (mmu_as->fault_stat >> AS_EXCEPTION_CODE_OFFSET) & 0xFF;
	uint32_t access_type = (mmu_as->fault_stat >> AS_ACCESS_TYPE_OFFSET) & AS_ACCESS_TYPE_MASK;
	uint32_t stream_id = (mmu_as->fault_stat >> MMU_STREAM_ID_OFFSET) & MMU_STREAM_ID_MASK;
	uint32_t utlb_id = (mmu_as->fault_stat >> MMU_UTLB_ID_OFFSET) & MMU_UTLB_ID_MASK;
	uint32_t fault_adrmode = hvgr_mmu_get_fault_adrmode(mmu_as->fault_stat);
	uint32_t mem_info = hvgr_mmu_get_mem_info(mmu_as->fault_stat);
	char fault_info[PAGE_FAULT_INFO_LEN] = {0};
	int ret;

	if (mmu_as->fault_type == MMU_BUS_FAULT) {
		hvgr_err(gdev, HVGR_MEM, "Bus fault is AS%u at VA 0x%016llx",
			mmu_as->no, mmu_as->fault_addr);
		return;
	}

	ret = snprintf_s(fault_info, PAGE_FAULT_INFO_LEN, PAGE_FAULT_INFO_LEN - 1,
#ifdef CONFIG_DFX_DEBUG_FS
		"Unhandled Page fault in AS%u at VA 0x%016llx\n"
#else
		"Unhandled Page fault in AS%u at VA %pK\n"
#endif
		"Reason: %s\n"
		"raw fault status: 0x%x\n"
		"decoded fault status: %s\n"
		"exception type 0x%x\n"
		"access type 0x%x: %s\n"
		"source id 0x%x\n"
		"utlb id 0x%x\n"
		"stream id 0x%x\n"
		"fault_adrmode 0x%x\n"
		"mem_info 0x%x\n"
		"pid: %d\n"
		"tgid: %d\n"
		"tsk_name: %s\n",
#ifdef CONFIG_DFX_DEBUG_FS
		mmu_as->no, mmu_as->fault_addr, reason, mmu_as->fault_stat,
#else
		mmu_as->no, (void *)mmu_as->fault_addr, reason, mmu_as->fault_stat,
#endif
		(((mmu_as->fault_stat & ((uint32_t)1 << MMU_DECODE_BIT_OFFSET)) != 0U) ?
		"DECODER FAULT" : "SLAVE FAULT"),
		exception_type,
		access_type, hvgr_mmu_get_access_type(mmu_as->fault_stat),
		source_id, utlb_id, stream_id, fault_adrmode, mem_info,
		(ctx == NULL ? 0 : ctx->pid), (ctx == NULL ? 0 : ctx->tgid),
		(ctx == NULL ? "unknown" : ctx->process_name));
	if (ret > 0)
		hvgr_err(gdev, HVGR_MEM, "%s", fault_info);

#if defined(HVGR_VK_EXT_DEVICE_FAULT) && HVGR_VK_EXT_DEVICE_FAULT != 0
		hvgr_fault_info_fill(ctx, hvgr_mmu_get_fault_type(mmu_as->fault_stat),
			"Unhandled Page fault", mmu_as->fault_addr, 0, 0);
#endif
}

static void hvgr_mmu_reset_gpu(struct hvgr_ctx *ctx, struct hvgr_mmu_as *mmu_as, char *reason)
{
	uint32_t source_id;
	uint32_t stream_id;
	uint32_t exception_type;
	enum hvgr_dmd_id dmd_id;
	int ret;
	char dmd_msg[MAX_DMD_LOG_LENTH] = {0};
#if hvgr_version_ge(300)
	unsigned long flags;
#endif

	source_id = (mmu_as->fault_stat >> AS_SOURCE_ID_OFFSET) & AS_SOURCE_ID_MASK;
	stream_id = (mmu_as->fault_stat >> MMU_STREAM_ID_OFFSET) & MMU_STREAM_ID_MASK;
	exception_type = (mmu_as->fault_stat >> AS_EXCEPTION_CODE_OFFSET) & (uint32_t)0xFF;
	if (mmu_as->fault_type == MMU_BUS_FAULT) {
		dmd_id = DMD_BUS_FAULT;
		ret = snprintf_s(dmd_msg, MAX_DMD_LOG_LENTH, MAX_DMD_LOG_LENTH - 1UL,
			"higpu bus fault");
	} else {
		dmd_id = DMD_PAGE_FAULT;
		ret = snprintf_s(dmd_msg, MAX_DMD_LOG_LENTH, MAX_DMD_LOG_LENTH - 1UL,
			"%s,%s,as%u,exception_type:0x%x,source_id:0x%x,stream_id:0x%x,"
			"task:%s,%d,api:%u",
			"higpu page fault", hvgr_mmu_get_access_type(mmu_as->fault_stat),
			mmu_as->no, exception_type, source_id, stream_id,
			hvgr_get_main_process_name(ctx), hvgr_get_ctx_compat(ctx), ctx->api_mode);
	}

	if (ret > 0)
		hvgr_datan_gpu_fault_type_set(ctx->gdev, dmd_id, dmd_msg);

#ifdef CONFIG_HVGR_DFX_SH
	hvgr_dmd_set_sid(ctx, source_id);
#endif
	hvgr_mmu_show_fault_info(ctx->gdev, ctx, mmu_as, reason);
#if hvgr_version_lt(300)
	hvgr_mmu_clear_fault(ctx->gdev, mmu_as);
#else
	spin_lock_irqsave(&ctx->gdev->mem_dev.mmu_hw_lock, flags);
	ctx->gdev->mem_dev.fault_as_num--;
	spin_unlock_irqrestore(&ctx->gdev->mem_dev.mmu_hw_lock, flags);
#endif
	hvgr_pm_gpu_reset(ctx->gdev, GPU_RESET_TYPE_NORMAL);
}

static void hvgr_mmu_proc_no_ctx_fault(struct hvgr_device * const gdev, struct hvgr_mmu_as *mmu_as)
{
	hvgr_mmu_show_fault_info(gdev, NULL, mmu_as, "No context");
#if hvgr_version_lt(300)
	hvgr_mmu_clear_fault(gdev, mmu_as);
	hvgr_mmu_unmask_fault(gdev, mmu_as);
#else
	hvgr_mmu_fault_clear_all_as(NULL, gdev);
#endif
}

static bool hvgr_mmu_fault_area_illegal(struct hvgr_mem_area *fault_area, char **reset_reason)
{
	if (fault_area == NULL) {
		*reset_reason = "Memory is not mapped on the GPU";
		return true;
	}

#ifndef HVGR_FEATURE_SWAP_PF
	if ((fault_area->attribute & HVGR_MEM_ATTR_GROWABLE) == 0) {
		*reset_reason = "Memory is not growable";
		return true;
	}
#endif

	return false;
}

static bool hvgr_mmu_fault_no_need_proc(struct hvgr_mmu_as *mmu_as,
	struct hvgr_mem_area *fault_area, uint64_t *add_pages)
{
	uint64_t offset;
	uint64_t offset_page;
	uint64_t new_pages;
	uint64_t temp_pages;

	offset = mmu_as->fault_addr - fault_area->gva;
	offset_page = offset >> PAGE_SHIFT;

	if (offset_page < fault_area->pages)
		return true;

	new_pages = offset_page - fault_area->pages + 1;
	if (fault_area->extent != 0) {
		temp_pages = new_pages % fault_area->extent;
		if (temp_pages != 0)
			new_pages = new_pages + fault_area->extent - temp_pages;
	}

	if (new_pages + fault_area->pages > fault_area->max_pages)
		new_pages = fault_area->max_pages - fault_area->pages;

	if (new_pages == 0)
		return true;

	*add_pages = new_pages;
	return false;
}

static void hvgr_mmu_clear_recover_as(struct hvgr_ctx *ctx, struct hvgr_mmu_as *mmu_as,
	uint32_t pages)
{
#if hvgr_version_lt(300)
	uint32_t as_bits;

	as_bits = mmu_page_fault_bit(mmu_as->no);
	if (mmu_as->fault_type == MMU_BUS_FAULT)
		as_bits |= mmu_bus_fault_bit(mmu_as->no);

	hvgr_mmu_fault_clear_flush_unmask(ctx, mmu_as->fault_addr, pages, as_bits);
#else
	hvgr_mmu_fault_clear_all_as(ctx, ctx->gdev);
#endif
}

static void hvgr_mmu_trans_fault_no_proc(struct hvgr_ctx *ctx, struct hvgr_mmu_as *mmu_as,
	uint64_t gva, uint64_t pages)
{
	dev_dbg(ctx->gdev->dev,
		"Ignoring page fault 0x%llx in growable area 0x%llx-0x%llx",
		mmu_as->fault_addr, gva, (gva + (pages << PAGE_SHIFT)));

	hvgr_mmu_clear_recover_as(ctx, mmu_as, 0u);
}

static long hvgr_mmu_fault_add_pages(struct hvgr_ctx *ctx, struct hvgr_mmu_as *mmu_as,
	struct hvgr_mem_area *fault_area, uint64_t add_pages, uint32_t *level)
{
	long ret;
	uint64_t add_gva;
	struct page **pages = NULL;
	struct hvgr_mmu_setup_paras mmu_para = {0};

	pages = &fault_area->page_array[fault_area->pages];

	ret = hvgr_mem_pool_ctx_alloc(ctx, add_pages, (void **)pages, fault_area->attribute);
	if (ret != 0) {
		hvgr_err(ctx->gdev, HVGR_MEM, "ctx_%u mmu fault alloc 0x%lx pages fail %ld",
			ctx->id, add_pages, ret);
		return ret;
	}

	add_gva = fault_area->gva + (fault_area->pages << PAGE_SHIFT);
	hvgr_mem_attr2flag(fault_area);

	mmu_para.gva = add_gva;
	mmu_para.page_array = pages;
	mmu_para.pages = add_pages;
	mmu_para.mmu_flag = fault_area->mmu_flag;
	mmu_para.flags = fault_area->flags;

	ret = hvgr_mmu_set_up(ctx, &mmu_para, level, fault_area);
	if (ret != 0) {
		hvgr_mem_pool_ctx_free(ctx, add_pages, (void **)pages, 0,
			fault_area->attribute);
		hvgr_err(ctx->gdev, HVGR_MEM, "ctx_%u mmu fault setup pt 0x%lx pages fail %ld",
			ctx->id, add_pages, ret);
		return ret;
	}

	fault_area->pages += add_pages;
	if (fault_area->property != HVGR_MEM_PROPERTY_JIT) {
		atomic_add((int)add_pages, &ctx->mem_ctx.used_grow_pages);
		atomic_add((int)add_pages, &fault_area->growable_pages);
	}

	return 0;
}

static int hvgr_mmu_try_swapin_ctx(struct hvgr_ctx *ctx, struct hvgr_mmu_as *mmu_as,
	char **reset_reason)
{
#if defined(CONFIG_LIBLINUX) && !defined(CONFIG_HVGR_VIRTUAL)
#ifndef HVGR_FEATURE_SWAP_PF
	if (hvgr_switch_try_to_foreground(ctx, ctx->tgid, HVGR_SWAP_FRONT_GPU) != 0) {
		hvgr_err(ctx->gdev, HVGR_SWAP, "ctx_%u (%d:%d) swap in failed",
			ctx->id, (int)ctx->tgid, (int)ctx->pid);
		*reset_reason = "ctx sw to frontground fail";
		return -1;
	}
#endif
#endif
	return 0;
}

static bool hvgr_mmu_ctx_dmabuf_proc(struct hvgr_ctx *ctx, struct hvgr_mmu_as *mmu_as,
	struct hvgr_mem_area *fault_area)
{
#ifdef CONFIG_LIBLINUX
#ifdef CONFIG_DMABUF_RECLAIM
	unsigned long ino[HVGR_MEM_IMPORT_MAX] = {0};
	uint32_t i;
	uint64_t gva;
	uint64_t pages;
	int ret = 0;
	char *reset_reason = NULL;

	if (unlikely(fault_area != NULL && fault_area->property == HVGR_MEM_PROPERTY_IMPORT)) {
		if (atomic_read(&fault_area->import.data.umm.free_tlb_cnt) != 0) {
			for (i = 0U; i < fault_area->import.data.umm.cnt && i < HVGR_MEM_IMPORT_MAX; i++)
				ino[i] = hvgr_mem_get_dmabuf_ino(ctx,
					fault_area->import.data.umm.record[i].dmabuf);

			gva = fault_area->gva;
			pages = fault_area->pages;
			mutex_unlock(&ctx->mem_ctx.area_mutex);

			hvgr_debug(ctx->gdev, HVGR_IMPORT, "ctx_%u import area 0x%lx:%lu fault 0x%lx %u",
				ctx->id, gva, pages, mmu_as->fault_addr, i);

			ret = gpu_pf_dmabuf_resume_inos(ino, i);
			if (ret != 0) {
				reset_reason = "Import dmabuf restore fail";
				hvgr_mmu_reset_gpu(ctx, mmu_as, reset_reason);
				return false;
			}

			hvgr_mmu_trans_fault_no_proc(ctx, mmu_as, gva, pages);
			return false;
		}

		/* free_tlb_cnt is zero */
		if (!fault_area->import.data.umm.fault) {
			fault_area->import.data.umm.fault = true;
			hvgr_debug(ctx->gdev, HVGR_IMPORT, "ctx_%u import area 0x%lx:%lu fault 0x%lx may recover, try again",
				ctx->id, fault_area->gva, fault_area->pages, mmu_as->fault_addr);
			gva = fault_area->gva;
			pages = fault_area->pages;
			mutex_unlock(&ctx->mem_ctx.area_mutex);
			hvgr_mmu_trans_fault_no_proc(ctx, mmu_as, gva, pages);

			return false;
		} else {
			hvgr_err(ctx->gdev, HVGR_IMPORT, "ctx_%u import area 0x%lx:%lu fault 0x%lx enter twice, go fault",
				ctx->id, fault_area->gva, fault_area->pages, mmu_as->fault_addr);
			/* will be checked illegal */
		}
	}
#endif
#endif
	return true;
}

void hvgr_mmu_trans_fault_process(struct hvgr_ctx *ctx, struct hvgr_mmu_as *mmu_as)
{
	struct hvgr_mem_area *fault_area = NULL;
	char *reset_reason = NULL;
	uint64_t add_pages = 0;
	uint64_t gva;
	uint64_t pages;
	uint32_t level = 0;
	bool need_do_pf = true;
#ifdef HVGR_FEATURE_SWAP_PF
	long result = 0;
#endif
	bool is_swap_out_area = false;

	mutex_lock(&ctx->mem_ctx.area_mutex);
	fault_area = hvgr_mem_zone_find_area_by_gva_range(&ctx->mem_ctx, mmu_as->fault_addr);
	if (unlikely(fault_area == NULL)) {
		reset_reason = "Memory is not mapped on the GPU";
		hvgr_err(ctx->gdev, HVGR_MEM, "mmu fault trans area illegal %s", reset_reason);
		goto fault_reset;
	}
#if defined(CONFIG_LIBLINUX)
	is_swap_out_area = fault_area->swap_out;
#endif
	if (hvgr_mmu_try_swapin_ctx(ctx, mmu_as, &reset_reason) != 0)
		goto fault_reset;

#ifndef HVGR_FEATURE_SWAP_PF
	if (is_swap_out_area) {
		hvgr_debug(ctx->gdev, HVGR_MEM, "ctx_%u area swap in succ no need proc,fault_addr:0x%lx gva=0x%lx",
			ctx->id, mmu_as->fault_addr, fault_area->gva);
		gva = fault_area->gva;
		pages = fault_area->pages;
		mutex_unlock(&ctx->mem_ctx.area_mutex);
		hvgr_mmu_trans_fault_no_proc(ctx, mmu_as, gva, pages);
		return;
	}
#endif
	/* unlock area_mutex in func */
	need_do_pf = hvgr_mmu_ctx_dmabuf_proc(ctx, mmu_as, fault_area);
	if (!need_do_pf)
		return;

	if (hvgr_mmu_fault_area_illegal(fault_area, &reset_reason)) {
		hvgr_err(ctx->gdev, HVGR_MEM, "mmu fault trans area illegal %s", reset_reason);
		goto fault_reset;
	}

#ifdef HVGR_FEATURE_SWAP_PF
	if (fault_area->swap_out) {
		result = hvgr_switch_area_swap_in(ctx, fault_area, false);
		if (result != 0) {
			hvgr_err(ctx->gdev, HVGR_SWAP, "ctx_%u (%d:%d) mmu fault 0x%llx 0x%llx %llu:%llu swap in failed",
				ctx->id, (int)ctx->tgid, (int)ctx->pid, fault_area->gva,
				fault_area->attribute, fault_area->pages, fault_area->max_pages);
			if (result == HVGR_SW_OPER_FAILED_NEED_CLOSE_CTX)
				hvgr_token_finish_direct(ctx, MEM_SWAP_PF_FAULT_TOKEN_VALUE);
			reset_reason = "Area swap in failed";
			goto fault_reset;
		}
	}
#endif

	if (hvgr_mmu_fault_no_need_proc(mmu_as, fault_area, &add_pages)) {
		gva = fault_area->gva;
		pages = fault_area->pages;
		mutex_unlock(&ctx->mem_ctx.area_mutex);
		hvgr_mmu_trans_fault_no_proc(ctx, mmu_as, gva, pages);
		return;
	}

#ifdef HVGR_FEATURE_SWAP_PF
	if ((fault_area->attribute & HVGR_MEM_ATTR_GROWABLE) == 0) {
		reset_reason = "Memory is not growable";
		goto fault_reset;
	}
#endif

	if (hvgr_mmu_fault_add_pages(ctx, mmu_as, fault_area, add_pages, &level) == 0) {
		mutex_unlock(&ctx->mem_ctx.area_mutex);
		hvgr_mmu_clear_recover_as(ctx, mmu_as, (uint32_t)add_pages);
		return;
	}

	reset_reason = "Add pages fail";
fault_reset:
	mutex_unlock(&ctx->mem_ctx.area_mutex);
	hvgr_mmu_reset_gpu(ctx, mmu_as, reset_reason);
}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(5, 10, 0))
void hvgr_mmu_pf_worker(struct work_struct *work)
#else
void hvgr_mmu_pf_worker(struct kthread_work *work)
#endif
{
	struct hvgr_mmu_as *mmu_as = NULL;
	struct hvgr_mem_dev *mem_dev = NULL;
	struct hvgr_device *gdev = NULL;
	char *reset_reason = NULL;

	mmu_as = container_of(work, struct hvgr_mmu_as, pf_work);
	mem_dev = container_of(mmu_as, struct hvgr_mem_dev, mmu_as[mmu_as->no]);
	gdev = container_of(mem_dev, struct hvgr_device, mem_dev);

#ifdef CONFIG_DFX_DEBUG_FS
	if (mmu_as->no == DATAN_CT_DUMP_ASID && gdev->ct_dev.ct_ctx != NULL)
		hvgr_debug(gdev, HVGR_MEM, "perf count va: %llx", gdev->ct_dev.ct_ctx->gpu_va);
#endif

	mmu_as->ctx = hvgr_cq_lookup_ctx(gdev, (int)mmu_as->no);
	if (mmu_as->ctx == NULL) {
		hvgr_mmu_proc_no_ctx_fault(gdev, mmu_as);
		goto out;
	}

	if (unlikely(mmu_as->protected_mode)) {
		hvgr_mmu_reset_gpu(mmu_as->ctx, mmu_as, "Permission failure");
		hvgr_cq_sched_release_ctx(gdev, mmu_as->ctx);
		goto out;
	}

	if (hvgr_mmu_is_trans_fault(mmu_as->fault_stat)) {
		hvgr_mmu_trans_fault_process(mmu_as->ctx, mmu_as);
	} else {
		reset_reason = hvgr_mmu_other_fault_process(mmu_as->ctx, mmu_as);
		if (reset_reason != NULL)
			hvgr_mmu_reset_gpu(mmu_as->ctx, mmu_as, reset_reason);
	}

	hvgr_cq_sched_release_ctx(gdev, mmu_as->ctx);
out:
	atomic_dec(&gdev->mem_dev.pending_faults);
}

#if (LINUX_VERSION_CODE < KERNEL_VERSION(5, 10, 0))
void hvgr_mmu_bf_worker(struct work_struct *work)
#else
void hvgr_mmu_bf_worker(struct kthread_work *work)
#endif
{
	struct hvgr_mmu_as *mmu_as = NULL;
	struct hvgr_mem_dev *mem_dev = NULL;
	struct hvgr_device *gdev = NULL;

	mmu_as = container_of(work, struct hvgr_mmu_as, bf_work);
	mem_dev = container_of(mmu_as, struct hvgr_mem_dev, mmu_as[mmu_as->no]);
	gdev = container_of(mem_dev, struct hvgr_device, mem_dev);

	mmu_as->ctx = hvgr_cq_lookup_ctx(gdev, (int)mmu_as->no);
	if (mmu_as->ctx == NULL) {
		hvgr_mmu_proc_no_ctx_fault(gdev, mmu_as);
		goto out;
	}

	if (unlikely(mmu_as->protected_mode)) {
		hvgr_mmu_reset_gpu(mmu_as->ctx, mmu_as, "Permission failure");
		hvgr_cq_sched_release_ctx(gdev, mmu_as->ctx);
		goto out;
	}

	if (hvgr_pm_get_gpu_status(gdev) != HVGR_PM_POWER_OFF) {
		(void)hvgr_mmu_hal_disable(mmu_as->ctx);
		hvgr_mmu_clear_fault(mmu_as->ctx->gdev, mmu_as);
	}

	hvgr_mmu_reset_gpu(mmu_as->ctx, mmu_as, "MMU bus fault");
	hvgr_cq_sched_release_ctx(gdev, mmu_as->ctx);
out:
	atomic_dec(&gdev->mem_dev.pending_faults);
}

void hvgr_mmu_process_fault(struct hvgr_device * const gdev, struct hvgr_mmu_as *mmu_as)
{
	if (mmu_as->fault_type == MMU_PAGE_FAULT) {
		atomic_inc(&gdev->mem_dev.pending_faults);
#if (LINUX_VERSION_CODE < KERNEL_VERSION(5, 10, 0))
		WARN_ON(work_pending(&mmu_as->pf_work));
		(void)queue_work(mmu_as->fault_wq, &mmu_as->pf_work);
#else
		(void)kthread_queue_work(mmu_as->fault_wq, &mmu_as->pf_work);
#endif
	} else {
		atomic_inc(&gdev->mem_dev.pending_faults);
#if (LINUX_VERSION_CODE < KERNEL_VERSION(5, 10, 0))
		WARN_ON(work_pending(&mmu_as->bf_work));
		(void)queue_work(mmu_as->fault_wq, &mmu_as->bf_work);
#else
		(void)kthread_queue_work(mmu_as->fault_wq, &mmu_as->bf_work);
#endif
	}
}

static void hvgr_mmu_int_process(struct hvgr_device * const gdev, uint32_t stat)
{
	uint32_t bus_fault;
	uint32_t page_fault;
	uint32_t irq_mask;
	uint32_t as_no;
#if hvgr_version_lt(300)
	uint32_t val;
#endif
	unsigned long flags;
	struct hvgr_mmu_as *mmu_as = NULL;

	hvgr_mmu_get_fault(stat, &page_fault, &bus_fault);

	spin_lock_irqsave(&gdev->mem_dev.mmu_hw_lock, flags);
	irq_mask = hvgr_read_reg(gdev, mmu_control_reg(gdev, MMU_IRQ_MASK));
#ifndef CONFIG_HVGR_MMU_HM
	hvgr_write_reg(gdev, mmu_control_reg(gdev, MMU_IRQ_MASK), 0);
#else
	(void)liblinux_ext_hvgr_mmu_irq_mask(0);
#endif
#if hvgr_version_lt(300)
	spin_unlock_irqrestore(&gdev->mem_dev.mmu_hw_lock, flags);
#endif

#if hvgr_version_ge(300)
	if (unlikely(gdev->mem_dev.fault_as_num != 0u))
		hvgr_err(gdev, HVGR_MEM, "mmu fault last fault as num is %u",
			gdev->mem_dev.fault_as_num);

	gdev->mem_dev.fault_as_num = 0u;
#endif

	while (bus_fault | page_fault) {
		as_no = (uint32_t)ffs(bus_fault | page_fault) - 1;
		if (unlikely(as_no >= MMU_ADDR_SPACE_MAX)) {
			hvgr_err(gdev, HVGR_MEM, "As no is invalid, as_no = %u", as_no);
			continue;
		}
		mmu_as = &gdev->mem_dev.mmu_as[as_no];
		mmu_as->protected_mode = false;
		mmu_as->no = as_no;
		mmu_as->fault_type = (bus_fault & (1U << as_no)) ? MMU_BUS_FAULT : MMU_PAGE_FAULT;
		mmu_as->fault_addr = hvgr_read_reg(gdev,
			mmu_control_reg(gdev, mmu_as_reg(as_no, AS_FAULTADDRESS_HI)));
		mmu_as->fault_addr <<= 32;
		mmu_as->fault_addr |= hvgr_read_reg(gdev,
			mmu_control_reg(gdev, mmu_as_reg(as_no, AS_FAULTADDRESS_LO)));
		mmu_as->fault_stat = hvgr_read_reg(gdev,
			mmu_control_reg(gdev, mmu_as_reg(as_no, AS_FAULTSTATUS)));

		if (mmu_as->fault_type == MMU_BUS_FAULT) {
			bus_fault &= ~(1U << as_no);
			irq_mask &= ~(mmu_bus_fault_bit(as_no) | mmu_page_fault_bit(as_no));
		} else {
			page_fault &= ~(1U << as_no);
			irq_mask &= ~(mmu_page_fault_bit(as_no));
		}
#if hvgr_version_ge(300)
		gdev->mem_dev.fault_as_num++;
#endif
		hvgr_mmu_process_fault(gdev, mmu_as);
	}
#if hvgr_version_lt(300)
	spin_lock_irqsave(&gdev->mem_dev.mmu_hw_lock, flags);
	val = hvgr_read_reg(gdev, mmu_control_reg(gdev, MMU_IRQ_MASK));
	val |= irq_mask;
#ifndef CONFIG_HVGR_MMU_HM
	hvgr_write_reg(gdev, mmu_control_reg(gdev, MMU_IRQ_MASK), val);
#else
	(void)liblinux_ext_hvgr_mmu_irq_mask(val);
#endif
#endif
	spin_unlock_irqrestore(&gdev->mem_dev.mmu_hw_lock, flags);
}

long hvgr_mmu_fault_wq_init(struct hvgr_device * const gdev)
{
	struct hvgr_mmu_as *mmu_as = NULL;
	uint32_t i;
	char wq_name[32] = {0};

	for (i = 0; i < MMU_ADDR_SPACE_MAX; i++) {
		mmu_as = &gdev->mem_dev.mmu_as[i];
		(void)snprintf_s(wq_name, sizeof(wq_name), sizeof(wq_name) - 1, "gpu-as%u", i);
#if (LINUX_VERSION_CODE < KERNEL_VERSION(5, 10, 0))
		mmu_as->fault_wq = alloc_workqueue(wq_name, WQ_HIGHPRI | WQ_UNBOUND, 1);
		if (mmu_as->fault_wq == NULL) {
			hvgr_err(gdev, HVGR_MEM, "mmu fault alloc wq for as%u fail", i);
			return -EINVAL;
		}

		INIT_WORK(&mmu_as->pf_work, hvgr_mmu_pf_worker);
		INIT_WORK(&mmu_as->bf_work, hvgr_mmu_bf_worker);
#else
		mmu_as->fault_wq = kthread_create_worker(0, wq_name);
		if (mmu_as->fault_wq == NULL) {
			hvgr_err(gdev, HVGR_MEM, "mmu fault create k worker for as%u fail", i);
			return -EINVAL;
		}

		sched_set_fifo(mmu_as->fault_wq->task);
		kthread_init_work(&mmu_as->pf_work, hvgr_mmu_pf_worker);
		kthread_init_work(&mmu_as->bf_work, hvgr_mmu_bf_worker);
#endif
	}

	return 0;
}

irqreturn_t hvgr_mmu_irq_handler(int irq, void *data)
{
	struct hvgr_device * const gdev = (struct hvgr_device * const)data;
	uint32_t stat;

	if (hvgr_pm_get_gpu_status(gdev) == HVGR_PM_POWER_OFF)
		return IRQ_NONE;

	stat = hvgr_read_reg(gdev, mmu_control_reg(gdev, MMU_IRQ_STATUS));
	if (stat == 0)
		return IRQ_NONE;

	hvgr_mmu_int_process(gdev, stat);
	return IRQ_HANDLED;
}

long hvgr_mmu_irq_init(struct hvgr_device * const gdev)
{
	if (hvgr_mmu_fault_wq_init(gdev) != 0)
		return -EINVAL;

	return hvgr_register_irq(gdev, MMU_IRQ, hvgr_mmu_irq_handler);
}

void hvgr_flush_mmu_faults(struct hvgr_device * const gdev)
{
	int i;
	struct hvgr_mmu_as *mmu_as = NULL;

	if (atomic_read(&gdev->mem_dev.pending_faults) == 0)
		return;

	for (i = 0; i < MMU_ADDR_SPACE_MAX; i++) {
		mmu_as = &gdev->mem_dev.mmu_as[i];
#if (LINUX_VERSION_CODE < KERNEL_VERSION(5, 10, 0))
		flush_workqueue(mmu_as->fault_wq);
#else
		kthread_flush_work(&mmu_as->pf_work);
		kthread_flush_work(&mmu_as->bf_work);
#endif
	}

#if hvgr_version_ge(300)
	if (unlikely(gdev->mem_dev.fault_as_num != 0u)) {
		hvgr_debug(gdev, HVGR_MEM, "mmu flush fault as num is %u",
			gdev->mem_dev.fault_as_num);
		gdev->mem_dev.fault_as_num = 0u;
	}
#endif
}

void hvgr_flush_mmu_faults_proc(struct hvgr_ctx * const ctx)
{
	int i;
	struct hvgr_mmu_as *mmu_as = NULL;
	struct hvgr_device *gdev = ctx->gdev;

	for (i = 0; i < MMU_ADDR_SPACE_MAX; i++) {
		mmu_as = &gdev->mem_dev.mmu_as[i];
#if (LINUX_VERSION_CODE < KERNEL_VERSION(5, 10, 0))
		flush_workqueue(mmu_as->fault_wq);
#else
		kthread_flush_work(&mmu_as->pf_work);
		kthread_flush_work(&mmu_as->bf_work);
#endif
	}
}
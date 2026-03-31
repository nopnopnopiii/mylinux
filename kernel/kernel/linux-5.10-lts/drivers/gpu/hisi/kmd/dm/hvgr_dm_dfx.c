/*
 * Copyright (c) Hisilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 *
 * This program is free software and is provided to you under the terms of the
 * GNU General Public License version 2 as published by the Free Software
 * Foundation, and any use by you of this program is subject to the terms
 * of such GNU licence.
 */

#include <securec.h>
#include <linux/errno.h>
#include <linux/string.h>

#include "hvgr_defs.h"
#include "hvgr_dm_dfx.h"
#include "hvgr_log_api.h"
#include "hvgr_pm_api.h"
#include "hvgr_dm_driver_base.h"
#include "mem/hvgr_mem_zone.h"
#include "hvgr_lock.h"
#include "hvgr_mem_dfx.h"

#ifdef CONFIG_DFX_DEBUG_FS
struct hvgr_job_fault_report {
	char *fault_name;
	void (*report)(struct hvgr_report_data *fault_data);
};

struct hvgr_cq_fault_dump_mode {
	char *fault_name;
	uint64_t before_len;
	uint64_t after_len;
};

void hvgr_fault_report_detail_oom(struct hvgr_report_data *fault_data);
void hvgr_fault_report_detail_cq(struct hvgr_report_data *fault_data);
void hvgr_fault_report_detail_delayedbus(struct hvgr_report_data *fault_data);
void hvgr_fault_report_detail_tu_hang(struct hvgr_report_data *fault_data);
void hvgr_fault_report_detail_hebc_fault(struct hvgr_report_data *fault_data);

static struct hvgr_job_fault_report hvgr_fault_report_tbl[] = {
	{"OUT_OF_MEMORY",       hvgr_fault_report_detail_oom},
	{"FAULT_ENTRY",         hvgr_fault_report_detail_cq},
	{"FAULT_INST",          hvgr_fault_report_detail_cq},
	{"DELAYED_BUS_FAULT",   hvgr_fault_report_detail_delayedbus},
#if hvgr_version_ge(300)
	{"FAULT_ENTRYLIST",     hvgr_fault_report_detail_cq},
	{"FAULT_SPLIT",         hvgr_fault_report_detail_cq},
#endif
#if hvgr_version_ge(500)
	{"FAULT_TU_HANG",     	hvgr_fault_report_detail_tu_hang},
	{"HEBC_FAULT",         	hvgr_fault_report_detail_hebc_fault},
#endif
};

static struct hvgr_cq_fault_dump_mode hvgr_cq_fault_dump_tbl[] = {
	{"FAULT_ENTRY",         0,      256},
	{"FAULT_INST",          384,    128},
#if hvgr_version_ge(300)
	{"FAULT_ENTRYLIST",     0,      256},
	{"FAULT_SPLIT",         384,    128},
#endif
};

#define MEM_DUMP_BLOCK_SIZE	4
static void hvgr_dfx_dump_page(struct hvgr_ctx * const ctx, struct hvgr_mem_area *area,
	size_t head_offset, size_t tail_offset, size_t dump_page)
{
	size_t i;
	uint32_t *map = NULL;
	pgprot_t prot = PAGE_KERNEL;
	size_t size = MEM_DUMP_BLOCK_SIZE * sizeof(*map);

	if (unlikely(area->page_array == NULL))
		return;

	if (unlikely(dump_page >= area->pages))
		return;

	map = vmap(&area->page_array[dump_page], 1, VM_MAP, prot);
	if (map == NULL)
		return;

	for (i = head_offset; i < tail_offset; i += size) {
		hvgr_debug(ctx->gdev, HVGR_DM, "dump mem 0x%016llx: %08x %08x %08x %08x.",
			(uint64_t)i + area->gva + ((uint64_t)dump_page << PAGE_SHIFT),
			map[i / sizeof(*map)], map[i / sizeof(*map) + 1],
			map[i / sizeof(*map) + 2], map[i / sizeof(*map) + 3]);
	}
	vunmap(map);
	map = NULL;
}

#define HVGR_DUMP_VA_ALIGN	4
static void hvgr_dfx_dump_mem(struct hvgr_ctx * const ctx, struct hvgr_mem_area *area,
	uint64_t gva, uint64_t before_len, uint64_t after_len)
{
	size_t head_page;
	size_t tail_page;
	size_t head_offset;
	size_t tail_offset;
	uint64_t head_gva = ((gva - before_len) >= area->gva) ? (gva - before_len) : area->gva;
	uint64_t tail_gva = ((gva + after_len) <= (area->gva + (area->pages << PAGE_SHIFT))) ?
		(gva + after_len) : (area->gva + (area->pages << PAGE_SHIFT));

	head_gva = (head_gva >> HVGR_DUMP_VA_ALIGN) << HVGR_DUMP_VA_ALIGN;
	tail_gva = (tail_gva >> HVGR_DUMP_VA_ALIGN) << HVGR_DUMP_VA_ALIGN;
	head_page = (head_gva - area->gva) >> PAGE_SHIFT;
	tail_page = (tail_gva - area->gva) >> PAGE_SHIFT;
	head_offset = (head_gva - area->gva) % PAGE_SIZE;
	tail_offset = (tail_gva - area->gva) % PAGE_SIZE;

	hvgr_debug(ctx->gdev, HVGR_DM, "dump mem 0x%016llx from 0x%016llx to 0x%016llx.",
		gva, head_gva, tail_gva);

	if (head_page == tail_page) {
		hvgr_dfx_dump_page(ctx, area, head_offset, tail_offset, head_page);
	} else {
		hvgr_dfx_dump_page(ctx, area, head_offset, PAGE_SIZE, head_page);
		hvgr_dfx_dump_page(ctx, area, 0, tail_offset, tail_page);
	}

	return;
}

static bool hvgr_dfx_dump_mem_check(struct hvgr_mem_area *area, struct hvgr_ctx *ctx)
{
	if (area == NULL) {
		hvgr_debug(ctx->gdev, HVGR_DM, "dump mem no area.");
		return false;
	}

	if ((area->attribute & HVGR_MEM_ATTR_SECURE) != 0) {
		hvgr_debug(ctx->gdev, HVGR_DM, "dump mem secure attr.");
		return false;
	}

	return true;
}

void hvgr_fault_report_detail_oom(struct hvgr_report_data *fault_data)
{
	uint32_t i;
	struct hvgr_ctx *ctx = NULL;
	struct hvgr_mem_area *area = NULL;

	for (i = 0; i < CQ_CHANNEL_NUM; i++) {
		if (fault_data->ctx[i] == NULL)
			continue;

		ctx = fault_data->ctx[i];
		mutex_lock(&ctx->mem_ctx.area_mutex);
		area = hvgr_mem_zone_find_area_by_gva_range(&ctx->mem_ctx, fault_data->address);
		if (area == NULL) {
			mutex_unlock(&ctx->mem_ctx.area_mutex);
			continue;
		}

		hvgr_debug(ctx->gdev, HVGR_DM, "%s detail ch%u ctx_%u pid: %d"
			" prop %lx, pages: %lu/%lu", hvgr_exception_name(fault_data->fault_code),
			i, ctx->id, ctx->pid, area->property, area->pages, area->max_pages);
		mutex_unlock(&ctx->mem_ctx.area_mutex);
	}
}

static struct hvgr_cq_fault_dump_mode *hvgr_dfx_get_cq_dump_mode(uint32_t fault_code)
{
	uint32_t i;
	size_t arry_size = ARRAY_SIZE(hvgr_cq_fault_dump_tbl);
	const char *fault_name  = hvgr_exception_name(fault_code);

	for (i = 0; i < arry_size; i++) {
		if (strcmp(fault_name, hvgr_cq_fault_dump_tbl[i].fault_name) == 0)
			return &hvgr_cq_fault_dump_tbl[i];
	}

	return NULL;
}

void hvgr_fault_report_detail_cq(struct hvgr_report_data *fault_data)
{
	struct hvgr_ctx *ctx = NULL;
	struct hvgr_mem_area *area = NULL;
	struct hvgr_cq_fault_dump_mode *mode = hvgr_dfx_get_cq_dump_mode(fault_data->fault_code);

	if (unlikely(fault_data->channel_id >= CQ_CHANNEL_NUM))
		return;

	if (unlikely(mode == NULL))
		return;

	ctx = fault_data->ctx[fault_data->channel_id];
	if (ctx == NULL)
		return;

	mutex_lock(&ctx->mem_ctx.area_mutex);
	hvgr_debug(ctx->gdev, HVGR_DM, "%s detail ch%u ctx_%u pid: %d",
		hvgr_exception_name(fault_data->fault_code),
		fault_data->channel_id, ctx->id, ctx->pid);
	area = hvgr_mem_zone_find_area_by_gva_range(&ctx->mem_ctx, fault_data->address);
	if (!hvgr_dfx_dump_mem_check(area, ctx))
		goto unlock_exit;

	hvgr_dfx_dump_mem(ctx, area, fault_data->address, mode->before_len, mode->after_len);
unlock_exit:
	mutex_unlock(&ctx->mem_ctx.area_mutex);
}

static void hvgr_dfx_decode_l2_fault(uint64_t address, struct hvgr_l2_fault_data *data)
{
	if (unlikely(data == NULL))
		return;

	data->pa = HVGR_L2FAULT_GET_PA(address);
	data->stream_id = HVGR_L2FAULT_GET_STREAMID(address);
	data->source_id = HVGR_L2FAULT_GET_SROUCEID(address);
}

void hvgr_fault_report_detail_delayedbus(struct hvgr_report_data *fault_data)
{
	uint32_t i;
	struct hvgr_ctx *ctx = NULL;
	struct hvgr_l2_fault_data l2_data = {0};
	uint64_t align_pa;

	hvgr_dfx_decode_l2_fault(fault_data->address, &l2_data);
	align_pa = l2_data.pa & 0xffffffffffff0000ULL;
	hvgr_debug(hvgr_get_device(), HVGR_DM, "%s detail source id: 0x%x, stream id: 0x%x,"
		" pa: 0x%lx, align: 0x%lx", hvgr_exception_name(fault_data->fault_code),
		l2_data.source_id, l2_data.stream_id, l2_data.pa, align_pa);

	for (i = 0U; i < CQ_CHANNEL_NUM; i++) {
		if (fault_data->ctx[i] == NULL)
			continue;

		ctx = fault_data->ctx[i];
		hvgr_dfx_find_pa_in_ctx(ctx, align_pa);
	}
	hvgr_debug(hvgr_get_device(), HVGR_DM, "%s detail end",
		hvgr_exception_name(fault_data->fault_code));
}

#define HEBC_DECOMPRESSION_ERROR(address)          (uint32_t)(((address) >> 0) & 0x1)
#define HEBC_ILLEGAL_HEADER(address)               (uint32_t)(((address) >> 1) & 0x1)
#define HEBC_HEADER_PAYLOAD_MISMATCH(address)      (uint32_t)(((address) >> 2) & 0x1)

#define TU_NORMAL_PATH_BUSY(address)               (uint32_t)(((address) >> 0) & 0x1)
#define BLND_DMA_READBACK_PATH_BUSY(address)       (uint32_t)(((address) >> 1) & 0x1)
#define UTLB_PREFETCH_PATH_BUSY(address)           (uint32_t)(((address) >> 2) & 0x1)
#define SHARP_RELEASE_PATH_BUSY(address)           (uint32_t)(((address) >> 3) & 0x1)
#define TU_HANG_HEBCD_BUSY(address)                (uint32_t)(((address) >> 4) & 0x1)

void hvgr_fault_report_detail_tu_hang(struct hvgr_report_data *fault_data)
{
	uint64_t address = fault_data->address;
	hvgr_debug(hvgr_get_device(), HVGR_DM, "%s detail TuNormalPathBusy(%u), BlndDmaReadBackPathBusy(%u),"
		" UtlbPrefetchPathBusy(%u), SharpReleasePathBusy(%u), HebcdBusy(%u)",
		hvgr_exception_name(fault_data->fault_code),
		TU_NORMAL_PATH_BUSY(address), BLND_DMA_READBACK_PATH_BUSY(address),
		UTLB_PREFETCH_PATH_BUSY(address), SHARP_RELEASE_PATH_BUSY(address),
		TU_HANG_HEBCD_BUSY(address));
}

void hvgr_fault_report_detail_hebc_fault(struct hvgr_report_data *fault_data)
{
	uint64_t address = fault_data->address;
	hvgr_debug(hvgr_get_device(), HVGR_DM, "%s detail HebcdDecompressionError(%u),"
		" IllegalHeader(%u), HeaderPayloadMismatch(%u)",
		hvgr_exception_name(fault_data->fault_code),
		HEBC_DECOMPRESSION_ERROR(address), HEBC_ILLEGAL_HEADER(address),
		HEBC_HEADER_PAYLOAD_MISMATCH(address));
}

static int hvgr_dfx_set_report_data(struct hvgr_device *gdev,
	struct hvgr_job_fault_data *data, struct hvgr_ctx *ctx[CQ_CHANNEL_NUM])
{
	struct hvgr_fault_report *report_data = &gdev->dm_dev.fault_report_data;
	uint32_t i;
	unsigned long flags;

	if (unlikely(ctx == NULL))
		return -EINVAL;

	if (unlikely(data == NULL))
		return -EINVAL;

	spin_lock_irqsave(&report_data->report_lock, flags);
	if (report_data->fault_data.fault_code != 0) {
		hvgr_debug(gdev, HVGR_DM, "not report 0x%x when 0x%x is reporting",
			data->fault_code, report_data->fault_data.fault_code);
		spin_unlock_irqrestore(&report_data->report_lock, flags);
		return -EPERM;
	}

	report_data->fault_data.fault_code = data->fault_code;
	report_data->fault_data.address = data->address;
	report_data->fault_data.channel_id = data->channel_id;
	for (i = 0; i < CQ_CHANNEL_NUM; i++) {
		report_data->fault_data.ctx[i] = ctx[i];
		if (ctx[i] != NULL)
			kref_get(&ctx[i]->ctx_kref);
	}
	spin_unlock_irqrestore(&report_data->report_lock, flags);
	return 0;
}

static void hvgr_dfx_clear_report_data(struct hvgr_device *gdev)
{
	struct hvgr_fault_report *data = &gdev->dm_dev.fault_report_data;
	uint32_t i;
	struct hvgr_ctx *temp_ctx[CQ_CHANNEL_NUM] = {NULL};
	unsigned long flags;

	spin_lock_irqsave(&data->report_lock, flags);
	data->fault_data.fault_code = 0;
	data->fault_data.address = 0;
	data->fault_data.channel_id = 0;
	for (i = 0; i < CQ_CHANNEL_NUM; i++) {
		if (data->fault_data.ctx[i] != NULL) {
			temp_ctx[i] = data->fault_data.ctx[i];
			data->fault_data.ctx[i] = NULL;
		}
	}
	spin_unlock_irqrestore(&data->report_lock, flags);

	for (i = 0; i < CQ_CHANNEL_NUM; i++) {
		if (temp_ctx[i] != NULL)
			(void)kref_put(&temp_ctx[i]->ctx_kref, hvgr_ctx_kref_release);
	}
}

static void hvgr_fault_report_post_work(struct work_struct *data)
{
	struct hvgr_fault_report *fault_report = NULL;
	uint32_t i;
	size_t arry_size = ARRAY_SIZE(hvgr_fault_report_tbl);
	const char *fault_name = NULL;

	fault_report = container_of(data, struct hvgr_fault_report, post_work);
	if (unlikely(fault_report == NULL))
		return;

	fault_name = hvgr_exception_name(fault_report->fault_data.fault_code);
	for (i = 0; i < arry_size; i++) {
		if (strcmp(fault_name, hvgr_fault_report_tbl[i].fault_name) == 0) {
			if (likely(hvgr_fault_report_tbl[i].report != NULL))
				hvgr_fault_report_tbl[i].report(&fault_report->fault_data);
			goto exit_clear_data;
		}
	}

	hvgr_debug(hvgr_get_device(), HVGR_DM, "[%s]%u no detail dfx.",
		fault_name, fault_report->fault_data.fault_code);
exit_clear_data:
	hvgr_dfx_clear_report_data(hvgr_get_device());
}
#endif

void hvgr_dfx_init(struct hvgr_device * const gdev)
{
#ifdef CONFIG_DFX_DEBUG_FS
	struct hvgr_fault_report *report_data = &gdev->dm_dev.fault_report_data;

	spin_lock_init(&report_data->report_lock);

	report_data->wq = alloc_workqueue("gpu-fault-repot", WQ_HIGHPRI | WQ_UNBOUND, 1);
	if (report_data->wq == NULL) {
		dev_err(gdev->dev, "[HVGR_ERROR] alloc fault report wq failed!");
		return;
	}

	INIT_WORK(&report_data->post_work, hvgr_fault_report_post_work);
#endif
}

void hvgr_dfx_term(struct hvgr_device * const gdev)
{
#ifdef CONFIG_DFX_DEBUG_FS
	struct hvgr_fault_report *report_data = &gdev->dm_dev.fault_report_data;

	if (report_data->wq != NULL) {
		flush_workqueue(report_data->wq);
		destroy_workqueue(report_data->wq);
	}
#endif
}

static void hvgr_gpu_fault_process_detail(struct hvgr_device *gdev,
	struct hvgr_job_fault_data *data, struct hvgr_ctx *ctx[CQ_CHANNEL_NUM])
{
#ifdef CONFIG_DFX_DEBUG_FS
	struct hvgr_fault_report *report_data = &gdev->dm_dev.fault_report_data;

	if (hvgr_dfx_set_report_data(gdev, data, ctx) == 0)
		(void)queue_work(report_data->wq, &report_data->post_work);
#endif
}

void hvgr_gpu_fault_show_process(struct hvgr_device *gdev,
	struct hvgr_job_fault_data *data, char *process_info, uint32_t info_len)
{
	uint32_t chn;
	struct hvgr_ctx *ctx = NULL;
	struct hvgr_ctx *ctx_array[CQ_CHANNEL_NUM] = {NULL};
	struct hvgr_cq_dev * const cq_dev = &gdev->cq_dev;
	char process[HVGR_PROCESS_DATA_LEN] = {0};
	int len = 0;
	int ret;

	hvgr_spin_lock_irqsave_macro(gdev, &cq_dev->schedule_lock);

	for (chn = 0; chn < CQ_CHANNEL_NUM; chn++) {
		struct hvgr_cq_ctx *cq_ctx = cq_dev->channel_info[chn].running_queue;

		if (cq_ctx == NULL)
			continue;

		ctx = cq_ctx->ctx;
		ctx_array[chn] = ctx;
		hvgr_get_process_info(process, HVGR_PROCESS_DATA_LEN, ctx);
		hvgr_err(gdev, HVGR_DM, "GPU FAULT ch%u %s, asid: %u, apimode: %u, cq-pri: %u",
			chn, process, ctx->asid, ctx->api_mode, cq_ctx->priority);
		ret = snprintf_s(process_info + len, info_len - len, info_len - 1 - len,
			" %s:%u,%d,%u,%u", hvgr_get_main_process_name(ctx), chn,
			hvgr_get_ctx_compat(ctx), ctx->api_mode, cq_ctx->priority);
		if (likely(ret >= 0))
			len += ret;
	}

	/* inside lock to make sure ctx not release */
	hvgr_gpu_fault_process_detail(gdev, data, ctx_array);
	hvgr_spin_unlock_irqrestore(gdev, &cq_dev->schedule_lock);
}


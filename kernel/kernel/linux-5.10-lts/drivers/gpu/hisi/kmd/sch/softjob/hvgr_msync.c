/*
 * Copyright (c) Hisilicon Technologies Co., Ltd. 2021-2022. All rights reserved.
 *
 * This program is free software and is provided to you under the terms of the
 * GNU General Public License version 2 as published by the Free Software
 * Foundation, and any use by you of this program is subject to the terms
 * of such GNU licence.
 */

#include "hvgr_msync.h"

#include <linux/kernel.h>
#include <linux/jiffies.h>
#include <linux/mm.h>
#include <linux/completion.h>
#include <securec.h>

#include "apicmd/hvgr_cq_defs.h"
#include "apicmd/hvgr_kmd_defs.h"
#include "hvgr_mem_api.h"
#include "hvgr_assert.h"
#include "hvgr_msync_defs.h"
#include "hvgr_softjob.h"
#include "hvgr_log_api.h"
#include "hvgr_cq_driver_adapt.h"
#include "hvgr_sch_api.h"

#define CQ_SEMAPHORE_ADDR_ALIGNED_SIZE  (32U)  /* unit 4 byte. */
#define CQ_SEMAPHORE_NUMS  (8192U)  /* How may semaphore pre-alloc */
#define CQ_SEMAPHORE_PAGE_SIZE_L1  (CQ_SEMAPHORE_ADDR_ALIGNED_SIZE * CQ_SEMAPHORE_NUMS)
#define CQ_SEMAPHORE_PAGE_SIZE_L2  (CQ_SEMAPHORE_ADDR_ALIGNED_SIZE * TOKEN_NUMS)

#ifdef CONFIG_DFX_DEBUG_FS
static long hvgr_token_idx_record_init(struct hvgr_ctx * const ctx)
{
	struct hvgr_token_finish_idx_record *record = NULL;

	record = vmalloc(sizeof(*record));
	if (record == NULL) {
		hvgr_err(ctx->gdev, HVGR_CQ, "%s vmalloc fail", __func__);
		return -ENOMEM;
	}

	(void)memset_s(record, sizeof(*record), 0, sizeof(*record));
	ctx->ctx_cq.idx_record = record;
	return 0;
}

static void hvgr_token_idx_record_term(struct hvgr_ctx * const ctx)
{
	if (ctx->ctx_cq.idx_record == NULL)
		return;
	vfree(ctx->ctx_cq.idx_record);
	ctx->ctx_cq.idx_record = NULL;
}

static void hvgr_token_idx_record(struct hvgr_ctx * const ctx, uint32_t new_rd, uint32_t new_wr)
{
	struct hvgr_token_finish_idx_record *record = ctx->ctx_cq.idx_record;

	if (record == NULL) {
		hvgr_err(ctx->gdev, HVGR_CQ, "%s record is null", __func__);
		return;
	}

	record->rd_idx[record->pos] = new_rd;
	record->wr_idx[record->pos] = new_wr;
	record->pos = (record->pos + 1U) % HVGR_TOKEN_FINISH_RECORD_MAX;
}

static void hvgr_token_idx_record_print(struct hvgr_ctx * const ctx)
{
	uint32_t i;
	struct hvgr_token_finish_idx_record *record = ctx->ctx_cq.idx_record;

	if (record == NULL || record->pos == HVGR_TOKEN_FINISH_RECORD_MAX) {
		hvgr_err(ctx->gdev, HVGR_CQ, "%s fail.", __func__);
		return;
	}

	for (i = record->pos; i < HVGR_TOKEN_FINISH_RECORD_MAX; i++)
		hvgr_err(ctx->gdev, HVGR_CQ, "%s ctx_%u, pos=%u, rd=%u,wr=%u", __func__,
			ctx->id, i, record->rd_idx[i], record->wr_idx[i]);

	for (i = 0; i < record->pos; i++)
		hvgr_err(ctx->gdev, HVGR_CQ, "%s ctx_%u, pos=%u, rd=%u,wr=%u", __func__,
			ctx->id, i, record->rd_idx[i], record->wr_idx[i]);
}
#endif

#if defined(HVGR_DOORBELL_FEATURE) && HVGR_DOORBELL_FEATURE > 0
void hvgr_doorbell_set(struct hvgr_ctx * const ctx)
{
	hvgr_write_reg(ctx->gdev, cq_control_reg(ctx->gdev, CQ_DOORBELL), HVGR_MSYNC_DOORBELL);
}
#endif

uint64_t hvgr_semaphore_get_addr(struct hvgr_ctx * const ctx, uint64_t sema_addr)
{
	struct hvgr_cq_semp_info *info = NULL;
	unsigned long flags;
	struct hvgr_cq_ctx_data *ctx_cq = NULL;
	u64 ret_addr;

	if (unlikely(ctx == NULL))
		return 0;

	ctx_cq = &ctx->ctx_cq;
	if (unlikely(sema_addr == 0 ||
		(sema_addr & (CQ_SEMAPHORE_ADDR_ALIGNED_SIZE - 1)) != 0)) {
		hvgr_err(ctx->gdev, HVGR_CQ, "%s, sema_addr=0x%lx not valid\n",
			__func__, sema_addr);
		return 0;
	}

	spin_lock_irqsave(&ctx_cq->semp_lock, flags);
	info = &ctx->ctx_cq.semp_info;
	if (unlikely(!ctx_cq->semp_res_flag || info->semp_buffer->kva == 0 || info->semp_buffer->uva == 0 ||
		info->size == 0))
		goto exit;

	if (unlikely((sema_addr < info->semp_buffer->uva) ||
		(sema_addr >
		(info->semp_buffer->uva + info->size - CQ_SEMAPHORE_ADDR_ALIGNED_SIZE))))
		goto exit;

	ret_addr = info->semp_buffer->kva + (sema_addr - info->semp_buffer->uva);
	spin_unlock_irqrestore(&ctx_cq->semp_lock, flags);
	return ret_addr;
exit:
	hvgr_err(ctx->gdev, HVGR_CQ, "%s, sema_addr=0x%lx, semp_res_flag=%d\n",
		__func__, sema_addr, (int)ctx_cq->semp_res_flag);
	spin_unlock_irqrestore(&ctx_cq->semp_lock, flags);
	return 0;
}

void hvgr_semaphore_print_value(struct hvgr_ctx * const ctx, uint64_t sema_kaddr,
	uint64_t sema_uaddr, uint64_t sema_value)
{
	uint64_t cur_value;
	unsigned long flags;
	struct hvgr_cq_ctx_data *ctx_cq = NULL;
	struct hvgr_cq_semp_info *info = NULL;

	if (unlikely((ctx == NULL) || (sema_kaddr == 0)))
		return;

	ctx_cq = &ctx->ctx_cq;

	spin_lock_irqsave(&ctx_cq->semp_lock, flags);
	info = &ctx->ctx_cq.semp_info;
	if (unlikely(!ctx_cq->semp_res_flag || info->semp_buffer->kva == 0 || info->semp_buffer->uva == 0 ||
		info->size == 0)) {
		spin_unlock_irqrestore(&ctx_cq->semp_lock, flags);
		return;
	}

	cur_value = *((volatile uint64_t *)u64_to_ptr(sema_kaddr));
	if (cur_value != 0U || sema_uaddr == 0U)
		hvgr_err(ctx->gdev, HVGR_CQ,
			"%s, cur_value is 0x%llx, set value 0x%llx, sem_addr 0x%llx\n",
			__func__, cur_value, sema_value, sema_uaddr);
	spin_unlock_irqrestore(&ctx_cq->semp_lock, flags);
	return;
}

bool hvgr_semaphore_is_set(struct hvgr_ctx * const ctx, uint64_t sema_addr, uint64_t sema_value)
{
	volatile uint64_t *addr = NULL;
	unsigned long flags;
	struct hvgr_cq_ctx_data *ctx_cq = NULL;
	bool ret = false;
	struct hvgr_cq_semp_info *info = NULL;

	if (unlikely((ctx == NULL) || (sema_addr == 0)))
		return false;

	ctx_cq = &ctx->ctx_cq;
	addr = (volatile uint64_t *)u64_to_ptr(sema_addr);

	spin_lock_irqsave(&ctx_cq->semp_lock, flags);
	info = &ctx->ctx_cq.semp_info;
	if (unlikely(!ctx_cq->semp_res_flag || info->semp_buffer->kva == 0 || info->semp_buffer->uva == 0 ||
		info->size == 0)) {
		spin_unlock_irqrestore(&ctx_cq->semp_lock, flags);
		return false;
	}

	ret = (*addr == sema_value);
	spin_unlock_irqrestore(&ctx_cq->semp_lock, flags);
	return ret;
}

void hvgr_semaphore_set(struct hvgr_ctx * const ctx, uint64_t sema_addr, uint64_t sema_value)
{
	volatile uint64_t *addr = NULL;
	unsigned long flags;
	struct hvgr_cq_ctx_data *ctx_cq = NULL;
	struct hvgr_cq_semp_info *info = NULL;

	if (unlikely((ctx == NULL) || (sema_addr == 0))) {
		pr_err("[HVGR_ERR]%s, ctx or sema_addr is null .\n", __func__);
		return;
	}

	ctx_cq = &ctx->ctx_cq;
	addr = (volatile uint64_t *)u64_to_ptr(sema_addr);

	spin_lock_irqsave(&ctx_cq->semp_lock, flags);
	info = &ctx->ctx_cq.semp_info;
	if (unlikely(!ctx_cq->semp_res_flag || info->semp_buffer->kva == 0 || info->semp_buffer->uva == 0 ||
		info->size == 0)) {
		hvgr_err(ctx->gdev, HVGR_CQ, "%s, semp_buffer has been freed .\n", __func__);
		spin_unlock_irqrestore(&ctx_cq->semp_lock, flags);
		return;
	}

	*addr = sema_value;
	spin_unlock_irqrestore(&ctx_cq->semp_lock, flags);

#if defined(HVGR_DOORBELL_FEATURE) && HVGR_DOORBELL_FEATURE > 0
	hvgr_doorbell_set(ctx);
#endif
}

static long hvgr_cq_alloc_semp_memory(struct hvgr_ctx * const ctx, uint32_t size)
{
	struct hvgr_mem_area *area = NULL;
	struct hvgr_mem_alloc_para para = {0};

	size = (uint32_t)hvgr_mem_page_align(size);
	para.property = CQ_SEM_MEM_PROPERTY;
	para.attribute = HVGR_MEM_ATTR_CPU_RD | HVGR_MEM_ATTR_CPU_WR |
		HVGR_MEM_ATTR_GPU_RD | HVGR_MEM_ATTR_GPU_WR |
		HVGR_MEM_ATTR_KMD_ACCESS | HVGR_MEM_ATTR_CANNOT_SWAP;
	para.pages = (uint32_t)hvgr_page_nums(size);
	para.max_pages = para.pages;
	area = hvgr_mem_allocate(ctx, &para, NULL, true);
	if (!area) {
		hvgr_err(ctx->gdev, HVGR_CQ, "%s, alloc semp fail %d.\n", __func__, __LINE__);
		return -EFAULT;
	}

	ctx->ctx_cq.semp_info.semp_buffer = area;
	ctx->ctx_cq.semp_info.size = size;

	return 0;
}

long hvgr_ioctl_alloc_semp(struct hvgr_ctx * const ctx,
	union hvgr_ioctl_para_alloc_semp * const para)
{
	long ret;
	uint32_t size;
	unsigned long flags;
	struct hvgr_cq_ctx_data *ctx_cq = NULL;

	if ((ctx == NULL) || (para == NULL))
		return -1;

	if (unlikely(para->in.size != CQ_SEMAPHORE_PAGE_SIZE_L1 &&
		para->in.size != CQ_SEMAPHORE_PAGE_SIZE_L2)) {
		hvgr_err(ctx->gdev, HVGR_CQ, "%s, alloc size is invalid.\n", __func__);
		return -EINVAL;
	}

	mutex_lock(&ctx->ctx_lock);
	ctx_cq = &ctx->ctx_cq;
	size = para->in.size;

	if (hvgr_ctx_flag(ctx, HVGR_CTX_FLAG_DYING)) {
		hvgr_err(ctx->gdev, HVGR_CQ, "not alloc semp after deconfig drv");
		mutex_unlock(&ctx->ctx_lock);
		return -EINVAL;
	}

	if (ctx_cq->semp_res_flag) {
		hvgr_err(ctx->gdev, HVGR_CQ, "%s, semp has already been alloced.\n", __func__);
		mutex_unlock(&ctx->ctx_lock);
		return 0;
	}

	ret = hvgr_cq_alloc_semp_memory(ctx, size);
	if (ret != 0) {
		hvgr_err(ctx->gdev, HVGR_CQ, "%s, alloc cq semp mem fail(%ld).\n",
			__func__, ret);
		mutex_unlock(&ctx->ctx_lock);
		return -EFAULT;
	}

	spin_lock_irqsave(&ctx_cq->semp_lock, flags);
	ctx_cq->semp_res_flag = true;
	spin_unlock_irqrestore(&ctx_cq->semp_lock, flags);

	para->out.semaphore_addr = ctx->ctx_cq.semp_info.semp_buffer->gva;

	mutex_unlock(&ctx->ctx_lock);
	return 0;
}

long hvgr_ioctl_free_semp(struct hvgr_ctx * const ctx, union hvgr_ioctl_para_free_semp * const para)
{
	return 0;
}

long hvgr_msync_init(struct hvgr_ctx * const ctx)
{
#ifdef CONFIG_DFX_DEBUG_FS
	if (hvgr_token_idx_record_init(ctx) != 0 ) {
		hvgr_err(ctx->gdev, HVGR_CQ, "%s token idx record init failt.", __func__);
		return -ENOMEM;
	}
#endif
	return 0;
}

void hvgr_msync_term(struct hvgr_ctx * const ctx)
{
	unsigned long flags;
	struct hvgr_cq_ctx_data *ctx_cq = NULL;

	if (unlikely(ctx == NULL))
		return;

#ifdef CONFIG_DFX_DEBUG_FS
	hvgr_token_idx_record_term(ctx);
#endif

	ctx_cq = &ctx->ctx_cq;
	spin_lock_irqsave(&ctx_cq->semp_lock, flags);
	ctx_cq->semp_res_flag = false;
	spin_unlock_irqrestore(&ctx_cq->semp_lock, flags);
	if (ctx->ctx_cq.semp_info.semp_buffer != NULL) {
		hvgr_mem_free_kernel_area(ctx, ctx->ctx_cq.semp_info.semp_buffer);
		ctx->ctx_cq.semp_info.semp_buffer = NULL;
	}
}

void hvgr_msync_event_wakeup(struct hvgr_ctx * const ctx)
{
	wake_up_interruptible(&ctx->softq_wait);
#ifdef event_write
	event_write(ctx->kfile);
#endif
	ctx->token_process_step = TOKEN_PROCESS_WAKEUP;
}

bool hvgr_msync_event_checkdata_no_lock(struct hvgr_ctx * const ctx)
{
	struct hvgr_cq_ctx_data *ctx_cq = &ctx->ctx_cq;

	return ctx_cq->token_finish_wr != ctx_cq->token_finish_rd;
}

bool hvgr_msync_event_checkdata(struct hvgr_ctx * const ctx)
{
	struct hvgr_cq_ctx_data *ctx_cq = &ctx->ctx_cq;
	unsigned long flags;
	bool result = false;

	spin_lock_irqsave(&ctx_cq->event_lock, flags);
	result = ctx_cq->token_finish_wr != ctx_cq->token_finish_rd;
	spin_unlock_irqrestore(&ctx_cq->event_lock, flags);

	return result;
}

void hvgr_msync_event_enqueue(struct hvgr_ctx * const ctx, struct msync_event *event)
{
	uint32_t wr;
	struct hvgr_cq_ctx_data *ctx_cq = &ctx->ctx_cq;
	unsigned long flags;

	hvgr_info(ctx->gdev, HVGR_CQ, "%s ctx_%u token=%u, enqueue",
		__func__, ctx->id, event->data);
	hvgr_assert((event->status != 0) && (event->data != 0));

	if (((event->data < CQ_TOKEN_NUMS) && (event->data != 0)) ||
#ifdef HVGR_FEATURE_SWAP_PF
		(event->data == MEM_SWAP_PF_FAULT_TOKEN_VALUE) ||
#endif
		(event->data == CQ_ERR_FLOW_TOKEN_VALUE)) {
		spin_lock_irqsave(&ctx_cq->event_lock, flags);
		wr = ctx_cq->token_finish_wr;
		if (unlikely(((wr + 1) & (CQ_TOKEN_NUMS - 1)) == ctx_cq->token_finish_rd)) {
			hvgr_err(ctx->gdev, HVGR_CQ, "ctx_%u token_notify_nums full", ctx->id);
#ifdef CONFIG_DFX_DEBUG_FS
			hvgr_token_idx_record_print(ctx);
#endif
			spin_unlock_irqrestore(&ctx_cq->event_lock, flags);
			return;
		}
		(void)memcpy_s(&ctx_cq->token_finish[wr], sizeof(*event), event, sizeof(*event));
		ctx->token_process_step = TOKEN_PROCESS_ENQUEUE;
		ctx_cq->token_finish_wr = (wr + 1) & (CQ_TOKEN_NUMS - 1);
#ifdef CONFIG_DFX_DEBUG_FS
		hvgr_token_idx_record(ctx, ctx_cq->token_finish_rd, ctx_cq->token_finish_wr);
#endif
		spin_unlock_irqrestore(&ctx_cq->event_lock, flags);
	} else {
		hvgr_err(ctx->gdev, HVGR_CQ, "%s ctx_%u token=%u, status=%u",
			__func__, ctx->id, event->data, (unsigned int)event->status);
	}
}

uint32_t hvgr_token_dequeue(struct hvgr_ctx * const ctx, char __user *buf, uint32_t num)
{
	unsigned long flags;
	uint32_t len = 0;
	uint32_t real_num;
	uint32_t read_num;
	uint32_t rd, wr;
	struct hvgr_cq_ctx_data *ctx_cq = &ctx->ctx_cq;
	void *src = NULL;
	uint32_t cpy_len;

	mutex_lock(&ctx_cq->event_data_lock);
	spin_lock_irqsave(&ctx_cq->event_lock, flags);
	rd = ctx_cq->token_finish_rd;
	wr = ctx_cq->token_finish_wr;
	spin_unlock_irqrestore(&ctx_cq->event_lock, flags);

	if (unlikely((rd >= CQ_TOKEN_NUMS) || (wr >= CQ_TOKEN_NUMS)))
		goto exit;

	src = &ctx_cq->token_finish[rd];
	if (rd == wr)
		goto exit;

	if (rd < wr) {
		real_num = wr - rd;
		read_num = min(real_num, num);
		if (read_num != 0) {
			cpy_len = read_num * (uint32_t)sizeof(struct msync_event);
			if (copy_to_user(buf, src, cpy_len) != 0)
				goto exit;
		} else {
			goto exit;
		}

		rd = (rd + read_num) & (CQ_TOKEN_NUMS - 1);
		len = read_num & (CQ_TOKEN_NUMS - 1);
	} else {
		real_num = wr + CQ_TOKEN_NUMS - rd;
		read_num = min(real_num, num);
		if (read_num > CQ_TOKEN_NUMS - rd) {
			cpy_len = (CQ_TOKEN_NUMS - rd) * (uint32_t)sizeof(struct msync_event);
			if (copy_to_user(buf, src, cpy_len) != 0)
				goto exit;
			len = CQ_TOKEN_NUMS - rd;

			buf += len * (uint32_t)sizeof(struct msync_event);
			src = &ctx_cq->token_finish[0];
			read_num = read_num - len;
			cpy_len = read_num * (uint32_t)sizeof(struct msync_event);
			if (copy_to_user(buf, src, cpy_len) != 0)
				goto exit;
			rd = read_num & (CQ_TOKEN_NUMS - 1);
			len += read_num;
		} else {
			cpy_len = read_num * (uint32_t)sizeof(struct msync_event);
			if (copy_to_user(buf, src, cpy_len) != 0)
				goto exit;
			rd = (rd + read_num) & (CQ_TOKEN_NUMS - 1);
			len = read_num & (CQ_TOKEN_NUMS - 1);
		}
	}

	ctx->token_process_step = TOKEN_PROCESS_DEQUEUE;

	spin_lock_irqsave(&ctx_cq->event_lock, flags);
	ctx_cq->token_finish_rd = rd;
#ifdef CONFIG_DFX_DEBUG_FS
	hvgr_token_idx_record(ctx, ctx_cq->token_finish_rd, ctx_cq->token_finish_wr);
#endif
	if (ctx_cq->token_finish_rd != ctx_cq->token_finish_wr)
		hvgr_msync_event_wakeup(ctx);
#ifdef CONFIG_LIBLINUX_HVGR_POLL_OPT
	else if (!(atomic_read(&ctx->softq_closed) != 0) && ctx->kfile != NULL)
		liblinux_pal_sync_wakeup(ctx->kfile->liblinux_private, 0);
#endif
	spin_unlock_irqrestore(&ctx_cq->event_lock, flags);
exit:
	mutex_unlock(&ctx_cq->event_data_lock);
#ifdef CONFIG_LIBLINUX_HVGR_POLL_OPT
	if (len == 0)
		hvgr_msync_liblinux_pal_sync_wakeup(ctx);
#endif
	if (unlikely(len > num))
		hvgr_err(ctx->gdev, HVGR_CQ, "%s len=%u, num=%u", __func__, len, num);

	len *= (uint32_t)sizeof(struct msync_event);
	return len;
}

uint32_t hvgr_msync_get_event_read_num(struct hvgr_ctx * const ctx, uint32_t count)
{
	uint32_t event_size = (uint32_t)sizeof(struct msync_event);
	uint32_t num = 0;

	if (unlikely(count < event_size || (count % event_size) != 0)) {
		hvgr_err(ctx->gdev, HVGR_CQ, "%s count=%u:%u is invalid",
			__func__, count, event_size);
		return num;
	}

	num = count / event_size;
	if (unlikely(num > MSYNC_TRANS_MAX)) {
		hvgr_err(ctx->gdev, HVGR_CQ, "%s read event num[%u] reach limit.", __func__, num);
		num = MSYNC_TRANS_MAX;
	}

	return num;
}

#ifdef CONFIG_LIBLINUX_HVGR_POLL_OPT
void hvgr_msync_liblinux_pal_sync_wakeup(struct hvgr_ctx * const ctx)
{
	unsigned long flags;

	spin_lock_irqsave(&ctx->ctx_cq.event_lock, flags);
	if (ctx->kfile == NULL) {
		hvgr_err(ctx->gdev, HVGR_CQ, "%s ctx_%u kfile has been freed.", __func__, ctx->id);
		goto no_file;
	}
	if (hvgr_msync_event_checkdata_no_lock(ctx) || (atomic_read(&ctx->softq_closed) != 0))
		liblinux_pal_sync_wakeup(ctx->kfile->liblinux_private, POLLIN | POLLRDNORM);
	else
		liblinux_pal_sync_wakeup(ctx->kfile->liblinux_private, 0);
no_file:
	spin_unlock_irqrestore(&ctx->ctx_cq.event_lock, flags);
}
#endif
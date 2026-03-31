/*
 * Copyright (c) Hisilicon Technologies Co., Ltd. 2021-2022. All rights reserved.
 *
 * This program is free software and is provided to you under the terms of the
 * GNU General Public License version 2 as published by the Free Software
 * Foundation, and any use by you of this program is subject to the terms
 * of such GNU licence.
 */

#include "hvgr_mem_debugfs.h"

#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/uaccess.h>
#ifdef CONFIG_DFX_DEBUG_FS
#include <linux/debugfs.h>
#include <linux/proc_fs.h>
#endif
#include <linux/seq_file.h>
#include <securec.h>

#include "hvgr_debugfs_api.h"
#include "hvgr_dm_api.h"
#include "hvgr_mem_api.h"
#include "hvgr_log_api.h"
#ifdef CONFIG_HVGR_MMU_HM
#include "hvgr_mmu_api.h"
#include "hvgr_fcp.h"
#endif
#ifdef HVGR_FEATURE_SYSTEM_CACHE
#include "hvgr_mem_sc.h"
#endif

#define HVGR_MEM_PROFILE_MAX_SIZE ((64 + ((80 + (56 * 64)) * 3 * 15) + (56 * 6)))

static void hvgr_mem_get_jit_total_pages(struct hvgr_ctx *ctx, uint64_t *using,
	uint64_t *pool, uint64_t *using_cnt, uint64_t *pool_cnt)
{
	struct hvgr_mem_area *iter = NULL;
	struct hvgr_mem_area *temp = NULL;

	mutex_lock(&ctx->mem_ctx.jit_shrink_mutex);
	list_for_each_entry_safe(iter, temp, &ctx->mem_ctx.jit_pool_head, jit_node) {
		(*pool) += iter->pages;
		(*pool_cnt)++;
	}

	list_for_each_entry_safe(iter, temp, &ctx->mem_ctx.jit_using_head, jit_node) {
		(*using) += iter->pages;
		(*using_cnt)++;
	}

	mutex_unlock(&ctx->mem_ctx.jit_shrink_mutex);
}

struct hvgr_mem_usage_stat {
	uint64_t summary;
	uint64_t grow;
	uint64_t pt;
	uint64_t kmd;
	uint64_t jit_using;
	uint64_t jit_pool;
	uint64_t jit_using_cnt;
	uint64_t jit_pool_cnt;
	int map_a_cnt;
	int map_m_cnt;
	int map_i_cnt;
};

static void hvgr_mem_get_used_memory_statistic(struct hvgr_ctx *ctx,
	struct hvgr_mem_usage_stat *used)
{
	used->summary = ((uint64_t)hvgr_mem_get_ctx_using_page(ctx)) * PAGE_SIZE;
	used->grow = ((uint64_t)atomic_read(&(ctx->mem_ctx.used_grow_pages))) * PAGE_SIZE;
	used->pt = ((uint64_t)atomic_read(&(ctx->mem_ctx.used_pt_pages))) * PAGE_SIZE;
	used->kmd = ((uint64_t)atomic_read(&(ctx->mem_ctx.used_kmd_pages))) * PAGE_SIZE;
	used->map_a_cnt = atomic_read(&(ctx->mem_ctx.map_a_cnt));
	used->map_m_cnt = atomic_read(&(ctx->mem_ctx.map_m_cnt));
	used->map_i_cnt = atomic_read(&(ctx->mem_ctx.map_i_cnt));

	used->jit_using = 0U;
	used->jit_pool = 0U;
	used->jit_using_cnt = 0U;
	used->jit_pool_cnt = 0U;
	hvgr_mem_get_jit_total_pages(ctx, &used->jit_using, &used->jit_pool, &used->jit_using_cnt,
		&used->jit_pool_cnt);
	used->jit_using *= PAGE_SIZE;
	used->jit_pool *= PAGE_SIZE;
}

#ifdef CONFIG_DFX_DEBUG_FS
static int hvgr_mem_profile_show(struct seq_file *sfile, void *data)
{
	struct hvgr_ctx *ctx = sfile->private;
	struct hvgr_mem_usage_stat used = {0};

	mutex_lock(&ctx->mem_ctx.profile_mutex);
	seq_write(sfile, ctx->mem_profile_buf, (size_t)ctx->mem_profile_size);
	seq_putc(sfile, '\n');
	mutex_unlock(&ctx->mem_ctx.profile_mutex);

	hvgr_mem_get_used_memory_statistic(ctx, &used);
	seq_printf(sfile,
		"ctx_%u %10d %10d summary:%llu grow:%llu kmd:%llu pt:%llu jit:%llu (%llu:%llu:%llu) map:%d %d %d\n",
		ctx->id, ctx->pid, ctx->tgid, used.summary, used.grow, used.kmd, used.pt,
		used.jit_using, used.jit_using_cnt, used.jit_pool_cnt, used.jit_pool,
		used.map_a_cnt, used.map_m_cnt, used.map_i_cnt);

	return 0;
}

/*
 *  File operations related to debugfs entry for mem_profile
 */
static int hvgr_mem_profile_open(struct inode *in, struct file *file)
{
	return single_open(file, hvgr_mem_profile_show, in->i_private);
}

static const struct file_operations hvgr_mem_profile_fops = {
	.open = hvgr_mem_profile_open,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = single_release,
};
#endif

long hvgr_mem_add_profile(struct hvgr_ctx * const ctx, uint64_t user_buf, uint64_t size)
{
	char *kbuf = NULL;
#ifdef CONFIG_DFX_DEBUG_FS
	struct dentry *profile = NULL;
#endif

	if (unlikely(user_buf == 0 || size == 0 || size > HVGR_MEM_PROFILE_MAX_SIZE)) {
		hvgr_err(ctx->gdev, HVGR_MEM, "mem profile size %lu addr 0x%lx error",
			size, user_buf);
		return -EINVAL;
	}

	kbuf = kvzalloc(size + 1, GFP_KERNEL);
	if (kbuf == NULL) {
		hvgr_err(ctx->gdev, HVGR_MEM, "mem profile malloc fail");
		return -ENOMEM;
	}

	if (copy_from_user(kbuf, u64_to_user_ptr(user_buf), size) != 0) {
		hvgr_err(ctx->gdev, HVGR_MEM, "mem profile copy from user fail");
		kvfree(kbuf);
		return -EFAULT;
	}

	kbuf[size] = '\0';
	if (unlikely((uint64_t)strlen(kbuf) != size)) {
		hvgr_err(ctx->gdev, HVGR_MEM, "mem profile buffer len %lu and size %lu not match",
			(uint64_t)strlen(kbuf), size);
		kvfree(kbuf);
		return -EINVAL;
	}

	mutex_lock(&ctx->mem_ctx.profile_mutex);
#ifdef CONFIG_DFX_DEBUG_FS
	if (!hvgr_ctx_flag(ctx, HVGR_CTX_FLAG_MEM_PROFILE_ADDED)) {
		profile = debugfs_create_file("mem_profile", S_IRUGO, ctx->debugfs_dir, ctx,
			&hvgr_mem_profile_fops);
		if (profile == NULL) {
			mutex_unlock(&ctx->mem_ctx.profile_mutex);
			hvgr_err(ctx->gdev, HVGR_MEM, "mem profile create file fail");
			kvfree(kbuf);
			return -EFAULT;
		}

		hvgr_ctx_flag_set(ctx, HVGR_CTX_FLAG_MEM_PROFILE_ADDED);
	}
#endif

	if (ctx->mem_profile_buf != NULL)
		kvfree(ctx->mem_profile_buf);

	ctx->mem_profile_buf = kbuf;
	ctx->mem_profile_size = size;

	mutex_unlock(&ctx->mem_ctx.profile_mutex);
	return 0;
}

void hvgr_mem_remove_profile(struct hvgr_ctx * const ctx)
{
	mutex_lock(&ctx->mem_ctx.profile_mutex);

	if (ctx->mem_profile_buf != NULL)
		kvfree(ctx->mem_profile_buf);

	ctx->mem_profile_buf = NULL;
	ctx->mem_profile_size = 0;
	mutex_unlock(&ctx->mem_ctx.profile_mutex);
}

#if defined(CONFIG_LIBLINUX)
#define OUTPUT_STEP    500U
static void hvgr_mem_show_profile_buffer(struct hvgr_ctx *ctx)
{
	char buff[OUTPUT_STEP + 1] = {0};
	uint32_t cur = 0U;
	uint32_t copy_len = 0U;

	while (cur < ctx->mem_profile_size) {
		copy_len = (ctx->mem_profile_size - cur > OUTPUT_STEP) ?
			OUTPUT_STEP : ctx->mem_profile_size - cur;
		if (memcpy_s(buff, OUTPUT_STEP, ctx->mem_profile_buf + cur, copy_len) != EOK)
			break;

		buff[copy_len] = '\0';
		pr_err("%.*s\n", (int)copy_len, buff);
		cur += copy_len;
	}
}
#else
static void hvgr_mem_show_profile_buffer(struct hvgr_ctx *ctx)
{
	pr_err("%.*s\n", (int)ctx->mem_profile_size, ctx->mem_profile_buf);
}
#endif

static void hvgr_mem_profile_kmsg(struct hvgr_ctx *ctx, struct hvgr_mem_usage_stat *used)
{
	pr_err("ctx_%u %10d %10d used summary:%llu grow:%llu driver:%llu kmd:%llu jit:%llu map:%d %d %d\n",
		ctx->id, ctx->pid, ctx->tgid,
		used->summary, used->grow, used->pt + used->kmd, used->kmd, used->jit_using,
		used->map_a_cnt, used->map_m_cnt, used->map_i_cnt);

	if (ctx->mem_profile_buf == NULL)
		return;

	hvgr_mem_show_profile_buffer(ctx);
}

#ifdef HVGR_FEATURE_SYSTEM_CACHE
uint32_t hvgr_mem_get_sc_pool_pages(struct list_head *pool_list)
{
	struct hvgr_sc_mem_pool *sc_pool = NULL;
	struct list_head *node = NULL;
	struct list_head *next_node = NULL;
	uint32_t pages = 0U;

	if (pool_list == NULL)
		return 0U;

	list_for_each_safe(node, next_node, pool_list) {
		sc_pool = container_of(node, struct hvgr_sc_mem_pool, node);
		pages += sc_pool->pool.pool.cur_size;
	}

	return pages;
}
#endif

int hvgr_mem_profile_all_show(struct seq_file *sfile, void *data)
{
	struct hvgr_device *dev = hvgr_get_device();
	struct hvgr_ctx *tmp = NULL;
	struct hvgr_ctx *ctx = NULL;
	struct hvgr_pool *pool = NULL;
	struct hvgr_mem_dev *mem_dev = NULL;
	struct hvgr_mem_usage_stat used = {0};
	uint32_t pool_pages = 0;
	uint32_t dev_pool_pages = 0;
	uint32_t i;
#if defined(HVGR_STATE_BUNDLE2) && HVGR_STATE_BUNDLE2 > 0
	struct common_mcu *mcu_data = &dev->dm_dev.mcu_data;
#endif

	if (unlikely(dev == NULL))
		return -EINVAL;

	mutex_lock(&dev->dm_dev.ctx_list_mutex);
	list_for_each_entry_safe(ctx, tmp, &dev->dm_dev.ctx_list, dev_link) {
		mutex_lock(&ctx->mem_ctx.profile_mutex);
		hvgr_mem_get_used_memory_statistic(ctx, &used);
		if (sfile != NULL) {
			seq_printf(sfile,
				"ctx_%u %10d %10d used summary:%llu grow:%llu "
				"driver:%llu kmd:%llu jit:%llu map:%d %d %d\n",
				ctx->id, ctx->pid, ctx->tgid, used.summary, used.grow,
				used.pt + used.kmd, used.kmd, used.jit_using, used.map_a_cnt,
				used.map_m_cnt, used.map_i_cnt);
			if (ctx->mem_profile_buf != NULL) {
				seq_write(sfile, ctx->mem_profile_buf,
					(size_t)ctx->mem_profile_size);
				seq_printf(sfile, "%s", "\n");
			}
		} else {
			hvgr_mem_profile_kmsg(ctx, &used);
		}
		mutex_unlock(&ctx->mem_ctx.profile_mutex);
		for (i = 0; i < MEM_POOL_NUM; i++) {
			pool = &ctx->mem_ctx.mem_pool[i].pool;
			pool_pages += pool->cur_size;
		}

#ifdef HVGR_FEATURE_SYSTEM_CACHE
		for (i = 0; i < SC_MEM_POOL_NUM; i++)
			pool_pages +=
				hvgr_mem_get_sc_pool_pages(&ctx->mem_ctx.sc_data.mem_pool_list[i]);
#endif
	}
	mutex_unlock(&dev->dm_dev.ctx_list_mutex);

	mem_dev = &dev->mem_dev;
	for (i = 0; i < MEM_POOL_NUM; i++) {
		pool = &mem_dev->mem_pool[i].pool;
		dev_pool_pages += pool->cur_size;
	}
#ifdef HVGR_FEATURE_SYSTEM_CACHE
	for (i = 0; i < SC_MEM_POOL_NUM; i++)
		dev_pool_pages +=
			hvgr_mem_get_sc_pool_pages(&mem_dev->sc_data.mem_pool_list[i]);
#endif

	if (sfile != NULL)
		seq_printf(sfile, "pool pages:%u %u\n", dev_pool_pages, pool_pages);
	else
		pr_err("pool pages:%u %u\n", dev_pool_pages, pool_pages);
#if defined(HVGR_STATE_BUNDLE2) && HVGR_STATE_BUNDLE2 > 0
	if (sfile != NULL)
		seq_printf(sfile, "kmd-mcu pages %u\n", mcu_data->alloc_page_size);
	else
		pr_err("kmd-mcu pages %u\n", mcu_data->alloc_page_size);
#endif

	return 0;
}

#ifdef CONFIG_DFX_DEBUG_FS

#ifdef CONFIG_LIBLINUX
void hvgr_switch_prev_ktime_init(ktime_t *begin)
{
	*begin = ktime_get();
}

uint32_t hvgr_switch_get_diff_and_update_ktime(ktime_t *begin)
{
	uint32_t diff;
	ktime_t now = ktime_get();

	diff = (uint32_t)ktime_to_us(ktime_sub(now, *begin));
	*begin = now;

	return diff;
}

void hvgr_switch_fill_fsnode(struct hvgr_switch_fs *dst, struct hvgr_switch_fs *src)
{
	dst->same_va_total_pages = src->same_va_total_pages;
	dst->real_swaped_pages = src->real_swaped_pages;
	dst->cache_pages = src->cache_pages;
	dst->tgid = src->tgid;
	dst->id = src->id;
	dst->status = src->status;
	(void)memcpy_s(dst->status_str, sizeof(dst->status_str),
		src->status_str, sizeof(src->status_str));
	(void)memcpy_s(dst->diff_time, sizeof(dst->diff_time),
		src->diff_time, sizeof(src->diff_time));
}

void hvgr_switch_list_add_fsinfo(struct hvgr_ctx * const ctx, struct hvgr_switch_fs *fs)
{
	struct hvgr_switch_fs *fs_node = NULL;
	struct hvgr_switch_fs *head = NULL;
	struct hvgr_switch_fs *tail = NULL;
	struct hvgr_device *gdev = ctx->gdev;

	fs_node = kvzalloc(sizeof(*fs_node), GFP_KERNEL);
	if (unlikely(fs_node == NULL)) {
		hvgr_err(gdev, HVGR_MEM, "[ctx_sw]alloc fs node failed, tgid:%d", ctx->tgid);
		return;
	}

	hvgr_switch_fill_fsnode(fs_node, fs);

	mutex_lock(&gdev->dm_dev.switch_fs_mutex);
	if (list_empty(&gdev->dm_dev.switch_fs_list) != 0) {
		list_add(&fs_node->node, &gdev->dm_dev.switch_fs_list);
	} else {
		head = list_first_entry(&gdev->dm_dev.switch_fs_list, struct hvgr_switch_fs, node);
		if (head->end_idx - head->start_idx < MAX_INSTANCE_COUNT - 1U) {
			fs_node->start_idx = head->start_idx;
			fs_node->end_idx = head->end_idx + 1U;
			list_add(&fs_node->node, &gdev->dm_dev.switch_fs_list);
		} else {
			fs_node->start_idx = head->start_idx + 1U;
			fs_node->end_idx = head->end_idx + 1U;
			if (fs_node->end_idx == U32_MAX) {
				fs_node->start_idx = 0U;
				fs_node->end_idx = MAX_INSTANCE_COUNT - 1U;
			}
			list_add(&fs_node->node, &gdev->dm_dev.switch_fs_list);
			tail = list_last_entry(&gdev->dm_dev.switch_fs_list, struct hvgr_switch_fs, node);
			list_del(&tail->node);
			kvfree(tail);
		}
	}
	mutex_unlock(&gdev->dm_dev.switch_fs_mutex);
}

void hvgr_switch_update_front_info(struct hvgr_ctx * const ctx, struct hvgr_switch_fs *fs)
{
	struct hvgr_device *gdev = ctx->gdev;
	struct hvgr_switch_fs *iter = NULL;
	struct hvgr_switch_fs *tmp = NULL;
	enum recycle_step i;

	mutex_lock(&gdev->dm_dev.switch_fs_mutex);
	list_for_each_entry_safe(iter, tmp, &gdev->dm_dev.switch_fs_list, node) {
		if (iter->tgid == fs->tgid) {
			for (i = DATA_CHECK_II; i < MAX_STEP; i++)
				iter->diff_time[i] = fs->diff_time[i];
			(void)memset_s(iter->status_str, sizeof(iter->status_str), 0,
				sizeof(iter->status_str));
			(void)memcpy_s(iter->status_str, sizeof(iter->status_str),
				fs->status_str, strlen(fs->status_str));
			iter->status = fs->status;
			break;
		}
	}
	mutex_unlock(&gdev->dm_dev.switch_fs_mutex);
}

void hvgr_switch_fill_in_used_time(struct hvgr_switch_fs *info, enum recycle_step step,
	ktime_t *begin)
{
	uint32_t diff = hvgr_switch_get_diff_and_update_ktime(begin);

	info->diff_time[step] = diff;
}

void hvgr_switch_fill_in_page_info(uint32_t num, struct hvgr_switch_fs *info, struct hvgr_ctx *ctx)
{
	info->cache_pages = num;
	info->same_va_total_pages = (uint32_t)atomic_read(&ctx->ctx_sw.same_va_total_pages);
}

void hvgr_switch_update_stat_info(struct hvgr_switch_fs *info, enum context_swtich_status sts,
	const char *str)
{
	info->status = sts;
	(void)memset_s(info->status_str, sizeof(info->status_str), 0, sizeof(info->status_str));
	(void)memcpy_s(info->status_str, sizeof(info->status_str), str, strlen(str));
}
#endif

#else

#ifdef CONFIG_LIBLINUX
void hvgr_switch_prev_ktime_init(ktime_t *begin)
{
}

uint32_t hvgr_switch_get_diff_and_update_ktime(ktime_t *begin)
{
	return 0;
}

void hvgr_switch_fill_fsnode(struct hvgr_switch_fs *dst, struct hvgr_switch_fs *src)
{
}

void hvgr_switch_list_add_fsinfo(struct hvgr_ctx * const ctx, struct hvgr_switch_fs *fs)
{
}

void hvgr_switch_update_front_info(struct hvgr_ctx * const ctx, struct hvgr_switch_fs *fs)
{
}

void hvgr_switch_fill_in_used_time(struct hvgr_switch_fs *info, enum recycle_step step,
	ktime_t *begin)
{
}

void hvgr_switch_fill_in_page_info(uint32_t num, struct hvgr_switch_fs *info, struct hvgr_ctx *ctx)
{
}

void hvgr_switch_update_stat_info(struct hvgr_switch_fs *info, enum context_swtich_status sts,
	const char *str)
{
}
#endif

#endif

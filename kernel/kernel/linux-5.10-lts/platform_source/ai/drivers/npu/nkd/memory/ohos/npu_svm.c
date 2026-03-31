/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2012-2020. All rights reserved.
 * Description:
 */
#include "npu_svm.h"

#include <linux/err.h>
#include <linux/iommu.h>
#include <linux/mutex.h>
#include <linux/slab.h>
#include <linux/iommu/mm_iommu.h>
#include <linux/pid.h>
#include <linux/iommu/mm_svm.h>
#include <linux/sched/task.h>
#include <securec.h>
#include <linux/time.h>
#include <linux/delay.h>
#if (LINUX_VERSION_CODE >= KERNEL_VERSION(4, 12, 0))
#include <linux/sched/mm.h>
#endif

#include "mm_smmu.h"
#include "npu_platform.h"
#include "npu_log.h"
#ifdef CONFIG_FFRT_UNIFORM_ID
#include "uniform_id.h"
#endif

int npu_svm_bind(struct npu_dev_ctx *cur_dev_ctx, pid_t manager_pid, pid_t svm_pid, uint16_t *uid)
{
	int ret = 0;
	int item = 0;
	struct t_svm_manager *svm_manager = NULL;
	struct npu_platform_info *plat_info = NULL;

	cond_return_error(cur_dev_ctx == NULL, -1, "illegal cur_dev_ctx\n");

	plat_info = npu_plat_get_info();
	cond_return_error(plat_info == NULL, -1, "get platform info failed\n");

	if (manager_pid <= 0 || svm_pid <= 0) {
		npu_drv_err("illegal pid\n");
		return -1;
	}

	svm_manager = (struct t_svm_manager *)cur_dev_ctx->svm_manager;
	cond_return_error(svm_manager == NULL, -1, "illegal svm_manager\n");

	mutex_lock(&svm_manager->lock);

	item = npu_check_item_bypid(svm_manager, svm_pid);
	cond_goto_error(item == -1, free_lock, ret, -1, "get item failed\n");

	if (svm_manager->svm_pid_info[item].npu_svm != NULL) {
		npu_drv_info("pid:%d had svm bind task\n", svm_pid);
		ret = 0;
		goto free_lock;
	}

	svm_manager->svm_pid_info[item].npu_svm =
		(void *)mm_svm_bind_task(plat_info->pdev, (u32)svm_pid, svm_manager->svm_pid_info[item].ssid);

	if (svm_manager->svm_pid_info[item].npu_svm == NULL) {
		npu_drv_err("mm svm bind task failed\n");
		ret = -EBUSY;
	}

free_lock:
	mutex_unlock(&svm_manager->lock);
	if (ret == 0 && uid != NULL)
		*uid = svm_manager->svm_pid_info[item].ssid;
	return ret;
}

int npu_get_ssid_bypid(u8 devid, pid_t manager_pid, pid_t svm_pid,
	uint16_t *ssid, uint64_t *ttbr, uint64_t *tcr)
{
	int ret = 0;
	int item = 0;
	struct npu_dev_ctx *cur_dev_ctx = NULL;
	struct t_svm_manager *svm_manager = NULL;
	struct npu_platform_info *plat_info = NULL;

	plat_info = npu_plat_get_info();
	cond_return_error(plat_info == NULL, -1, "get platform info failed\n");

	if (devid >= NPU_DEV_NUM || manager_pid <= 0 || svm_pid <= 0 ||
		ssid == NULL || ttbr == NULL || tcr == NULL) {
		npu_drv_err("illegal input para\n");
		return -1;
	}

	cur_dev_ctx = get_dev_ctx_by_id(devid);
	cond_return_error(cur_dev_ctx == NULL, -1, "illegal cur_dev_ctx\n");

	svm_manager = (struct t_svm_manager *)cur_dev_ctx->svm_manager;
	cond_return_error(svm_manager == NULL, -1, "illegal svm_manager\n");

	mutex_lock(&svm_manager->lock);

	item = npu_check_item_bypid(svm_manager, svm_pid);
	cond_goto_error(item == -1, free_resource, ret, -1, "get item failed\n");

	if (svm_manager->svm_pid_info[item].npu_svm == NULL) {
		svm_manager->svm_pid_info[item].npu_svm =
			(void*)mm_svm_bind_task(plat_info->pdev, (u32)svm_pid, svm_manager->svm_pid_info[item].ssid);
		if (svm_manager->svm_pid_info[item].npu_svm == NULL) {
			npu_drv_err("mm svm bind task failed\n");
			ret = -EBUSY;
			goto free_resource;
		}
	}

	ret = mm_svm_get_ssid(svm_manager->svm_pid_info[item].npu_svm, ssid, ttbr, tcr);
	if (ret != 0)
		npu_drv_err("fail to get ssid, ret = %d\n", ret);

free_resource:
	mutex_unlock(&svm_manager->lock);
	return ret;
}

int npu_svm_flushcache_bypid(struct npu_dev_ctx *cur_dev_ctx, pid_t svm_pid)
{
	int ret;
	struct t_svm_manager *svm_manager = NULL;
	int item = 0;

	cond_return_error(svm_pid <= 0, -1, "illegal pid: svm flush cache pid = %d\n", svm_pid);
	cond_return_error(cur_dev_ctx == NULL, -1, "illegal cur_dev_ctx\n");
	svm_manager = (struct t_svm_manager *)cur_dev_ctx->svm_manager;
	cond_return_error(svm_manager == NULL, -1, "illegal svm_manager\n");

	mutex_lock(&svm_manager->lock);
	item = npu_check_item_bypid(svm_manager, svm_pid);
	cond_goto_error(item == -1, OUT, ret, -1, "get item failed\n");
	cond_goto_warn(svm_manager->svm_pid_info[item].npu_svm == NULL, OUT, ret, 0, "mm svm has not bind\n");

	npu_drv_warn("mm_svm_flush_cache, svm pid = %d\n", svm_pid);

	ret = mm_svm_flush_cache((u32)svm_pid, 0, 1UL << VA_BITS);
	if (ret != 0)
		npu_drv_err("mm svm flush cache failed, ret = %d\n", ret);
OUT:
	mutex_unlock(&svm_manager->lock);
	return ret;
}

int npu_get_ttbr(u64 *ttbr, u64 *tcr, pid_t process_id)
{
	npu_drv_warn("no need to get ttbr in LDK");
	return 0;
}

static int npu_svm_rebind(struct t_svm_pid_info *item)
{
	int ret = 0;
	struct npu_platform_info *plat_info = NULL;

	plat_info = npu_plat_get_info();
	cond_return_error(plat_info == NULL, -1, "get platform info failed\n");

	if (item->npu_svm == NULL) {	
		item->npu_svm =
			(void*)mm_svm_bind_task(plat_info->pdev, (u32)item->svm_pid, item->ssid);
		if (item->npu_svm == NULL) {
			npu_drv_err("mm svm bind task failed\n");
			ret = -EBUSY;
		}
	}
	return ret;
}

#ifdef CONFIG_FFRT_UNIFORM_ID
int npu_manager_svm_bind(struct npu_dev_ctx *cur_dev_ctx)
{
	struct t_svm_manager *svm_manager = NULL;
	struct t_svm_pid_info *item = NULL;
	int i;
	int ret = 0;
	cond_return_error(cur_dev_ctx == NULL, -1, "cur_dev_ctx is null\n");
	svm_manager = (struct t_svm_manager *)cur_dev_ctx->svm_manager;
	cond_return_error(svm_manager == NULL, -1, "svm manager is null\n");
	mutex_lock(&svm_manager->lock);
	for (i = 0; i < DRVDEV_APP_MAX_NUM; i++) {
		item = &svm_manager->svm_pid_info[i];
		if (item->svm_pid > 0 && item->ssid != UINT16_MAX)
			ret += npu_svm_rebind(item);
	}
	mutex_unlock(&svm_manager->lock);
	return ret;
}
#else
int npu_manager_svm_bind(struct npu_dev_ctx *cur_dev_ctx)
{
	struct t_svm_manager *svm_manager = NULL;
	struct t_svm_pid_info *item = NULL;
	int ret = 0;
	int i = 0;
	struct npu_platform_info *plat_info = NULL;

	plat_info = npu_plat_get_info();
	cond_return_error(plat_info == NULL, -1, "get platform info failed\n");

	cond_return_error(cur_dev_ctx == NULL, -1, "cur_dev_ctx is null\n");
	svm_manager = (struct t_svm_manager *)cur_dev_ctx->svm_manager;
	cond_return_error(svm_manager == NULL, -1, "svm manager is null\n");

	mutex_lock(&svm_manager->lock);
	for(i = 0; i < DRVDEV_APP_MAX_NUM; i++) {
		item = &svm_manager->svm_pid_info[i];
		if (item->svm_pid > 0 && 
			svm_manager->svm_pid_info[i].manager_pid == svm_manager->svm_pid_info[i].svm_pid)
			ret += npu_svm_rebind(item);
	}
	mutex_unlock(&svm_manager->lock);

	return ret;
}
#endif

pid_t npu_svm_get_root_pid(u8 devid, pid_t manager_pid, pid_t ori_pid)
{
	int i;
	struct npu_dev_ctx *cur_dev_ctx = NULL;
	struct t_svm_manager *svm_manager = NULL;

	cond_return_error(manager_pid <= 0 || ori_pid <= 0, -1,
		"illegal manager_pid=%d, ori_pid=%d\n", manager_pid, ori_pid);
	cond_return_error(devid >= NPU_DEV_NUM, -1, "illegal npu dev id, devid=%u\n", devid);

	cur_dev_ctx = get_dev_ctx_by_id(devid);
	cond_return_error(cur_dev_ctx == NULL, -1, "cur_dev_ctx is null\n");

	svm_manager = (struct t_svm_manager *)cur_dev_ctx->svm_manager;
	cond_return_error(svm_manager == NULL, -1, "illegal svm_manager\n");

	mutex_lock(&svm_manager->lock);
	for (i = 0; i < DRVDEV_APP_MAX_NUM; i++) {
		if (svm_manager->svm_pid_info[i].ori_pid == ori_pid &&
			svm_manager->svm_pid_info[i].manager_pid == manager_pid) {
				mutex_unlock(&svm_manager->lock);
				return svm_manager->svm_pid_info[i].svm_pid;
			}
	}
	npu_drv_err("cannot find root_id by ori_pid=%d\n", ori_pid);
	mutex_unlock(&svm_manager->lock); // not found
	return -1;
}

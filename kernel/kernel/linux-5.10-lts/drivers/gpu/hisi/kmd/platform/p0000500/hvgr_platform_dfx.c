/*
 * Copyright (c) Hisilicon Technologies Co., Ltd. 2023-2023. All rights reserved.
 */

#include <linux/security.h>
#include <linux/version.h>
#include <linux/kthread.h>
#include <linux/device.h>

#include "hvgr_log_api.h"
#include "hvgr_dm_api.h"
#include "hvgr_platform_api.h"

void hvgr_dmd_msg_check(struct hvgr_device *gdev)
{
	struct task_struct *tsk = NULL;

	if (unlikely(gdev == NULL))
		return;

	if (gdev->dm_dev.dmd_msg->dmd_sh_flag != 0u || gdev->dm_dev.dmd_msg->dmd_fault_cnt == 0u ||
		!hvgr_dmd_need_check_nv(gdev))
		return;

	gdev->dm_dev.dmd_msg->dmd_sh_flag = 1u;

	tsk = kthread_run(hvgr_dmd_sh_process, (void *)gdev, "dmd_sh_process");
	if (IS_ERR(tsk)) {
		gdev->dm_dev.dmd_msg->dmd_sh_flag = 0u;
		hvgr_err(gdev, HVGR_DM, "higpu_dmd: sh tsk fail");
	}
}

void hvgr_dfv_health_check(struct hvgr_device *gdev)
{
	return;
}

/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: udk dfx interfaces
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr 21 16:55:50 2025
 */

#include <udk/dfx.h> 
#include <internal/init.h>
#include <libhmsrv_sys/hm_timer.h>
#include <libhmsync/raw_rwlock_guard.h>
#include <libhwsecurec/securec.h>
#include <libstrict/strict.h>
#include <udk/errno.h>
#include <udk/iolib.h>
#include <udk/log.h>
#include <udk/mm_fusion.h>
#include <udk/mutex.h>
#include <udk/timer.h>

#include "dfx_internal.h"

#define UDK_DFX_COMP_ENABLE_CMD 0
#define UDK_DFX_COMP_DISABLE_CMD 1

struct udk_dfx_mgr {
	struct dlist_node comp_list;
	struct udk_mutex list_mutex;
};

static struct udk_dfx_mgr dfx_mgr = {
	.comp_list = DLIST_HEAD_INIT(dfx_mgr.comp_list),
	.list_mutex = UDK_MUTEX_INIT
};

int udk_dfx_stats_reaper(const char *comp_name, char *buf, size_t len)
{
	int ret = -ENOBUFS;
	struct udk_dfx_comp *dfx_comp = NULL;
	if (comp_name == NULL || buf == NULL || len == 0) {
		udk_warn("invalid input params\n");
		return -EINVAL;
	}

	udk_mutex_lock(&dfx_mgr.list_mutex);
	dlist_for_each_entry(dfx_comp, &dfx_mgr.comp_list, struct udk_dfx_comp, list) {
		if (strcmp(comp_name, dfx_comp->name) == 0) {
			if (dfx_comp->stats_reaper != NULL) {
				ret = dfx_comp->stats_reaper(buf, len);
			}
			break;
		}
	}
	udk_mutex_unlock(&dfx_mgr.list_mutex);

	return ret;
}

int udk_dfx_send_command(const char *type, int cmd_id)
{
	int ret = -EOPNOTSUPP;
	struct udk_dfx_comp *dfx_comp = NULL;
	if (type == NULL || cmd_id < 0) {
		return -EINVAL;
	}

	udk_mutex_lock(&dfx_mgr.list_mutex);
	dlist_for_each_entry(dfx_comp, &dfx_mgr.comp_list, struct udk_dfx_comp, list) {
		if (strcmp(type, dfx_comp->name) == 0) {
			udk_info("dfx comp %s receive command %d\n", dfx_comp->name, cmd_id);
			dfx_comp->send_cmd(cmd_id);
			ret = 0;
			break;
		}
	}
	udk_mutex_unlock(&dfx_mgr.list_mutex);

	return ret;
}

int udk_dfx_comp_register(struct udk_dfx_comp *dfx_comp)
{
	struct udk_dfx_comp *comp = NULL;

	if (dfx_comp == NULL || dfx_comp->name == NULL) {
		return -EINVAL;
	}

	udk_mutex_lock(&dfx_mgr.list_mutex);
	dlist_for_each_entry(comp, &dfx_mgr.comp_list, struct udk_dfx_comp, list) {
		if (strcmp(comp->name, dfx_comp->name) == 0) {
			udk_warn("comp %s already exit\n", comp->name);
			udk_mutex_unlock(&dfx_mgr.list_mutex);
			return -EINVAL;
		}
	}

	dlist_insert(&dfx_mgr.comp_list, &dfx_comp->list);
	udk_mutex_unlock(&dfx_mgr.list_mutex);

	return 0;
}

static int udk_dfx_comp_init(void)
{
	int ret;

	ret = udk_dfx_mm_init();
	if (ret < 0) {
		return ret;
	}

	ret = udk_dfx_io_init();
	if (ret < 0) {
		return ret;
	}

	ret = udk_dfx_abnormal_io_init();
	if (ret < 0) {
		return ret;
	}

	return 0;
}

#ifdef CONFIG_UDK_DFX_SYSFS
static int udk_dfx_sysfs_create(void)
{
	int ret = 0;
	struct udk_dfx_comp *dfx_comp = NULL;

	udk_mutex_lock(&dfx_mgr.list_mutex);
	dlist_for_each_entry(dfx_comp, &dfx_mgr.comp_list, struct udk_dfx_comp, list) {
		if (dfx_comp->sysfs_create != NULL) {
			ret = dfx_comp->sysfs_create();
			if (ret != 0) {
				udk_error("%s create sysfs fail\n", dfx_comp->name);
				break;
			}
		}
	}
	udk_mutex_unlock(&dfx_mgr.list_mutex);

	return ret;
}
#else
static int udk_dfx_sysfs_create(void)
{
	return 0;
}
#endif

static int udk_dfx_periodic_work(struct udk_work *work)
{
	struct udk_dfx_comp *dfx_comp = container_of(work, struct udk_dfx_comp, work);

	udk_work_destroy(work);
	if (dfx_comp->trigger_job != NULL) {
		dfx_comp->trigger_job();
	}

	return 0;
}

static int udk_delayed_work_init_priodic(void)
{
	int ret = 0;
	struct udk_dfx_comp *comp = NULL;

	udk_mutex_lock(&dfx_mgr.list_mutex);
	dlist_for_each_entry(comp, &dfx_mgr.comp_list, struct udk_dfx_comp, list) {
		if (comp->job_period == 0ULL || comp->trigger_job == NULL) {
			continue;
		}

		ret = udk_delayed_work_init(&comp->work, udk_dfx_periodic_work, 1);
		if (ret < 0) {
			udk_error("init delay work fail, ret=%s\n", hmstrerror(ret));
			break;
		}

		udk_workqueue_delayed_work_set_priodic_flag(&comp->work);
		ret = udk_workqueue_add_delayed_work_default(&comp->work, comp->job_period);
		if (ret < 0) {
			udk_error("add delay work fail, ret=%s\n", hmstrerror(ret));
			break;
		}
	}
	udk_mutex_unlock(&dfx_mgr.list_mutex);

	return ret;
}

static int udk_dfx_init(void)
{
	int ret;

	ret = udk_dfx_comp_init();
	if (ret < 0) {
		return ret;
	}

	ret = udk_dfx_sysfs_create();
	if (ret < 0) {
		return ret;
	}

	ret = udk_delayed_work_init_priodic();
	if (ret < 0) {
		return ret;
	}

	udk_info("udk dfx init end\n");

	return 0;
}

udk_init_call(udk_dfx_init);

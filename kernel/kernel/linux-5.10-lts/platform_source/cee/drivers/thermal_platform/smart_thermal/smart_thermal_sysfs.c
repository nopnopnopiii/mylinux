// SPDX-License-Identifier: GPL-2.0
/*
 * smart_thermal_sysfs.c
 *
 * smart thermal sysfs
 *
 * Copyright (C) 2017-2025 Huawei Technologies Co., Ltd.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 and
 * only version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 */

#include "smart_thermal.h"
#include <linux/thermal.h>
#include <linux/kthread.h>
#include <linux/types.h>
#include <linux/mutex.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/sched/task.h>
#include <linux/of_platform.h>
#include <uapi/linux/sched/types.h>
#include <platform_include/cee/linux/lpm_thermal.h>
#include <securec.h>

#if defined(CONFIG_THERMAL_GOV_DYNAMIC_INTERVAL_CTRL) && defined(CONFIG_THERMAL_NPU_V2)
#include <npu_thermal.h>
#endif

#if defined(CONFIG_THERMAL_GOV_DYNAMIC_INTERVAL_CTRL) && defined(CONFIG_THERMAL_NPU_V2)
static ssize_t npu_dyn_ctrl_threshold_show(struct device *dev,
					   struct device_attribute *attr,
					   char *buf)
{
	int temp_threshold = 0;
	int ret = 0;

	ret = get_npu_thermal_threshold(&temp_threshold);
	if (ret != 0)
		return ret;

	return (ssize_t)sprintf_s(buf, PAGE_SIZE, "%d\n",
				  temp_threshold);
}

static ssize_t npu_dyn_ctrl_threshold_store(struct device *dev,
					    struct device_attribute *attr,
					    const char *buf, size_t count)
{
	int temp_threshold = 0;
	int ret = count;

	if (kstrtoint(buf, 10, &temp_threshold))
		return -EINVAL;

	(void)set_npu_thermal_threshold(temp_threshold);

	return ret;
}

static DEVICE_ATTR_RW(npu_dyn_ctrl_threshold);

static ssize_t npu_dyn_ctrl_timeout_store(struct device *dev,
					  struct device_attribute *attr,
					  const char *buf, size_t count)
{
	int timeout = 0;
	int ret = count;

	if (kstrtoint(buf, 10, &timeout))
		return -EINVAL;

	(void)set_npu_thermal_timeout((unsigned int)timeout);

	return ret;
}

static DEVICE_ATTR_WO(npu_dyn_ctrl_timeout);
#endif

void smart_thermal_sysfs_destroy(struct smart_thermal_t *s_thermal)
{
	if (IS_ERR_OR_NULL(s_thermal))
		return;

#if defined(CONFIG_THERMAL_GOV_DYNAMIC_INTERVAL_CTRL) && defined(CONFIG_THERMAL_NPU_V2)
	device_remove_file(s_thermal->device, &dev_attr_npu_dyn_ctrl_threshold);
	device_remove_file(s_thermal->device, &dev_attr_npu_dyn_ctrl_timeout);
#endif

	if (smart_thermal_get_class() != NULL) {
		device_destroy(smart_thermal_get_class(), THERMAL_SMART_DEVT);
		s_thermal->device = NULL;
	}
}

int smart_thermal_sysfs_create(struct smart_thermal_t *s_thermal)
{
	int ret = 0;

	if (IS_ERR_OR_NULL(s_thermal)) {
		pr_err("%s: input ptr is null\n", __func__);
		return -EINVAL;
	}

	s_thermal->device = device_create(smart_thermal_get_class(),
					  NULL, THERMAL_SMART_DEVT, NULL,
					  "smart_thermal");
	if (IS_ERR_OR_NULL(s_thermal->device)) {
		pr_err("Smart thermal device create error\n");
		ret = (int)PTR_ERR(s_thermal->device);
		goto device_destroy;
	}

#if defined(CONFIG_THERMAL_GOV_DYNAMIC_INTERVAL_CTRL) && defined(CONFIG_THERMAL_NPU_V2)
	ret = device_create_file(s_thermal->device, &dev_attr_npu_dyn_ctrl_threshold);
	if (ret != 0) {
		pr_err("Smart thermal npu_dyn_ctrl_threshold create error\n");
		goto device_destroy;
	}
	ret = device_create_file(s_thermal->device, &dev_attr_npu_dyn_ctrl_timeout);
	if (ret != 0) {
		pr_err("Smart thermal npu_dyn_ctrl_timeout create error\n");
		goto device_destroy;
	}
#endif

	return 0;

device_destroy:
	smart_thermal_sysfs_destroy(s_thermal);

	return ret;
}

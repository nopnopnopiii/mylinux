// SPDX-License-Identifier: GPL-2.0
/*
 * smart_thermal.c
 *
 * smart thermal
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
#include <linux/device.h>
#include <linux/kthread.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/sched/task.h>
#include <linux/of_platform.h>
#include <uapi/linux/sched/types.h>
#include <securec.h>

static struct smart_thermal g_smart_thermal;

int smart_thermal_set_class(struct class *thermal_class)
{
	if (IS_ERR_OR_NULL(thermal_class)) {
		pr_err("%s: set smart thermal class err!\n", __func__);
		return -EINVAL;
	}

	g_smart_thermal.thermal_class = thermal_class;

	return 0;
}

struct class *smart_thermal_get_class(void)
{
	return g_smart_thermal.thermal_class;
}

int smart_thermal_init(void)
{
	int ret = 0;
	struct smart_thermal_t *s_thermal = &g_smart_thermal.s_thermal;

#ifdef CONFIG_SMART_THERMAL_SYSFS
	ret = smart_thermal_sysfs_create(s_thermal);
#endif /* CONFIG_SMART_THERMAL_SYSFS */

	return ret;
}

void smart_thermal_exit(void)
{
	struct smart_thermal_t *s_thermal = &g_smart_thermal.s_thermal;

#ifdef CONFIG_SMART_THERMAL_SYSFS
	smart_thermal_sysfs_destroy(s_thermal);
#endif /* CONFIG_SMART_THERMAL_SYSFS */

	return;
}

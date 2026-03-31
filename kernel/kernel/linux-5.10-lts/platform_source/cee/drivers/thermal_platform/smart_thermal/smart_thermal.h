/*
 * smart_thermal.h
 *
 * header of smart thermal
 *
 * Copyright (C) 2020-2025 Huawei Technologies Co., Ltd.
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

#ifndef __SMART_THERMAL_H_
#define __SMART_THERMAL_H_
#include <linux/thermal.h>
#include <linux/device.h>
#include <linux/types.h>
#include <linux/of_platform.h>
#include <platform_include/cee/linux/lpm_thermal.h>

struct smart_thermal_t {
	struct device *device;
};

struct smart_thermal {
	struct class *thermal_class;
	struct smart_thermal_t s_thermal;
};

int smart_thermal_set_class(struct class *thermal_class);
struct class *smart_thermal_get_class(void);
int smart_thermal_init(void);
void smart_thermal_exit(void);
#ifdef CONFIG_SMART_THERMAL_SYSFS
int smart_thermal_sysfs_create(struct smart_thermal_t *s_thermal);
void smart_thermal_sysfs_destroy(struct smart_thermal_t *s_thermal);
#endif /* CONFIG_SMART_THERMAL_SYSFS */

#endif /* __SMART_THERMAL_H_ */

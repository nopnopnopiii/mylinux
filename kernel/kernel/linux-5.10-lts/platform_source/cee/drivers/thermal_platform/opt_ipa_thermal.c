/*
 * opt_ipa_thermal.c
 *
 * optimal ipa thermal module
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 */

#include <securec.h>
#include <platform_include/cee/linux/lpm_thermal.h>
#include <thermal_core.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/thermal.h>
#include "opt_ipa_thermal.h"

#define DEF_ROOM_TEMPERATURE	20000
#define DEFAULT_CDEV_WEIGHT	100
#define LOWEST_TEMPERATURE	(-300000)

#ifdef	MAX_THERMAL_CLUSTER_NUM
#undef	MAX_THERMAL_CLUSTER_NUM
#endif
#define MAX_THERMAL_CLUSTER_NUM	3

struct cdev_ratio_data {
	int cdev_temps[MAX_THERMAL_CLUSTER_NUM];
	int max_temp;
	int max_temp_id;
	bool is_read;
};

struct optimal_ipa_info g_opt_ipa_soc_info = {
	.is_read = false,
};

static int ipa_get_dev_temp(const char *name, int *val)
{
	int id, ret;

	id = ipa_get_tsensor_id(name);
	if (id < 0) {
		pr_err("%s:tsensor %s is not exist.\n", __func__, name);
		return -ENODEV;
	}

	ret = ipa_get_sensor_value((u32)id, val);
	if (ret != 0) {
		pr_err("%s:get %s temp fail\n", __func__, name);
		return ret;
	}

	return ret;
}

static int get_cdev_temp(char *cdev_name, int *temp)
{
	int ret = 0;
	char actor_name[THERMAL_NAME_LENGTH] = {0};

	ret = ipa_get_actor_name_by_cdev(cdev_name, actor_name);
	if (ret != 0) {
		pr_err("%s:get cdev%s actor name fail\n", __func__, cdev_name);
		return ret;
	}

	ret = ipa_get_dev_temp(actor_name, temp);
	if (ret != 0) {
		pr_err("%s:get %s temp fail\n", __func__, actor_name);
		return ret;
	}

	return ret;
}

static int get_delta_temp_interval(int temp)
{
	int interval = 0;
	int i;

	if (!g_opt_ipa_soc_info.is_read) {
		pr_err("%s optimal ipa is not ready\n", __func__);
		return interval;
	}

	for (i = MAX_INTERVAL_NUM - 1; i >= 0; i--) {
		if (temp >= g_opt_ipa_soc_info.temp_interval[i]) {
			interval = i;
			break;
		}
	}

	return interval;
}

static void get_cdev_infos(struct thermal_zone_device *tz,
			   struct cdev_ratio_data *cdev_info)
{
	struct thermal_instance *instance = NULL;
	int max_temp = LOWEST_TEMPERATURE;
	int max_temp_id = 0;
	int temp, actor_id;
	int ret = 0;

	list_for_each_entry(instance, &tz->thermal_instances, tz_node) {
		struct thermal_cooling_device *cdev = instance->cdev;

		actor_id = ipa_get_actor_id_by_cdev(cdev->type);
		if (actor_id < 0) {
			pr_err("%s:get %s actor id fail\n", __func__, cdev->type);
			return;
		}

		ret = get_cdev_temp(cdev->type, &temp);
		if (ret != 0) {
			pr_err("%s:get %s temp fail\n", __func__, cdev->type);
			return;
		}

		cdev_info->cdev_temps[actor_id] = temp;
		if (max_temp < temp) {
			max_temp = temp;
			max_temp_id = actor_id;
		}
	}
	cdev_info->max_temp = max_temp;
	cdev_info->max_temp_id = max_temp_id;
	cdev_info->is_read = true;
}

static inline void set_cdev_ratio_default(void)
{
	int i;

	for (i = 0; i < MAX_THERMAL_CLUSTER_NUM; i++)
		g_opt_ipa_soc_info.cdev_ratios[i] = DEFAULT_CDEV_WEIGHT;
}

static void cal_cdev_ratio(struct thermal_zone_device *tz,
			   struct cdev_ratio_data *cdev_info)
{
	struct thermal_instance *instance = NULL;
	struct thermal_cooling_device *cdev = NULL;
	int actor_id, cdev_delta_temp, interval;

	list_for_each_entry(instance, &tz->thermal_instances, tz_node) {
		cdev = instance->cdev;
		cdev_delta_temp = 0;
		interval = 0;
		actor_id = ipa_get_actor_id_by_cdev(cdev->type);
		if (actor_id < 0) {
			pr_err("%s:get %s actor id fail\n", __func__, cdev->type);
			set_cdev_ratio_default();
			return;
		}

		cdev_delta_temp = cdev_info->max_temp - cdev_info->cdev_temps[actor_id];
		interval = get_delta_temp_interval(cdev_delta_temp);
		g_opt_ipa_soc_info.cdev_ratios[actor_id] = g_opt_ipa_soc_info.power_ratios[interval];
	}
}

void opt_ipa_cal_cdevs_weight(struct thermal_zone_device *tz)
{
	struct cdev_ratio_data cdev_info = {0};

	if (tz == NULL) {
		pr_err("%s invalid thermal zone\n", __func__);
		return;
	}

	if (!tz->is_soc_thermal)
		return;

	if (!g_opt_ipa_soc_info.is_read) {
		pr_err("%s optimal ipa is not ready\n", __func__);
		set_cdev_ratio_default();
		return;
	}

	get_cdev_infos(tz, &cdev_info);
	if (!cdev_info.is_read) {
		pr_err("%s cdev_info is not ready\n", __func__);
		set_cdev_ratio_default();
		return;
	}
	cal_cdev_ratio(tz, &cdev_info);
}

int opt_ipa_get_weight(struct thermal_zone_device *tz,
		       struct thermal_cooling_device *cdev)
{
	int actor_id;

	if (tz == NULL || cdev == NULL) {
		pr_err("%s invalid thermal zone or cooling device\n", __func__);
		return DEFAULT_CDEV_WEIGHT;
	}

	if (!tz->is_soc_thermal)
		return DEFAULT_CDEV_WEIGHT;

	if (tz->optimal_ipa_state == OPT_IPA_NORMAL) {
		return DEFAULT_CDEV_WEIGHT;
	}

	actor_id = ipa_get_actor_id_by_cdev(cdev->type);
	if (actor_id < 0) {
		pr_err("%s:get %s actor id fail\n", __func__, cdev->type);
		return DEFAULT_CDEV_WEIGHT;
	}

	return g_opt_ipa_soc_info.cdev_ratios[actor_id];
}

void opt_ipa_params_destroy(struct thermal_zone_device *tz)
{
	if (tz == NULL) {
		pr_err("%s: invalid thermal zone\n", __func__);
		return;
	}

	if (!tz->is_soc_thermal) {
		pr_err("%s: %s is not soc thermal\n", __func__, tz->type);
		return;
	}

	opt_ipa_destroy_attrs(tz);
}

int opt_ipa_params_init(struct thermal_zone_device *tz)
{
	int ret = 0;

	if (tz == NULL) {
		pr_err("%s invalid thermal zone\n", __func__);
		return -EINVAL;
	}

	if (!tz->is_soc_thermal) {
		pr_err("%s: %s is not soc thermal\n", __func__, tz->type);
		return -ENODEV;
	}

	ret = opt_ipa_creat_attrs(tz);
	if (ret != 0) {
		pr_err("%s opt-ipa attrs init err\n", __func__);
		opt_ipa_params_destroy(tz);
	}

	return ret;
}

static void opt_ipa_reset_info(void)
{
	(void)memset_s(&g_opt_ipa_soc_info, sizeof(g_opt_ipa_soc_info),
		       0, sizeof(g_opt_ipa_soc_info));
	g_opt_ipa_soc_info.is_read = false;
}

void opt_ipa_parse_parameters(struct device_node *np)
{
	int ret;
	struct device_node *child;

	if (!np) {
		pr_err("%s opt-ipa parse parameters err for invalid np\n", __func__);
		return;
	}

	/* only for soc_thermal now */
	if (strncmp(np->name, SOC_THERMAL_NAME, SOC_THERMAL_NAME_LEN) != 0) {
		pr_err("%s opt-ipa is disabled in %s\n",
		       __func__, np->name);
		return;
	}

	child = of_get_child_by_name(np, "optimal-ipa");
	if (!child) {
		pr_err("%s no opt-ipa in %s\n", __func__, np->name);
		goto node_put;
	}

	ret = of_property_read_u32(child, "temp-interval-num",
				   &g_opt_ipa_soc_info.interval_num);
	if (ret != 0) {
		pr_err("%s opt-ipa temp-interval-num read err for %s\n",
		       __func__, child->name);
		opt_ipa_reset_info();
		goto node_put;
	}

	ret = of_property_read_u32_array(child, "temp-intervals",
					 g_opt_ipa_soc_info.temp_interval,
					 g_opt_ipa_soc_info.interval_num);
	if (ret != 0) {
		pr_err("%s opt-ipa temp-intervals read err for %s\n",
		       __func__, child->name);
		opt_ipa_reset_info();
		goto node_put;
	}

	ret = of_property_read_u32_array(child, "power-ratios",
					 g_opt_ipa_soc_info.power_ratios,
					 g_opt_ipa_soc_info.interval_num);
	if (ret != 0) {
		pr_err("%s opt-ipa power-ratios read err for %s\n",
		       __func__, child->name);
		opt_ipa_reset_info();
		goto node_put;
	}

	/* read dtsi ok, set true */
	g_opt_ipa_soc_info.is_read = true;

node_put:
	of_node_put(child);
}

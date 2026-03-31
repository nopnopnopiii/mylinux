/*
 * opt_ipa_thermal_sysfs.c
 *
 * optimal ipa thermal sysfs module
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
#include <linux/device.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/thermal.h>
#ifndef CONFIG_LIBLINUX
#include <trace/events/power.h>
#endif
#include "opt_ipa_thermal.h"

ssize_t opt_ipa_state_show(struct device *dev,
			   struct device_attribute *attr,
			   char *buf);
ssize_t opt_ipa_state_store(struct device *dev,
			    struct device_attribute *attr,
			    const char *buf, size_t count);
#ifdef CONFIG_THERMAL_EMULATION
ssize_t opt_control_temp_show(struct device *dev,
			      struct device_attribute *attr,
			      char *buf);
ssize_t opt_control_temp_store(struct device *dev,
			       struct device_attribute *attr,
			       const char *buf, size_t count);
ssize_t opt_weight_show(struct device *dev,
			struct device_attribute *attr, char *buf);
ssize_t opt_weight_store(struct device *dev,
			 struct device_attribute *attr,
			 const char *buf, size_t count);

static struct device_attribute g_opt_temp_attrs[] = {
	{
		.attr = {.name = "control_temp_0", .mode = 0640, },
		.show = opt_control_temp_show,
		.store = opt_control_temp_store,
	},
	{
		.attr = {.name = "control_temp_1", .mode = 0640, },
		.show = opt_control_temp_show,
		.store = opt_control_temp_store,
	},
	{
		.attr = {.name = "control_temp_2", .mode = 0640, },
		.show = opt_control_temp_show,
		.store = opt_control_temp_store,
	},
	{
		.attr = {.name = "control_temp_3", .mode = 0640, },
		.show = opt_control_temp_show,
		.store = opt_control_temp_store,
	},
	{
		.attr = {.name = "control_temp_4", .mode = 0640, },
		.show = opt_control_temp_show,
		.store = opt_control_temp_store,
	},
};

static struct device_attribute g_opt_weights_attrs[] = {
	{
		.attr = {.name = "weight_0", .mode = 0640, },
		.show = opt_weight_show,
		.store = opt_weight_store,
	},
	{
		.attr = {.name = "weight_1", .mode = 0640, },
		.show = opt_weight_show,
		.store = opt_weight_store,
	},
	{
		.attr = {.name = "weight_2", .mode = 0640, },
		.show = opt_weight_show,
		.store = opt_weight_store,
	},
	{
		.attr = {.name = "weight_3", .mode = 0640, },
		.show = opt_weight_show,
		.store = opt_weight_store,
	},
	{
		.attr = {.name = "weight_4", .mode = 0640, },
		.show = opt_weight_show,
		.store = opt_weight_store,
	},
};
#endif /* CONFIG_THERMAL_EMULATION */

static struct device_attribute g_opt_other_attrs[] = {
	{
		.attr = {.name = "optimal_ipa_state", .mode = 0640, },
		.show = opt_ipa_state_show,
		.store = opt_ipa_state_store,
	},
};

static struct device_attribute *g_opt_weight_attrs;

static struct attribute_group g_opt_ipa_attr_group = {
	.name = "optimal_ipa",
	.attrs = NULL,
};

ssize_t opt_ipa_state_show(struct device *dev,
			   struct device_attribute *attr,
			   char *buf)
{
	struct thermal_zone_device *tz = to_thermal_zone(dev);

	return (ssize_t)sprintf_s(buf, PAGE_SIZE, "%d\n",
				  tz->optimal_ipa_state);
}

ssize_t opt_ipa_state_store(struct device *dev,
			    struct device_attribute *attr,
			    const char *buf, size_t count)
{
	struct thermal_zone_device *tz = to_thermal_zone(dev);
	int state;

	if (kstrtoint(buf, 10, &state))
		return -EINVAL;

	if (state < OPT_IPA_NORMAL || state >= OPT_IPA_MAX) {
		pr_err("%s opt-ipa state err\n", __func__);
		return -EINVAL;
	}

	tz->optimal_ipa_state = state;	

	return count;
}

#ifdef CONFIG_THERMAL_EMULATION
static inline bool check_previous(int value, int indx,
				  int *param_values)
{
	if (indx > 0)
		return value >= param_values[indx - 1];

	return true;
}

static inline bool check_next(int value, int indx,
			      int *param_values,
			      int length)
{
	if (indx < length - 1)
		return value <= param_values[indx + 1];
	
	return true;
}

static bool check_value_valid(int value, int indx,
			      int *param_values, int length)
{
	/* negative value, invalid array, length or subscript */
	if (value < 0 || param_values == NULL ||
	    length < 1 || indx < 0 || indx >= length)
		return false;

	return check_previous(value, indx, param_values) &&
	       check_next(value, indx, param_values, length);
}

ssize_t opt_control_temp_show(struct device *dev,
			      struct device_attribute *attr,
			      char *buf)
{
	int indx, temperature;

	if (sscanf_s(attr->attr.name, "control_temp_%d", &indx) != 1)
		return -EINVAL;

	temperature = g_opt_ipa_soc_info.temp_interval[indx];

	return (ssize_t)sprintf_s(buf, PAGE_SIZE, "%d\n", temperature);
}

ssize_t opt_control_temp_store(struct device *dev,
			       struct device_attribute *attr,
			       const char *buf, size_t count)
{
	int temp, indx;
	ssize_t ret = count;
	int length = g_opt_ipa_soc_info.interval_num;

	if (sscanf_s(attr->attr.name, "control_temp_%d", &indx) != 1)
		return -EINVAL;

	if (kstrtoint(buf, 10, &temp))
		return -EINVAL;

	if (check_value_valid(temp, indx, g_opt_ipa_soc_info.temp_interval, length))
		g_opt_ipa_soc_info.temp_interval[indx] = temp;
	else
		return -EINVAL;

	return ret;
}

ssize_t opt_weight_show(struct device *dev,
			struct device_attribute *attr, char *buf)
{
	int indx, weight;

	if (sscanf_s(attr->attr.name, "weight_%d", &indx) != 1)
		return -EINVAL;

	weight = g_opt_ipa_soc_info.power_ratios[indx];

	return (ssize_t)sprintf_s(buf, PAGE_SIZE, "%d\n", weight);
}

ssize_t opt_weight_store(struct device *dev,
			 struct device_attribute *attr,
			 const char *buf, size_t count)
{
	int indx, weight;
	ssize_t ret = count;
	int length = g_opt_ipa_soc_info.interval_num;

	if (sscanf_s(attr->attr.name, "weight_%d", &indx) != 1)
		return -EINVAL;

	if (kstrtoint(buf, 10, &weight))
		return -EINVAL;

	if (check_value_valid(weight, indx, g_opt_ipa_soc_info.power_ratios, length))
		g_opt_ipa_soc_info.power_ratios[indx] = weight;
	else
		return -EINVAL;

	return ret;
}
#endif /* CONFIG_THERMAL_EMULATION */

/**
 * opt_ipa_creat_attrs() - create attributes for opt ipa
 * @tz:		the thermal zone device
 *
 * helper function to instantiate sysfs entries for every optimal
 * ipa parameters.
 *
 * Return: 0 on success, the proper error value otherwise.
 */
int opt_ipa_creat_attrs(struct thermal_zone_device *tz)
{
	struct attribute **attrs;
	int attr_nums, other_attr_nums;
	int i, indx, ret;
	int length = 0;

	if (tz == NULL) {
		pr_err("%s opt-ipa attrs init err for nullptr\n", __func__);
		return -EINVAL;
	}

	if (!tz->is_soc_thermal) {
		pr_err("%s: %s is not soc thermal\n", __func__, tz->type);
		return -ENODEV;
	}

	if (tz->ori_attr_groups_size == 0) {
		pr_err("%s opt-ipa attrs init err for zero length\n", __func__);
		return -EINVAL;
	}

#ifdef CONFIG_THERMAL_EMULATION
	length = g_opt_ipa_soc_info.interval_num;
	if (length < 0)
		length = 0;
#endif /* CONFIG_THERMAL_EMULATION */

	other_attr_nums = ARRAY_SIZE(g_opt_other_attrs);
	attr_nums = length * 2 + other_attr_nums;

	attrs = kcalloc(attr_nums + 1, sizeof(*attrs), GFP_KERNEL);
	if (!attrs) {
		pr_err("%s opt-ipa attrs kcalloc err\n", __func__);
		return -ENOMEM;
	}

#ifdef CONFIG_THERMAL_EMULATION
	/* control temp, weight */
	for (indx = 0; indx < length; indx++) {
		attrs[indx] = &g_opt_temp_attrs[indx].attr;
		attrs[length + indx] = &g_opt_weights_attrs[indx].attr;
	}
#endif /* CONFIG_THERMAL_EMULATION */
	/* other attrs */
	for (indx = 0; indx < other_attr_nums; indx++)
		attrs[length * 2 + indx] = &g_opt_other_attrs[indx].attr;
	/* last set NULL */
	attrs[attr_nums] = NULL;

	g_opt_ipa_attr_group.attrs = attrs;
	tz->opt_ipa_attr_group = &g_opt_ipa_attr_group;
	if (tz->ori_attr_groups_size - 1 < 0) {
		pr_err("%s opt-ipa attrs init err for zero length\n", __func__);
		return -ENODEV;
	}

	for (i = 0; i < cal_extra_attr_group_size(tz); i++)
		if (tz->device.groups[tz->ori_attr_groups_size - 1 + i] == NULL)
			break;
	tz->optimal_ipa_attr_index = tz->ori_attr_groups_size - 1 + i;
	tz->device.groups[tz->optimal_ipa_attr_index] = tz->opt_ipa_attr_group;
	ret = device_add_groups(&tz->device,
				&tz->device.groups[tz->optimal_ipa_attr_index]);
	if (ret) {
		pr_err("%s opt-ipa attrs group creating fails\n",
		       __func__);
		opt_ipa_destroy_attrs(tz);
	}

	return ret;
}

/**
 * opt_ipa_destroy_attrs() - destroy attributes for optimal ipa
 * @tz:		the thermal zone device
 *
 * helper function to free resources allocated by opt_ipa_creat_attrs()
 */
void opt_ipa_destroy_attrs(struct thermal_zone_device *tz)
{
	if (!tz)
		return;

	if (!tz->is_soc_thermal) {
		pr_err("%s: %s is not soc thermal\n", __func__, tz->type);
		return;
	}

	device_remove_groups(&tz->device, &tz->device.groups[tz->optimal_ipa_attr_index]);

	kfree(g_opt_weight_attrs);
	g_opt_weight_attrs = NULL;

	/* tz->opt_ipa_attr_group->attrs = g_opt_ipa_attr_group.attrs
	 * keep g_opt_ipa_attr_group, and just free its attrs
	 */
	kfree(tz->opt_ipa_attr_group->attrs);
	tz->opt_ipa_attr_group->attrs = NULL;
	tz->opt_ipa_attr_group = NULL;
}

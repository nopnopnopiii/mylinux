/*
 * margin_thermal.c
 *
 * margin thermal module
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
#include <linux/module.h>
#include <linux/of.h>
#include <linux/slab.h>
#include <linux/thermal.h>
#include <linux/workqueue.h>
#include <linux/platform_device.h>
#include <platform_include/cee/linux/lpm_thermal.h>
#include <platform_include/display/dkmd/dkmd_notify.h>
#ifdef CONFIG_LIBLINUX
#include <liblinux/pal.h>
#endif
#include <ipa_thermal.h>
#include <thermal_event_ctrl.h>

#include "margin_thermal.h"

#define DEFAULT_SHELL_SAMPLE_COUNT	1
#define MAX_POLLING_DELAY		5000

static struct margin_thermal_info g_margin_thermal_info = {0};

#ifdef CONFIG_THERMAL_POWER_QUOTA
static struct notifier_block margin_dkmd_notify = {
	.notifier_call = margin_dkmd_notifier,
};
#endif

struct margin_thermal_info *get_margin_thermal_info(void)
{
	return &g_margin_thermal_info;
}

static void margin_thermal_work(struct work_struct *work)
{
	int ret = 0;
	int shell_temp;
	struct margin_thermal_zone *pzone = NULL;
	struct margin_thermal_params *param = NULL;

	pzone = container_of(work, struct margin_thermal_zone, thermal_work.work);
	if (IS_ERR_OR_NULL(pzone)) {
		pr_err("%s: Invalid margin thermal work\n", __func__);
		return;
	}

	param = pzone->param;
	if (IS_ERR_OR_NULL(param)) {
		pr_err("invalid margin thermal zone data\n");
		return;
	}

#ifdef CONFIG_THERMAL_POWER_QUOTA
	ret = margin_thermal_cal_power_quota(param);
	if (ret != 0)
		goto delay_work;
#endif
	shell_temp = get_shell_frame_temp();
#ifdef CONFIG_LIBLINUX
	ret = liblinux_ext_thermal_get_shell_temp(&shell_temp, sizeof(int));
	if (ret != 0) {
		pr_err("%s: hmkernel get shell temp failed\n", __func__);
		goto delay_work;
	}
#endif

delay_work:
	if (param->shell_sample_count == 0)
		return;
	param->sample_count = (param->sample_count + 1) % param->shell_sample_count;
	mod_delayed_work(system_freezable_power_efficient_wq,
			 &pzone->thermal_work,
			 msecs_to_jiffies((unsigned int)pzone->param->tz_polling_delay));
}


static struct thermal_zone_params margin_tz_params = {
	.no_hwmon = true,
};

static void margin_thermal_reset_info(void)
{
	(void)memset_s(&g_margin_thermal_info, sizeof(g_margin_thermal_info),
		       0, sizeof(g_margin_thermal_info));
}

static struct margin_thermal_params *margin_thermal_parse_dt(struct platform_device *pdev)
{
	struct margin_thermal_params *param = NULL;
	struct device_node *np = pdev->dev.of_node;
	int tmp_data, i;
	int ret = 0;

	if (IS_ERR_OR_NULL(np))
		return NULL;

	param = devm_kzalloc(&pdev->dev, sizeof(*param), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(param)) {
		dev_err(&pdev->dev, "failed to allocate margin thermal params\n");
		goto err_parse_dt;
	}

	ret = of_property_read_s32(np, "shell-polling-delay", &tmp_data);
	if (ret != 0 || tmp_data <= 0 || tmp_data > MAX_POLLING_DELAY) {
		pr_err("%s: parse shell-polling-delay fail\n", __func__);
		goto err_parse_dt;
	}
	param->shell_polling_delay = tmp_data;

	ret = of_property_read_s32(np, "tz-polling-delay", &tmp_data);
	if (ret != 0 || tmp_data <= 0 || tmp_data > MAX_POLLING_DELAY) {
		pr_err("%s: parse tz-polling-delay fail\n", __func__);
		goto err_parse_dt;
	}
	param->tz_polling_delay = tmp_data;
	g_margin_thermal_info.tz_polling_delay = tmp_data;

	ret = of_property_read_u32(np, "tz-num", &tmp_data);
	if (ret != 0 || tmp_data <= 0) {
		pr_info("%s: parse tz-num fail\n", __func__);
		g_margin_thermal_info.tz_num = 0;
		goto err_parse_dt;
	}
	g_margin_thermal_info.tz_num = tmp_data;

	for (i = 0; i < g_margin_thermal_info.tz_num; i++) {
		ret = of_property_read_string_index(np, "tz-name",
						    i, &g_margin_thermal_info.tz_name[i]);
		if (ret != 0) {
			pr_err("%s: parse tz-name fail\n", __func__);
			goto err_parse_dt;
		}
	}

	ret = of_property_read_u32(np, "power-coeff-idx", &tmp_data);
	if (ret != 0) {
		pr_info("%s: parse power_coeff_idx fail\n", __func__);
		g_margin_thermal_info.tz_num = 0;
		goto err_parse_dt;
	}
	g_margin_thermal_info.device_id = tmp_data;

	param->sample_count = 0;
	if (param->shell_polling_delay > param->tz_polling_delay)
		param->shell_sample_count = param->shell_polling_delay / param->tz_polling_delay;
	else
		param->shell_sample_count = DEFAULT_SHELL_SAMPLE_COUNT;

	return param;

err_parse_dt:
	margin_thermal_reset_info();
	devm_kfree(&pdev->dev, param);
	dev_err(&pdev->dev, "Parsing device tree data error\n");

	return NULL;
}

static struct thermal_zone_device_ops thdev_ops = {0};

static int margin_thermal_probe(struct platform_device *pdev)
{
	struct margin_thermal_zone *pzone = NULL;
	struct margin_thermal_params *param = NULL;
	int ret = 0;

	if (IS_ERR_OR_NULL(pdev)) {
		pr_err("%s: pdev is NULL\n", __func__);
		return -ENODEV;
	}

	param = margin_thermal_parse_dt(pdev);
	if (ZERO_OR_NULL_PTR(param)) {
		dev_err(&pdev->dev, "failed to parse dt\n");
		return -ENODEV;
	}

	pzone = devm_kzalloc(&pdev->dev, sizeof(*pzone), GFP_KERNEL);
	if (ZERO_OR_NULL_PTR(pzone)) {
		ret = -ENOMEM;
		goto err_pzone;
	}

	pzone->param = param;

	pzone->thermal_dev =
		thermal_zone_device_register("margin_thermal", 0, 0, pzone,
					     &thdev_ops, &margin_tz_params,
					     0, 0);
	if (IS_ERR_OR_NULL(pzone->thermal_dev)) {
		dev_err(&pdev->dev, "Register thermal zone device failed.\n");
		ret = (int)PTR_ERR(pzone->thermal_dev);
		goto err_register;
	}
	dev_info(&pdev->dev, "Thermal zone device registered.\n");

	platform_set_drvdata(pdev, pzone);
	ret = thermal_zone_device_enable(pzone->thermal_dev);
	if (ret != 0) {
		dev_err(&pdev->dev, "Enable thermal zone device failed.\n");
		ret = -EINVAL;
		goto err_enable;
	}

#ifdef CONFIG_THERMAL_POWER_QUOTA
	margin_thermal_init_power_state();

	/* dkmd regeister */
	ret = dkmd_register_client(&margin_dkmd_notify);
	if (ret != 0) {
		pr_err("%s: unable to register fb_notifier: %d", __func__, ret);
		goto err_dkmd;
	}

#ifdef CONFIG_THERMAL_EMULATION
	ret = margin_thermal_creat_attrs(pzone->thermal_dev);
	if (ret != 0) {
		dev_err(&pdev->dev, "Create attrs for thermal zone device failed.\n");
		ret = -EINVAL;
		goto err_attrs;
	}
#endif
#endif

	/* margin thermal work init */
	INIT_DELAYED_WORK(&pzone->thermal_work, margin_thermal_work);
	g_margin_thermal_info.delayed_work = &pzone->thermal_work;
	if (param->tz_polling_delay != 0)
		mod_delayed_work(system_freezable_power_efficient_wq,
				 &pzone->thermal_work,
				 msecs_to_jiffies((unsigned int)param->tz_polling_delay));

	return ret;

#ifdef CONFIG_THERMAL_POWER_QUOTA
err_dkmd:
	dkmd_unregister_client(&margin_dkmd_notify);
#endif
err_attrs:
	thermal_zone_device_disable(pzone->thermal_dev);
err_enable:
	thermal_zone_device_unregister(pzone->thermal_dev);
err_register:
	devm_kfree(&pdev->dev, pzone);
err_pzone:
	devm_kfree(&pdev->dev, param);

	return ret;
}

static int margin_thermal_remove(struct platform_device *pdev)
{
	struct margin_thermal_zone *pzone = platform_get_drvdata(pdev);

	if (IS_ERR_OR_NULL(pzone))
		return 0;

	if (pzone->param)
		(void)memset_s(pzone->param, sizeof(*(pzone->param)), 0, sizeof(*(pzone->param)));
	devm_kfree(&pdev->dev, pzone->param);
	margin_thermal_reset_info();
#ifdef CONFIG_THERMAL_POWER_QUOTA
	dkmd_unregister_client(&margin_dkmd_notify);
#ifdef CONFIG_THERMAL_EMULATION
	margin_thermal_destroy_attrs(pzone->thermal_dev);
#endif
#endif
	thermal_zone_device_unregister(pzone->thermal_dev);
	cancel_delayed_work(&pzone->thermal_work);

	return 0;
}

#ifdef CONFIG_OF
static const struct of_device_id margin_thermal_match[] = {
	{ .compatible = "ithermal,margin_thermal" },
	{},
};
MODULE_DEVICE_TABLE(of, margin_thermal_match);
#endif

static int margin_dev_pm_suspend(struct device *dev)
{
	(void)dev;
	cancel_delayed_work(g_margin_thermal_info.delayed_work);

	return 0;
}

static int margin_dev_pm_resume(struct device *dev)
{
	(void)dev;
	mod_delayed_work(system_freezable_power_efficient_wq,
			 g_margin_thermal_info.delayed_work,
			 msecs_to_jiffies(g_margin_thermal_info.tz_polling_delay));

	return 0;
}

static const struct dev_pm_ops margin_dev_pm_ops = {
	.suspend = margin_dev_pm_suspend,
	.resume  = margin_dev_pm_resume,
};

static struct platform_driver margin_thermal_driver = {
	.driver = {
		.name = "margin_thermal",
		.of_match_table = of_match_ptr(margin_thermal_match),
		.pm = &margin_dev_pm_ops,
	},
	.probe = margin_thermal_probe,
	.remove = margin_thermal_remove,
};

module_platform_driver(margin_thermal_driver);

MODULE_DESCRIPTION("thermal margin thermal driver");
MODULE_LICENSE("GPL v2");

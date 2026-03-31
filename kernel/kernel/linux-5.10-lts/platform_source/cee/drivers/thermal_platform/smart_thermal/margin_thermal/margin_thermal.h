/* Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved. */
#ifndef __MARGIN_THERMAL__H_
#define __MARGIN_THERMAL__H_

#include <platform_include/cee/linux/lpm_thermal.h>

#define POWER_QUOTA_NUM		6
#define PERIPHERAL_POWER_NUM	6

struct margin_thermal_zone {
	struct thermal_zone_device *thermal_dev;
	struct delayed_work thermal_work;
	struct margin_thermal_params *param;
};

struct margin_thermal_params {
	int shell_polling_delay;
	int tz_polling_delay;
	int sample_count;
	int shell_sample_count;
	int thermal_pressure;
};

struct margin_thermal_run_info {
	int device_id;
	int peri_state;
	int target_shell_temp[POWER_QUOTA_NUM];
};

struct margin_thermal_info {
	int device_id;
	bool is_associated;
	int tz_num;
	const char *tz_name[CAPACITY_OF_ARRAY];
	struct thermal_zone_device *tz_dev[CAPACITY_OF_ARRAY];
	int ntc_temps[CAPACITY_OF_ARRAY];
	struct delayed_work *delayed_work;
	int tz_polling_delay;
};

struct margin_thermal_info *get_margin_thermal_info(void);
#ifdef CONFIG_THERMAL_POWER_QUOTA
bool margin_thermal_camera_is_on(void);
void margin_thermal_init_power_state(void);
bool margin_thermal_batt_is_discharging(void);
int margin_thermal_get_power_quota(u32 index, int *power_quota);
int margin_thermal_cal_power_quota(struct margin_thermal_params *param);
int margin_dkmd_notifier(struct notifier_block *nb, unsigned long action, void *data);
#endif
#if defined(CONFIG_THERMAL_POWER_QUOTA) && defined(CONFIG_THERMAL_EMULATION)
bool margin_thermal_is_dpm_debug_mode(void);
int margin_thermal_creat_attrs(struct thermal_zone_device *tz);
void margin_thermal_destroy_attrs(struct thermal_zone_device *tz);
int thermal_margin_set_target_temps(int *temps, unsigned long size);
int thermal_margin_get_target_temps(int *temps, unsigned long size);
#ifdef CONFIG_MARGIN_THERMAL_DEBUG
int thermal_margin_get_power_quotas(int *quotas, unsigned long size);
#endif
#endif

#endif /* __MARGIN_THERMAL__H_ */

/* Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved. */
#ifndef __OPT_IPA_THERMAL_H_
#define __OPT_IPA_THERMAL_H_

#define MAX_INTERVAL_NUM	5

struct optimal_ipa_info {
	bool is_read;
	int interval_num;
	int temp_interval[MAX_INTERVAL_NUM];
	int power_ratios[MAX_INTERVAL_NUM];
	int cdev_ratios[MAX_THERMAL_CLUSTER_NUM];
};

enum OPTIMAL_IPA_STATUS {
	OPT_IPA_NORMAL = 0,
	OPT_IPA_GAME,
	OPT_IPA_MAX,
};

extern struct optimal_ipa_info g_opt_ipa_soc_info;

void opt_ipa_parse_parameters(struct device_node *np);
int opt_ipa_creat_attrs(struct thermal_zone_device *tz);
void opt_ipa_destroy_attrs(struct thermal_zone_device *tz);

#endif /* __OPT_IPA_THERMAL_H_ */

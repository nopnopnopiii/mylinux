/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: hand cert
 * Author: Huawei OS Kernel Lab
 * Create: Create: Tue July 25 12:10:24 2025
 */

#ifndef ULIBS_CODESIGN_HMPLUGIN_H
#define ULIBS_CODESIGN_HMPLUGIN_H

#include <stdint.h>

#define CS_PLUGINID_LEN 18
#define CS_PLUGINID_NUM_MAX 10
#define CS_PLUGINID_BASE 10
#define CS_MAX_PLUGINID_LIST_LEN ((CS_PLUGINID_NUM_MAX * CS_PLUGINID_LEN) + (CS_PLUGINID_NUM_MAX - 1))

struct codesign_plugin_info {
	uint64_t plugin_list[CS_PLUGINID_NUM_MAX];
	uint32_t count;
};

struct fsverity_plugin_info {
	uint32_t count;
	uint64_t plugin_list[];
};
#endif
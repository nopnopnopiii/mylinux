/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: misc agent manager function definition
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

#ifndef MISC_AGENT_H
#define MISC_AGENT_H

#include "agent.h"

#define WIDEVINE_NV_WVLOCK_SIZE   68
#define MISC_CONTROL_TIME_STR_LEN 30

enum misc_cmd_type{
	SEC_NV_INFO,
	SEC_GET_TIME,
};

struct misc_control_type {
	enum misc_cmd_type cmd;
	int32_t ret;
	int32_t magic;
	union args2 {
		/* bootloader lock status in nv partition */
		struct {
			uint8_t bootloader_info[WIDEVINE_NV_WVLOCK_SIZE];
		} nvinfo;
		struct {
			uint32_t seconds;
			uint32_t millis;
			char time_str[MISC_CONTROL_TIME_STR_LEN];
		} get_time;
	} args;
};

int misc_agent_response(struct smc_event_data *event_data);

#endif

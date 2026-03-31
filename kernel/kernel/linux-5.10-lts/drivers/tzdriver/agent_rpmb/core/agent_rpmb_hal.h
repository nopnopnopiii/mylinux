/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2012-2022. All rights reserved.
 * Description: function declarment for rpmb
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
#ifndef AGENT_RPMB_HAL_H
#define AGENT_RPMB_HAL_H

#include "agent_vrpmb.h"
#include "agent_rpmb.h"

#ifdef CONFIG_TEE_LOG_EXCEPTION_SINGLE
void report_rpmb_timeout(const char *description);
#endif
#ifdef CONFIG_RPMB_AGENT
int rpmb_agent_register(void);
#else
static inline int rpmb_agent_register(void)
{
	return 0;
}
#endif

#define IOCTL_TIMEOUT_MILLISECOND 5
#define REPORT_IOCTL_TIMEOUT_MILLISECOND 100
#define NANOS_PER_MILLISECOND 1000000
#define MAX_DESCRIPTION_LEN   100
#define MAX_TIMESTAMP_LEN     20

#endif

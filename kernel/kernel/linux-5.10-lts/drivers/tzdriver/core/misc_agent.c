/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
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
#include "misc_agent.h"
#include <linux/timer.h>
#include <linux/time.h>
#include <linux/timekeeping.h>
#include <securec.h>
#include "cmdmonitor.h"

static void misc_get_time_work(struct misc_control_type *trans_control)
{
	struct timespec64 kreal_time = {0};
	struct tm tstruct = {0};
	int ret;

	ret = __getnstimeofday64(&kreal_time);
	if (ret != 0) {
		trans_control->ret                   = -1;
		trans_control->args.get_time.seconds = 0;
		trans_control->args.get_time.millis  = 0;
	} else {
		trans_control->ret                   = 0;
		trans_control->args.get_time.seconds = (uint32_t)kreal_time.tv_sec;
		trans_control->args.get_time.millis  = (uint32_t)(kreal_time.tv_nsec / MS_TO_NS);

		kreal_time.tv_sec -= (long)sys_tz.tz_minuteswest * 60;
		time64_to_tm(kreal_time.tv_sec, 0, &tstruct);
		/* year(from 1900) months(0~11) days hour min second */
		errno_t rc = snprintf_s(trans_control->args.get_time.time_str, sizeof(trans_control->args.get_time.time_str),
			sizeof(trans_control->args.get_time.time_str) - 1, "%04d-%02d-%02d %02d:%02d:%02d.%03d ",
			tstruct.tm_year + 1900, tstruct.tm_mon + 1, tstruct.tm_mday, tstruct.tm_hour,
			tstruct.tm_min, tstruct.tm_sec, trans_control->args.get_time.millis);
		if (rc == -1) {
			trans_control->ret = -1;
			tloge("snprintf_s error %d\n", rc);
		}
	}
}

int misc_agent_response(struct smc_event_data *event_data)
{
	struct misc_control_type *trans_control = NULL;

	if (event_data == NULL || event_data->agent_buff_kernel == NULL)
		return -EINVAL;

	trans_control = (struct misc_control_type *)event_data->agent_buff_kernel;
	switch (trans_control->cmd) {
	case SEC_GET_TIME:
		misc_get_time_work(trans_control);
		break;
	default:
		tloge("misc agent error cmd\n");
		break;
	}

	__asm__ volatile("isb");
	__asm__ volatile("dsb sy");
	trans_control->magic = AGENT_MISC_ID;
	event_data->ret_flag = 1;
	__asm__ volatile("isb");
	__asm__ volatile("dsb sy");
	cmd_monitor_set_agent_status(AGENT_REE_THREAD_WORK_DONE);
	return 0;
}

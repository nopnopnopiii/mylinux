/*
 * blow_cognition.c
 *
 * blow detection result notify lpc
 *
 * Copyright (c) 2024-2025 Huawei Technologies CO., Ltd.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */

#include <linux/string.h>
#include "audio_log.h"
#include "audio_common_msg.h"
#include "dsp_om.h"
#include "audio_cognition.h"

#define LIMIT_BLOW_ALGO_CNT 10  // DO NOT CHANGE

static unsigned short g_ls_sound_intensity[LIMIT_BLOW_ALGO_CNT + 1];
static unsigned short g_ls_sound_direction[LIMIT_BLOW_ALGO_CNT + 1];
static unsigned int g_ls_timestamp[LIMIT_BLOW_ALGO_CNT + 1];

static void blow_res_print(struct blow_cognition_res_msg *blow_res)
{
	static int log_cnt = 0;

	g_ls_sound_intensity[log_cnt] = blow_res->sound_intensity;
	g_ls_sound_direction[log_cnt] = blow_res->sound_direction;
	g_ls_timestamp[log_cnt] = blow_res->time_stamp_blow_res;

	if (log_cnt == LIMIT_BLOW_ALGO_CNT - 1) {
		logi("last %u blow sound intensity: %u, %u, %u, %u, %u, %u, %u, %u, %u, %u",
			LIMIT_BLOW_ALGO_CNT, g_ls_sound_intensity[0], g_ls_sound_intensity[1], g_ls_sound_intensity[2],
			g_ls_sound_intensity[3], g_ls_sound_intensity[4], g_ls_sound_intensity[5], g_ls_sound_intensity[6],
			g_ls_sound_intensity[7], g_ls_sound_intensity[8], g_ls_sound_intensity[9]);
		logi("last %u blow sound direction: %u, %u, %u, %u, %u, %u, %u, %u, %u, %u",
			LIMIT_BLOW_ALGO_CNT, g_ls_sound_direction[0], g_ls_sound_direction[1], g_ls_sound_direction[2],
			g_ls_sound_direction[3], g_ls_sound_direction[4], g_ls_sound_direction[5], g_ls_sound_direction[6],
			g_ls_sound_direction[7], g_ls_sound_direction[8], g_ls_sound_direction[9]);
		logi("last %u blow time stamp: %u, %u, %u, %u, %u, %u, %u, %u, %u, %u",
			LIMIT_BLOW_ALGO_CNT, g_ls_timestamp[0], g_ls_timestamp[1], g_ls_timestamp[2],
			g_ls_timestamp[3], g_ls_timestamp[4], g_ls_timestamp[5], g_ls_timestamp[6],
			g_ls_timestamp[7], g_ls_timestamp[8], g_ls_timestamp[9]);
		log_cnt = 0;
	} else {
		log_cnt++;
	}
}

void rcv_dsp_blow_cognition_msg(enum socdsp_om_work_id work_id, const uint8_t *data, uint32_t len)
{
	struct blow_cognition_res_msg *blow_res_data = NULL;

	if (!data || len != sizeof(*blow_res_data)) {
		loge("data is null or size is invaled, size: %u", len);
		return;
	}

	blow_res_data = (struct blow_cognition_res_msg *)data;

	blow_res_print(blow_res_data);
	audio_cognition_notify_data(BLOW_COGNITION, (char *)blow_res_data, sizeof(*blow_res_data));
}

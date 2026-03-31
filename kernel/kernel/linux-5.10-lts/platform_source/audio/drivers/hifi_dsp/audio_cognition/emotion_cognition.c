/*
 * emotion_cognition.c
 *
 * emotion cognition result notify lpc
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

#include "audio_log.h"
#include "audio_common_msg.h"
#include "dsp_om.h"
#include "audio_cognition.h"

static void emotion_res_print(struct emotion_cognition_res_msg *emotion_data)
{
	logi("emotion cognition result: tag: %u, score: %u", emotion_data->tag, emotion_data->score);
}

void rcv_dsp_emotion_cognition_msg(enum socdsp_om_work_id work_id, const uint8_t *data, uint32_t len)
{
	struct emotion_cognition_res_msg *emotion_res_data = NULL;

	if (!data || len != sizeof(*emotion_res_data)) {
		loge("data is null or size is invaled, size: %u", len);
		return;
	}

	emotion_res_data = (struct emotion_cognition_res_msg *)data;

	emotion_res_print(emotion_res_data);
	audio_cognition_notify_data(EMOTION_COGNITION, (char *)emotion_res_data, sizeof(*emotion_res_data));
}

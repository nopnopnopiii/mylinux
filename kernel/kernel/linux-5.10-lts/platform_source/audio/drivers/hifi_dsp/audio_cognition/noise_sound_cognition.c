/*
 * noise_sound_cognition.c
 *
 * noise sound cognition result notify lpc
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

static void noise_sound_res_print(struct noise_sound_cognition_res_msg *noise_sound_data)
{
	logi("noise sound cognition result %u", noise_sound_data->detect_result);
}

void rcv_dsp_noise_sound_cognition_msg(enum socdsp_om_work_id work_id, const uint8_t *data, uint32_t len)
{
	struct noise_sound_cognition_res_msg *noise_sound_res_data = NULL;

	if (!data || len != sizeof(*noise_sound_res_data)) {
		loge("data is null or size is invaled, size: %u", len);
		return;
	}

	noise_sound_res_data = (struct noise_sound_cognition_res_msg *)data;

	noise_sound_res_print(noise_sound_res_data);
	audio_cognition_notify_data(NOISE_SOUND_COGNITION, (char *)noise_sound_res_data, sizeof(*noise_sound_res_data));
}

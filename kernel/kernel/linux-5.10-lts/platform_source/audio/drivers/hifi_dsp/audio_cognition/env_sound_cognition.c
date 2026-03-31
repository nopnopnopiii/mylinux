/*
 * env_sound_cognition.c
 *
 * enviroment sound cognition result notify lpc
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

static void env_sound_res_print(struct env_sound_res_msg *env_sound_data)
{
	logi("environment sound cognition result %u", env_sound_data->match_env_snd_type);
}

void rcv_dsp_env_sound_cognition_msg(enum socdsp_om_work_id work_id, const uint8_t *data, uint32_t len)
{
	struct env_sound_res_msg *env_sound_res_data = NULL;

	if (!data || len != sizeof(*env_sound_res_data)) {
		loge("data is null or size is invaled, size: %u", len);
		return;
	}

	env_sound_res_data = (struct env_sound_res_msg *)data;

	env_sound_res_print(env_sound_res_data);
	audio_cognition_notify_data(ENV_SOUND_COGNITION, (char *)env_sound_res_data, sizeof(*env_sound_res_data));
	audio_cognition_dump_data();
}

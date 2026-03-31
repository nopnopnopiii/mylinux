/*
 * audio_cognition.h
 *
 * audio cognition result notify lpc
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

#ifndef AUDIO_COGNITION_H
#define AUDIO_COGNITION_H

#include <linux/types.h>
#include "audio_common_msg.h"

int audio_cogniotion_init(void);
void audio_cogniotion_deinit(void);
void audio_cognition_notify_data(enum audio_cognition_type type, char *data, unsigned int size);
#ifdef OM_UPLOAD_COGNITION_DATA
void audio_cognition_dump_data(void);
#else
static inline void audio_cognition_dump_data(void) {}
#endif
#ifdef BLOW_COGNITION_ENABLE
void rcv_dsp_blow_cognition_msg(enum socdsp_om_work_id work_id, const uint8_t *data, uint32_t len);
#endif

#ifdef ENV_SOUND_COGNITION_ENABLE
void rcv_dsp_env_sound_cognition_msg(enum socdsp_om_work_id work_id, const uint8_t *data, uint32_t len);
#endif

#ifdef EMOTION_COGNITION_ENABLE
void rcv_dsp_emotion_cognition_msg(enum socdsp_om_work_id work_id, const uint8_t *data, uint32_t len);
#endif

#ifdef NOISE_SOUND_COGNITION_ENABLE
void rcv_dsp_noise_sound_cognition_msg(enum socdsp_om_work_id work_id, const uint8_t *data, uint32_t len);
#endif

#ifdef ENV_NOISE_COGNITION_ENABLE
void rcv_dsp_env_noise_cognition_msg(enum socdsp_om_work_id work_id, const uint8_t *data, uint32_t len);
void rcv_dsp_abnormal_noise_msg(enum socdsp_om_work_id work_id, const uint8_t *data, uint32_t len);
#endif
#endif

/*
 * vcodec_vdec_lpp.h
 *
 * This is for vdec lpp memory management
 *
 * Copyright (c) 2025-2025 Huawei Technologies CO., Ltd.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 */

#ifndef VCODEC_VDEC_LPP_H
#define VCODEC_VDEC_LPP_H

bool is_lpp_vctrl_valid(uint32_t cmd_id);
int32_t vdec_map_lpp_memory(void);
void vdec_unmap_lpp_memory(void);

#endif

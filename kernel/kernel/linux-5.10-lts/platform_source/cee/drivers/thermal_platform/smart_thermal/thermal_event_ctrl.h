/*
 * thermal_event_ctrl.h
 *
 * header of thermal event ctrl
 *
 * Copyright (C) 2020-2025 Huawei Technologies Co., Ltd.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 and
 * only version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 */

#ifndef __THERMAL_EVENT_CTRL_H_
#define __THERMAL_EVENT_CTRL_H_

enum MARGIN_THERMAL_CAMERA_POS {
	MARGIN_THERMAL_CAMERA_FRONT = 0,
	MARGIN_THERMAL_CAMERA_BACK,
	MARGIN_THERMAL_CAMERA_POS_MAX,
};

enum MARGIN_THERMAL_CAMERA_STATE {
	MARGIN_THERMAL_CAMERA_OFF = 0,
	MARGIN_THERMAL_CAMERA_ON,
	MARGIN_THERMAL_CAMERA_STATE_MAX,
};

int thermal_get_event_id(unsigned int *event_id);
int thermal_ctrl_set_event_id(void __user *uarg);
int thermal_ctrl_set_camera_action(void __user *uarg);
int thermal_ctrl_get_camera_state(unsigned int camera_pos,
				  unsigned int *camera_state);

#endif /* __THERMAL_EVENT_CTRL_H_ */

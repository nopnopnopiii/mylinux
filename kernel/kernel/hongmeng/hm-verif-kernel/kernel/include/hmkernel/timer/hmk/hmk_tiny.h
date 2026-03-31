/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: hmk
 * Author: Huawei OS Kernel Lab
 * Create: Wed May  8 23:41:32 2024
 */
#ifndef HMKERNEL_TIMER_HMK_HMK_TINY_H
#define HMKERNEL_TIMER_HMK_HMK_TINY_H

#if !defined(CONFIG_TIMERKIT_LEVEL_TIMER)

#include <hmkernel/timerkit/timer_def.h>
#include <hmkernel/timer/timer.h>
#include <hmkernel/timer/alarm_timer.h>
#include <hmk/timer/time/timeunit.h>

#define hmk_timer_s				timer_s
#define hmk_alarm_timer_s			alarm_timer_s

#define HMK_TIMER_DEFINE_OPS(prefix, classname, field_type, field_name) \
	static inline \
	void prefix##_set_##field_name(classname *timer, field_type field_name) \
	{ \
		timer->field_name = (typeof(timer->field_name))field_name; \
	} \
	static inline \
	field_type prefix##_##field_name##_of(classname *timer) \
	{ \
		return (field_type)timer->field_name; \
	}

#define bool_t					bool

#endif
#endif

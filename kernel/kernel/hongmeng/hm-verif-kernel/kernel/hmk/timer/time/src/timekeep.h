/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: timekeep
 * Author: Huawei OS Kernel Lab
 * Create: Sun Apr  7 20:41:09 2024
 */
#ifndef HMK_TIMER_TIME___TIMEKEEP_H
#define HMK_TIMER_TIME___TIMEKEEP_H

#include "timekeep_def.h"
#include "timekeep_dev_rato.h"
#include "timekeep_dev_rtc.h"
#include "timekeep_time.h"

struct timekeep_s *timekeep_global_of(void);

__notnull
void timekeep_init(struct timekeep_s *tk);

__notnull
void timekeep_register_callback_refresh(
		struct timekeep_s *tk,
		hmk_timecallback_refresh_fn callback_refresh);

__notnull
void timekeep_register_callback_refresh_zone(
		struct timekeep_s *tk,
		hmk_timecallback_refresh_zone_fn callback_refresh_zone);

__notnull
void timekeep_register_callback_settime(
		struct timekeep_s *tk,
		hmk_timecallback_settime_fn callback_settime);

__notnull
void timekeep_register_callback_setzone(
		struct timekeep_s *tk,
		hmk_timecallback_setzone_fn callback_setzone);

__notnull
void timekeep_register_callback_suspend(
		struct timekeep_s *tk,
		hmk_timecallback_suspend_fn callback_suspend);

__notnull
void timekeep_register_callback_resume(
		struct timekeep_s *tk,
		hmk_timecallback_resume_fn callback_resume);

__notnull
void timekeep_start(struct timekeep_s *tk);

__notnull
void timekeep_refresh_by_rtc(struct timekeep_s *tk);

__notnull
void timekeep_refresh(struct timekeep_s *tk);

__notnull
void timekeep_suspend(struct timekeep_s *tk);

__notnull
void timekeep_resume(struct timekeep_s *tk);

__notnull
void timekeep_settime(struct timekeep_s *tk, struct hmk_timereal_offset_s offset);

__notnull
int timekeep_adjtime(struct timekeep_s *tk, hmk_s64_t adj_freq, hmk_s64_t adj_round);

__notnull
void timekeep_setzone(struct timekeep_s *tk, struct hmk_timezone_s zone);

static inline __notnull
struct hmk_timereal_s timekeep_last_settime_real(struct timekeep_s *tk)
{
	return tk->last_settime_real_unit;
}

#endif

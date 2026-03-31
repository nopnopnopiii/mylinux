/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: timekeep
 * Author: Huawei OS Kernel Lab
 * Create: Sun Apr  7 20:41:09 2024
 */
#ifndef HMK_TIMER_TIME___TIMEKEEP_DEV_RTC_H
#define HMK_TIMER_TIME___TIMEKEEP_DEV_RTC_H

#include "timekeep_def.h"

static inline __notnull
struct hmk_timedev_rtc_ops_s *timekeep_rtc_dev_ops_of(struct timekeep_s *tk)
{
	struct hmk_timedev_rtc_ops_s *ret = tk->dev.rtc_ops;
	return ret;
}

static inline __notnull
int timekeep_rtc_init2dev_state_nolock(struct timekeep_s *tk)
{
	struct hmk_timedev_rtc_ops_s *rtc_ops = timekeep_rtc_dev_ops_of(tk);
	int err = timekeep_dev_ops_nolock(rtc_ops, init2dev_state);
	return err;
}

static inline __notnull
int timekeep_rtc_init2dev_event_handler_nolock(
		struct timekeep_s *tk, hmk_timedev_rtc_event_handler_fn handler)
{
	struct hmk_timedev_rtc_ops_s *rtc_ops = timekeep_rtc_dev_ops_of(tk);
	int err = timekeep_dev_ops_nolock(rtc_ops, init2dev_event_handler, handler);
	return err;
}

static inline __notnull_nr(1)
int timekeep_rtc_time_read_nolock(struct timekeep_s *tk, struct hmk_timereal_s *rtc_unit_rp)
{
	struct hmk_timeunit_s rtc_unit = HMK_TIMEUNIT_MAX;
	struct hmk_timedev_rtc_ops_s *rtc_ops = timekeep_rtc_dev_ops_of(tk);
	int err = timekeep_dev_ops_nolock(rtc_ops, time_read, &rtc_unit);
	if (err == E_HM_OK) {
		if (rtc_unit_rp != NULL) {
			*rtc_unit_rp = hmk_timereal(rtc_unit);
		} else {
			err = E_HM_INVAL;
		}
	}
	return err;
}

static inline __notnull
int timekeep_rtc_time_set_nolock(struct timekeep_s *tk, struct hmk_timereal_s rtc_unit)
{
	struct hmk_timedev_rtc_ops_s *rtc_ops = timekeep_rtc_dev_ops_of(tk);
	int err = timekeep_dev_ops_nolock(rtc_ops, time_set, hmk_timereal_of(rtc_unit));
	return err;
}

static inline __notnull_nr(1)
int timekeep_rtc_event_read_nolock(struct timekeep_s *tk, struct hmk_timereal_s *rtc_unit_rp)
{
	struct hmk_timeunit_s rtc_unit = HMK_TIMEUNIT_MAX;
	struct hmk_timedev_rtc_ops_s *rtc_ops = timekeep_rtc_dev_ops_of(tk);
	int err = timekeep_dev_ops_nolock(rtc_ops, event_read, &rtc_unit);
	if (err == E_HM_OK) {
		if (rtc_unit_rp != NULL) {
			*rtc_unit_rp = hmk_timereal(rtc_unit);
		} else {
			err = E_HM_INVAL;
		}
	}
	return err;
}

static inline __notnull
int timekeep_rtc_event_set_nolock(struct timekeep_s *tk, struct hmk_timereal_s rtc_unit)
{
	struct hmk_timereal_s now = hmk_timereal(HMK_TIMEUNIT_MAX);
	int err = timekeep_rtc_time_read_nolock(tk, &now);
	if (err == E_HM_OK) {
		if (hmk_timereal_le(rtc_unit, now)) {
			err = E_HM_INVAL;
		} else {
			struct hmk_timedev_rtc_ops_s *rtc_ops = timekeep_rtc_dev_ops_of(tk);
			err = timekeep_dev_ops_nolock(rtc_ops, event_set, hmk_timereal_of(rtc_unit));
		}
	}
	return err;
}

static inline __notnull
int timekeep_rtc_event_cancel_nolock(struct timekeep_s *tk)
{
	struct hmk_timedev_rtc_ops_s *rtc_ops = timekeep_rtc_dev_ops_of(tk);
	int err = timekeep_dev_ops_nolock(rtc_ops, event_cancel);
	return err;
}

static inline __notnull
int timekeep_rtc_status_read_nolock(struct timekeep_s *tk, struct hmk_timedev_rtc_status_s *status_rp)
{
	struct hmk_timedev_rtc_ops_s *rtc_ops = timekeep_rtc_dev_ops_of(tk);
	int err = timekeep_dev_ops_nolock(rtc_ops, status_read, status_rp);
	return err;
}

static inline __notnull
int timekeep_rtc_event_enable_nolock(struct timekeep_s *tk)
{
	struct hmk_timedev_rtc_ops_s *rtc_ops = timekeep_rtc_dev_ops_of(tk);
	int err = timekeep_dev_ops_nolock(rtc_ops, event_enable);
	return err;
}

static inline __notnull
int timekeep_rtc_event_disable_nolock(struct timekeep_s *tk)
{
	struct hmk_timedev_rtc_ops_s *rtc_ops = timekeep_rtc_dev_ops_of(tk);
	int err = timekeep_dev_ops_nolock(rtc_ops, event_disable);
	return err;
}

#ifdef CONFIG_HISI_TIMERKIT_STR_TYPE
static inline __notnull
int timekeep_rtc_str_status_read_nolock(struct timekeep_s *tk)
{
	struct hmk_timedev_rtc_ops_s *rtc_ops = timekeep_rtc_dev_ops_of(tk);
	int err = timekeep_dev_ops_nolock(rtc_ops, str_status_read);
	return err;
}
#endif /* CONFIG_HISI_TIMERKIT_STR_TYPE */

__notnull
int timekeep_rtc_register(struct timekeep_s *tk, struct hmk_timedev_rtc_ops_s *rtc_ops);

#endif

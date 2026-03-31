/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: time dev
 * Author: Huawei OS Kernel Lab
 * Create: Wed Apr  3 14:35:04 2024
 */
#ifndef HMK_TIMER_TIME_TIMEDEV_H
#define HMK_TIMER_TIME_TIMEDEV_H

#include "timeunit.h"
#include "timehwcnt.h"

/* We distinguish between the driver of time-read/set and event-read/set using
 * different driver object */
struct hmk_timedev_rato_ops_s;
typedef int (*hmk_timedev_rato_event_handler_fn)(
		struct hmk_timedev_rato_ops_s *clkdevops,
		struct hmk_timehwcnt_s curr_rato_hwcnt,
		void *arg,
		void *preempt_info);

struct hmk_timedev_rato_ops_s {
	int (*init2dev_state)(struct hmk_timedev_rato_ops_s *clkdevops);
	int (*init2dev_event_handler)(
			struct hmk_timedev_rato_ops_s *clkdevops,
			hmk_timedev_rato_event_handler_fn handler,
			void *arg);

	int (*start)(const struct hmk_timedev_rato_ops_s *clkdevops);

	int (*freq_read)(const struct hmk_timedev_rato_ops_s *clkdevops, hmk_u32_t *freq_rp);
	int (*time_read)(const struct hmk_timedev_rato_ops_s *clkdevops, struct hmk_timehwcnt_s *clk_hwcnt_rp);
	int (*time_read_nobarrier)(const struct hmk_timedev_rato_ops_s *clkdevops, struct hmk_timehwcnt_s *clk_hwcnt_rp);
	int (*time_set)(const struct hmk_timedev_rato_ops_s *clkdevops, struct hmk_timehwcnt_s clk_hwcnt);

	int (*event_read)(const struct hmk_timedev_rato_ops_s *clkdevops, struct hmk_timehwcnt_s *clk_hwcnt_rp);
	int (*event_set)(const struct hmk_timedev_rato_ops_s *clkdevops, struct hmk_timehwcnt_s clk_hwcnt);
	int (*event_cancel)(const struct hmk_timedev_rato_ops_s *clkdevops);

	int (*suspend)(const struct hmk_timedev_rato_ops_s *clkdevops);
	int (*resume)(const struct hmk_timedev_rato_ops_s *clkdevops);
	void (*dump)(const struct hmk_timedev_rato_ops_s *rato_pops);
};

struct hmk_timedev_rtc_status_s {
	unsigned int enable;
	unsigned int pending;
};

typedef int (*hmk_timedev_rtc_event_handler_fn)(void *preempt_info);
struct hmk_timedev_rtc_ops_s {
	int (*init2dev_state)(void);
	int (*init2dev_event_handler)(hmk_timedev_rtc_event_handler_fn handler);

	int (*time_read)(struct hmk_timeunit_s *rtc_unit_rp);
	int (*time_set)(struct hmk_timeunit_s rtc_unit);

	int (*status_read)(struct hmk_timedev_rtc_status_s *status_rp);

	int (*event_read)(struct hmk_timeunit_s *rtc_unit_rp);
	int (*event_set)(struct hmk_timeunit_s rtc_unit);
	int (*event_cancel)(void);

	int (*event_enable)(void);
	int (*event_disable)(void);
#ifdef CONFIG_HISI_TIMERKIT_STR_TYPE
	int (*str_status_read)(void);
#endif /* CONFIG_HISI_TIMERKIT_STR_TYPE */
};

#define HMK_TIMEDEV_RTC_NAME_LEN		20
struct hmk_timedev_rtc_s {
	char name[HMK_TIMEDEV_RTC_NAME_LEN];
	struct hmk_timedev_rtc_ops_s *ops;
};

#endif

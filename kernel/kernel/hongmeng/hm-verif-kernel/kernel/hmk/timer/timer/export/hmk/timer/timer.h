/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: base timer
 * Author: Huawei OS Kernel Lab
 * Create: Fri Mar 22 21:24:40 2024
 */
#ifndef HMK_TIMER_TIMER_H
#define HMK_TIMER_TIMER_H

#include "timer/alarm_timer.h"
#include "timer/generic_timer.h"
#include "timer/interval_timer.h"
#include "timer/timer.h"
#include "timer/timerctnr.h"

int hmk_timer_init(void);

struct hmk_timer_s *hmk_timer_create(
		hmk_timer_handler_fn handler,
		enum hmk_timer_usage_e usage,
		int lsys_clkid,
		enum hmk_timeunit_clockid_e clkid,
		int flags,
		struct hmk_timer_s *memory);

struct hmk_timer_s *hmk_timer_create_hwcnt(
		hmk_timer_handler_hwcnt_fn handler_hwcnt,
		int type,
		int lsys_clkid,
		enum hmk_timeunit_clockid_e clkid,
		int flags,
		struct hmk_timer_s *memory);

void hmk_timer_destroy(struct hmk_timer_s *timer);


int hmk_timer_attach(
		struct hmk_timer_s *timer,
		struct hmk_timeunit_s expire_unit,
		struct hmk_timeunit_s slack_unit);

int hmk_timer_attach_relative(
		struct hmk_timer_s *timer,
		struct hmk_timeunit_s expire_unit);

int hmk_timer_attach_nolock(
		struct hmk_timer_s *timer,
		struct hmk_timeunit_s expire_unit,
		struct hmk_timeunit_s slack_unit);

int hmk_timer_try_detach(
		struct hmk_timer_s *timer);

int hmk_timer_detach(
		struct hmk_timer_s *timer);

int hmk_timer_migrate(
		unsigned int dst_cpuid,
		struct hmk_timer_s *timer);

int hmk_timer_migrate_all(
		unsigned int dst_cpuid,
		unsigned int src_cpuid);

/* Handle unihb in ipi */
void hmk_timer_handle_unihb(void);

void hmk_timer_unihb_check_and_notify(
		unsigned int current_cpuid,
		struct hmk_timemono_s curr_mono_unit);

/* Handle timer interrupt */
int hmk_timer_handle_interrupt(struct hmk_timehwcnt_s curr_rato_hwcnt);

int hmk_alarm_timer_init(void);

struct hmk_alarm_timer_s *hmk_alarm_timer_create(
		hmk_timer_handler_fn handler,
		enum hmk_timer_usage_e usage,
		int lsys_clkid,
		enum hmk_timeunit_clockid_e clkid,
		int flags,
		struct hmk_alarm_timer_s *alarm_memory);

struct hmk_alarm_timer_s *hmk_alarm_timer_create_hwcnt(
		hmk_timer_handler_hwcnt_fn handler_hwcnt,
		int type,
		int lsys_clkid,
		enum hmk_timeunit_clockid_e clkid,
		int flags,
		struct hmk_alarm_timer_s *alarm_memory);

void hmk_alarm_timer_destroy(struct hmk_alarm_timer_s *alarm_timer);

int hmk_alarm_timer_init(void);

int hmk_alarm_timer_attach(
		struct hmk_alarm_timer_s *alarm_timer,
		struct hmk_timeunit_s expire_unit);

int hmk_alarm_timer_try_detach(
		struct hmk_alarm_timer_s *alarm_timer);

int hmk_alarm_timer_detach(
		struct hmk_alarm_timer_s *alarm_timer);

struct hmk_alarm_timer_s *hmk_alarm_timer_first(
		struct hmk_timereal_s *expire_real_unit_rp);

int hmk_alarm_timer_suspend(
		struct hmk_timeunit_s min_interval_to_last,
		struct hmk_timeunit_s min_interval_to_next);

int hmk_alarm_timer_resume(void);

struct hmk_generic_timer_s *hmk_generic_timer_create(
		hmk_timer_handler_fn handler,
		enum hmk_timer_usage_e usage,
		int lsys_clkid,
		struct hmk_generic_timer_s *memory);

void hmk_generic_timer_destroy(
		struct hmk_generic_timer_s *generic_timer);

int hmk_generic_timer_attach_directly(
		struct hmk_generic_timer_s *generic_timer,
		struct hmk_timeunit_s clk_unit,
		struct hmk_timeunit_s slack_unit);

int hmk_generic_timer_attach(
		struct hmk_generic_timer_s *generic_timer,
		int lsys_flags,
		struct hmk_timeunit_s expire_unit,
		struct hmk_timeunit_s slack_unit);

int hmk_generic_timer_try_detach(
		struct hmk_generic_timer_s *generic_timer);

int hmk_generic_timer_detach(
		struct hmk_generic_timer_s *generic_timer);

int hmk_interval_timer_create(
		struct hmk_interval_timer_s *interval_timer,
		hmk_interval_timer_callback_expire_fn callback_expire,
		hmk_interval_timer_callback_start_fn callback_start,
		hmk_interval_timer_callback_cancel_fn callback_cancel,
		enum hmk_timer_usage_e usage,
		int lsys_clkid);

int hmk_interval_timer_destroy(
		struct hmk_interval_timer_s *interval_timer);

int hmk_interval_timer_start(
		struct hmk_interval_timer_s *interval_timer,
		int lsys_flags,
		struct hmk_timeunit_s first_expire_unit,
		struct hmk_timeunit_s first_slack_unit,
		struct hmk_timeunit_s interval_unit);

int hmk_interval_timer_try_cancel(
		struct hmk_interval_timer_s *interval_timer,
		struct hmk_timeunit_s *remain_rp,
		struct hmk_timeunit_s *interval_rp);

int hmk_interval_timer_remain(
		struct hmk_interval_timer_s *interval_timer,
		struct hmk_timeunit_s *remain_rp,
		struct hmk_timeunit_s *interval_rp);

hmk_u64_t hmk_interval_timer_overrun_count(
		struct hmk_interval_timer_s *interval_timer);

void hmk_timer_reprogram_percpu(void);

int hmk_timer_reprogram_all(void);

struct hmk_timeunit_s hmk_timer_rbt_first_timeout(unsigned int cpuid);

struct hmk_timeunit_s hmk_timer_rbt_next_timeout(unsigned int cpuid);

int hmk_timer_recent_timeout(unsigned int cpuid, u64 *first_timeout, u64 *next_timeout);
#endif

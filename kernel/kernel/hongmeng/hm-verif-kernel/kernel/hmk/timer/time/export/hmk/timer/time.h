/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2024. All rights reserved.
 * Description: Definition of time unit
 * Author: Huawei OS Kernel Lab
 * Create: Mon Mar 18 14:04:30 2024
 */

#ifndef HMK_TIMER_TIME_H
#define HMK_TIMER_TIME_H

#include "time/timezone.h"
#include "time/timeunit.h"
#include "time/timehwcnt.h"
#include "time/timedev.h"
#include "time/timecallback.h"
#include "time/timeread.h"

int hmk_time_rato_global_start_nolock(void);

u32 hmk_time_rato_freq_read_nolock(void);

struct hmk_timehwcnt_s hmk_time_rato_time_read_nolock(void);

__notnull_nr(2)
int hmk_time_rato_percpu_init2dev_event_handler_nolock(
		unsigned int cpuid, hmk_timedev_rato_event_handler_fn handler, void *arg);

int hmk_time_rato_percpu_start_nolock(unsigned int cpuid);

u32 hmk_time_rato_percpu_freq_read_nolock(unsigned int cpuid);

struct hmk_timehwcnt_s hmk_time_rato_percpu_time_read_nolock(unsigned int cpuid);

int hmk_time_rato_percpu_event_set_nolock(unsigned int cpuid, struct hmk_timehwcnt_s hwcnt);

int hmk_time_rato_percpu_event_cancel_nolock(unsigned int cpuid);

int hmk_time_rato_percpu_suspend_nolock(unsigned int cpuid);

int hmk_time_rato_percpu_resume_nolock(unsigned int cpuid);

int hmk_time_rtc_exist(void);

int hmk_time_rtc_init2dev_event_handler_nolock(hmk_timedev_rtc_event_handler_fn handler);

int hmk_time_rtc_time_read_nolock(struct hmk_timereal_s *real_unit_rp);

int hmk_time_rtc_time_set_nolock(struct hmk_timereal_s rtc_unit);

int hmk_time_rtc_event_read_nolock(struct hmk_timereal_s *real_unit_rp);

int hmk_time_rtc_event_set_nolock(struct hmk_timereal_s rtc_unit);

int hmk_time_rtc_event_cancel_nolock(void);

int hmk_time_rtc_status_read_nolock(struct hmk_timedev_rtc_status_s *status_rp);

int hmk_time_rtc_event_enable_nolock(void);

int hmk_time_rtc_event_disable_nolock(void);

#ifdef CONFIG_HISI_TIMERKIT_STR_TYPE
int hmk_time_rtc_str_status_read_nolock(void);
#endif /* CONFIG_HISI_TIMERKIT_STR_TYPE */

void hmk_time_init(void);

void hmk_time_register_callback_refresh(
		hmk_timecallback_refresh_fn callback_refresh);

void hmk_time_register_callback_refresh_zone(
		hmk_timecallback_refresh_zone_fn callback_refresh_zone);

void hmk_time_register_callback_settime(
		hmk_timecallback_settime_fn callback_settime);

void hmk_time_register_callback_setzone(
		hmk_timecallback_setzone_fn callback_setzone);

void hmk_time_register_callback_suspend(
		hmk_timecallback_suspend_fn callback_suspend);

void hmk_time_register_callback_resume(
		hmk_timecallback_resume_fn callback_resume);

void hmk_time_rato_global_register(struct hmk_timedev_rato_ops_s *rato_ops);

void hmk_time_rato_percpu_register(struct hmk_timedev_rato_ops_s *rato_ops, unsigned int cpuid);

int hmk_time_rtc_register(struct hmk_timedev_rtc_ops_s *rtc_ops);

struct hmk_timeunit_s hmk_time_hwcnt_to_unit(struct hmk_timehwcnt_s hwcnt);

struct hmk_timehwcnt_s hmk_time_unit_to_hwcnt(struct hmk_timeunit_s unit);

struct hmk_timemono_s hmk_time_rato_to_mono_nolock(struct hmk_timehwcnt_s rato_hwcnt);

struct hmk_timemono_s hmk_time_rato_to_mono(struct hmk_timehwcnt_s rato_hwcnt);

struct hmk_timehwcnt_s hmk_time_mono_to_rato(struct hmk_timemono_s mono_unit);

struct hmk_timereal_s hmk_time_mono_to_real_nolock(struct hmk_timemono_s mono_unit);

struct hmk_timereal_s hmk_time_mono_to_real(struct hmk_timemono_s mono_unit);

struct hmk_timemono_s hmk_time_real_to_mono(struct hmk_timereal_s real_unit);

struct hmk_timeboot_s hmk_time_mono_to_boot_nolock(struct hmk_timemono_s mono_unit);

struct hmk_timeboot_s hmk_time_mono_to_boot(struct hmk_timemono_s mono_unit);

struct hmk_timemono_s hmk_time_boot_to_mono(struct hmk_timeboot_s boot_unit);

struct hmk_timemono_s hmk_time_clockid_to_mono(enum hmk_timeunit_clockid_e clockid, struct hmk_timeunit_s clockid_unit);

struct hmk_timeunit_s hmk_time_mono_to_clockid(enum hmk_timeunit_clockid_e clockid, struct hmk_timemono_s mono_unit);

struct hmk_timereal_s hmk_time_clockid_to_real(enum hmk_timeunit_clockid_e clockid, struct hmk_timeunit_s clockid_unit);

struct hmk_timemono_s hmk_time_mono_read_nolock(void);

struct hmk_timemono_s hmk_time_mono_read_nobarrier_nolock(void);

struct hmk_timereal_s hmk_time_real_read_nolock(void);

struct hmk_timeboot_s hmk_time_boot_read_nolock(void);

hmk_u64_t hmk_time_mono_unitcnt_read_nolock(void);

hmk_u64_t hmk_time_mono_unitcnt_read_nobarrier_nolock(void);

struct hmk_timemono_s hmk_time_mono_read(void);

struct hmk_timemono_s hmk_time_mono_read_nobarrier(void);

struct hmk_timereal_s hmk_time_real_read(void);

struct hmk_timeboot_s hmk_time_boot_read(void);

struct hmk_timemono_s hmk_time_mono_coarse_read_nolock(void);

struct hmk_timemono_s hmk_time_mono_nobarrier_read_nolock(void);

struct hmk_timereal_s hmk_time_real_coarse_read_nolock(void);

struct hmk_timeboot_s hmk_time_boot_coarse_read_nolock(void);

struct hmk_timehwcnt_s hmk_time_rato_coarse_read(void);

struct hmk_timemono_s hmk_time_mono_coarse_read(void);

struct hmk_timereal_s hmk_time_real_coarse_read(void);

struct hmk_timeboot_s hmk_time_boot_coarse_read(void);

__notnull
int hmk_time_clock_gettime(int lsys_clkid, struct hmk_timeunit_s *unit_rp);

__notnull
int hmk_time_gettimeofday(struct hmk_timereal_s *real_unit_rp, struct hmk_timezone_s *zone_rp);

struct hmk_timeunit_s hmk_time_clockid_read(enum hmk_timeunit_clockid_e clockid);

void hmk_time_start(void);

void hmk_time_refresh_by_rtc(void);

void hmk_time_refresh(void);

void hmk_time_suspend(void);

void hmk_time_resume(void);

void hmk_time_settime(struct hmk_timereal_offset_s offset);

int hmk_time_adjtime(hmk_s64_t adj_freq, hmk_s64_t adj_round);

void hmk_time_setzone(struct hmk_timezone_s zone);

struct hmk_timereal_s hmk_time_last_settime_real(void);

#endif

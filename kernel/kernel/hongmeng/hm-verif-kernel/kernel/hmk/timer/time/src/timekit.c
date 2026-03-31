/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: time kit
 * Author: Huawei OS Kernel Lab
 * Create: Sun Apr 14 13:00:09 2024
 */

#include <hmk/log.h>
#include <hmk/timer/time.h>

#include "timekeep.h"

__lltexport
struct timekeep_s timekeep_global_data = {};

struct timekeep_s *timekeep_global_of(void)
{
	return &timekeep_global_data;
}

int hmk_time_rato_global_start_nolock(void)
{
	return timekeep_rato_global_start_nolock(timekeep_global_of());
}

u32 hmk_time_rato_freq_read_nolock(void)
{
	u32 freq = timekeep_rato_freq_read_nolock(timekeep_global_of());
	BUG_ON(freq == 0);
	return freq;
}

struct hmk_timehwcnt_s hmk_time_rato_time_read_nolock(void)
{
	return timekeep_rato_time_read_nolock(timekeep_global_of());
}

int hmk_time_rato_percpu_init2dev_event_handler_nolock(
		unsigned int cpuid, hmk_timedev_rato_event_handler_fn handler, void *arg)
{
	return timekeep_rato_percpu_init2dev_event_handler_nolock(timekeep_global_of(), cpuid, handler, arg);
}

int hmk_time_rato_percpu_start_nolock(unsigned int cpuid)
{
	return timekeep_rato_percpu_start_nolock(timekeep_global_of(), cpuid);
}

u32 hmk_time_rato_percpu_freq_read_nolock(unsigned int cpuid)
{
	return timekeep_rato_percpu_freq_read_nolock(timekeep_global_of(), cpuid);
}

struct hmk_timehwcnt_s hmk_time_rato_percpu_time_read_nolock(unsigned int cpuid)
{
	return timekeep_rato_percpu_time_read_nolock(timekeep_global_of(), cpuid);
}

int hmk_time_rato_percpu_event_set_nolock(unsigned int cpuid, struct hmk_timehwcnt_s hwcnt)
{
	return timekeep_rato_percpu_event_set_nolock(timekeep_global_of(), cpuid, hwcnt);
}

int hmk_time_rato_percpu_event_cancel_nolock(unsigned int cpuid)
{
	return timekeep_rato_percpu_event_cancel_nolock(timekeep_global_of(), cpuid);
}

int hmk_time_rato_percpu_suspend_nolock(unsigned int cpuid)
{
	return timekeep_rato_percpu_suspend_nolock(timekeep_global_of(), cpuid);
}

int hmk_time_rato_percpu_resume_nolock(unsigned int cpuid)
{
	return timekeep_rato_percpu_resume_nolock(timekeep_global_of(), cpuid);
}

int hmk_time_rtc_exist(void)
{
	return timekeep_rtc_dev_ops_of(timekeep_global_of()) != NULL;
}

int hmk_time_rtc_init2dev_event_handler_nolock(hmk_timedev_rtc_event_handler_fn handler)
{
	return timekeep_rtc_init2dev_event_handler_nolock(timekeep_global_of(), handler);
}

int hmk_time_rtc_time_read_nolock(struct hmk_timereal_s *real_unit_rp)
{
	return timekeep_rtc_time_read_nolock(timekeep_global_of(), real_unit_rp);
}

int hmk_time_rtc_time_set_nolock(struct hmk_timereal_s rtc_unit)
{
	return timekeep_rtc_time_set_nolock(timekeep_global_of(), rtc_unit);
}

int hmk_time_rtc_event_read_nolock(struct hmk_timereal_s *real_unit_rp)
{
	return timekeep_rtc_event_read_nolock(timekeep_global_of(), real_unit_rp);
}

int hmk_time_rtc_event_set_nolock(struct hmk_timereal_s rtc_unit)
{
	return timekeep_rtc_event_set_nolock(timekeep_global_of(), rtc_unit);
}

int hmk_time_rtc_event_cancel_nolock(void)
{
	return timekeep_rtc_event_cancel_nolock(timekeep_global_of());
}

int hmk_time_rtc_status_read_nolock(struct hmk_timedev_rtc_status_s *status_rp)
{
	return timekeep_rtc_status_read_nolock(timekeep_global_of(), status_rp);
}

int hmk_time_rtc_event_enable_nolock(void)
{
	return timekeep_rtc_event_enable_nolock(timekeep_global_of());
}

int hmk_time_rtc_event_disable_nolock(void)
{
	return timekeep_rtc_event_disable_nolock(timekeep_global_of());
}

#ifdef CONFIG_HISI_TIMERKIT_STR_TYPE
int hmk_time_rtc_str_status_read_nolock(void)
{
	return timekeep_rtc_str_status_read_nolock(timekeep_global_of());
}
#endif /* CONFIG_HISI_TIMERKIT_STR_TYPE */

void hmk_time_init(void)
{
	return timekeep_init(timekeep_global_of());
}

void hmk_time_register_callback_refresh(
		hmk_timecallback_refresh_fn callback_refresh)
{
	return timekeep_register_callback_refresh(timekeep_global_of(), callback_refresh);
}

void hmk_time_register_callback_refresh_zone(
		hmk_timecallback_refresh_zone_fn callback_refresh_zone)
{
	return timekeep_register_callback_refresh_zone(timekeep_global_of(), callback_refresh_zone);
}

void hmk_time_register_callback_settime(
		hmk_timecallback_settime_fn callback_settime)
{
	return timekeep_register_callback_settime(timekeep_global_of(), callback_settime);
}

void hmk_time_register_callback_setzone(
		hmk_timecallback_setzone_fn callback_setzone)
{
	return timekeep_register_callback_setzone(timekeep_global_of(), callback_setzone);
}

void hmk_time_register_callback_suspend(
		hmk_timecallback_suspend_fn callback_suspend)
{
	return timekeep_register_callback_suspend(timekeep_global_of(), callback_suspend);
}

void hmk_time_register_callback_resume(
		hmk_timecallback_resume_fn callback_resume)
{
	return timekeep_register_callback_resume(timekeep_global_of(), callback_resume);
}

void hmk_time_rato_global_register(struct hmk_timedev_rato_ops_s *rato_ops)
{
	timekeep_rato_global_register(
			timekeep_global_of(), rato_ops);
	timekeep_rato_global_init2dev_state_nolock(
			timekeep_global_of());
}

void hmk_time_rato_percpu_register(struct hmk_timedev_rato_ops_s *rato_ops, unsigned int cpuid)
{
	timekeep_rato_percpu_register(
			timekeep_global_of(), rato_ops, cpuid);
	timekeep_rato_percpu_init2dev_state_nolock(
			timekeep_global_of(), cpuid);
}

int hmk_time_rtc_register(struct hmk_timedev_rtc_ops_s *rtc_ops)
{
	int err = E_HM_OK;
	err = timekeep_rtc_register(timekeep_global_of(), rtc_ops);
	if (err == E_HM_OK) {
		timekeep_rtc_init2dev_state_nolock(timekeep_global_of());
	}
	return err;
}

struct hmk_timeunit_s hmk_time_hwcnt_to_unit(struct hmk_timehwcnt_s hwcnt)
{
	return timekeep_hwcnt_to_unit(timekeep_global_of(), hwcnt);
}

struct hmk_timehwcnt_s hmk_time_unit_to_hwcnt(struct hmk_timeunit_s unit)
{
	return timekeep_unit_to_hwcnt(timekeep_global_of(), unit);
}

struct hmk_timemono_s hmk_time_rato_to_mono_nolock(struct hmk_timehwcnt_s rato_hwcnt)
{
	return timekeep_rato_to_mono_nolock(timekeep_global_of(), rato_hwcnt);
}

struct hmk_timemono_s hmk_time_rato_to_mono(struct hmk_timehwcnt_s rato_hwcnt)
{
	return timekeep_rato_to_mono(timekeep_global_of(), rato_hwcnt);
}

struct hmk_timehwcnt_s hmk_time_mono_to_rato(struct hmk_timemono_s mono_unit)
{
	return timekeep_mono_to_rato(timekeep_global_of(), mono_unit);
}

struct hmk_timereal_s hmk_time_mono_to_real_nolock(struct hmk_timemono_s mono_unit)
{
	return timekeep_mono_to_real_nolock(timekeep_global_of(), mono_unit);
}

struct hmk_timereal_s hmk_time_mono_to_real(struct hmk_timemono_s mono_unit)
{
	return timekeep_mono_to_real(timekeep_global_of(), mono_unit);
}

struct hmk_timemono_s hmk_time_real_to_mono(struct hmk_timereal_s real_unit)
{
	return timekeep_real_to_mono(timekeep_global_of(), real_unit);
}

struct hmk_timeboot_s hmk_time_mono_to_boot_nolock(struct hmk_timemono_s mono_unit)
{
	return timekeep_mono_to_boot_nolock(timekeep_global_of(), mono_unit);
}

struct hmk_timeboot_s hmk_time_mono_to_boot(struct hmk_timemono_s mono_unit)
{
	return timekeep_mono_to_boot(timekeep_global_of(), mono_unit);
}

struct hmk_timemono_s hmk_time_boot_to_mono(struct hmk_timeboot_s boot_unit)
{
	return timekeep_boot_to_mono(timekeep_global_of(), boot_unit);
}

struct hmk_timemono_s hmk_time_clockid_to_mono(enum hmk_timeunit_clockid_e clockid, struct hmk_timeunit_s clockid_unit)
{
	return timekeep_clockid_to_mono(timekeep_global_of(), clockid, clockid_unit);
}

struct hmk_timeunit_s hmk_time_mono_to_clockid(enum hmk_timeunit_clockid_e clockid, struct hmk_timemono_s mono_unit)
{
	return timekeep_mono_to_clockid(timekeep_global_of(), clockid, mono_unit);
}

struct hmk_timereal_s hmk_time_clockid_to_real(enum hmk_timeunit_clockid_e clockid, struct hmk_timeunit_s clockid_unit)
{
	return timekeep_clockid_to_real(timekeep_global_of(), clockid, clockid_unit);
}

struct hmk_timemono_s hmk_time_mono_read_nolock(void)
{
	return timekeep_mono_read_nolock(timekeep_global_of());
}

struct hmk_timemono_s hmk_time_mono_read_nobarrier_nolock(void)
{
	return timekeep_mono_read_nobarrier_nolock(timekeep_global_of());
}

struct hmk_timereal_s hmk_time_real_read_nolock(void)
{
	return timekeep_real_read_nolock(timekeep_global_of());
}

struct hmk_timeboot_s hmk_time_boot_read_nolock(void)
{
	return timekeep_boot_read_nolock(timekeep_global_of());
}

hmk_u64_t hmk_time_mono_unitcnt_read_nolock(void)
{
	return timekeep_mono_unitcnt_read_nolock(timekeep_global_of());
}

hmk_u64_t hmk_time_mono_unitcnt_read_nobarrier_nolock(void)
{
	return timekeep_mono_unitcnt_read_nobarrier_nolock(timekeep_global_of());
}

struct hmk_timemono_s hmk_time_mono_read(void)
{
	return timekeep_mono_read(timekeep_global_of());
}

struct hmk_timemono_s hmk_time_mono_read_nobarrier(void)
{
	return timekeep_mono_read_nobarrier(timekeep_global_of());
}

struct hmk_timereal_s hmk_time_real_read(void)
{
	return timekeep_real_read(timekeep_global_of());
}

struct hmk_timeboot_s hmk_time_boot_read(void)
{
	return timekeep_boot_read(timekeep_global_of());
}

struct hmk_timehwcnt_s hmk_time_rato_coarse_read(void)
{
	return timekeep_rato_coarse_read(timekeep_global_of());
}

struct hmk_timemono_s hmk_time_mono_coarse_read_nolock(void)
{
	return timekeep_mono_coarse_read_nolock(timekeep_global_of());
}

struct hmk_timereal_s hmk_time_real_coarse_read_nolock(void)
{
	return timekeep_real_coarse_read_nolock(timekeep_global_of());
}

struct hmk_timeboot_s hmk_time_boot_coarse_read_nolock(void)
{
	return timekeep_boot_coarse_read_nolock(timekeep_global_of());
}

struct hmk_timemono_s hmk_time_mono_coarse_read(void)
{
	return timekeep_mono_coarse_read(timekeep_global_of());
}

struct hmk_timereal_s hmk_time_real_coarse_read(void)
{
	return timekeep_real_coarse_read(timekeep_global_of());
}

struct hmk_timeboot_s hmk_time_boot_coarse_read(void)
{
	return timekeep_boot_coarse_read(timekeep_global_of());
}

int hmk_time_clock_gettime(int lsys_clkid, struct hmk_timeunit_s *unit_rp)
{
	int err = timekeep_clock_gettime(timekeep_global_of(), lsys_clkid, unit_rp);
	return err;
}

int hmk_time_gettimeofday(struct hmk_timereal_s *real_unit_rp, struct hmk_timezone_s *zone_rp)
{
	int err = timekeep_gettimeofday(timekeep_global_of(), real_unit_rp, zone_rp);
	return err;
}

struct hmk_timeunit_s hmk_time_clockid_read(enum hmk_timeunit_clockid_e clockid)
{
	return timekeep_clockid_read(timekeep_global_of(), clockid);
}

void hmk_time_start(void)
{
	return timekeep_start(timekeep_global_of());
}

void hmk_time_refresh_by_rtc(void)
{
	return timekeep_refresh_by_rtc(timekeep_global_of());
}

void hmk_time_refresh(void)
{
	return timekeep_refresh(timekeep_global_of());
}

void hmk_time_suspend(void)
{
	return timekeep_suspend(timekeep_global_of());
}

void hmk_time_resume(void)
{
	return timekeep_resume(timekeep_global_of());
}

void hmk_time_settime(struct hmk_timereal_offset_s offset)
{
	struct hmk_timereal_s curr_real_unit = hmk_time_real_read();
	hmk_time_log1("timer.settime", "pre", curr_real_unit);
	timekeep_settime(timekeep_global_of(), offset);
	curr_real_unit = hmk_time_real_read();
	hmk_time_log1("timer.settime", "post", curr_real_unit);
	return;
}

int hmk_time_adjtime(hmk_s64_t adj_freq, hmk_s64_t adj_round)
{
	return timekeep_adjtime(timekeep_global_of(), adj_freq, adj_round);
}

void hmk_time_setzone(struct hmk_timezone_s zone)
{
	return timekeep_setzone(timekeep_global_of(), zone);
}

struct hmk_timereal_s hmk_time_last_settime_real(void)
{
	return timekeep_last_settime_real(timekeep_global_of());
}

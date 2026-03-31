/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: legacy wrapper timer
 * Author: Huawei OS Kernel Lab
 * Create: Fri Apr 26 15:35:41 2024
 */
#include "../../time/src/timekeep.h"
#if defined(CONFIG_TIMERKIT_LEVEL_TIMER)
#include "../../timer/src/timerqueue.h"
#endif
#include <hmasm/drivers/arch_timer.h>

#include <lib/div.h>
#include <hmkernel/rtc.h>
#include <hmkernel/tcb.h>
#include <hmkernel/klocks.h>
#include <hmkernel/module.h>
#include <hmkernel/syscall.h>
#include <hmkernel/mm/udata.h>
#include <hmkernel/timer/time.h>
#include <hmkernel/timer/timer.h>
#include <hmkernel/timer/vtimer.h>
#include <hmkernel/timer/vtimekeep.h>
#include <hmkernel/timer/timer_usage.h>
#include <hmkernel/timer/vtimedev.h>
#include <mapi/hmkernel/rtc.h>
#include <mapi/hmkernel/timer/vtimer.h>
#include <hmkernel/trace/events/trace_list.h>
#include <hmkernel/capability/cap_permission.h>
#include <hmk/log.h>

#include <hmk/timer/timerctl.h>

struct tcb_s *sys_clock_gettime(struct tcb_s *caller, unsigned int clk_id, void *ts)
{
	struct tcb_s *tcb = hmk_timerctl_lsyscall_clock_gettime(caller, clk_id, ts);
	return tcb;
}

struct tcb_s *sys_gettimeofday(struct tcb_s *caller, void *tv, void *tz)
{
	struct tcb_s *tcb = hmk_timerctl_lsyscall_gettimeofday(caller, tv, tz);
	return tcb;
}

struct tcb_s *sys_tock_read(struct tcb_s *caller, unsigned int clkid, u64 *__user utock)
{
	struct tcb_s *tcb = hmk_timerctl_sysfast_tock_read(caller, clkid, utock);
	return tcb;
}

#if defined(CONFIG_TIMERKIT_LEVEL_TIMER)
struct tcb_s *sys_clock_nanosleep(struct tcb_s *caller, int clk_id,
				  int abs_flag, void *req, void *rem)
{
	struct tcb_s *tcb = hmk_timerctl_lsyscall_clock_nanosleep(caller, clk_id, abs_flag, req, rem);
	return tcb;
}

struct tcb_s *sys_nanosleep(struct tcb_s *caller, void *req, void *rem)
{
	struct tcb_s *tcb = hmk_timerctl_lsyscall_nanosleep(caller, req, rem);
	return tcb;
}

bool sleep_intr(struct tcb_s *tcb)
{
	bool ret = hmk_timerctl_lsyscallint_nanosleep(tcb);
	return ret;
}
#endif

struct tcb_s *sys_rtc_time_ctrl(struct tcb_s *caller, struct __rtc_time_s __user *time, enum __rtc_ops op)
{
	struct tcb_s *tcb = hmk_timerctl_sysfast_rtc_time_ctrl(caller, time, op);
	return tcb;
}

struct time_mono_t time_tock_to_mono_nolock(u64 tock)
{
	struct hmk_timeunit_s mono_unit = hmk_timemono_of(hmk_time_rato_to_mono_nolock(hmk_timehwcnt(tock)));
	struct time_mono_t ret = {
		.sec = hmk_timeunit_sec_of(mono_unit),
		.nsec = hmk_timeunit_nsec_of(mono_unit),
	};
	return ret;
}

struct time_mono_t time_tock_to_mono(u64 tock)
{
	struct hmk_timeunit_s mono_unit = hmk_timemono_of(hmk_time_rato_to_mono(hmk_timehwcnt(tock)));
	struct time_mono_t ret = {
		.sec = hmk_timeunit_sec_of(mono_unit),
		.nsec = hmk_timeunit_nsec_of(mono_unit),
	};
	return ret;
}

struct time_real_t time_mono_to_real_nolock(struct time_mono_t mtime)
{
	struct hmk_timeunit_s mono_unit = hmk_timeunit_sns(mtime.sec, mtime.nsec);
	struct hmk_timeunit_s real_unit = hmk_timereal_of(hmk_time_mono_to_real_nolock(hmk_timemono(mono_unit)));
	struct time_real_t ret = {
		.sec = hmk_timeunit_sec_of(real_unit),
		.nsec = hmk_timeunit_nsec_of(real_unit),
	};
	return ret;
}

struct time_boot_t time_mono_to_boot_nolock(struct time_mono_t mtime)
{
	struct hmk_timeunit_s mono_unit = hmk_timeunit_sns(mtime.sec, mtime.nsec);
	struct hmk_timeunit_s boot_unit = hmk_timeboot_of(hmk_time_mono_to_boot_nolock(hmk_timemono(mono_unit)));
	struct time_boot_t ret = {
		.sec = hmk_timeunit_sec_of(boot_unit),
		.nsec = hmk_timeunit_nsec_of(boot_unit),
	};
	return ret;
}

struct time_mono_t time_get_mono(void)
{
	struct hmk_timeunit_s mono_unit = hmk_timemono_of(hmk_time_mono_read());
	struct time_mono_t ret = {
		.sec = hmk_timeunit_sec_of(mono_unit),
		.nsec = hmk_timeunit_nsec_of(mono_unit),
	};
	return ret;
}

struct time_mono_t time_get_mono_nolock(void)
{
	struct hmk_timeunit_s mono_unit = hmk_timemono_of(hmk_time_mono_read_nolock());
	struct time_mono_t ret = {
		.sec = hmk_timeunit_sec_of(mono_unit),
		.nsec = hmk_timeunit_nsec_of(mono_unit),
	};
	return ret;
}

struct time_real_t time_get_real(void)
{
	struct hmk_timeunit_s real_unit = hmk_timereal_of(hmk_time_real_read());
	struct time_real_t ret = {
		.sec = hmk_timeunit_sec_of(real_unit),
		.nsec = hmk_timeunit_nsec_of(real_unit),
	};
	return ret;
}

struct time_real_t time_get_real_nolock(void)
{
	struct hmk_timeunit_s real_unit = hmk_timereal_of(hmk_time_real_read_nolock());
	struct time_real_t ret = {
		.sec = hmk_timeunit_sec_of(real_unit),
		.nsec = hmk_timeunit_nsec_of(real_unit),
	};
	return ret;
}

struct time_boot_t time_get_boot(void)
{
	struct hmk_timeunit_s boot_unit = hmk_timeboot_of(hmk_time_boot_read());
	struct time_boot_t ret = {
		.sec = hmk_timeunit_sec_of(boot_unit),
		.nsec = hmk_timeunit_nsec_of(boot_unit),
	};
	return ret;
}

struct time_boot_t time_get_boot_nolock(void)
{
	struct hmk_timeunit_s boot_unit = hmk_timeboot_of(hmk_time_boot_read_nolock());
	struct time_boot_t ret = {
		.sec = hmk_timeunit_sec_of(boot_unit),
		.nsec = hmk_timeunit_nsec_of(boot_unit),
	};
	return ret;
}

u32 vtimekeep_freq(void)
{
	u32 ret = hmk_time_rato_freq_read_nolock();
	return ret;
}

u64 vtimekeep_tock(void)
{
	struct hmk_timehwcnt_s hwcnt = hmk_time_rato_time_read_nolock();
	u64 ret = hmk_timehwcnt_of(hwcnt);
	return ret;
}

u64 vtimekeep_tock_start(void)
{
	/* tock_start = rato_mono_diff_tock */
	struct timekeep_s *tk = timekeep_global_of();
	struct hmk_timehwcnt_s lare_rato_hwcnt;
	struct hmk_timespec_s lare_mono_spec;

	hmk_timeholdlock_read_lock(&tk->lock);
	lare_rato_hwcnt = tk->spec.lare_rato_hwcnt;
	lare_mono_spec = tk->spec.lare_mono_spec;
	hmk_timeholdlock_read_unlock(&tk->lock);

	hmk_u64_t rato_hwcnt_data = hmk_timehwcnt_of(lare_rato_hwcnt);
	hmk_u64_t mono_hwcnt_data = hmk_timehwcnt_of(hmk_time_unit_to_hwcnt(hmk_timeunit_spec(lare_mono_spec)));
	return rato_hwcnt_data - mono_hwcnt_data;
}

u64 vtimekeep_tock_mono_offs(void)
{
	return 0;
}

s64 vtimekeep_tock_offset(void)
{
	/* tock_offset = real_mono_diff_tock */
	struct timekeep_s *tk = timekeep_global_of();
	struct hmk_timespec_s real_mono_diff_spec;

	hmk_timeholdlock_read_lock(&tk->lock);
	real_mono_diff_spec = tk->spec.real_mono_diff_spec;
	hmk_timeholdlock_read_unlock(&tk->lock);

	u64 real_mono_diff_hwcnt_data = hmk_timehwcnt_of(hmk_time_unit_to_hwcnt(hmk_timeunit_spec(real_mono_diff_spec)));
	return real_mono_diff_hwcnt_data;
}

u64 vtimekeep_tock_mono(void)
{
	struct hmk_timeunit_s mono_unit = hmk_timemono_of(hmk_time_mono_read());
	struct hmk_timehwcnt_s hwcnt = hmk_time_unit_to_hwcnt(mono_unit);
	u64 ret = hmk_timehwcnt_of(hwcnt);
	return ret;
}

u64 vtimekeep_tock_mono_nobarrier_nolock(void)
{
	struct hmk_timeunit_s mono_unit = hmk_timemono_of(hmk_time_mono_read_nobarrier_nolock());
	struct hmk_timehwcnt_s hwcnt = hmk_time_unit_to_hwcnt(mono_unit);
	u64 ret = hmk_timehwcnt_of(hwcnt);
	return ret;
}

u64 vtimekeep_tock_mono_nobarrier(void)
{
	struct hmk_timeunit_s mono_unit = hmk_timemono_of(hmk_time_mono_read_nobarrier());
	struct hmk_timehwcnt_s hwcnt = hmk_time_unit_to_hwcnt(mono_unit);
	u64 ret = hmk_timehwcnt_of(hwcnt);
	return ret;
}

u64 vtimekeep_tock_boot(void)
{
	struct hmk_timeunit_s boot_unit = hmk_timeboot_of(hmk_time_boot_read());
	struct hmk_timehwcnt_s hwcnt = hmk_time_unit_to_hwcnt(boot_unit);
	u64 ret = hmk_timehwcnt_of(hwcnt);
	return ret;
}

static u64 vtimekeep_tock_to_rato(
			u64 clk_tock,
			u64 clk_mono_diff_hwcnt_data,
			u64 lare_rato_hwcnt_data,
			u64 lare_mono_hwcnt_data)
{
	u64 mono_tock = 0;
	if (clk_tock >= clk_mono_diff_hwcnt_data) {
		mono_tock = clk_tock - clk_mono_diff_hwcnt_data;
	}

	s64 rato_mono_diff_hwcnt_data = (s64)(lare_rato_hwcnt_data - lare_mono_hwcnt_data);

	u64 rato_tock = 0;
	if (rato_mono_diff_hwcnt_data >= 0) {
		rato_tock = mono_tock + (u64)rato_mono_diff_hwcnt_data;
	} else if (mono_tock >= (u64)-rato_mono_diff_hwcnt_data) {
		rato_tock = mono_tock + (u64)rato_mono_diff_hwcnt_data;
	}
	return rato_tock;
}

static u64 vtimekeep_rato_to_tock(
			u64 rato,
			u64 clk_mono_diff_hwcnt_data,
			u64 lare_rato_hwcnt_data,
			u64 lare_mono_hwcnt_data)
{
	s64 rato_mono_diff_hwcnt_data = (s64)(lare_rato_hwcnt_data - lare_mono_hwcnt_data);

	u64 mono_tock = 0;
	mono_tock = rato - (u64)rato_mono_diff_hwcnt_data;

	return mono_tock + (u64)clk_mono_diff_hwcnt_data;
}

u64 vtimekeep_tock_boot_to_rato(u64 boot_tock)
{
	/* boot_rato_diff_tock = boot_mono_diff_tock - (rato_tock - mono_tock) */
	struct timekeep_s *tk = timekeep_global_of();
	struct hmk_timehwcnt_s lare_rato_hwcnt;
	struct hmk_timespec_s lare_mono_spec;
	struct hmk_timespec_s boot_mono_diff_spec;

	hmk_timeholdlock_read_lock(&tk->lock);
	lare_rato_hwcnt = tk->spec.lare_rato_hwcnt;
	lare_mono_spec = tk->spec.lare_mono_spec;
	boot_mono_diff_spec = tk->spec.boot_mono_diff_spec;
	hmk_timeholdlock_read_unlock(&tk->lock);

	u64 lare_rato_hwcnt_data = hmk_timehwcnt_of(lare_rato_hwcnt);
	u64 lare_mono_hwcnt_data = hmk_timehwcnt_of(hmk_time_unit_to_hwcnt(hmk_timeunit_spec(lare_mono_spec)));
	u64 boot_mono_diff_hwcnt_data = hmk_timehwcnt_of(hmk_time_unit_to_hwcnt(hmk_timeunit_spec(boot_mono_diff_spec)));

	u64 rato_tock = vtimekeep_tock_to_rato(
			boot_tock, boot_mono_diff_hwcnt_data, lare_rato_hwcnt_data, lare_mono_hwcnt_data);
	return rato_tock;
}

u64 vtimekeep_tock_boot_to_mono(u64 boot_tock)
{
	struct timekeep_s *tk = timekeep_global_of();
	struct hmk_timespec_s boot_mono_diff_spec;

	hmk_timeholdlock_read_lock(&tk->lock);
	boot_mono_diff_spec = tk->spec.boot_mono_diff_spec;
	hmk_timeholdlock_read_unlock(&tk->lock);

	u64 boot_mono_diff_hwcnt_data = hmk_timehwcnt_of(hmk_time_unit_to_hwcnt(hmk_timeunit_spec(boot_mono_diff_spec)));
	return boot_tock - boot_mono_diff_hwcnt_data;
}

u64 vtimekeep_tock_rato_to_boot(u64 rato_tock)
{
	struct timekeep_s *tk = timekeep_global_of();
	struct hmk_timehwcnt_s lare_rato_hwcnt;
	struct hmk_timespec_s lare_mono_spec;
	struct hmk_timespec_s boot_mono_diff_spec;

	hmk_timeholdlock_read_lock(&tk->lock);
	lare_rato_hwcnt = tk->spec.lare_rato_hwcnt;
	lare_mono_spec = tk->spec.lare_mono_spec;
	boot_mono_diff_spec = tk->spec.boot_mono_diff_spec;
	hmk_timeholdlock_read_unlock(&tk->lock);

	u64 lare_rato_hwcnt_data = hmk_timehwcnt_of(lare_rato_hwcnt);
	u64 lare_mono_hwcnt_data = hmk_timehwcnt_of(hmk_time_unit_to_hwcnt(hmk_timeunit_spec(lare_mono_spec)));
	u64 boot_mono_diff_hwcnt_data = hmk_timehwcnt_of(hmk_time_unit_to_hwcnt(hmk_timeunit_spec(boot_mono_diff_spec)));

	u64 boot_tock = vtimekeep_rato_to_tock(
			rato_tock, boot_mono_diff_hwcnt_data, lare_rato_hwcnt_data, lare_mono_hwcnt_data);
	return boot_tock;
}

u64 vtimekeep_tock_mono_to_boot(u64 mono_tock)
{
	struct timekeep_s *tk = timekeep_global_of();
	struct hmk_timespec_s boot_mono_diff_spec;

	hmk_timeholdlock_read_lock(&tk->lock);
	boot_mono_diff_spec = tk->spec.boot_mono_diff_spec;
	hmk_timeholdlock_read_unlock(&tk->lock);

	u64 boot_mono_diff_hwcnt_data = hmk_timehwcnt_of(hmk_time_unit_to_hwcnt(hmk_timeunit_spec(boot_mono_diff_spec)));
	return mono_tock + boot_mono_diff_hwcnt_data;
}

u64 vtimekeep_tock_real(void)
{
	struct hmk_timeunit_s real_unit = hmk_timereal_of(hmk_time_real_read());
	struct hmk_timehwcnt_s hwcnt = hmk_time_unit_to_hwcnt(real_unit);
	u64 ret = hmk_timehwcnt_of(hwcnt);
	return ret;
}

int ktimespec_to_tock(struct ktimespec *kts, u64 *tock)
{
	int err = E_HM_OK;
	if (tock == NULL) {
		err = E_HM_FAULT;
	} else if (kts == NULL) {
		*tock = (u64)-1;
	} else if (kts->tv_nsec < 0 || kts->tv_nsec >= __NSEC_PER_SEC ||
		   kts->tv_sec < 0) {
		err = E_HM_INVAL;
	} else {
		struct hmk_timeunit_s unit = hmk_timeunit_sns(kts->tv_sec, kts->tv_nsec);
		struct hmk_timehwcnt_s hwcnt = hmk_time_unit_to_hwcnt(unit);
		*tock = hmk_timehwcnt_of(hwcnt);
	}
	return err;
}

u64 vtimekeep_ns2tock(u64 ns)
{
	struct hmk_timeunit_s unit = hmk_timeunit(ns);
	struct hmk_timehwcnt_s hwcnt = hmk_time_unit_to_hwcnt(unit);
	return hmk_timehwcnt_of(hwcnt);
}

int tock_to_ktimespec(u64 tock, struct ktimespec *kts)
{
	struct hmk_timeunit_s unit = hmk_time_hwcnt_to_unit(hmk_timehwcnt(tock));
	kts->tv_sec = (long long)hmk_timeunit_sec_of(unit);
	kts->tv_nsec = (long long)hmk_timeunit_nsec_of(unit);
	return E_HM_OK;
}

void vtimekeep_start(void)
{
}

void vtimekeep_suspend_tock_dump(const char *category, const char *msg)
{
	UNUSED(category, msg);
}

void vtimekeep_update_tock_hold(void)
{
	hmk_time_refresh();
}

int vtimekeep_set_timezone(struct ktimezone_s *tz)
{
	int err = E_HM_OK;
	struct hmk_timezone_s zone = {
		.tz_minuteswest = tz->tz_minuteswest,
		.tz_dsttime = tz->tz_dsttime,
	};
	hmk_time_setzone(zone);
	return err;
}

int vtimekeep_set_real_offset(struct time_real_t *real_mono_diff)
{
	int err = E_HM_OK;
	struct hmk_timereal_offset_s real_mono_offset = {
		.sec = real_mono_diff->sec,
		.nsec = real_mono_diff->nsec,
	};
	struct hmk_timespec_s curr_mono_spec = hmk_timespec_unit(hmk_timemono_of(hmk_time_mono_read()));
	struct hmk_timespec_s curr_real_spec = hmk_timespec_unit(hmk_timereal_of(hmk_time_real_read()));
	struct hmk_timespec_s dest_real_spec = hmk_timespec_add_offset(curr_mono_spec, real_mono_offset);

	struct hmk_timereal_offset_s real_real_offset = {
		.sec = hmk_timespec_sec_of(dest_real_spec) - hmk_timespec_sec_of(curr_real_spec),
		.nsec = hmk_timespec_nsec_of(dest_real_spec) - hmk_timespec_nsec_of(curr_real_spec),
	};
	hmk_time_settime(real_real_offset);
	return err;
}

int vtimekeep_set_tock_policy(const struct vtimekeep_tock_policy *tock_policy)
{
	int err = hmk_time_adjtime(tock_policy->sec_length, tock_policy->adjtime_num);
	return err;
}

static u64 g_mono_time_suspend = 0ULL;
u64 *vtimekeep_mono_time_suspend_of(void)
{
	return &g_mono_time_suspend;
}

void vtimekeep_suspend(void)
{
	hmk_time_suspend();
}

void vtimekeep_resume(void)
{
	hmk_time_resume();
}

u64 rtc_read_lastts(void)
{
	return hmk_timerctl_rtc_read_lastts();
}

u64 rtc_read_offset(void)
{
	return hmk_timerctl_rtc_read_offset();
}

int rtc_read_sec(u32 *sec)
{
	return hmk_timerctl_rtc_read_sec(sec);
}

int rtc_set_sec(u32 sec)
{
	return hmk_timerctl_rtc_set_sec(sec);
}

bool rtc_device_exist(void)
{
	return hmk_timerctl_rtc_device_exist();
}

int rtc_enable_alarm_irq(void)
{
	return hmk_timerctl_rtc_enable_alarm_irq();
}

int rtc_disable_alarm_irq(void)
{
	return hmk_timerctl_rtc_disable_alarm_irq();
}

int rtc_read_alarm(struct __rtc_time_s *rtc_alarm_rp)
{
	return hmk_timerctl_rtc_read_alarm(rtc_alarm_rp);
}

int rtc_set_alarm(u32 sec, unsigned int enable)
{
	return hmk_timerctl_rtc_set_alarm(sec, enable);
}

#ifdef CONFIG_HISI_TIMERKIT_STR_TYPE
int rtc_str_status_read(void)
{
	return hmk_timerctl_rtc_read_str_status();
}
#endif /* CONFIG_HISI_TIMERKIT_STR_TYPE */

#if defined(CONFIG_TIMERKIT_LEVEL_TIMER)

bool vtimer_tick_is_on(unsigned int cpuid)
{
	return hmk_timerctl_percpu_tick_started(cpuid);
}

void vtimer_cancel_tick(unsigned int cpuid)
{
	return hmk_timerctl_percpu_tick_cancel(cpuid);
}

void vtimer_restart_tick(unsigned int cpuid)
{
	return hmk_timerctl_percpu_tick_restart(cpuid);
}

static int vtimer_start_percpu(unsigned int cpuid)
{
	hmk_timerctl_boot_start_percpu(cpuid);
	return E_HM_OK;
}
module_percpu_init(vtimer_start_percpu)

void timer_init(struct hmk_timer_s *timer,
		struct timer_ret_s (*callback)(struct hmk_timer_s *timer, u64 curr_time),
		enum timer_type type)
{
	(void)hmk_timer_create_hwcnt(callback, type, LSYSCALL_CLOCK_MONOTONIC, HMK_TIMEUNIT_CLOCKID_MONOTONIC, 0, timer);
}

int timer_add(struct hmk_timer_s *timer, u64 expire, u64 slack)
{
	struct hmk_timeunit_s expire_unit = hmk_timemono_of(hmk_time_rato_to_mono(hmk_timehwcnt(expire)));
	struct hmk_timeunit_s slack_unit = hmk_time_hwcnt_to_unit(hmk_timehwcnt(slack));

	int ret = hmk_timer_attach(timer, expire_unit, slack_unit);
	return ret;
}

int timer_add_nolock(struct hmk_timer_s *timer, u64 expire, u64 slack)
{
	struct hmk_timeunit_s expire_unit = hmk_timemono_of(hmk_time_rato_to_mono(hmk_timehwcnt(expire)));
	struct hmk_timeunit_s slack_unit = hmk_time_hwcnt_to_unit(hmk_timehwcnt(slack));

	int ret = hmk_timer_attach_nolock(timer, expire_unit, slack_unit);
	return ret;
}

int timer_add_relative(struct timer_s *timer, u64 expire_hwcnt)
{
	int err = timer_add(
		timer, vtimekeep_tock_add_safe(vtimekeep_tock(), expire_hwcnt), 0);
	return err;
}

int timer_add_relative_coarse(struct timer_s *timer, u64 coarse_hwcnt, u64 expire_hwcnt)
{
	int err = timer_add(
		timer, vtimekeep_tock_add_safe(coarse_hwcnt, expire_hwcnt), 0);
	return err;
}

int timer_add_maybe_slack(struct tcb_s *tcb, struct hmk_timer_s *timer, u64 expire)
{
	struct hmk_timeunit_s expire_unit = hmk_time_hwcnt_to_unit(hmk_timehwcnt(expire));
	struct hmk_timeunit_s slack_unit = hmk_timerctl_slack_relative_unit(tcb, expire_unit);
	struct hmk_timeunit_s expire_clk_unit = hmk_timeunit_add_saturation(
			hmk_timemono_of(hmk_time_mono_read()), expire_unit);

	int ret = hmk_timer_attach(timer, expire_clk_unit, slack_unit);
	return ret;
}

void timer_migrate(struct hmk_timer_s *timer, unsigned int target_cpu)
{
	hmk_timer_migrate(target_cpu, timer);
}

int timer_remove(struct hmk_timer_s *timer)
{
	int ret = hmk_timer_detach(timer);
	return ret;
}
int timer_try_remove(struct hmk_timer_s *timer)
{
	int ret = hmk_timer_try_detach(timer);
	return ret;
}

u64 timer_rmtime(const struct hmk_timer_s *timer)
{
	struct hmk_timeunit_s remain_unit = hmk_timer_remain(timer);
	struct hmk_timehwcnt_s remain_hwcnt = hmk_time_unit_to_hwcnt(remain_unit);
	return hmk_timehwcnt_of(remain_hwcnt);
}

static void rbtree_timer_dump_percpu_first_timer_nolock(void)
{
	struct hmk_timer_s *timer = NULL;
	struct hmk_timeunit_s first_timer_expire_mono_unit;
	u64 first_timer_expire_mono_sec;
	u64 first_timer_expire_mono_usec;
	for (unsigned int cpuid = 0; cpuid < U(CONFIG_NR_CPUS); cpuid++) {
		struct timerqueue_s *tq = timerqueuelist_at(timerqueuelist_global_of(), cpuid);
		if (tq == NULL || tq->first.timer == NULL) {
			klog_error_nolock("timer.rbtree: CPU%u: No timer\n", cpuid);
			continue;
		}
		timer = tq->first.timer;
		first_timer_expire_mono_unit = hmk_timemono_of(hmk_timer_unify_soft_expire_mono_unit(timer));
		first_timer_expire_mono_sec = hmk_timeunit_sec_of(first_timer_expire_mono_unit);
		first_timer_expire_mono_usec = hmk_timeunit_nsec_of(first_timer_expire_mono_unit);
		klog_error_nolock("timer.rbtree: CPU%u: usage=%d, timer->CPU=%u, state=%d, "
				  "expire time=%llu.%06llu, lsys_clkid=%d, clkid=%d, flags=%d\n",
				  cpuid, (int)timer->usage, timer->cpuid, (int)timer->state,
				  first_timer_expire_mono_sec, first_timer_expire_mono_usec,
				  (int)timer->lsys_clkid, (int)timer->clkid, (int)timer->flags);
	}
}

#define MAX_TRY_LOCK_TIMES 1000
void rbtree_timer_dump_percpu_first_timer(void)
{
	bool dumped = false;
	for(int i = 0; i < MAX_TRY_LOCK_TIMES; i++) {
		if (trylock_timer()) {
			rbtree_timer_dump_percpu_first_timer_nolock();
			dumped = true;
			unlock_timer();
			break;
		}
	}

	if (!dumped) {
		klog_error_nolock("timer.dump: failtolock\n");
		rbtree_timer_dump_percpu_first_timer_nolock();
	}
}

void rbtree_timer_dump_timer_status(void)
{
	unsigned int cpuid = smp_current_cpu_id();
	struct timekeep_s *tk = timekeep_global_of();
	struct hmk_timedev_rato_ops_s *rato_ops = tk->dev.rato_ops_percpu_list[cpuid];

	if (rato_ops != NULL && rato_ops->dump != NULL) {
		rato_ops->dump(rato_ops);
	}
}

void rbtree_timer_dump_last_timers(void)
{
}
#ifdef CONFIG_GROUP_BANDWIDTH_TIMER
struct hmk_timer_s *timer_usage_sched_fetch(void)
{
	struct hmk_timer_s *timer = hmk_timerctl_usage_sched_fetch();
	return timer;
}
#endif

#endif

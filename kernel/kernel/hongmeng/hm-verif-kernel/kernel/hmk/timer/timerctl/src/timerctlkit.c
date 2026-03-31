/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: legacy
 * Author: Huawei OS Kernel Lab
 * Create: Fri Apr 26 17:55:06 2024
 */

#include <hmk/timer/timerctl.h>
#include <hmk/timer/timerctl_utils.h>
#include <hmk/timer/time/timeunit.h>

#include "../../time/src/timekeep.h"

#include <lib/div.h>
#include <hmkernel/rtc.h>
#include <hmkernel/tcb.h>
#include <hmkernel/klocks.h>
#include <hmkernel/syscall.h>
#include <hmkernel/mm/udata.h>
#include <hmkernel/timer/time.h>
#include <hmkernel/timer/timer.h>
#include <hmkernel/timer/vtimer.h>
#include <hmkernel/timer/vtimekeep.h>
#include <hmkernel/timer/timer_usage.h>
#include <mapi/hmkernel/rtc.h>
#include <mapi/hmkernel/timer/vtimer.h>
#include <hmkernel/trace/events/trace_list.h>
#include <hmkernel/capability/cap_permission.h>
#include <hmkernel/cpu.h>
#include <hmkernel/smp.h>
#include <hmkernel/drivers/watchdog.h>
#include <hmasm/drivers/arch_timer.h>
#include <hmkernel/module_ops.h>
#include <hmkernel/module.h>
#include <hmkernel/mm/udata.h>
#include <hmkernel/interrupt/ipi.h>
#include <hmk/log.h>

#include "settime_update.h"
#include "suspend_resume.h"
#include "cpu_hotplug.h"

#if defined(CONFIG_TIMERKIT_LEVEL_TIMER)
#include "tick_timer.h"
#include "timer_slack.h"
#endif

#if defined(CONFIG_TIMERKIT_LEVEL_TIMER)
static void tick_timer_callback_func(struct tcb_s *preempted_tcb,
		unsigned int cpuid, struct hmk_timeunit_s curr_mono_unit);
#endif
int hmk_timerctl_boot_init(void)
{
	hmk_time_init();
#if defined(CONFIG_TIMERKIT_LEVEL_TIMER)
	hmk_timer_init();
	hmk_alarm_timer_init();
	tick_timer_init_global_callback(tick_timer_callback_func);
#endif
	return E_HM_OK;
}

#if defined(CONFIG_TIMERKIT_LEVEL_TIME)
mem_device_init(hmk_timerctl_boot_init);
#endif

static
void hmk_timerctl_callback_refresh(const struct hmk_timeholdspec_s *ths)
{
	udata_update_for_timerctl_refresh(ths);
}

static
void hmk_timerctl_callback_refresh_zone(const struct hmk_timeholdzone_s *thz)
{
	udata_update_for_timerctl_setzone(thz);
}

static
void hmk_timerctl_callback_settime(const struct hmk_timeholdspec_s *ths)
{
#if !defined(CONFIG_TIMERKIT_LEVEL_TIMER)
#if defined(CONFIG_MODULE_TIMER_RBTREE)
#ifndef __HOST_LLT__
	reset_pcp_clock();
#endif /* !__HOST_LLT__ */
#endif /* CONFIG_MODULE_TIMER_RBTREE */
#else
	hmk_timer_reprogram_all();
#endif /* CONFIG_TIMERKIT_LEVEL_TIMER */
	timerctl_settime_update_handle(ths);
}

static
void hmk_timerctl_callback_setzone(const struct hmk_timeholdzone_s *thz)
{
	timerctl_setzone_update_handle(thz);
	klog_info_nolock("timer.set_timezone tz_minuteswest=%ld tz_dsttime=%ld\n",
			(long)thz->timezone.tz_minuteswest, (long)thz->timezone.tz_dsttime);
}

static
void hmk_timerctl_callback_suspend(const struct hmk_timeholdspec_s *ths)
{
	UNUSED(ths);
}

static
void hmk_timerctl_callback_resume(const struct hmk_timeholdspec_s *ths)
{
	UNUSED(ths);
#if !defined(CONFIG_TIMERKIT_LEVEL_TIMER)
#if defined(CONFIG_MODULE_TIMER_RBTREE)
#ifndef __HOST_LLT__
	reset_pcp_clock();
#endif /* !__HOST_LLT__ */
#endif /* CONFIG_MODULE_TIMER_RBTREE */
#else
	hmk_timer_reprogram_all();
#endif /* CONFIG_TIMERKIT_LEVEL_TIMER */
}

void hmk_timerctl_boot_start(void)
{
	hmk_time_register_callback_refresh(hmk_timerctl_callback_refresh);
	hmk_time_register_callback_refresh_zone(hmk_timerctl_callback_refresh_zone);
	hmk_time_register_callback_settime(hmk_timerctl_callback_settime);
	hmk_time_register_callback_setzone(hmk_timerctl_callback_setzone);
	hmk_time_register_callback_suspend(hmk_timerctl_callback_suspend);
	hmk_time_register_callback_resume(hmk_timerctl_callback_resume);

#ifdef CONFIG_TIMERKIT_LEVEL_TIME
#ifdef CONFIG_BROADCAST_TIMER
	hwdog_feed_timer_init();
#endif
#endif

#if defined(CONFIG_TIMERKIT_LEVEL_TIMER)
	tick_timer_create_all();
#endif
	hmk_time_rato_global_start_nolock();
	hmk_time_start();
}

void hmk_timerctl_boot_register_rato_global(struct hmk_timedev_rato_ops_s *rato_dev_ops)
{
	hmk_time_rato_global_register(rato_dev_ops);
	hmk_timerctl_boot_start();
}

#if defined(CONFIG_TIMERKIT_LEVEL_TIMER)
void tick_timer_callback_func(struct tcb_s *preempted_tcb, unsigned int cpuid, struct hmk_timeunit_s curr_mono_unit)
{
	hwdogfeed_timer_maybe_remove(cpuid);
	update_timeout_of_lowdog(cpuid);
	if (hwdogfeed_is_feed_cpu(cpuid)) {
		(void)wdt_reset();
		hmk_time_refresh();
#ifndef __HOST_LLT__
		hmk_timer_unihb_check_and_notify(cpuid, hmk_timemono(curr_mono_unit));
		check_ipi_resched_and_retry();
#endif
	}

	cpu_time_acct_sample(cpuid, preempted_tcb, hmk_timeunit_of(curr_mono_unit));
	tcb_update_execute_time(preempted_tcb);
	hmk_cpu_timer_ctnr_handle_intr(preempted_tcb);
#ifndef __HOST_LLT__
	tcb_check_handle_itimer(preempted_tcb);
#endif
	sched_tick(cpuid, preempted_tcb);
}

#ifdef CONFIG_CPU_UPDATE_TICK_INTERVAL
#define VTIMEDEV_INTERVER_MAX_MS		10

int hmk_tick_timer_update_interval_percpu(unsigned int cpuid, unsigned int tick_interval_dur_ms)
{
	int err = E_HM_OK;
	unsigned int curr_cpuid = smp_current_cpu_id();
	if (curr_cpuid != cpuid) {
		err = E_HM_INVAL;
	}
	if (err == E_HM_OK) {
		if (tick_interval_dur_ms <= 0U || tick_interval_dur_ms > VTIMEDEV_INTERVER_MAX_MS) {
			err = E_HM_INVAL;
		}
	}
	if (err == E_HM_OK) {
		struct tick_timer_s *tick_timer = tick_timer_global_of(curr_cpuid);
		struct hmk_timeunit_s interval_dur_unit = hmk_timeunit(tick_interval_dur_ms * HMK_TIMEUNIT_NSEC_PER_MSEC);
		if (!hmk_timeunit_eq(tick_timer_interval_of(tick_timer), interval_dur_unit)) {
			tick_timer_set_interval(tick_timer, interval_dur_unit);
			hmk_info("timer.tick: interval_change cpu=%u interval=%llu\n",
					curr_cpuid, hmk_timeunit_of(tick_timer_interval_of(tick_timer)));
		}
	}
	return err;
}

u64 hmk_tick_hz_percpu_of(unsigned int cpuid)
{
	struct tick_timer_s *tick_timer = tick_timer_global_of(cpuid);
	struct hmk_timeunit_s interval = tick_timer_interval_of(tick_timer);
	return __NSEC_PER_SEC / interval.nsec;
}
#endif /* CONFIG_CPU_UPDATE_TICK_INTERVAL */

static
void hmk_timerctl_percpu_lowdogfeed(unsigned int cpuid)
{
	update_timeout_of_lowdog(cpuid);
	/*
	 * Ensure that other cpu observes the updated lowdog timeout
	 * before the timer state changes to TIMERDEV_STATE_START.
	 *
	 * Paired smp_rmb: obtain_hungry_lowdogs@watchdog.c
	 */
	smp_wmb();
}

void hmk_timerctl_percpu_start(unsigned int cpuid)
{
	struct tick_timer_s *tick_timer = tick_timer_global_of(cpuid);
	if (tick_timer != NULL) {
		/* Feed lowdog must be placed in front of tick_timer_set_state.
		 * If the vtimer state changes after a long period of tickless,
		 * and the lowdog is not feed in time, other core will mistakenly
		 * think that lowdog bite occurred.
		 */
		hmk_timerctl_percpu_lowdogfeed(cpuid);
		hmk_time_rato_percpu_start_nolock(cpuid);
		tick_timer_start(tick_timer);
		tick_timer_set_state(tick_timer, TICK_TIMER_STATE_START);
		if (!tick_timer_inited_of(tick_timer)) {
			hmk_timer_reprogram_percpu();
			tick_timer_set_inited(tick_timer, true);
		}
	}
}

void hmk_timerctl_percpu_cancel(unsigned int cpuid)
{
	struct tick_timer_s *tick_timer = tick_timer_global_of(cpuid);
	if (tick_timer != NULL) {
		hmk_time_rato_percpu_event_cancel_nolock(cpuid);
		tick_timer_cancel(tick_timer);
		tick_timer_set_state(tick_timer, TICK_TIMER_STATE_STOP);
		tick_timer_set_inited(tick_timer, false);
	}
}

int hmk_timerctl_percpu_migrate_timers(unsigned int src_cpuid, unsigned int dst_cpuid)
{
	hmk_timerctl_percpu_cancel(src_cpuid);
	int err = hmk_timer_migrate_all(dst_cpuid, src_cpuid);
	return err;
}

/* Tick enable and disable interfaces */
void hmk_timerctl_percpu_tick_cancel(unsigned int cpuid)
{
	struct tick_timer_s *tick_timer = tick_timer_global_of(cpuid);
	if (tick_timer != NULL && tick_timer_state_of(tick_timer) == TICK_TIMER_STATE_START) {
		tick_timer_cancel(tick_timer);
		tick_timer_set_state(tick_timer, TICK_TIMER_STATE_TICKOFF);
	}
}

/* This func should be called on current cpu.
 * Paramter cpu should be current cpu.
 */
void hmk_timerctl_percpu_tick_restart(unsigned int cpuid)
{
	struct tick_timer_s *tick_timer = tick_timer_global_of(cpuid);
	if (tick_timer != NULL && tick_timer_state_of(tick_timer) == TICK_TIMER_STATE_TICKOFF) {
		/* Feed lowdog must be placed in front of tick_timer_set_state.
		 * If the vtimer state changes after a long period of tickless,
		 * and the lowdog is not feed in time, other core will mistakenly
		 * think that lowdog bite occurred.
		 */
		hmk_timerctl_percpu_lowdogfeed(cpuid);
		tick_timer_start(tick_timer);
		tick_timer_set_state(tick_timer, TICK_TIMER_STATE_START);
	}
}

static
enum tick_timer_state_e timerctl_percpu_tick_state_of(unsigned int cpuid)
{
	enum tick_timer_state_e ret = TICK_TIMER_STATE_INVAL;
	struct tick_timer_s *tick_timer = tick_timer_global_of(cpuid);
	if (tick_timer != NULL) {
		ret = tick_timer_state_of(tick_timer);
	}
	return ret;
}

bool hmk_timerctl_percpu_tick_started(unsigned int cpuid)
{
	return timerctl_percpu_tick_state_of(cpuid) == TICK_TIMER_STATE_START;
}

void hmk_timerctl_shut_stop_percpu(unsigned int cpuid)
{
	tick_timer_uninstall_percpu(cpuid);
}

struct hmk_timeunit_s hmk_timerctl_slack_relative_unit(
		struct tcb_s *tcb, struct hmk_timeunit_s expire_unit)
{
	return timerctl_slack_relative_unit(tcb, expire_unit);
}

int hmk_timerctl_read_value_from_user(bool is_uctx32, const void __user *utimeout, u64 *value)
{
	int err = E_HM_OK;
	if (utimeout == NULL) {
		*value = ~0ULL;
	} else {
		struct ktimespec ts = {0};
		if (is_uctx32) {
			struct ktimespec32 ts32 = {0};
			err = copy_from_user_faultin(&ts32, utimeout,  sizeof(ts32));
			if (err == E_HM_OK) {
				ts = ktimespec32_to_ktimespec(ts32);
			}
		} else {
			err = copy_from_user_faultin(&ts, utimeout,  sizeof(ts));
		}
		if (err == E_HM_OK) {
			err = ktimespec_check(ts);
		}
		if (err == E_HM_OK) {
			*value = ktimespec_to_ns(ts);
		}
	}
	return err;
}

void hmk_tick_timer_set_preempted_tcb(struct tcb_s *preempted_tcb)
{
	unsigned int cpuid = smp_current_cpu_id();
	struct tick_timer_s *tick_timer = tick_timer_global_of(cpuid);
	tick_timer_set_preempted_tcb(tick_timer, preempted_tcb);
}
#endif

static
int hmk_timerctl_rtc_event_handler(void *preempted_info)
{
	UNUSED(preempted_info);
	return 0;
}

int hmk_timerctl_boot_register_rtc(struct hmk_timedev_rtc_ops_s *rtc_dev_ops)
{
	int err = E_HM_OK;
	err = hmk_time_rtc_register(rtc_dev_ops);
	if (err == E_HM_OK) {
		err = hmk_time_rtc_init2dev_event_handler_nolock(hmk_timerctl_rtc_event_handler);
	}
	if (err == E_HM_OK) {
		hmk_time_refresh_by_rtc();
	}
	return err;
}

int hmk_timerctl_boot_late_device_init(void)
{
	timerctl_suspend_resume_init();
	timerctl_settime_update_init();
	return E_HM_OK;
}
#if defined(CONFIG_TIMERKIT_LEVEL_TIME)
late_device_init(hmk_timerctl_boot_late_device_init);
#if defined(CONFIG_TIMERKIT_LEVEL_TIMER)
late_device_init(hmk_timerctl_cpu_hotplug_init);
#endif
#endif

int hmk_timerctl_boot_early_device_percpu_pre_init(unsigned int cpuid)
{
	return E_HM_OK;
}
#if defined(CONFIG_TIMERKIT_LEVEL_TIME)
early_device_percpu_pre_init(hmk_timerctl_boot_early_device_percpu_pre_init);
#endif

static
int hmk_timerctl_percpu_rato_event_handler(
		struct hmk_timedev_rato_ops_s *clkdevops,
		struct hmk_timehwcnt_s curr_rato_hwcnt,
		void *arg,
		void *preempted_info)
{
	UNUSED(clkdevops, curr_rato_hwcnt, arg, preempted_info);
	int ret = E_HM_OK;
#if defined(CONFIG_TIMERKIT_LEVEL_TIMER)
	struct tcb_s *preempted_tcb = (struct tcb_s *)preempted_info;
	hmk_tick_timer_set_preempted_tcb(preempted_tcb);

	ret = hmk_timer_handle_interrupt(curr_rato_hwcnt);
#endif
	return ret;
}

void hmk_timerctl_boot_register_rato_percpu(struct hmk_timedev_rato_ops_s *rato_dev_ops, unsigned int cpuid)
{
	hmk_time_rato_percpu_register(rato_dev_ops, cpuid);
	hmk_time_rato_percpu_init2dev_event_handler_nolock(cpuid, hmk_timerctl_percpu_rato_event_handler, NULL);
}

int hmk_timerctl_boot_late_device_percpu_pre_init(unsigned int cpuid)
{
#if defined(CONFIG_TIMERKIT_LEVEL_TIMER)
	tick_timer_install_percpu(cpuid);
#endif
	return E_HM_OK;
}
#if defined(CONFIG_TIMERKIT_LEVEL_TIME)
late_device_percpu_pre_init(hmk_timerctl_boot_late_device_percpu_pre_init);
#endif

void hmk_timerctl_boot_start_percpu(unsigned int cpuid)
{
#if !defined(CONFIG_TIMERKIT_LEVEL_TIMER)
	hmk_time_rato_percpu_start_nolock(cpuid);
#else
	hmk_timerctl_percpu_start(cpuid);
#endif
}

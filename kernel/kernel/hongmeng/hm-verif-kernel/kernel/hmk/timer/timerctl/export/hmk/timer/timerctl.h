/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: timer usage
 * Author: Huawei OS Kernel Lab
 * Create: Sun Apr 14 09:54:44 2024
 */
#ifndef HMK_TIMER_TIMERCTL_H
#define HMK_TIMER_TIMERCTL_H

#include <hmk/timer/time.h>

#if defined(CONFIG_TIMERKIT_LEVEL_TIMER)
#include <hmk/timer/timer.h>
#include "timerctl/idle_broadcast_timer.h"
#include "timerctl/idle_hwdogfeed_timer.h"
#include "timerctl/timer_usage.h"
#include "timerctl/cpu_timer.h"
#endif

#include <hmkernel/time.h>

int hmk_timerctl_boot_init(void);

void hmk_timerctl_boot_register_rato_global(struct hmk_timedev_rato_ops_s *rato_dev_ops);

int hmk_timerctl_boot_register_rtc(struct hmk_timedev_rtc_ops_s *rtc_dev_ops);

int hmk_timerctl_boot_late_device_init(void);

int hmk_timerctl_boot_early_device_percpu_pre_init(unsigned int cpuid);

void hmk_timerctl_boot_register_rato_percpu(struct hmk_timedev_rato_ops_s *rato_dev_ops, unsigned int cpuid);

int hmk_timerctl_boot_late_device_percpu_pre_init(unsigned int cpuid);

void hmk_timerctl_boot_start(void);

void hmk_timerctl_boot_start_percpu(unsigned int cpuid);

struct tcb_s *hmk_timerctl_lsyscall_clock_gettime(struct tcb_s *caller, unsigned int clk_id, void __user *ts);

struct tcb_s *hmk_timerctl_lsyscall_gettimeofday(struct tcb_s *caller, void __user *tv, void __user *tz);

struct tcb_s *hmk_timerctl_sysfast_tock_read(
	struct tcb_s *caller, unsigned int clkid, u64 *__user tock_urp);

struct tcb_s *hmk_timerctl_sysfast_rtc_time_ctrl(
	struct tcb_s *caller, struct __rtc_time_s __user *rtc_arg_urp, enum __rtc_ops op);

u64 hmk_timerctl_rtc_read_lastts(void);

u64 hmk_timerctl_rtc_read_offset(void);

int hmk_timerctl_rtc_read_sec(u32 *sec);

int hmk_timerctl_rtc_set_sec(u32 sec);

bool hmk_timerctl_rtc_device_exist(void);

int hmk_timerctl_rtc_enable_alarm_irq(void);

int hmk_timerctl_rtc_disable_alarm_irq(void);

int hmk_timerctl_rtc_read_alarm(struct __rtc_time_s *rtc_alarm_rp);

int hmk_timerctl_rtc_set_alarm(u32 sec, unsigned int enable);

#ifdef CONFIG_HISI_TIMERKIT_STR_TYPE
int hmk_timerctl_rtc_read_str_status(void);
#endif /* CONFIG_HISI_TIMERKIT_STR_TYPE */

#if defined(CONFIG_TIMERKIT_LEVEL_TIMER)
void hmk_timerctl_shut_stop_percpu(unsigned int cpuid);

void hmk_timerctl_percpu_start(unsigned int cpuid);

void hmk_timerctl_percpu_cancel(unsigned int cpuid);

int hmk_timerctl_percpu_migrate_timers(unsigned int src_cpuid, unsigned int dst_cpuid);

void hmk_timerctl_percpu_tick_cancel(unsigned int cpuid);

void hmk_timerctl_percpu_tick_restart(unsigned int cpuid);

bool hmk_timerctl_percpu_tick_started(unsigned int cpuid);

bool hmk_timerctl_lsyscallint_nanosleep(struct tcb_s *tcb);

struct tcb_s *hmk_timerctl_lsyscall_clock_nanosleep(
		struct tcb_s *caller, int lsys_clkid,
		int abs_flag, const void *request, void *remain_urp);

struct tcb_s *hmk_timerctl_lsyscall_nanosleep(
		struct tcb_s *caller, const void *request, void __user *remain_urp);

int hmk_timerctl_read_value_from_user(bool is_uctx32, const void __user *utimeout, u64 *value);

#ifdef CONFIG_DOPRA_TICK
struct tcb_s *hmk_timerctl_lsyscall_dopra_tick(struct tcb_s *caller, void *ticks);
#endif

struct hmk_timeunit_s hmk_timerctl_slack_relative_unit(
		struct tcb_s *tcb, struct hmk_timeunit_s expire_unit);

void hmk_tick_timer_set_preempted_tcb(struct tcb_s *preempted_tcb);
#ifdef CONFIG_CPU_UPDATE_TICK_INTERVAL
int hmk_tick_timer_update_interval_percpu(unsigned int cpuid, unsigned int tick_interval_dur_ms);
u64 hmk_tick_hz_percpu_of(unsigned int cpuid);
#endif /* CONFIG_CPU_UPDATE_TICK_INTERVAL */
#endif /* CONFIG_TIMERKIT_LEVEL_TIMER */

#endif

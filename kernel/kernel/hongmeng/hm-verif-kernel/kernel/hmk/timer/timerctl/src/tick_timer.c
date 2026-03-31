/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2019-2020. All rights reserved.
 * Description: Oneshot mode timer device implementation
 * Author: Huawei OS Kernel Lab
 * Create: Tue Dec 31 07:30:40 2019
 */
#include "tick_timer.h"

#include <hmkernel/sched/sched.h>
#include <hmkernel/tcb.h>
#include <hmasm/smp.h>
#include <hmasm/drivers/arch_timer.h>

#include <hmk/log.h>

__lltexport
tick_timer_callback_fn tick_timer_callback = NULL;

void tick_timer_init_global_callback(tick_timer_callback_fn callback)
{
	tick_timer_callback = callback;
}

__lltexport
struct tick_timer_s tick_timer_list[CONFIG_NR_CPUS];

__lltexport
struct tick_timer_s *tick_timer_global_list[CONFIG_NR_CPUS];

struct tick_timer_s *tick_timer_global_of(unsigned int cpuid)
{
	return tick_timer_global_list[cpuid];
}

void tick_timer_install_percpu(unsigned int cpuid)
{
	tick_timer_global_list[cpuid] = &tick_timer_list[cpuid];
}

void tick_timer_uninstall_percpu(unsigned int cpuid)
{
	tick_timer_global_list[cpuid] = NULL;
}

static
struct hmk_timer_handler_ret_s tick_timer_handler(struct hmk_timer_s *timer, struct hmk_timeunit_s curr_mono_unit)
{
	unsigned int cpuid = smp_current_cpu_id();
	struct tick_timer_s *tick_timer = tick_timer_of_timer(timer);
	struct tcb_s *preempted_tcb = tick_timer_preempted_tcb_of(tick_timer);

	BUG_ON(tick_timer == NULL);
#if defined(CONFIG_DEBUG_BUILD) && !defined(__HOST_LLT__)
	BUG_ON(hmk_timer_cpuid_of(timer) != cpuid,
	       "timer cpu %u tcb %s tcb_cpu %u state %u curr cpu %u tcb %s\n",
	       hmk_timer_cpuid_of(timer), tcb_name_of(preempted_tcb), tcb_cpu_of(preempted_tcb),
	       (u32)tick_timer->state, cpuid, tcb_name_of(tcb_current()));
#endif
	tick_timer_callback(preempted_tcb, cpuid, curr_mono_unit);

	struct hmk_timeunit_s interval_unit = tick_timer_interval_of(tick_timer);

	struct hmk_timeunit_s next_expire_unit = hmk_timeunit_add_saturation(
			hmk_timer_hard_expire_unit_of(timer), interval_unit);
	if (hmk_timeunit_le(next_expire_unit, curr_mono_unit)) {
		next_expire_unit = hmk_timeunit_add_saturation(curr_mono_unit, interval_unit);
	}

	return (struct hmk_timer_handler_ret_s) { next_expire_unit };
}

void tick_timer_create(struct tick_timer_s *tick_timer)
{
	struct hmk_timer_s *timer = tick_timer_of(tick_timer);

	struct hmk_timeunit_s interval_unit = hmk_timeunit(HMK_TIMEUNIT_NSEC_PER_SEC / CONFIG_VTIMEDEV_ONESHOT_TICK_HZ);
	tick_timer_set_interval(tick_timer, interval_unit);

	(void)hmk_timer_create(
		tick_timer_handler,
		HMK_TIMER_USAGE_INTERNAL_TICK, LSYSCALL_CLOCK_MONOTONIC, HMK_TIMEUNIT_CLOCKID_MONOTONIC, 0, timer);
}

void tick_timer_create_all(void)
{
	for (unsigned int cpuid = 0; cpuid < CONFIG_NR_CPUS; cpuid++) {
		tick_timer_create(&tick_timer_list[cpuid]);
	}
}

static struct hmk_timeunit_s cal_tick_timer_mono_unit_base(
		struct hmk_timeunit_s curr_mono_unit, struct hmk_timeunit_s interval)
{
	hmk_u64_t tick_timer_runcount = hmk_timeunit_divcnt(curr_mono_unit, interval);
	struct hmk_timeunit_s mono_unit_base = hmk_timeunit(tick_timer_runcount * hmk_timeunit_of(interval));
	return mono_unit_base;
}

void tick_timer_start(struct tick_timer_s *tick_timer)
{
	struct hmk_timer_s *timer = tick_timer_of(tick_timer);
	struct hmk_timeunit_s interval = tick_timer_interval_of(tick_timer);

	struct hmk_timemono_s curr_mono_unit = hmk_time_mono_read();
	struct hmk_timeunit_s tick_timer_mono_unit_base = cal_tick_timer_mono_unit_base(
			hmk_timemono_of(curr_mono_unit), interval);
	struct hmk_timeunit_s expire_mono_unit = hmk_timeunit_add_saturation(tick_timer_mono_unit_base, interval);
	int err = hmk_timer_attach(timer, expire_mono_unit, HMK_TIMEUNIT_ZERO);
	if (err != 0) {
		hmk_error("timer.tick: start_fail cpu=%d\n", smp_current_cpu_id());
	}
}

void tick_timer_cancel(struct tick_timer_s *tick_timer)
{
	struct hmk_timer_s *timer = tick_timer_of(tick_timer);
	hmk_timer_detach(timer);
}

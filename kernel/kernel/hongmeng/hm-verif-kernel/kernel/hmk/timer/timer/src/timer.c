/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: timer
 * Author: Huawei OS Kernel Lab
 * Create: Thu Apr 11 11:50:57 2024
 */

#include <hmk/timer/timer.h>

#include <hmkernel/smp.h>
#include <hmk/log.h>

#include "timerqueue.h"

#include "adapter.h"

__lltexport
struct timerqueue_s timerqueue_global_data[CONFIG_NR_CPUS];

static
void hmk_timer_manidev(void *data)
{
	UNUSED(data);

	unsigned int cpuid = smp_current_cpu_id();

	timerqueue_lock();
	struct timerqueue_s *tq = timerqueuelist_at(timerqueuelist_global_of(), cpuid);
	struct timerqueue_first_s first = tq->first;
	timerqueue_unlock();

	timerqueue_manidev_self_nolock(tq, first, hmk_time_rato_time_read_nolock());
}

static
int hmk_timer_manidev_nolock(struct timerqueue_s *tq, bool ipi)
{
	int err = E_HM_OK;
	if (smp_current_cpu_id() == tq->cpuid) {
		err = timerqueue_manidev_self_nolock(tq, tq->first, hmk_time_rato_time_read_nolock());
	} else if (ipi) {
		timerqueue_unlock();
		smp_call_function(cpuset_one(tq->cpuid), hmk_timer_manidev, NULL, true);
		timerqueue_lock();
	}
	return err;
}

int hmk_timer_init(void)
{
	struct timerqueuelist_s timerqueue_global = {timerqueue_global_data};
	int err = timerqueue_init(timerqueue_global, CONFIG_NR_CPUS, hmk_timer_manidev_nolock);
	return err;
}

static
struct hmk_timer_s *timer_alloc(
		enum hmk_timer_usage_e usage,
		struct hmk_timer_s *memory)
{
	UNUSED(usage);
	return memory;
}

struct hmk_timer_s *hmk_timer_create(
		hmk_timer_handler_fn handler,
		enum hmk_timer_usage_e usage,
		int lsys_clkid,
		enum hmk_timeunit_clockid_e clkid,
		int flags,
		struct hmk_timer_s *memory)
{
	BUG_ON(!(usage >= HMK_TIMER_USAGE_INVALID));
	struct hmk_timer_s *timer = timer_alloc(usage, memory);
	struct hmk_timer_ctnrlinkdata_s ctnrlinkdata;
	mem_zero_s(ctnrlinkdata);
	hmk_timer_set_ctnrlinkdata(timer, ctnrlinkdata);
	hmk_timer_set_soft_expire_unit(timer, HMK_TIMEUNIT_MAX);
	hmk_timer_set_hard_expire_unit(timer, HMK_TIMEUNIT_MAX);
	hmk_timer_set_handler(timer, handler);
	hmk_timer_set_usage(timer, usage);
	hmk_timer_set_lsys_clkid(timer, lsys_clkid);
	hmk_timer_set_clkid(timer, clkid);
	hmk_timer_set_flags(timer, flags);
	hmk_timer_set_cpuid(timer, CONFIG_NR_CPUS);
	hmk_timer_set_state(timer, HMK_TIMER_STATE_INIT);
	return timer;
}

struct hmk_timer_s *hmk_timer_create_hwcnt(
		hmk_timer_handler_hwcnt_fn handler_hwcnt,
		int type,
		int lsys_clkid,
		enum hmk_timeunit_clockid_e clkid,
		int flags,
		struct hmk_timer_s *memory)
{
	BUG_ON(!(type < HMK_TIMER_USAGE_INVALID));
	struct hmk_timer_s *timer = timer_alloc((enum hmk_timer_usage_e)type, memory);
	struct hmk_timer_ctnrlinkdata_s ctnrlinkdata;
	mem_zero_s(ctnrlinkdata);
	hmk_timer_set_ctnrlinkdata(timer, ctnrlinkdata);
	hmk_timer_set_soft_expire_unit(timer, HMK_TIMEUNIT_MAX);
	hmk_timer_set_hard_expire_unit(timer, HMK_TIMEUNIT_MAX);
	hmk_timer_set_handler_hwcnt(timer, handler_hwcnt);
	hmk_timer_set_usage(timer, type);
	hmk_timer_set_lsys_clkid(timer, lsys_clkid);
	hmk_timer_set_clkid(timer, clkid);
	hmk_timer_set_flags(timer, flags);
	hmk_timer_set_cpuid(timer, CONFIG_NR_CPUS);
	hmk_timer_set_state(timer, HMK_TIMER_STATE_INIT);
	return timer;
}

void hmk_timer_destroy(
		struct hmk_timer_s *timer)
{
	hmk_timer_set_state(timer, HMK_TIMER_STATE_UNINIT);
}

int hmk_timer_attach(
		struct hmk_timer_s *timer,
		struct hmk_timeunit_s expire_unit,
		struct hmk_timeunit_s slack_unit)
{
	struct timerqueue_s *tq = timerqueuelist_at(timerqueuelist_global_of(), smp_current_cpu_id());
	int err = timerqueue_attach(tq, timer, expire_unit, slack_unit);
	return err;
}

int hmk_timer_attach_relative(
		struct hmk_timer_s *timer,
		struct hmk_timeunit_s expire_unit)
{
	struct hmk_timeunit_s soft_expire_unit = HMK_TIMEUNIT_MAX;

	soft_expire_unit = hmk_timeunit_add_saturation(
			hmk_timemono_of(hmk_time_mono_read()), expire_unit);
	return hmk_timer_attach(timer, soft_expire_unit, HMK_TIMEUNIT_ZERO);
}

int hmk_timer_attach_nolock(
		struct hmk_timer_s *timer,
		struct hmk_timeunit_s expire_unit,
		struct hmk_timeunit_s slack_unit)
{
	int cpuid = (int)smp_current_cpu_id();

	struct timerqueue_s *tq = timerqueuelist_at(timerqueuelist_global_of(), cpuid);

	struct hmk_timeunit_s soft_expire_unit = expire_unit;
	struct hmk_timeunit_s hard_expire_unit = hmk_timeunit_add_saturation(expire_unit, slack_unit);

	int err = timerqueue_attach_nolock(tq, timer, soft_expire_unit, hard_expire_unit);
	return err;
}

int hmk_timer_try_detach(
		struct hmk_timer_s *timer)
{
	return timerqueue_try_detach(timerqueuelist_global_of(), timer);
}

int hmk_timer_detach(
		struct hmk_timer_s *timer)
{
	return timerqueue_detach(timerqueuelist_global_of(), timer);
}

int hmk_timer_migrate(
		unsigned int dst_cpuid,
		struct hmk_timer_s *timer)
{
	int err = timerqueue_migrate(timerqueuelist_global_of(), dst_cpuid, timer);
	return err;
}

int hmk_timer_migrate_all(
		unsigned int dst_cpuid,
		unsigned int src_cpuid)
{
	struct timerqueue_s *dst_tq = timerqueuelist_at(timerqueuelist_global_of(), dst_cpuid);
	struct timerqueue_s *src_tq = timerqueuelist_at(timerqueuelist_global_of(), src_cpuid);
	int err = timerqueue_migrate_all(dst_tq, src_tq);
	return err;
}

static
bool hmk_timer_handle_run_until(
		struct timerqueue_s *tq, struct hmk_timemono_s curr_mono_unit)
{
	bool ret = timerqueue_run_until(
		tq, curr_mono_unit, TIMER_SLACK_MAX_HANDLE_CNT, TIMER_SLACK_CLK_LOOKAHEAD_CNT);
	return ret;
}

void hmk_timer_handle_unihb(void)
{
	int cpuid = (int)smp_current_cpu_id();
	struct timerqueue_s *tq = timerqueuelist_at(timerqueuelist_global_of(), cpuid);

	struct hmk_timemono_s curr_mono_unit = hmk_time_mono_read();

	hmk_timer_handle_run_until(tq, curr_mono_unit);
}

__lltexport
struct hmk_timemono_s hmk_timer_unihb_last_mono_unit = {0};

static
void hmk_timer_unihb_check_and_notify_nolock(
		unsigned int current_cpuid,
		struct hmk_timemono_s curr_mono_unit)
{
	bool notify = true;
	if (hmk_timeunit_lt(hmk_timemono_diff_saturation(curr_mono_unit, hmk_timer_unihb_last_mono_unit),
			   TIMER_SLACK_UNIHB_INTERVAL_UNIT)) {
		notify = false;
	}

	if (notify) {
		cpuset_t notify_cpuset = cpuset_empty;
		cpuset_t idle_cpuset = hmk_sched_idle_cpuset();
		for (unsigned int cpuid = 0; cpuid < CONFIG_NR_CPUS; cpuid++) {
			if (cpuid == current_cpuid) {
				/* Ignore the current cpu, as it's already handled. */
				continue;
			}

			if (!cpuset_has(idle_cpuset, cpuid)) {
				/* None idle cpu has tick */
				continue;
			}

			struct timerqueue_s *tq = timerqueuelist_at(timerqueuelist_global_of(), cpuid);
			if (!timerqueue_lookahead_need_unihb_nolock(tq, curr_mono_unit, TIMER_SLACK_CLK_LOOKAHEAD_CNT)) {
				/* Not found */
				continue;
			}

			notify_cpuset = cpuset_add(notify_cpuset, cpuid);
		}
		if (!cpuset_is_empty(notify_cpuset)) {
			hmk_timer_unihb_last_mono_unit = curr_mono_unit;
			timerqueue_unlock();
			hmk_sched_unihb_notify(notify_cpuset);
			timerqueue_lock();
		}
	}
}

void hmk_timer_unihb_check_and_notify(
		unsigned int current_cpuid,
		struct hmk_timemono_s curr_mono_unit)
{
	timerqueue_lock();
	hmk_timer_unihb_check_and_notify_nolock(current_cpuid, curr_mono_unit);
	timerqueue_unlock();
}

int hmk_timer_handle_interrupt(struct hmk_timehwcnt_s curr_rato_hwcnt)
{
	unsigned int current_cpuid = smp_current_cpu_id();
	struct timerqueue_s *tq = timerqueuelist_at(timerqueuelist_global_of(), current_cpuid);

	struct hmk_timemono_s curr_mono_unit = hmk_time_rato_to_mono(curr_rato_hwcnt);

	bool exhausted = hmk_timer_handle_run_until(tq, curr_mono_unit);

	return !exhausted;
}

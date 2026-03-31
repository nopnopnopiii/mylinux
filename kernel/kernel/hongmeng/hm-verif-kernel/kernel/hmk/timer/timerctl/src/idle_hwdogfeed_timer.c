/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2019-2020. All rights reserved.
 * Description: Abstract layer for tick
 * Author: Huawei OS Kernel Lab
 * Create: Tue Nov 05 10:34:11 2019
 */

#include <hmk/timer/timerctl.h>

#include <hmkernel/cpu.h>
#include <hmkernel/smp.h>
#include <hmkernel/tcb.h>
#include <hmkernel/strict.h>
#include <hmkernel/spinlock.h>
#include <hmkernel/drivers/watchdog.h>
#include <hmkernel/interrupt/interrupt.h>
#include <hmkernel/ticketlock.h>
#include <hmk/log.h>

#if defined(CONFIG_TIMERKIT_LEVEL_TIMER)

/*
 * The value is used to avoid vtimekeep overflow, default value is 100ms.
 */
#define HWDOGFEED_MAX_INTERVAL_MS		100ULL
#define HWDOGFEED_MAX_INTERVAL_UNIT		hmk_timeunit(HWDOGFEED_MAX_INTERVAL_MS * HMK_TIMEUNIT_NSEC_PER_MSEC)
static struct hmk_timer_s hwdogfeed_timer __rw_after_init_bss;
static enum hwdogfeed_timer_state_e hwdogfeed_timer_state __rw_after_init_bss;
static struct kticketlock_s hwdogfeed_timer_lock = KTICKETLOCK_INIT(LOCK_timer);
static u64 hwdogfeed_timer_remove_rato_tock;
static unsigned int hwdogfeed_last_tickless_feed_cpu;
static unsigned int hwdogfeed_cpu;

static inline
void hwdogfeed_lock(void)
{
	kticketlock_lock(&hwdogfeed_timer_lock);
}

static inline
void hwdogfeed_unlock(void)
{
	kticketlock_unlock(&hwdogfeed_timer_lock);
}

static inline
bool hwdogfeed_status_is_busy_nolock(void)
{
	return hwdogfeed_cpu == INVALID_HWDOGFEED_CPU && hwdogfeed_timer_state == HWDOGFEED_TIMER_STATE_BUSY;
}

static inline
bool hwdogfeed_status_is_free_nolock(void)
{
	return hwdogfeed_cpu != INVALID_HWDOGFEED_CPU && hwdogfeed_timer_state == HWDOGFEED_TIMER_STATE_FREE;
}

static inline
void hwdogfeed_status_set_busy_nolock(void)
{
	hwdogfeed_cpu = INVALID_HWDOGFEED_CPU;
	hwdogfeed_timer_state = HWDOGFEED_TIMER_STATE_BUSY;
}

static inline
void hwdogfeed_status_set_free_nolock(unsigned int cpuid)
{
	hwdogfeed_cpu = cpuid;
	hwdogfeed_timer_state = HWDOGFEED_TIMER_STATE_FREE;
}

static
struct hmk_timer_handler_ret_s hwdogfeed_timer_handler(struct hmk_timer_s *timer, struct hmk_timeunit_s curr_mono_time)
{
	UNUSED(timer);
	(void)wdt_reset();
	hmk_time_refresh();

	hwdogfeed_last_tickless_feed_cpu = smp_current_cpu_id();

	struct hmk_timeunit_s next_expire_mono_unit = hmk_timeunit_add_saturation(curr_mono_time, HWDOGFEED_MAX_INTERVAL_UNIT);

	return (struct hmk_timer_handler_ret_s) { next_expire_mono_unit };
}

void hwdogfeed_timer_init(void)
{
	(void)hmk_timer_create(
		hwdogfeed_timer_handler,
		HMK_TIMER_USAGE_INTERNAL_HWDOGFEED, LSYSCALL_CLOCK_MONOTONIC, HMK_TIMEUNIT_CLOCKID_MONOTONIC, 0, &hwdogfeed_timer);

	hwdogfeed_status_set_free_nolock(0U);
}

void hwdogfeed_timer_maybe_add(void)
{
	unsigned int cpuid = smp_current_cpu_id();

	hwdogfeed_lock();
	if (hwdogfeed_status_is_free_nolock()) {
		struct hmk_timeunit_s next_expire_mono_unit = hmk_timeunit_add_saturation(
				hmk_timemono_of(hmk_time_mono_read()), HWDOGFEED_MAX_INTERVAL_UNIT);
		if (hmk_timer_attach(&hwdogfeed_timer, next_expire_mono_unit, HMK_TIMEUNIT_ZERO) == E_HM_OK) {
			hwdogfeed_status_set_busy_nolock();
		}
	} else {
		if (!hwdogfeed_status_is_busy_nolock()) {
			klog_error("timer.hwdogfeed_timer: CPU:%u, hwdogfeed_cpu=%u, state=%d\n",
			  cpuid, hwdogfeed_cpu, hwdogfeed_timer_state);
		}
	}
	hwdogfeed_unlock();
}

void hwdogfeed_timer_maybe_remove(unsigned int cpuid)
{
	hwdogfeed_lock();
	if (hwdogfeed_status_is_busy_nolock()) {
		(void)hmk_timer_detach(&hwdogfeed_timer);
		hwdogfeed_status_set_free_nolock(cpuid);
		hwdogfeed_timer_remove_rato_tock = vtimekeep_tock();
	} else {
		if (!hwdogfeed_status_is_free_nolock()) {
			klog_error("timer.hwdogfeed_timer: CPU:%u, cpuid=%u, hwdogfeed_cpu=%u, state=%d\n",
			  smp_current_cpu_id(), cpuid, hwdogfeed_cpu, hwdogfeed_timer_state);
		}
	}
	hwdogfeed_unlock();
}

void hwdogfeed_cpu_update(unsigned int cpuid)
{
	hwdogfeed_lock();
	if (hwdogfeed_status_is_busy_nolock() || hwdogfeed_status_is_free_nolock()) {
		hwdogfeed_status_set_free_nolock(cpuid);
	} else {
		klog_error("timer.hwdogfeed_timer: hwdogfeed_cpu=%u, state=%d\n",
				   hwdogfeed_cpu, hwdogfeed_timer_state);
	}
	hwdogfeed_unlock();
}

u32 hwdogfeed_timer_get_state(void)
{
	return hwdogfeed_timer_state;
}

u64 hwdogfeed_timer_get_expire_rato_tock(void)
{
	struct hmk_timehwcnt_s hwcnt = hmk_time_mono_to_rato(
		hmk_timer_unify_hard_expire_mono_unit(&hwdogfeed_timer));
	return hmk_timehwcnt_of(hwcnt);
}

u64 hwdogfeed_timer_get_remove_rato_tock(void)
{
	return hwdogfeed_timer_remove_rato_tock;
}


unsigned int hwdogfeed_last_tickless_feed_cpu_fetch(void)
{
	return hwdogfeed_last_tickless_feed_cpu;
}

unsigned int hwdogfeed_cpu_fetch(void)
{
	unsigned int cpuid = 0U;

	hwdogfeed_lock();
	cpuid = hwdogfeed_cpu;
	hwdogfeed_unlock();

	return cpuid;
}

bool hwdogfeed_is_feed_cpu(unsigned int cpuid)
{
	bool ret = false;

	hwdogfeed_lock();
	if (hwdogfeed_cpu == cpuid) {
		ret = true;
	}
	hwdogfeed_unlock();

	return ret;
}

#endif

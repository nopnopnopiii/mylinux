/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: timerkit
 * Author: Huawei OS Kernel Lab
 * Create: Sun Apr 14 17:42:50 2024
 */

#include <hmk/timer/timer.h>
#include <hmasm/drivers/arch_timer.h>

#include <hmkernel/smp.h>
#include <hmkernel/interrupt.h>
#include <hmk/log.h>

#include "adapter.h"

#include "timerqueue.h"

void hmk_timer_reprogram_percpu(void)
{
	unsigned int cpuid = smp_current_cpu_id();
	struct timerqueue_first_s first;
	struct timerqueue_s *tq = timerqueuelist_at(timerqueuelist_global_of(), cpuid);

	timerqueue_lock();
	first = timerqueue_refresh_first(tq);
	timerqueue_unlock();

	timerqueue_manidev_self_nolock(tq, first, hmk_time_rato_time_read_nolock());
}

static
void hmk_timer_reprogram_all_percpu(void *data)
{
	UNUSED(data);
	hmk_timer_reprogram_percpu();
}

int hmk_timer_reprogram_all(void)
{
	int err = on_each_online_cpu(hmk_timer_reprogram_all_percpu, NULL, true);
	return err;
}

struct hmk_timeunit_s hmk_timer_rbt_first_timeout(unsigned int cpuid)
{
	struct timerqueue_s *tq = timerqueuelist_at(timerqueuelist_global_of(), cpuid);

	timerqueue_lock();
	struct timerqueue_first_s first_queue = timerqueue_next_first_nolock(tq);
	timerqueue_unlock();

	return hmk_timemono_of(first_queue.hard_expire_mono_unit);
}

struct hmk_timeunit_s hmk_timer_rbt_next_timeout(unsigned int cpuid)
{
	struct timerqueue_s *tq = timerqueuelist_at(timerqueuelist_global_of(), cpuid);

	timerqueue_lock();
	struct timerqueue_first_s first_queue = timerqueue_next_next_nolock(tq);
	timerqueue_unlock();

	return hmk_timemono_of(first_queue.hard_expire_mono_unit);
}

#define TICK_DURATION_NS  10000000
int hmk_timer_recent_timeout(unsigned int cpuid, u64 *first_timeout, u64 *next_timeout)
{
	int err = E_HM_OK;
	struct hmk_timeunit_s curr_time;

	if (cpuid >= CONFIG_NR_CPUS) {
		err = E_HM_INVAL;
	}

	if (err == E_HM_OK) {
		curr_time = hmk_timemono_of(hmk_time_mono_read());
		struct hmk_timeunit_s first = hmk_timer_rbt_first_timeout(cpuid);
		*first_timeout = hmk_timeunit_of(hmk_timeunit_sub_saturation(first, curr_time));
		if (*first_timeout <= TICK_DURATION_NS) {
			struct hmk_timeunit_s next = hmk_timer_rbt_next_timeout(cpuid);
			*next_timeout = hmk_timeunit_of(hmk_timeunit_sub_saturation(next, curr_time));
		}
	}

	return err;
}

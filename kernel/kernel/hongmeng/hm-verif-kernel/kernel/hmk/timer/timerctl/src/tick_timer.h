/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: tick timer
 * Author: Huawei OS Kernel Lab
 * Create: Sat Apr 20 22:31:27 2024
 */
#ifndef HMK_TIMER_TIMERCTL___TICK_TIMER_H
#define HMK_TIMER_TIMERCTL___TICK_TIMER_H

#include <hmk/timer/timer.h>

enum tick_timer_state_e {
	TICK_TIMER_STATE_STOP,
	TICK_TIMER_STATE_START,
	TICK_TIMER_STATE_TICKOFF,
	TICK_TIMER_STATE_INVAL,
};

struct tick_timer_s {
	struct hmk_timer_s timer;
	struct hmk_timeunit_s interval;
	struct tcb_s *preempted_tcb;
	enum tick_timer_state_e state;
	bool inited;
};
hmk_state(tick_timer_s);

static inline
struct tick_timer_s *tick_timer_of_timer(struct hmk_timer_s *timer)
{
	return container_of(timer, struct tick_timer_s, timer);
}

typedef void (*tick_timer_callback_fn)(
		struct tcb_s *preempted_tcb, unsigned int cpuid, struct hmk_timeunit_s curr_mono_unit);

static inline
struct hmk_timer_s *tick_timer_of(struct tick_timer_s *tick_timer)
{
	return &tick_timer->timer;
}

HMK_TIMER_DEFINE_OPS(tick_timer, struct tick_timer_s, struct hmk_timeunit_s, interval);
HMK_TIMER_DEFINE_OPS(tick_timer, struct tick_timer_s, struct tcb_s *, preempted_tcb);
HMK_TIMER_DEFINE_OPS(tick_timer, struct tick_timer_s, enum tick_timer_state_e, state);
HMK_TIMER_DEFINE_OPS(tick_timer, struct tick_timer_s, bool, inited);

void tick_timer_init_global_callback(tick_timer_callback_fn callback);

struct tick_timer_s *tick_timer_global_of(unsigned int cpuid);

void tick_timer_install_percpu(unsigned int cpuid);

void tick_timer_uninstall_percpu(unsigned int cpuid);

void tick_timer_create(struct tick_timer_s *tick_timer);

void tick_timer_create_all(void);

void tick_timer_start(struct tick_timer_s *tick_timer);

void tick_timer_cancel(struct tick_timer_s *tick_timer);

#endif

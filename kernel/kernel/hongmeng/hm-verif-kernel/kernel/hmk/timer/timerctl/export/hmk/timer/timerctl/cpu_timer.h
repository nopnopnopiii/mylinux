/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: interval timer
 * Author: Huawei OS Kernel Lab
 * Create: Thu Oct 17 15:08:26 2024
 */
#ifndef HMK_TIMER_TIMER_CPU_TIMER_H
#define HMK_TIMER_TIMER_CPU_TIMER_H

#include <hmkernel/timerkit/timer_def.h>
#include <hmk/timer/time.h>
#include <hmk/timer/timer.h>

struct hmk_cpu_timer_ctnr_s {
	union hmk_timerctnr_s ctnr;
};

enum hmk_cpu_timer_state_e {
	HMK_CPU_TIMER_STATE_FREE,
	HMK_CPU_TIMER_STATE_ONTREE,
};

struct hmk_cpu_timer_s {
	struct hmk_timer_s timer;
	struct hmk_cpu_timer_ctnr_s *ctnr;
	enum hmk_cpu_timer_state_e state;
	struct hmk_timeunit_s curr_exec_unit;
	struct hmk_timeunit_s interval_unit;
	hmk_u64_t runcount;
	u32 target_cnode_idx;
	cref_t target_tcb_cref;
};
hmk_state(hmk_cpu_timer_s);

static inline
struct hmk_timer_s *hmk_cpu_timer_of(struct hmk_cpu_timer_s *cpu_timer)
{
	return &cpu_timer->timer;
}

static inline
struct hmk_cpu_timer_s *hmk_cpu_timer_of_timer(struct hmk_timer_s *timer)
{
	return container_of(timer, struct hmk_cpu_timer_s, timer);
}

HMK_TIMER_DEFINE_OPS(hmk_cpu_timer, struct hmk_cpu_timer_s, struct hmk_cpu_timer_ctnr_s *, ctnr);
HMK_TIMER_DEFINE_OPS(hmk_cpu_timer, struct hmk_cpu_timer_s, enum hmk_cpu_timer_state_e, state);
HMK_TIMER_DEFINE_OPS(hmk_cpu_timer, struct hmk_cpu_timer_s, struct hmk_timeunit_s, curr_exec_unit);
HMK_TIMER_DEFINE_OPS(hmk_cpu_timer, struct hmk_cpu_timer_s, struct hmk_timeunit_s, interval_unit);
HMK_TIMER_DEFINE_OPS(hmk_cpu_timer, struct hmk_cpu_timer_s, hmk_u64_t, runcount);
HMK_TIMER_DEFINE_OPS(hmk_cpu_timer, struct hmk_cpu_timer_s, u32, target_cnode_idx);
HMK_TIMER_DEFINE_OPS(hmk_cpu_timer, struct hmk_cpu_timer_s, cref_t, target_tcb_cref);

static inline
bool hmk_cpu_timer_is_thread(struct hmk_cpu_timer_s *cpu_timer)
{
	return hmk_timer_lsys_clkid_of(hmk_cpu_timer_of(cpu_timer)) == LSYSCALL_CLOCK_THREAD_CPUTIME_ID;
}

static inline
bool hmk_cpu_timer_expired(struct hmk_cpu_timer_s *cpu_timer)
{
	return hmk_timeunit_le(
			hmk_timer_hard_expire_unit_of(hmk_cpu_timer_of(cpu_timer)),
			hmk_cpu_timer_curr_exec_unit_of(cpu_timer));
}

#ifdef CONFIG_TIMERKIT_TIMER_CPUTIME
void hmk_cpu_timer_ctnr_cleanup(struct hmk_cpu_timer_ctnr_s *ctnr);
void hmk_cpu_timer_ctnr_handle_intr(struct tcb_s *tcb);
#else /* !CONFIG_TIMER_CPUTIME */
static inline void hmk_cpu_timer_ctnr_cleanup(__maybe_unused struct hmk_cpu_timer_ctnr_s *ctnr)
{
	UNUSED(ctnr);
}
static inline void hmk_cpu_timer_ctnr_handle_intr(__maybe_unused struct tcb_s *tcb)
{
	UNUSED(tcb);
}
#endif

#endif

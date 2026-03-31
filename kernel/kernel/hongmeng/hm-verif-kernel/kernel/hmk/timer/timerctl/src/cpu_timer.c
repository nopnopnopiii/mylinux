/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: interval timer
 * Author: Huawei OS Kernel Lab
 * Create: Thu Oct 17 17:20:51 2024
 */

#include <hmkernel/ctrlmem/kobjs/thread.h>
#include <hmkernel/ctrlmem/kobjs/process.h>
#include <hmkernel/capability/cap_cnode.h>
#include <hmkernel/capability/cap_timer.h>
#include <hmkernel/tcb.h>
#include "../../../../capability/cspace.h"

#include <hmk/timer/timerctl.h>

static inline
struct hmk_cpu_timer_ctnr_s *hmk_cpu_timer_ctnr_of_tcb(struct tcb_s *tcb)
{
	return &tcb->kobj_thread->cpu_timer_ctnr;
}

static inline
struct hmk_cpu_timer_ctnr_s *hmk_cpu_timer_ctnr_of_cnode(struct CNode_s *cnode)
{
	struct hmk_cpu_timer_ctnr_s *ctnr = NULL;
	struct capability_s *cnode_pcap = cnode_cap_of(cnode);
	if (cnode_pcap != NULL) {
		ctnr = &cnode_kobj_process_of(cnode_pcap)->cpu_timer_ctnr;
	}
	return ctnr;
}

static inline
struct CNode_s *hmk_cpu_timer_ctnr_cnode_of(struct hmk_cpu_timer_ctnr_s *ctnr)
{
	struct ctrlmem_kobj_process_s *kobj_process;

	kobj_process = container_of(ctnr, struct ctrlmem_kobj_process_s, cpu_timer_ctnr);
	return cnode_of_kobj_process(kobj_process);
}

static inline
struct tcb_s *hmk_cpu_timer_ctnr_tcb_of(struct hmk_cpu_timer_ctnr_s *ctnr)
{
	struct ctrlmem_kobj_thread_s *kobj_thread;

	kobj_thread = container_of(ctnr, struct ctrlmem_kobj_thread_s, cpu_timer_ctnr);
	return (struct tcb_s *)vatomicptr_read_rlx(&kobj_thread->tcb);
}

static int hmk_cpu_timer_create(
		struct hmk_cpu_timer_s *cpu_timer,
		hmk_timer_handler_fn handler,
		unsigned long lsys_clkid,
		unsigned long target_cnode_idx,
		unsigned long target_tcb_cref)
{
	(void)hmk_timer_create(handler, HMK_TIMER_USAGE_PTIMER,
			 lsys_clkid, HMK_TIMEUNIT_CLOCKID_MAX, 0, hmk_cpu_timer_of(cpu_timer));

	hmk_cpu_timer_set_ctnr(cpu_timer, NULL);
	hmk_cpu_timer_set_state(cpu_timer, HMK_CPU_TIMER_STATE_FREE);
	hmk_cpu_timer_set_curr_exec_unit(cpu_timer, HMK_TIMEUNIT_ZERO);
	hmk_cpu_timer_set_interval_unit(cpu_timer, HMK_TIMEUNIT_ZERO);
	hmk_cpu_timer_set_runcount(cpu_timer, -1);
	hmk_cpu_timer_set_target_cnode_idx(cpu_timer, target_cnode_idx);
	hmk_cpu_timer_set_target_tcb_cref(cpu_timer, target_tcb_cref);

	return E_HM_OK;
}

static void hmk_cpu_timer_update_exec_unit_nolock(struct hmk_cpu_timer_s *cpu_timer)
{
	u64 exec_time = 0;
	struct tcb_s *target_tcb = NULL;
	struct tcb_s *curr_tcb = tcb_effective_tcb_of(tcb_current());
	struct CNode_s *target_cnode = NULL;
	struct hmk_cpu_timer_ctnr_s *ctnr = hmk_cpu_timer_ctnr_of(cpu_timer);

	if (ctnr != NULL) {
		unlock_cap_timer();
		tcb_update_execute_time(curr_tcb);
		lock_cap_timer();
		if (hmk_cpu_timer_is_thread(cpu_timer)) {
			target_tcb = hmk_cpu_timer_ctnr_tcb_of(ctnr);
			exec_time = tcb_get_execute_time(target_tcb);
		} else {
			target_cnode = hmk_cpu_timer_ctnr_cnode_of(ctnr);
			exec_time = cnode_get_execute_time(target_cnode);
		}
		hmk_cpu_timer_set_curr_exec_unit(cpu_timer, hmk_timeunit(exec_time));
	}
}

static struct hmk_timeunit_s hmk_cpu_timer_remain_nolock(struct hmk_cpu_timer_s *cpu_timer)
{
	struct hmk_timeunit_s expire_unit = hmk_timer_hard_expire_unit_of(hmk_cpu_timer_of(cpu_timer));
	struct hmk_timeunit_s curr_exec_unit = hmk_cpu_timer_curr_exec_unit_of(cpu_timer);
	struct hmk_timeunit_s remain = hmk_timeunit_sub_saturation(expire_unit, curr_exec_unit);
	return remain;
}

static int hmk_cpu_timer_attach_nolock(struct hmk_cpu_timer_s *cpu_timer, struct hmk_timeunit_s expire_unit)
{
	int err = E_HM_OK;
	struct hmk_cpu_timer_ctnr_s *ctnr = hmk_cpu_timer_ctnr_of(cpu_timer);

	if (ctnr != NULL) {
		if (hmk_cpu_timer_state_of(cpu_timer) == HMK_CPU_TIMER_STATE_FREE) {
			hmk_timer_set_expire_unit(hmk_cpu_timer_of(cpu_timer), expire_unit, expire_unit);
			hmk_timerctnr_attach_nolock(&(ctnr->ctnr), hmk_cpu_timer_of(cpu_timer));
			hmk_cpu_timer_set_state(cpu_timer, HMK_CPU_TIMER_STATE_ONTREE);
		} else {
			err = E_HM_BUSY;
		}
	} else {
		err = E_HM_SRCH;
	}

	return err;
}

static inline
void hmk_cpu_timer_ctnr_remove_nolock(struct hmk_cpu_timer_ctnr_s *ctnr, struct hmk_cpu_timer_s *cpu_timer)
{
	hmk_timerctnr_detach_nolock(&(ctnr->ctnr), hmk_cpu_timer_of(cpu_timer));
	hmk_cpu_timer_set_state(cpu_timer, HMK_CPU_TIMER_STATE_FREE);
}

static int hmk_cpu_timer_detach_nolock(struct hmk_cpu_timer_s *cpu_timer)
{
	int err = E_HM_OK;
	struct hmk_cpu_timer_ctnr_s *ctnr = hmk_cpu_timer_ctnr_of(cpu_timer);

	if (hmk_cpu_timer_state_of(cpu_timer) == HMK_CPU_TIMER_STATE_ONTREE) {
		hmk_cpu_timer_ctnr_remove_nolock(ctnr, cpu_timer);
	} else {
		err = E_HM_NOOBJ;
	}

	return err;
}

static inline void cap_cpu_timer_destroy_nolock(struct cap_timer_s *cap_timer);

void hmk_cpu_timer_ctnr_cleanup(struct hmk_cpu_timer_ctnr_s *ctnr)
{
	struct hmk_timer_s *curr = NULL;
	struct hmk_timer_s *next = NULL;
	lock_cap_timer();
	hmk_timerctnr_for_each_timer_safe_nolock(curr, next, &(ctnr->ctnr)) {
		struct hmk_cpu_timer_s *cpu_timer = hmk_cpu_timer_of_timer(curr);
		struct cap_timer_s *cap_timer = container_of(cpu_timer, struct cap_timer_s, u.cpu_timer);
		cap_cpu_timer_destroy_nolock(cap_timer);
		hmk_cpu_timer_set_ctnr(cpu_timer, NULL);
	}
	unlock_cap_timer();
}

static void hmk_cpu_timer_handle_nolock(struct hmk_cpu_timer_s *cpu_timer)
{
	struct hmk_timer_handler_ret_s handler_ret;
	struct hmk_cpu_timer_ctnr_s *ctnr = hmk_cpu_timer_ctnr_of(cpu_timer);
	hmk_timer_handler_fn handler = hmk_timer_handler_of(hmk_cpu_timer_of(cpu_timer));

	if (hmk_cpu_timer_state_of(cpu_timer) == HMK_CPU_TIMER_STATE_ONTREE) {
		hmk_cpu_timer_ctnr_remove_nolock(ctnr, cpu_timer);
	}

	unlock_cap_timer();
	handler_ret = handler(hmk_cpu_timer_of(cpu_timer), hmk_cpu_timer_curr_exec_unit_of(cpu_timer));
	lock_cap_timer();
	if (!hmk_timeunit_eq(handler_ret.next_expire_clkid_unit, HMK_TIMEUNIT_MAX)) {
		hmk_cpu_timer_attach_nolock(cpu_timer, handler_ret.next_expire_clkid_unit);
	} else {
		hmk_cpu_timer_set_state(cpu_timer, HMK_CPU_TIMER_STATE_FREE);
	}
}

static void hmk_cpu_timer_ctnr_run_until(struct hmk_cpu_timer_ctnr_s *ctnr, struct hmk_timeunit_s exec_unit)
{
	struct hmk_timer_s *curr = NULL;
	struct hmk_timer_s *next = NULL;
	struct hmk_cpu_timer_s *curr_cpu_timer = NULL;
	struct hmk_cpu_timer_s *next_cpu_timer = NULL;
	DLIST_HEAD(expire_list);

	/* lock_cnode here, thus timer expire handler and
	 * timer operations will not execute concurrently.
	 */
	lock_cnode();
	lock_cap_timer();

	hmk_timerctnr_for_each_timer_safe_nolock(curr, next, &(ctnr->ctnr)) {
		struct hmk_cpu_timer_s *cpu_timer = hmk_cpu_timer_of_timer(curr);
		hmk_cpu_timer_set_curr_exec_unit(cpu_timer, exec_unit);
		if (!hmk_cpu_timer_expired(cpu_timer)) {
			break;
		}
		hmk_cpu_timer_ctnr_remove_nolock(ctnr, cpu_timer);
		hmk_timer_set_ctnrlinkdata(curr, (struct hmk_timer_ctnrlinkdata_s){0});
		dlist_insert_tail(&expire_list, &(curr->ctnrlinkdata.u.list_node));
	}

	dlist_for_each_entry_safe(curr_cpu_timer, next_cpu_timer, &expire_list,
				  struct hmk_cpu_timer_s, timer.ctnrlinkdata.u.list_node) {
		dlist_delete(&(curr_cpu_timer->timer.ctnrlinkdata.u.list_node));
		hmk_timer_set_ctnrlinkdata(hmk_cpu_timer_of(curr_cpu_timer), (struct hmk_timer_ctnrlinkdata_s){0});
		hmk_cpu_timer_handle_nolock(curr_cpu_timer);
	}

	unlock_cap_timer();
	unlock_cnode();
}

static inline
bool hmk_cpu_timer_ctnr_not_empty(struct hmk_cpu_timer_ctnr_s *ctnr)
{
	return (ctnr != NULL && !hmk_timerctnr_empty_nolock(&ctnr->ctnr));
}

static void thread_cpu_timer_intr_handler(struct tcb_s *tcb)
{
	struct hmk_cpu_timer_ctnr_s *ctnr = hmk_cpu_timer_ctnr_of_tcb(tcb);
	u64 execute_time = 0ULL;

	if (hmk_cpu_timer_ctnr_not_empty(ctnr)) {
		execute_time = tcb_get_execute_time(tcb);
		hmk_cpu_timer_ctnr_run_until(ctnr, hmk_timeunit(execute_time));
	}
}

static void process_cpu_timer_intr_handler(struct tcb_s *tcb)
{
	struct CNode_s *cnode = tcb_cnode_of(tcb);
	struct hmk_cpu_timer_ctnr_s *ctnr = hmk_cpu_timer_ctnr_of_cnode(cnode);
	u64 execute_time = 0ULL;

	if (hmk_cpu_timer_ctnr_not_empty(ctnr)) {
		execute_time = cnode_get_execute_time(cnode);
		hmk_cpu_timer_ctnr_run_until(ctnr, hmk_timeunit(execute_time));
	}
}

void hmk_cpu_timer_ctnr_handle_intr(struct tcb_s *tcb)
{
	thread_cpu_timer_intr_handler(tcb);
	process_cpu_timer_intr_handler(tcb);
}

static
struct hmk_timer_handler_ret_s hmk_cpu_timer_handler(struct hmk_timer_s *timer, struct hmk_timeunit_s curr_unit)
{
	struct hmk_timer_handler_ret_s ret = {0};

	struct hmk_timeunit_s next_expire_unit = HMK_TIMEUNIT_MAX;
	lock_cap_timer();
	struct hmk_cpu_timer_s *cpu_timer = hmk_cpu_timer_of_timer(timer);
	struct hmk_timeunit_s expire_unit = hmk_timer_hard_expire_unit_of(timer);
	struct hmk_timeunit_s interval_unit = hmk_cpu_timer_interval_unit_of(cpu_timer);
	if (!hmk_timeunit_eq(interval_unit, HMK_TIMEUNIT_ZERO)) {
		hmk_u64_t curr_runcount = hmk_cpu_timer_runcount_of(cpu_timer);
		hmk_u64_t runcount = hmk_interval_timer_next_step_count(
			expire_unit, curr_unit, interval_unit,
			/* The cpu timer does not need to prevent interrupt storms,
			 * because it is triggered in tick_timer_callback,
			 * thus pass zero as min_handle_interval_unit.
			 */
			HMK_TIMEUNIT_ZERO,
			&next_expire_unit);

		hmk_cpu_timer_set_runcount(cpu_timer, curr_runcount + runcount);
	} else {
		hmk_cpu_timer_set_runcount(cpu_timer, 0);
	}
	unlock_cap_timer();
	ret.next_expire_clkid_unit = next_expire_unit;

	struct cap_timer_s *cap_timer = container_of(cpu_timer, struct cap_timer_s, u.cpu_timer);
	if (!cap_timer_expire(cap_timer, interval_unit, curr_unit)) {
		ret.next_expire_clkid_unit = HMK_TIMEUNIT_MAX;
	}
	return ret;
}

static int
cap_cpu_timer_create(struct tcb_s *caller_tcb, struct CNode_s *caller_cnode,
		     struct cap_timer_s *cap_timer, unsigned long clk_id,
		     unsigned long target_cnode_idx, unsigned long target_tcb_cref)
{
	struct hmk_cpu_timer_s *cpu_timer = &cap_timer->u.cpu_timer;
	u32 cpu_timer_target_cnode_idx = (u32)target_cnode_idx;
	cref_t cpu_timer_target_tcb_cref = (cref_t)target_tcb_cref;
	if (cpu_timer_target_cnode_idx == 0U) {
		cpu_timer_target_cnode_idx = cnode_idx_of(caller_cnode);
	}
	if (cpu_timer_target_tcb_cref == 0) {
		cpu_timer_target_tcb_cref = tcb_cref_of(caller_tcb);
	}
	int ret = hmk_cpu_timer_create(cpu_timer, hmk_cpu_timer_handler, clk_id,
				       cpu_timer_target_cnode_idx, cpu_timer_target_tcb_cref);
	return ret;
}

static inline
void cap_cpu_timer_destroy_nolock(struct cap_timer_s *cap_timer)
{
	hmk_cpu_timer_detach_nolock(&cap_timer->u.cpu_timer);
	hmk_timer_destroy(hmk_cpu_timer_of(&cap_timer->u.cpu_timer));
	cap_timer_tcb_unlink(cap_timer);
}

static void
cap_cpu_timer_destroy(struct cap_timer_s *cap_timer)
{
	lock_cap_timer();
	cap_cpu_timer_destroy_nolock(cap_timer);
	unlock_cap_timer();
}

static struct hmk_cpu_timer_ctnr_s *hmk_cpu_timer_get_timer_ctnr(struct hmk_cpu_timer_s *cpu_timer)
{
	struct CNode_s *target_cnode = NULL;
	struct tcb_s *target_tcb = NULL;
	struct hmk_cpu_timer_ctnr_s *ctnr = NULL;

	target_cnode = cspace_lookup(cpu_timer->target_cnode_idx);
	if (target_cnode != NULL) {
		if (hmk_cpu_timer_is_thread(cpu_timer)) {
			struct capability_s *pcap = cnode_lookup_and_get_nolock(
					target_cnode, cpu_timer->target_tcb_cref, hmobj_Thread);
			if (!IS_PTR_ERR(pcap)) {
				target_tcb = tcb_of_cap(pcap);
				cap_refcnt_dec(pcap);
				ctnr = hmk_cpu_timer_ctnr_of_tcb(target_tcb);
			}
		} else {
			ctnr = hmk_cpu_timer_ctnr_of_cnode(target_cnode);
		}
	}

	return ctnr;
}

static int
cap_cpu_timer_start(struct cap_timer_s *cap_timer, struct tcb_s *tcb,
		    int flags, unsigned long long value_ns, unsigned long long interval_ns)
{
	int err = E_HM_OK;
	struct hmk_cpu_timer_s *cpu_timer;

	lock_cnode();

	cpu_timer = &cap_timer->u.cpu_timer;
	struct hmk_cpu_timer_ctnr_s *ctnr = hmk_cpu_timer_get_timer_ctnr(cpu_timer);

	lock_cap_timer();
	if (ctnr != NULL) {
		if (tcb->timer_state == (u16)TCB_TIMER_FREE) {
			hmk_cpu_timer_set_ctnr(cpu_timer, ctnr);
			hmk_cpu_timer_update_exec_unit_nolock(cpu_timer);

			struct hmk_timeunit_s first_unit = hmk_timeunit(value_ns);
			struct hmk_timeunit_s interval_unit = hmk_timeunit(interval_ns);
			if (!hmk_generic_timer_normalize_is_abstime(flags)) {
				first_unit = hmk_timeunit_add_saturation(
						hmk_cpu_timer_curr_exec_unit_of(cpu_timer), first_unit);
			}
			hmk_timer_set_flags(hmk_cpu_timer_of(cpu_timer), LSYSCALL_TIMER_ABSTIME);
			err = hmk_cpu_timer_attach_nolock(cpu_timer, first_unit);
			if (err == E_HM_OK) {
				hmk_cpu_timer_set_interval_unit(cpu_timer, interval_unit);
				hmk_cpu_timer_set_runcount(cpu_timer, -1);
				cap_timer_tcb_link(cap_timer, tcb);
			}
		} else {
#ifdef CONFIG_TIMER_FEATURE
			err = E_HM_OBJEXIST;
#else
			err = E_HM_INVAL;
#endif
		}
	} else {
		err = E_HM_SRCH;
	}

	if (err == E_HM_OK && hmk_cpu_timer_expired(cpu_timer)) {
		hmk_cpu_timer_handle_nolock(cpu_timer);
	}

	unlock_cap_timer();
	unlock_cnode();

	return err;
}

static int cap_cpu_timer_cancel(
		struct cap_timer_s *cap_timer,
		struct hmk_timeunit_s *remain_unit,
		struct hmk_timeunit_s *interval_unit)
{
	lock_cnode();
	lock_cap_timer();

	struct hmk_cpu_timer_s *cpu_timer = &cap_timer->u.cpu_timer;
	if (hmk_cpu_timer_state_of(cpu_timer) == HMK_CPU_TIMER_STATE_ONTREE) {
		hmk_cpu_timer_update_exec_unit_nolock(cpu_timer);
	}

	int err = hmk_cpu_timer_detach_nolock(cpu_timer);
	if (err == E_HM_NOOBJ) {
		err = E_HM_OK;
	}
	if (err == E_HM_OK) {
		cap_timer_tcb_unlink(cap_timer);
		*remain_unit = hmk_cpu_timer_remain_nolock(cpu_timer);
		*interval_unit = hmk_cpu_timer_interval_unit_of(cpu_timer);
	}
	unlock_cap_timer();
	unlock_cnode();

	return err;
}

static int cap_cpu_timer_remain(
		struct cap_timer_s *cap_timer,
		struct hmk_timeunit_s *remain_unit,
		struct hmk_timeunit_s *interval_unit)
{
	int err = E_HM_OK;

	lock_cnode();
	lock_cap_timer();

	struct hmk_cpu_timer_s *cpu_timer = &cap_timer->u.cpu_timer;
	if (hmk_cpu_timer_state_of(cpu_timer) == HMK_CPU_TIMER_STATE_ONTREE) {
		hmk_cpu_timer_update_exec_unit_nolock(cpu_timer);
		*remain_unit = hmk_cpu_timer_remain_nolock(cpu_timer);
		*interval_unit = hmk_cpu_timer_interval_unit_of(cpu_timer);
	}

	unlock_cap_timer();
	unlock_cnode();

	return err;
}

static u64 cap_cpu_timer_overrun_count(struct cap_timer_s *cap_timer)
{
	lock_cap_timer();
	struct hmk_cpu_timer_s *cpu_timer = &cap_timer->u.cpu_timer;
	u64 count = hmk_cpu_timer_runcount_of(cpu_timer);
	hmk_cpu_timer_set_runcount(cpu_timer, -1);
	unlock_cap_timer();
	return count;
}

const struct timer_ops_s cap_cpu_timer_ops = {
	.timer_create = cap_cpu_timer_create,
	.timer_destroy = cap_cpu_timer_destroy,
	.timer_start = cap_cpu_timer_start,
	.timer_cancel = cap_cpu_timer_cancel,
	.timer_remain = cap_cpu_timer_remain,
	.timer_overrun_count = cap_cpu_timer_overrun_count,
};

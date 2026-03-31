/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2020-2022. All rights reserved.
 * Description: Implementation of time
 * Author: Huawei OS Kernel Lab
 * Create: Sat Feb 29 11:31:37 2020
 */

#include <hmk/timer/timerctl.h>
#include <hmk/timer/timerctl_utils.h>

#include <hmkernel/tcb.h>
#include <hmkernel/klocks.h>

#include <hmk/log.h>

static
void nanosleep_unset_remain_time_ptr(struct tcb_s *tcb)
{
	struct actv_unblock_s *unblock = tcb_curr_actv_unblock_of(tcb);
	if (actv_unblock_rmtime_is_ptr_set(unblock)) {
		actv_unblock_rmtime_unset_ptr(unblock);
	}
}

static
int nanosleep_set_remain_time_ptr(struct tcb_s *tcb, void *remain_urp)
{
	int err = E_HM_OK;
	struct actv_unblock_s *unblock = tcb_curr_actv_unblock_of(tcb);

	if (tcb_is_32bit(tcb)) {
		actv_unblock_rmtime_set_ptr(unblock, remain_urp, RMTIME_TYPE_REM32);
	} else {
		actv_unblock_rmtime_set_ptr(unblock, remain_urp, RMTIME_TYPE_REM);
	}

	return err;
}

static
int nanosleep_set_retval_hmsigintr(struct tcb_s *caller)
{
	int err;
	bool is_lsyscall = arch_uctx_is_lsyscall(tcb_curr_uctx_of(caller));
	if (is_lsyscall) {
		tcb_set_retval(caller, -hmerrno2posix(E_HM_RESTARTBLOCK));
		set_need_postproc(arch_current_cpu_local());
		err = E_HM_RETVAL;
	} else {
		err = E_HM_RESTARTBLOCK;
	}

	return err;
}

static
int nanosleep_remain_copy_to_user(
		struct tcb_s *caller, void __user *remain_urp, struct hmk_timeunit_s rem_unit)
{
	int err;

	struct ktimespec kts = timeunit_to_ktimespec(rem_unit);
	if (tcb_is_32bit(caller)) {
		struct ktimespec32 kts32 = ktimespec_to_ktimespec32(kts);
		err = copy_to_user_faultin(remain_urp, &kts32, sizeof(kts32));
	} else {
		err = copy_to_user_faultin(remain_urp, &kts, sizeof(kts));
	}

	return err;
}

static
int nanosleep_request_copy_from_user(struct tcb_s *caller, const void __user *request, struct hmk_timeunit_s *unit_rp)
{
	int err = E_HM_OK;

	struct ktimespec kts;
	if (tcb_is_32bit(caller)) {
		struct ktimespec32 kts32;
		err = copy_from_user_faultin(&kts32, request, sizeof(kts32));
		if (err == E_HM_OK) {
			kts = ktimespec32_to_ktimespec(kts32);
		}
	} else {
		err = copy_from_user_faultin(&kts, request, sizeof(kts));
	}

	if (err == E_HM_OK) {
		err = nanosleep_request_check(kts);
		if (err == E_HM_OK) {
			*unit_rp = ktimespec_to_timeunit(kts);
		}
	}

	return err;
}

static
struct hmk_timer_handler_ret_s sleep_timer_callback(struct hmk_timer_s *timer, struct hmk_timeunit_s curr_unit)
{
	struct hmk_timer_handler_ret_s ret = { HMK_TIMEUNIT_MAX };

	struct tcb_s *tcb = tcb_of_block_generic_timer(timer);
	bool is_lsyscall = arch_uctx_is_lsyscall(tcb_curr_uctx_of(tcb));
	int errno = is_lsyscall ? -hmerrno2posix(E_HM_OK) : E_HM_OK;

	UNUSED(curr_unit);

	tcb_lock(tcb);
	if (tcb_state_of(tcb) == TCB_STATE_BLOCKED && tcb_block_reason_of(tcb) == TCB_BLOCK_SLEEP) {
		tcb_unblock(tcb, TCB_BLOCK_SLEEP, errno);
	}
	nanosleep_unset_remain_time_ptr(tcb);
	tcb_unlock(tcb);

	return ret;
}

static
int nanosleep_add_timer(
		struct tcb_s *caller,
		int lsys_clkid, enum hmk_timeunit_clockid_e clkid, int flags,
		struct hmk_timeunit_s clk_unit, struct hmk_timeunit_s rem_unit)
{
	UNUSED(rem_unit);
	struct hmk_timeunit_s slack_unit = HMK_TIMEUNIT_ZERO;

	tcb_block(caller, TCB_BLOCK_SLEEP);

	/* Last time, the tcb's timer is unknown. so we reuse the previous to remove */
	struct hmk_timer_s *prev_used_timer = tcb_block_generic_timer_of(caller);
	(void)hmk_timer_destroy(prev_used_timer);

	/* This time, we re initilize it to the default case */
	tcb_block_timer_init(caller);
	struct hmk_timer_s *timer = tcb_block_generic_timer_of(caller);

	(void)hmk_timer_create(sleep_timer_callback, HMK_TIMER_USAGE_LSYSCALL_SLEEP, lsys_clkid, clkid, flags, timer);

#ifdef CONFIG_TIMER_SLACK
	slack_unit = hmk_timerctl_slack_relative_unit(caller, rem_unit);
#endif

	hmk_timer_attach(timer, clk_unit, slack_unit);
	return E_HM_RETVAL;
}

static
int nanosleep_remain_needcopy(
		struct tcb_s *caller, void __user *remain_urp,
		int lsys_clkid, enum hmk_timeunit_clockid_e clkid, int flags,
		struct hmk_timeunit_s clk_unit, struct hmk_timeunit_s rem_unit)
{
	int err;

	err = tcb_check_blockable(caller);
	if (err == E_HM_HMSIGINTR) {
		err = nanosleep_remain_copy_to_user(caller, remain_urp, rem_unit);
		if (err == E_HM_OK) {
			err = nanosleep_set_retval_hmsigintr(caller);
		}
	} else if (err != E_HM_OK) {
		int ret = nanosleep_remain_copy_to_user(caller, remain_urp, rem_unit);
		if (ret != E_HM_OK) {
			err = ret;
		}
	} else {
		err = nanosleep_set_remain_time_ptr(caller, remain_urp);
	}

	if (err == E_HM_OK) {
		if (hmk_timeunit_of(rem_unit) != 0ULL) {
			err = nanosleep_add_timer(caller, lsys_clkid, clkid, flags, clk_unit, rem_unit);
		} else {
			nanosleep_unset_remain_time_ptr(caller);
		}
	}

	return err;
}

static int nanosleep_remain_nocopy(
		struct tcb_s *caller,
		int lsys_clkid, enum hmk_timeunit_clockid_e clkid, int flags,
		struct hmk_timeunit_s clk_unit, struct hmk_timeunit_s rem_unit)
{
	int err;

	err = tcb_check_blockable(caller);
	if (err == E_HM_HMSIGINTR) {
		err = nanosleep_set_retval_hmsigintr(caller);
	}

	if (err == E_HM_OK && hmk_timeunit_of(rem_unit) != 0ULL) {
		err = nanosleep_add_timer(caller, lsys_clkid, clkid, flags, clk_unit, rem_unit);
	}

	return err;
}

static int nanosleep_remain(
		struct tcb_s *caller, void __user *remain_urp,
		int lsys_clkid, enum hmk_timeunit_clockid_e clkid, int flags,
		struct hmk_timeunit_s clk_unit, struct hmk_timeunit_s rem_unit)
{
	int err = E_HM_OK;

	struct actv_s *caller_actv = tcb_curr_actv_of_nolock(caller);
	if (remain_urp != NULL) {
		caller_actv->lsyscall.args.restart_block.nanosleep.remain_urp = remain_urp;
		err = nanosleep_remain_needcopy(caller, remain_urp, lsys_clkid, clkid, flags, clk_unit, rem_unit);
	} else {
		caller_actv->lsyscall.args.restart_block.nanosleep.remain_urp = NULL;
		err = nanosleep_remain_nocopy(caller, lsys_clkid, clkid, flags, clk_unit, rem_unit);
	}

	return err;
}

static int nanosleep_request_read(
		struct tcb_s *caller, const void __user *request,
		struct hmk_timeunit_s *unit_rp)
{
	int err;

	if (request == NULL) {
		err = E_HM_POSIX_FAULT;
	} else {
		err = nanosleep_request_copy_from_user(caller, request, unit_rp);
	}
	return err;
}

struct tcb_s *hmk_timerctl_lsyscall_clock_nanosleep(
		struct tcb_s *caller, int lsys_clkid,
		int abs_flag, const void __user *request, void __user *remain_urp)
{
	int err = E_HM_OK;
	struct hmk_timeunit_s request_unit = HMK_TIMEUNIT_MAX;

	err = nanosleep_request_read(caller, request, &request_unit);
	if (err != E_HM_OK) {
		klog_warn("time transfer failed\n");
	} else if (lsys_clkid != (int)LSYSCALL_CLOCK_REALTIME &&
		   lsys_clkid != (int)LSYSCALL_CLOCK_MONOTONIC) {
		if (lsys_clkid == (int)LSYSCALL_CLOCK_THREAD_CPUTIME_ID) {
			err = E_HM_OPNOTSUPP;
		} else {
			klog_warn("unsupported lsys_clkid=%d\n", lsys_clkid);
			err = E_HM_INVAL;
		}
	} else {
		/* No action required */
	}

	enum hmk_timeunit_clockid_e expire_clkid = HMK_TIMEUNIT_CLOCKID_MAX;
	struct hmk_timeunit_s expire_clk_unit = HMK_TIMEUNIT_MAX;
	struct hmk_timeunit_s expire_rem_unit = HMK_TIMEUNIT_MAX;
	if (err == E_HM_OK) {
		err = hmk_generic_timer_normalize_clock_expire(lsys_clkid, abs_flag, request_unit, &expire_clkid, &expire_clk_unit);
		if (err == E_HM_OK) {
			expire_rem_unit = hmk_timeunit_sub_saturation(expire_clk_unit, hmk_time_clockid_read(expire_clkid));
		}
	}

	tcb_lock(caller);
	if (err == E_HM_OK) {
		err = nanosleep_remain(
			caller, remain_urp, lsys_clkid, expire_clkid, (int)((unsigned int)abs_flag & LSYSCALL_TIMER_ABSTIME),
			expire_clk_unit, expire_rem_unit);
	}
	tcb_unlock(caller);

	return ERR_TO_TCB(err);
}

struct tcb_s *hmk_timerctl_lsyscall_nanosleep(
		struct tcb_s *caller, const void __user *request, void __user *remain_urp)
{
	struct tcb_s *tcb = hmk_timerctl_lsyscall_clock_nanosleep(
			caller, LSYSCALL_CLOCK_MONOTONIC, 0, request, remain_urp);
	return tcb;
}

static int nanosleep_restart_block(struct restart_block *rb)
{
	int err = E_HM_OK;
	struct tcb_s *caller = tcb_current();
	struct hmk_timer_s *timer = tcb_block_generic_timer_of(caller);
	int flags = hmk_timer_flags_of(timer);

	/* Note: in restart, we should keep the slack instead of treat it into the hard limit */
	int expire_lsys_clkid = rb->nanosleep.expire_lsys_clkid;
	enum hmk_timeunit_clockid_e expire_clkid = rb->nanosleep.expire_clkid;
	struct hmk_timeunit_s expire_clk_unit = rb->nanosleep.expire_clk_unit;
	struct hmk_timeunit_s expire_rem_unit =
		hmk_timeunit_sub_saturation(expire_clk_unit, hmk_time_clockid_read(expire_clkid));
	if (hmk_timeunit_of(expire_rem_unit) != 0ULL) {
		tcb_lock(caller);
		if (err == E_HM_OK) {
			tcb_set_in_restart_block(caller, true);
			err = nanosleep_remain(
				caller, rb->nanosleep.remain_urp,
				expire_lsys_clkid, expire_clkid, flags, expire_clk_unit, expire_rem_unit);
			tcb_set_in_restart_block(caller, false);
		}
		tcb_unlock(caller);
	}

	return err;
}

static void nanosleep_copyout_remain_time(struct tcb_s *tcb, long long sec, long long nsec)
{
	struct actv_unblock_s *unblock = tcb_curr_actv_unblock_of(tcb);

	if (actv_unblock_rmtime_is_ptr_set(unblock)) {
		if (tcb_is_32bit(tcb)) {
			actv_unblock_rmtime_set_rem32(unblock, (s32)sec, (s32)nsec);
		} else {
			actv_unblock_rmtime_set_rem(unblock, sec, nsec);
		}
		actv_unblock_set_actions(unblock, ACTV_UNBLOCK_ACT_RMTIME_COPYOUT);
	}
}

bool hmk_timerctl_lsyscallint_nanosleep(struct tcb_s *tcb)
{
	bool ret = false;
	struct hmk_timer_s *timer = NULL;

	timer = tcb_block_generic_timer_of(tcb);
	/*
	 * When interrupted by a signal, the pending timer should be detached.
	 * Set RMTIME_COPYOUT restore hook. When the interrupted tcb is reshculed
	 * copy remaining time to user space.
	 */
	tcb_lock(tcb);
	if (hmk_timer_try_detach(timer) == E_HM_OK) {
		struct actv_s *caller_actv = tcb_curr_actv_of_nolock(tcb);

		struct hmk_timeunit_s remain_unit = hmk_timer_remain(timer);
		long long remain_sec = (long long)hmk_timeunit_sec_of(remain_unit);
		long long remain_nsec = (long long)hmk_timeunit_nsec_of(remain_unit);
		/* The remain argument is unused, and unnecessary, when flags is TIMER_ABSTIME.
		 * (An absolute sleep can be restarted using the same request argument.)
		 */
		if (!hmk_generic_timer_normalize_is_abstime(hmk_timer_flags_of(timer))) {
			nanosleep_copyout_remain_time(tcb, remain_sec, remain_nsec);
		}
		if (hmk_timeunit_of(remain_unit) != 0ULL) {
			caller_actv->lsyscall.args.restart_block.fn = nanosleep_restart_block;
			caller_actv->lsyscall.args.restart_block.nanosleep.expire_lsys_clkid = hmk_timer_lsys_clkid_of(timer);
			caller_actv->lsyscall.args.restart_block.nanosleep.expire_clkid = hmk_timer_clkid_of(timer);
			caller_actv->lsyscall.args.restart_block.nanosleep.expire_clk_unit = hmk_timer_hard_expire_unit_of(timer);
			actv_set_lsyscall_arg_type(&caller_actv->lsyscall,
						   ACTV_LSYSCALL_ARG_TYPE_RESTART_SYSCALL);
		}
		ret = true;
	}
	tcb_unlock(tcb);

	return ret;
}

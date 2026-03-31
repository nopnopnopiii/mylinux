/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: sysfast rtc
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr 22 09:48:03 2024
 */

#include <hmk/timer/timerctl.h>

#include <hmkernel/time.h>
#include <hmkernel/rtc.h>
#include <hmkernel/tcb.h>
#include <hmkernel/uaccess.h>
#include <hmkernel/capability/cap_timer.h>
#include <hmkernel/capability/cap_permission.h>
#include <hmkernel/timer/timerfd.h>

#include "suspend_resume.h"

__lltexport
u64 global_rtc_lastts = 0ULL;

static
bool rtc_is_need_copy_ctrl_from_user(enum __rtc_ops op)
{
	bool is_need;

	switch(op) {
	case __RTC_SET_TIME:
	case __RTC_SET_ALARM:
	case __RTC_SET_IRQ:
		is_need = true;
		break;
	default:
		is_need = false;
		break;
	}

	return is_need;
}

static
int rtc_copy_ctrl_from_user(enum __rtc_ops op, struct __rtc_time_s __user *rtc_arg_urp, struct __rtc_time_s *rtc_arg_rp)
{
	int ret = E_HM_OK;

	if (rtc_is_need_copy_ctrl_from_user(op)) {
		ret = copy_from_user_faultin(rtc_arg_rp, rtc_arg_urp, sizeof(struct __rtc_time_s));
		if ((ret == E_HM_OK) && (rtc_arg_rp->sec > MAX_RTC_SET_LIMIT_SEC)) {
			ret = E_HM_INVAL;
		}
	}

	return ret;
}

static
bool rtc_is_need_copy_ctrl_to_user(enum __rtc_ops op)
{
	bool is_need;

	switch(op) {
	case __RTC_READ_TIME:
	case __RTC_READ_ALARM:
	case __RTC_READ_OFFSET:
	case __RTC_READ_PID_AND_NAME:
		is_need = true;
		break;
	default:
		is_need = false;
		break;
	}

	return is_need;
}

static
int rtc_copy_ctrl_to_user(enum __rtc_ops op, struct __rtc_time_s __user *rtc_arg_urp, struct __rtc_time_s *rtc_arg_rp)
{
	int ret = E_HM_OK;

	if (rtc_is_need_copy_ctrl_to_user(op)) {
		ret = copy_to_user_faultin(rtc_arg_urp, rtc_arg_rp, sizeof(struct __rtc_time_s));
	}

	return ret;
}

/*
 * Read the current second from rtc device.
 */
static __notnull
int rtc_ops_read_time(struct __rtc_time_s *rtc_arg_rp)
{
	int err = E_HM_OK;

	if (err == E_HM_OK) {
		struct hmk_timereal_s curr_rtc_unit = hmk_timereal(HMK_TIMEUNIT_MAX);
		err = hmk_time_rtc_time_read_nolock(&curr_rtc_unit);
		if (err == E_HM_OK) {
			rtc_arg_rp->sec = hmk_timeunit_sec_of(hmk_timereal_of(curr_rtc_unit));
		}
	}

	return err;
}

/*
 * Set the second of rtc device.
 */
static
int rtc_ops_set_time(struct __rtc_time_s *rtc_arg_rp)
{
	int err = E_HM_OK;
	u64 sec = rtc_arg_rp->sec;

	if (err == E_HM_OK && sec > MAX_RTC_SET_LIMIT_SEC) {
		err = E_HM_INVAL;
	}

	if (err == E_HM_OK) {
		err = hmk_time_rtc_time_set_nolock(hmk_timereal(hmk_timeunit_sns(sec, 0)));
	}
	if (err == E_HM_OK) {
		global_rtc_lastts = (u64)sec;
	}
	return err;
}

static
int rtc_ops_set_irq(struct __rtc_time_s *rtc_arg_rp)
{
	bool enable = rtc_arg_rp->enable;
	int ret;

	if (enable != 0) {
		ret = hmk_time_rtc_event_enable_nolock();
	} else {
		ret = hmk_time_rtc_event_disable_nolock();
	}
	return ret;
}

/*
 * Read the alarm second from rtc device
 */
static
int rtc_ops_read_alarm(struct __rtc_time_s *rtc_arg_rp)
{
	struct hmk_timereal_s curr_event_unit = {0};
	int err = hmk_time_rtc_event_read_nolock(&curr_event_unit);

	struct hmk_timedev_rtc_status_s curr_status = {0};
	if (err == E_HM_OK) {
		err = hmk_time_rtc_status_read_nolock(&curr_status);
	}
	if (err == E_HM_OK) {
		rtc_arg_rp->sec = hmk_timeunit_sec_of(hmk_timereal_of(curr_event_unit));
		rtc_arg_rp->pending = curr_status.pending;
		rtc_arg_rp->enable = curr_status.enable;
	}
	return err;
}

/*
 * Set the alarm second to rtc device
 */
static
int rtc_ops_set_alarm(struct __rtc_time_s *rtc_arg_rp)
{
	int err = E_HM_OK;
	u64 sec = rtc_arg_rp->sec;

	if (err == E_HM_OK && sec > MAX_RTC_SET_LIMIT_SEC) {
		err = E_HM_INVAL;
	}
	if (err == E_HM_OK) {
		struct hmk_timereal_s now_real_unit;
		err = hmk_time_rtc_time_read_nolock(&now_real_unit);
		if (err == E_HM_OK) {
			if (sec <= hmk_timeunit_sec_of(hmk_timereal_of(now_real_unit))) {
				err = E_HM_INVAL;
			}
		}
	}
	if (err == E_HM_OK) {
		err = hmk_time_rtc_event_set_nolock(hmk_timereal(hmk_timeunit_sns(sec, 0)));
	}
	if (err == E_HM_OK) {
		err = rtc_ops_set_irq(rtc_arg_rp);
	}
	return err;
}

static
int rtc_ops_read_offset(struct __rtc_time_s *rtc_arg_rp)
{
	int err = E_HM_OK;
	rtc_arg_rp->sec = 0;
	return err;
}

#if defined(CONFIG_TIMERKIT_LEVEL_TIMER)
static
struct tcb_s *alarm_timer_tcb_of(struct hmk_timer_s *timer)
{
	struct tcb_s *tcb = NULL;

	enum hmk_timer_usage_e usage = hmk_timer_usage_of(timer);
	if (usage == HMK_TIMER_USAGE_PTIMER || usage == HMK_TIMER_USAGE_PTIMER_ALARM) {
		struct hmk_interval_timer_s *interval_timer = hmk_interval_timer_of_timer(timer);
		struct cap_timer_s *cap_timer =	container_of(interval_timer, struct cap_timer_s, u.interval_timer);
		tcb = cap_timer->link_tcb;
	} else if (usage == HMK_TIMER_USAGE_LSYSCALL_FUTEX) {
		tcb = tcb_of_block_generic_timer(timer);
	} else {
			/* no action required */
	}
	return tcb;
}

void alarm_timer_next_pid_and_name(int *pid_rp, char *name_rp)
{
	struct hmk_timereal_s expire_real_unit = {0};
	struct hmk_alarm_timer_s *next_timer = hmk_alarm_timer_first(&expire_real_unit);

	if (next_timer != NULL) {
		enum hmk_timer_usage_e usage = hmk_timer_usage_of(&next_timer->timer);
		struct tcb_s *tcb = alarm_timer_tcb_of(&next_timer->timer);
		struct hmk_timeunit_s rem = hmk_timereal_diff_saturation(expire_real_unit, hmk_time_real_read());

		if (!hmk_timeunit_le(rem, ALARM_TIMERQUEUE_SUSPEND_MIN_INTERVAL_TO_NEXT)) {
			if (tcb != NULL) {
				(void)strncpy(name_rp, tcb_name_of(tcb), ALARMTIMER_OWNER_NAME_LEN - 1);
				*pid_rp = (int)(*tcb_miscdata_of(tcb, MISCDATA_TCB_PID));
			} else if (usage == HMK_TIMER_USAGE_TIMERFD || usage == HMK_TIMER_USAGE_TIMERFD_ALARM) {
				struct timerfd_timer_s *timerfd_timer = timerfd_timer_of_timer(&next_timer->timer);
				(void)strncpy(name_rp, timerfd_timer->thread_name, ALARMTIMER_OWNER_NAME_LEN - 1);
				*pid_rp = timerfd_timer->thread_pid;
			}
		}
	}
}
#endif

static
int rtc_ops_read_pid_and_name(struct __rtc_time_s *rtc_arg_rp)
{
	alarm_timer_next_pid_and_name(&rtc_arg_rp->pid, rtc_arg_rp->name);
	return E_HM_OK;
}

struct tcb_s *hmk_timerctl_sysfast_rtc_time_ctrl(
		struct tcb_s *caller, struct __rtc_time_s __user *rtc_arg_urp, enum __rtc_ops op)
{
	int ret = E_HM_OK;
	struct __rtc_time_s rtc_arg = {0};

#ifndef __HOST_LLT__
	ret = permission_check(tcb_curr_cnode_of(caller), NULL, CPERMISSION_ALARM_TIMER);
#endif
	if (ret == E_HM_OK) {
		ret = rtc_copy_ctrl_from_user(op, rtc_arg_urp, &rtc_arg);
	}

	if (ret == E_HM_OK) {
		switch(op) {
		case __RTC_READ_TIME:
			ret = rtc_ops_read_time(&rtc_arg);
			break;
		case __RTC_SET_TIME:
			/* Note: add log */
			ret = rtc_ops_set_time(&rtc_arg);
			break;
		case __RTC_READ_ALARM:
			ret= rtc_ops_read_alarm(&rtc_arg);
			break;
		case __RTC_SET_ALARM:
			ret = rtc_ops_set_alarm(&rtc_arg);
			break;
		case __RTC_SET_IRQ:
			ret = rtc_ops_set_irq(&rtc_arg);
			break;
		case __RTC_READ_OFFSET:
			ret = rtc_ops_read_offset(&rtc_arg);
			break;
		case __RTC_READ_PID_AND_NAME:
			ret = rtc_ops_read_pid_and_name(&rtc_arg);
			break;
		default:
			ret = E_HM_NOSYS;
			break;
		}
	}

	if (ret == E_HM_OK) {
		ret = rtc_copy_ctrl_to_user(op, rtc_arg_urp, &rtc_arg);
	}

	return ERR_TO_TCB(ret);
}

u64 hmk_timerctl_rtc_read_lastts(void)
{
	return global_rtc_lastts;
}

u64 hmk_timerctl_rtc_read_offset(void)
{
	return 0;
}

int hmk_timerctl_rtc_read_sec(u32 *sec)
{
	int err = E_HM_OK;
	if (sec == NULL) {
		err = E_HM_INVAL;
	}
	if (err == E_HM_OK) {
		struct __rtc_time_s rtc_arg = {0};
		err = rtc_ops_read_time(&rtc_arg);
		*sec = rtc_arg.sec;
	}
	return err;
}

int hmk_timerctl_rtc_set_sec(u32 sec)
{
	struct __rtc_time_s rtc_arg = {
		.sec = sec,
	};
	int err = rtc_ops_set_time(&rtc_arg);
	return err;
}

bool hmk_timerctl_rtc_device_exist(void)
{
	return hmk_time_rtc_exist();
}

int hmk_timerctl_rtc_enable_alarm_irq(void)
{
	struct __rtc_time_s rtc_arg = {
		.enable = 1,
	};
	int err = rtc_ops_set_irq(&rtc_arg);
	return err;
}

int hmk_timerctl_rtc_disable_alarm_irq(void)
{
	struct __rtc_time_s rtc_arg = {
		.enable = 0,
	};
	int err = rtc_ops_set_irq(&rtc_arg);
	return err;
}

int hmk_timerctl_rtc_read_alarm(struct __rtc_time_s *rtc_alarm_rp)
{
	struct __rtc_time_s rtc_arg = {0};
	int err = E_HM_OK;
	if (rtc_alarm_rp == NULL) {
		err = E_HM_INVAL;
	}
	if (err == E_HM_OK) {
		err = rtc_ops_read_alarm(&rtc_arg);
	}
	if (err == E_HM_OK) {
		rtc_alarm_rp->sec = rtc_arg.sec;
		rtc_alarm_rp->pending = rtc_arg.pending;
		rtc_alarm_rp->enable = rtc_arg.enable;
	}
	return err;
}

int hmk_timerctl_rtc_set_alarm(u32 sec, unsigned int enable)
{
	int err = E_HM_OK;
	if (enable) {
		err = hmk_timerctl_rtc_enable_alarm_irq();
		if (err == E_HM_OK) {
			struct __rtc_time_s rtc_arg = {
				.sec = sec,
			};
			err = rtc_ops_set_alarm(&rtc_arg);
		}
	} else {
		err = hmk_timerctl_rtc_disable_alarm_irq();
	}
	return err;
}

#ifdef CONFIG_HISI_TIMERKIT_STR_TYPE
int hmk_timerctl_rtc_read_str_status(void)
{
	return hmk_time_rtc_str_status_read_nolock();
}
#endif /* CONFIG_HISI_TIMERKIT_STR_TYPE */

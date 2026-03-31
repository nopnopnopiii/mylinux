/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: suspend resume
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr 22 15:02:22 2024
 */

#include <hmk/timer/timerctl.h>

#include "suspend_resume.h"

#include <hmkernel/smp.h>
#include <hmkernel/drivers/pm_suspend.h>
#include <hmkernel/timer/alarm_timer.h>

#ifdef CONFIG_KERNEL_PM_SUSPEND
static
int timerctl_rato_pm_dev_suspend(struct pm_dev_s *pm_dev)
{
	UNUSED(pm_dev);

	unsigned int cpuid = smp_current_cpu_id();
	int err = hmk_time_rato_percpu_suspend_nolock(cpuid);
	return err;
}

static
void timerctl_rato_pm_dev_resume(struct pm_dev_s *pm_dev)
{
	UNUSED(pm_dev);

	unsigned int cpuid = smp_current_cpu_id();
	(void)hmk_time_rato_percpu_resume_nolock(cpuid);
}

__lltexport
struct pm_dev_s timerctl_rato_pm_dev = {
	.name = "clock-dev",
	.list = DLIST_HEAD_INIT(timerctl_rato_pm_dev.list),
	.suspend = timerctl_rato_pm_dev_suspend,
	.resume = timerctl_rato_pm_dev_resume,
#ifdef CONFIG_KERNEL_PM_HIBERNATION
	.freeze = timerctl_rato_pm_dev_suspend,
	.thaw = timerctl_rato_pm_dev_resume,
	.restore = timerctl_rato_pm_dev_resume,
#endif
};

static
void timerctl_rato_pm_dev_register(void)
{
	/* First register should always success */
	pm_cpu_dev_register(&timerctl_rato_pm_dev);
}

#if defined(CONFIG_TIMERKIT_LEVEL_TIMER)

static
int timerctl_alarm_pm_suspend(struct pm_dev_s *pm_dev)
{
	UNUSED(pm_dev);
	int err = hmk_alarm_timer_suspend(
			ALARM_TIMERQUEUE_SUSPEND_MIN_INTERVAL_TO_LAST,
			ALARM_TIMERQUEUE_SUSPEND_MIN_INTERVAL_TO_NEXT);
	if (err == E_HM_NOOBJ) {
		err = E_HM_OK;
	}
	return err;
}

static
void timerctl_alarm_pm_resume(struct pm_dev_s *pm_dev)
{
	UNUSED(pm_dev);
	(void)hmk_alarm_timer_resume();
}

static
struct pm_dev_s timerctl_alarm_pm_dev = {
	.name = "alarm-timer",
	.list = DLIST_HEAD_INIT(timerctl_alarm_pm_dev.list),
	.suspend = timerctl_alarm_pm_suspend,
	.resume = timerctl_alarm_pm_resume,
#ifdef CONFIG_KERNEL_PM_HIBERNATION
	.freeze = NULL,
	.thaw = NULL,
	.restore = NULL,
#endif
};

#endif

static
void timerctl_alarm_pm_dev_register(void)
{
#ifdef CONFIG_RTC

#if !defined(CONFIG_TIMERKIT_LEVEL_TIMER)
	alarm_timer_pm_dev_register();
#else
	int err = pm_dev_register(&timerctl_alarm_pm_dev);
	BUG_ON(err < 0);
#endif

#endif
}

void timerctl_suspend_resume_init(void)
{
#ifdef __HOST_LLT__
	llt_pm_dev_unregister();
#endif
	timerctl_rato_pm_dev_register();
	timerctl_alarm_pm_dev_register();
}

#else
void timerctl_suspend_resume_init(void)
{
}
#endif

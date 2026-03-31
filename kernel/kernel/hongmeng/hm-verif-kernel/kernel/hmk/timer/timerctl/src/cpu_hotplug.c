/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2019-2020. All rights reserved.
 * Description: Vtimedev vtimer
 * Author: Huawei OS Kernel Lab
 * Create: Tue Dec 31 07:30:40 2019
 */

#include <hmk/timer/timerctl.h>

#include <hmkernel/cpu.h>
#include <hmkernel/module.h>
#include <hmkernel/drivers/pm_cpu.h>
#include <hmkernel/smp.h>

#include <hmasm/smp.h>

#include "cpu_hotplug.h"

static
void timerctl_cpu_hotplug_handler(struct knotifier_obj *knobj, int value, void *private)
{
	UNUSED(knobj, private);
	int err;
	unsigned int cpuid = smp_current_cpu_id();

	hwdogfeed_timer_maybe_add();

	if (value == (int)PM_CPU_HOTPLUG_DOWN) {
		unsigned int target_cpuid = (unsigned int)cpuset_first_cpu(cpu_online_set());
		err = hmk_timerctl_percpu_migrate_timers(cpuid, target_cpuid);
		if (err < 0) {
			klog_error("migrate timers failed %d\n", err);
		}
		hmk_timerctl_shut_stop_percpu(cpuid);
	} else if (value == (int)PM_CPU_SUSPEND_DOWN) {
		hmk_timerctl_percpu_cancel(cpuid);
	}
}

static struct knotifier_obj timerctl_cpu_hotplug_knobj = {
	.list = DLIST_HEAD_INIT(timerctl_cpu_hotplug_knobj.list),
	.handler = timerctl_cpu_hotplug_handler,
	.prio = 0,
};

int hmk_timerctl_cpu_hotplug_init(void)
{
	NOFAIL(cpu_hotplug_register_notif(&timerctl_cpu_hotplug_knobj));
	return E_HM_OK;
}

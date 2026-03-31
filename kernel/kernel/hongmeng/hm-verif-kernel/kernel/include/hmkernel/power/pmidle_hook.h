/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Export header file of cpufreq hook.
 * Create: Fri Feb 21 17:12:12 2025
 */

#ifndef PMIDLE_HOOK_H
#define PMIDLE_HOOK_H

#include <uapi/hmkernel/power/idle.h>
#include <mapi/hmkernel/lite_hook.h>

LITE_HOOK_DECLARE_VOID(hisi_pm_idle_operate_hook,
	LH_PROTO(u64 curr_time, unsigned int cpu, vatomic32_t *deep_idle_cpuset),
	LH_ARGS(curr_time, cpu, deep_idle_cpuset, deep_idle));

LITE_HOOK_DECLARE_VOID(hisi_pm_idle_update_hook,
	LH_PROTO(unsigned int cpu, void __user *stat),
	LH_ARGS(cpu, stat));

LITE_HOOK_DECLARE_VOID(hisi_pm_idle_enter_hook,
	LH_PROTO(unsigned int cpu, u32 state, struct __idle_sys_stat *stat),
	LH_ARGS(cpu, state, stat));

LITE_HOOK_DECLARE_VOID(hisi_pm_idle_exit_hook,
	LH_PROTO(unsigned int cpu, u32 state, struct __idle_sys_stat *stat),
	LH_ARGS(cpu, state, stat));
#endif

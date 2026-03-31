/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: timer adapter
 * Author: Huawei OS Kernel Lab
 * Create: Thu Apr 11 15:12:25 2024
 */
#ifndef HMK_TIMER_TIMER___ADAPTER_H
#define HMK_TIMER_TIMER___ADAPTER_H

#include <hmkernel/klocks.h>
#include <hmkernel/cpuset.h>

cpuset_t hmk_sched_idle_cpuset(void);

void hmk_sched_unihb_notify(cpuset_t cpuset);

#endif

/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: timer import
 * Author: Huawei OS Kernel Lab
 * Create: Thu Apr 11 15:12:25 2024
 */
#include "adapter.h"

#include <hmkernel/scheduler.h>
#include <hmkernel/sched/sched.h>

cpuset_t hmk_sched_idle_cpuset(void)
{
	return get_idle_cpuset();
}

void hmk_sched_unihb_notify(cpuset_t cpuset)
{
	notify_cpuset_with_flag(cpuset, IPI_FLAG_TIMER_SLACK_UNIHB);
}

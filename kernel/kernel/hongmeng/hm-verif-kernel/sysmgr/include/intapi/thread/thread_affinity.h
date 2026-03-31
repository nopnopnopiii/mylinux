/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Thread affinity interface header file
 * Author: Huawei OS Kernel Lab
 * Create: Thur Feb 27 20:25:40 2025
 */

#ifndef H_SYSMGR_INCLUDE_THREAD_AFFINITY_H
#define H_SYSMGR_INCLUDE_THREAD_AFFINITY_H

#include <hmkernel/cpuset.h>

int thread_set_current_affinity(__cpuset_t cpuset);
int thread_get_current_affinity(__cpuset_t *cpuset);

#endif

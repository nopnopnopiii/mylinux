/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: Support fdtable about hmv
 * Author: Huawei OS Kernel Lab
 * Create: Sat Dec 28 17:05:01 2024
 */
#ifndef HMKERNEL_FDTABLE_HMV_H
#define HMKERNEL_FDTABLE_HMV_H
#include <hmkernel/kernel.h>

struct cap_fdtable_s;

int fdtable_init_vm_cref(struct cap_fdtable_s *fdtable, int hmv_fd, cref_t vm_cref);
#endif

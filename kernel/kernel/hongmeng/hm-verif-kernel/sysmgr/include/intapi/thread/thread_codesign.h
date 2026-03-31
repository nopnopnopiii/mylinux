/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Definition for codesign information of thread
 * Author: Huawei OS Kernel Lab
 * Create: Wed June 04 18:30:00 2025
 */
#ifndef SYSMGR_INCLUDE_THREAD_CODESIGN_H
#define SYSMGR_INCLUDE_THREAD_CODESIGN_H

#include <intapi/vfs/vfs_codesign.h>

int thread_fill_codesign_info(struct codesign_info_s *info);

#endif /* SYSMGR_INCLUDE_THREAD_CODESIGN_H */

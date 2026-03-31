/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Declare interface of process for udk
 * Author: Huawei OS Kernel Lab
 * Create: Tues Apr 1 15:27:05 2025
 */

#ifndef __SYSMGR_INTAPI_UDKMGR_PROCESS_H__
#define __SYSMGR_INTAPI_UDKMGR_PROCESS_H__

#include <stdint.h>
#include <stddef.h>

int udkmgr_process_name_of_current(char *name, size_t len);
int udkmgr_process_cmdline_of_current(char *buf, unsigned int buf_size);
#endif /* __SYSMGR_INTAPI_PROCESS_IOMEM_H__ */

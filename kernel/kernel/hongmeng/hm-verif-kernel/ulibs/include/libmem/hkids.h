/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Mem hkids function declaration
 * Author: Huawei OS Kernel Lab
 * Create: Sat Apr 22 17:09:21 2025
 */
#ifndef ULIBS_INCLUDE_LIBMEM_HKIDS_H
#define ULIBS_INCLUDE_LIBMEM_HKIDS_H

#include <stdio.h>

#define HKIDS_MEM_EVENT_PUAF  0x1
#define HKIDS_MEM_EVENT_DOUBLE_FREE  0x2
#define HKIDS_MEM_EVENT_TYPE_CONFUSION 0x3

typedef void (*hkids_report_mem_event_func_t)(int event_type);

void hkids_report_mem_event_func_set(hkids_report_mem_event_func_t func);
void hkids_report_mem_event(int event_type);

#endif

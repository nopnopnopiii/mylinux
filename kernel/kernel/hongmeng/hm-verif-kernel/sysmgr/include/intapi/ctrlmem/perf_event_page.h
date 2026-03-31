/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: UAPI of internal structure of kobj vspace
 * Author: Huawei OS Kernel Lab
 * Create: Wed Jan 08 10:28:25 2025
 */

#ifndef INTAPI_CTRLMEM_PERF_EVENT_PAGE_H
#define INTAPI_CTRLMEM_PERF_EVENT_PAGE_H

#include <hmasm/memory.h>

int ctrlmem_perf_event_page_alloc(void **p_page);
void ctrlmem_perf_event_page_free(void *page);

#endif

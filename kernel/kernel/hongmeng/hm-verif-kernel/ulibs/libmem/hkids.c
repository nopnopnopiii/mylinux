/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: HKIDS function implementation
 * Author: Huawei OS Kernel Lab
 * Create: Thu Apr 27 09:57:53 2025
 */
#include <libmem/hkids.h>

static hkids_report_mem_event_func_t hkids_report_mem_event_func = NULL;

void hkids_report_mem_event_func_set(hkids_report_mem_event_func_t func)
{
	hkids_report_mem_event_func = func;
}

void hkids_report_mem_event(int event_type)
{
	if (hkids_report_mem_event_func != NULL) {
		hkids_report_mem_event_func(event_type);
	}
}

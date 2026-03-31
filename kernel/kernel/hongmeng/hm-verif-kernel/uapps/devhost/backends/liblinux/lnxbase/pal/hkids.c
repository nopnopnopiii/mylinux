/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: liblinux PAL implement for reporting hkids device teardown event
 * Author: Huawei OS Kernel Lab
 * Create: Wed Jun 25 10:39:08 2025
 */
#include <liblinux/pal.h>
#include <libdevhost/devhost.h>
#include <libhmsrv_sys/hm_hkids.h>
int
liblinux_pal_report_hkids_teardown_event(int event, const char *desc)
{
	return hm_hkids_report_device_teardown_info(event, desc);
}

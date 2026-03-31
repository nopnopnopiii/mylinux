/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Declare interface of time
 * Author: Huawei OS Kernel Lab
 * Create: Wed Apr 02 09:27:28 CST 2025
 */

#ifndef __DEVHOST_UDK_TIME_H__
#define __DEVHOST_UDK_TIME_H__
#include <time.h>

time_t udk_mktime(struct tm *time);
int udk_time_add(struct timespec *time, unsigned long us);
long udk_time_diff(struct timespec *start, struct timespec *end);

#endif /* __DEVHOST_UDK_TIME_H__ */

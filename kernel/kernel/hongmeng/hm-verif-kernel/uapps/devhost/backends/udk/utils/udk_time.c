/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Define interface of time
 * Author: Huawei OS Kernel Lab
 * Create: Wed Apr 02 09:26:17 CST 2025
 */
#include <time.h>

#include <hongmeng/errno.h>
#include <libhmsrv_sys/hm_timer.h>

#include <udk/time.h>


time_t udk_mktime(struct tm *time)
{
	return mktime(time);
}

int udk_time_add(struct timespec *time, unsigned long us)
{
	if (time == NULL) {
		return -EINVAL;
	}

	time->tv_sec += (long)(us / USEC_PER_SEC);
	time->tv_nsec += (long)((us % USEC_PER_SEC) * NSEC_PER_USEC);

	if (time->tv_nsec >= NSEC_PER_SEC) {
		time->tv_sec += (long)(time->tv_nsec / NSEC_PER_SEC);
		time->tv_nsec = (long)(time->tv_nsec % NSEC_PER_SEC);
	}

	return 0;
}

long udk_time_diff(struct timespec *start, struct timespec *end)
{
	long sec = 0;
	long nsec = 0;

	if (end->tv_nsec < start->tv_nsec) {
		sec = end->tv_sec - start->tv_sec - 1;
		nsec = end->tv_nsec + NSEC_PER_SEC - start->tv_nsec;
	} else {
		sec = end->tv_sec - start->tv_sec;
		nsec = end->tv_nsec - start->tv_nsec;
	}
	nsec = sec * NSEC_PER_SEC + nsec;

	return nsec;
}

/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: time lock
 * Author: Huawei OS Kernel Lab
 * Create: Sun Apr  7 16:00:24 2024
 */
#ifndef HMK_TIMER_TIME_TIMEHOLDLOCK_H
#define HMK_TIMER_TIME_TIMEHOLDLOCK_H

#include <hmkernel/seqlock.h>

struct hmk_timeholdlock_s {
	struct __seqcnt_s seqcnt_lock;
};

#define hmk_timeholdlock_init(thl_ptr) \
	do { \
		__seqcnt_init(&(thl_ptr)->seqcnt_lock); \
	} while (0)

#define hmk_timeholdlock_read_lock(thl_ptr) \
	do { \
		hmk_u32_t seqcnt;\
		do { \
			seqcnt = __seqcnt_start_read(&(thl_ptr)->seqcnt_lock)

#define hmk_timeholdlock_read_unlock(thl_ptr) \
		} while (__seqcnt_retry_read(&(thl_ptr)->seqcnt_lock, seqcnt) != 0); \
	} while (0)

#endif

/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: timekeep
 * Author: Huawei OS Kernel Lab
 * Create: Sun Apr  7 20:41:09 2024
 */
#ifndef HMK_TIMER_TIME___TIMEKEEP_DEV_RATO_H
#define HMK_TIMER_TIME___TIMEKEEP_DEV_RATO_H

#include "timekeep_def.h"

static inline __notnull
struct hmk_timedev_rato_ops_s *timekeep_rato_global_dev_ops_of(struct timekeep_s *tk)
{
	struct hmk_timedev_rato_ops_s *ret = tk->dev.rato_ops_global;
	return ret;
}

#define timekeep_dev_ops_nolock(ops, name, ...) \
	({ \
		int _err = E_HM_OK; \
		if ((ops) == NULL) { \
			_err = E_HM_INVAL; \
		} else if ((ops)->name == NULL) { \
			_err = E_HM_OPNOTSUPP; \
		} else { \
			_err = (ops)->name(__VA_ARGS__); \
		} \
		_err; \
	})

static inline __notnull
int timekeep_rato_global_init2dev_state_nolock(struct timekeep_s *tk)
{
	struct hmk_timedev_rato_ops_s *rato_ops = timekeep_rato_global_dev_ops_of(tk);
	int err = timekeep_dev_ops_nolock(rato_ops, init2dev_state, rato_ops);
	return err;
}

static inline __notnull
int timekeep_rato_global_start_nolock(struct timekeep_s *tk)
{
	struct hmk_timedev_rato_ops_s *rato_ops = timekeep_rato_global_dev_ops_of(tk);
	int err = timekeep_dev_ops_nolock(rato_ops, start, rato_ops);
	return err;
}

static inline __notnull
u32 timekeep_rato_freq_read_nolock(struct timekeep_s *tk)
{
	hmk_u32_t freq = 0;
	struct hmk_timedev_rato_ops_s *rato_ops = timekeep_rato_global_dev_ops_of(tk);
	(void)timekeep_dev_ops_nolock(rato_ops, freq_read, rato_ops, &freq);
	return freq;
}

static inline __notnull
struct hmk_timehwcnt_s timekeep_rato_time_read_nolock(struct timekeep_s *tk)
{
	struct hmk_timehwcnt_s rato_hwcnt = {0};
	struct hmk_timedev_rato_ops_s *rato_ops = timekeep_rato_global_dev_ops_of(tk);
	(void)timekeep_dev_ops_nolock(rato_ops, time_read, rato_ops, &rato_hwcnt);
	return rato_hwcnt;
}

static inline __notnull
struct hmk_timehwcnt_s timekeep_rato_time_read_nobarrier_nolock(struct timekeep_s *tk)
{
	struct hmk_timehwcnt_s rato_hwcnt = {0};
	struct hmk_timedev_rato_ops_s *rato_ops = timekeep_rato_global_dev_ops_of(tk);
	(void)timekeep_dev_ops_nolock(rato_ops, time_read_nobarrier, rato_ops, &rato_hwcnt);
	return rato_hwcnt;
}

static inline __notnull
struct hmk_timedev_rato_ops_s *timekeep_rato_percpu_dev_ops_of(struct timekeep_s *tk, unsigned int cpuid)
{
	struct hmk_timedev_rato_ops_s *ret = NULL;
	if (cpuid < CONFIG_NR_CPUS) {
		ret = tk->dev.rato_ops_percpu_list[cpuid];
	}
	return ret;
}

static inline __notnull
int timekeep_rato_percpu_init2dev_state_nolock(struct timekeep_s *tk, unsigned int cpuid)
{
	struct hmk_timedev_rato_ops_s *rato_ops = timekeep_rato_percpu_dev_ops_of(tk, cpuid);
	int err = timekeep_dev_ops_nolock(rato_ops, init2dev_state, rato_ops);
	return err;
}

static inline __notnull_nr(1, 3)
int timekeep_rato_percpu_init2dev_event_handler_nolock(
		struct timekeep_s *tk, unsigned int cpuid, hmk_timedev_rato_event_handler_fn handler, void *arg)
{
	struct hmk_timedev_rato_ops_s *rato_ops = timekeep_rato_percpu_dev_ops_of(tk, cpuid);
	int err = timekeep_dev_ops_nolock(rato_ops, init2dev_event_handler, rato_ops, handler, arg);
	return err;
}

static inline
int timekeep_rato_percpu_start_nolock(struct timekeep_s *tk, unsigned int cpuid)
{
	struct hmk_timedev_rato_ops_s *rato_ops = timekeep_rato_percpu_dev_ops_of(tk, cpuid);
	int err = timekeep_dev_ops_nolock(rato_ops, start, rato_ops);
	return err;
}

static inline __notnull
u32 timekeep_rato_percpu_freq_read_nolock(struct timekeep_s *tk, unsigned int cpuid)
{
	hmk_u32_t freq = 0;
	struct hmk_timedev_rato_ops_s *rato_ops = timekeep_rato_percpu_dev_ops_of(tk, cpuid);
	if (rato_ops != NULL) {
		(void)timekeep_dev_ops_nolock(rato_ops, freq_read, rato_ops, &freq);
	}
	return freq;
}

static inline __notnull
struct hmk_timehwcnt_s timekeep_rato_percpu_time_read_nolock(struct timekeep_s *tk, unsigned int cpuid)
{
	struct hmk_timehwcnt_s rato_hwcnt = {0};
	struct hmk_timedev_rato_ops_s *rato_ops = timekeep_rato_percpu_dev_ops_of(tk, cpuid);
	if (rato_ops != NULL) {
		(void)timekeep_dev_ops_nolock(rato_ops, time_read, rato_ops, &rato_hwcnt);
	}
	return rato_hwcnt;
}

static inline __notnull
int timekeep_rato_percpu_event_set_nolock(struct timekeep_s *tk, unsigned int cpuid, struct hmk_timehwcnt_s hwcnt)
{
	int err = E_HM_INVAL;
	struct hmk_timedev_rato_ops_s *rato_ops = timekeep_rato_percpu_dev_ops_of(tk, cpuid);
	if (rato_ops != NULL) {
		err = rato_ops->event_set(rato_ops, hwcnt);
	}
	return err;
}

static inline __notnull
int timekeep_rato_percpu_event_cancel_nolock(struct timekeep_s *tk, unsigned int cpuid)
{
	int err = E_HM_INVAL;
	struct hmk_timedev_rato_ops_s *rato_ops = timekeep_rato_percpu_dev_ops_of(tk, cpuid);
	if (rato_ops != NULL) {
		err = rato_ops->event_cancel(rato_ops);
	}
	return err;
}

static inline __notnull
int timekeep_rato_percpu_suspend_nolock(struct timekeep_s *tk, unsigned int cpuid)
{
	struct hmk_timedev_rato_ops_s *rato_ops = timekeep_rato_percpu_dev_ops_of(tk, cpuid);
	int err = timekeep_dev_ops_nolock(rato_ops, suspend, rato_ops);
	return err;
}

static inline __notnull
int timekeep_rato_percpu_resume_nolock(struct timekeep_s *tk, unsigned int cpuid)
{
	struct hmk_timedev_rato_ops_s *rato_ops = timekeep_rato_percpu_dev_ops_of(tk, cpuid);
	int err = timekeep_dev_ops_nolock(rato_ops, resume, rato_ops);
	return err;
}

__notnull
void timekeep_rato_global_register(struct timekeep_s *tk, struct hmk_timedev_rato_ops_s *rato_ops);

__notnull
void timekeep_rato_percpu_register(struct timekeep_s *tk, struct hmk_timedev_rato_ops_s *rato_ops, unsigned int cpuid);

#define timekeep_rato_read_nolock(tkh) \
	timekeep_rato_time_read_nolock(container_of(tkh, struct timekeep_s, spec))

#define timekeep_rato_read_nobarrier_nolock(tkh) \
	timekeep_rato_time_read_nobarrier_nolock(container_of(tkh, struct timekeep_s, spec))

#endif

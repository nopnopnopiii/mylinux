/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: hmk timerctl utility
 * Author: Huawei OS Kernel Lab
 * Create: Fri Apr 19 20:15:30 2024
 */
#ifndef HMK_TIMER_TIMERCTL_UTILS_H
#define HMK_TIMER_TIMERCTL_UTILS_H

#include <hmk/timer/timerctl.h>
#include <hmkernel/timer/time.h>
#include <hmkernel/activation/struct.h>
#include <hmkernel/tcb.h>

static inline
struct ktimespec32 ktimespec_to_ktimespec32(struct ktimespec spec)
{
	struct ktimespec32 spec32 = {
		.tv_sec = spec.tv_sec,
		.tv_nsec = spec.tv_nsec,
	};
	return spec32;
}

static inline
struct ktimespec ktimespec32_to_ktimespec(struct ktimespec32 spec32)
{
	struct ktimespec spec = {
		.tv_sec = spec32.tv_sec,
		.tv_nsec = spec32.tv_nsec,
	};
	return spec;
}

static inline
struct kitimerspec32 kitimerspec_to_kitimerspec32(struct kitimerspec kits)
{
	struct kitimerspec32 kits32;
	kits32.it_value = ktimespec_to_ktimespec32(kits.it_value);
	kits32.it_interval = ktimespec_to_ktimespec32(kits.it_interval);
	return kits32;
}

static inline
struct kitimerspec kitimerspec32_to_kitimerspec(struct kitimerspec32 kits32)
{
	struct kitimerspec kits;
	kits.it_value = ktimespec32_to_ktimespec(kits32.it_value);
	kits.it_interval = ktimespec32_to_ktimespec(kits32.it_interval);
	return kits;
}

static inline
struct ktimeval32 ktimeval_to_ktimeval32(struct ktimeval val)
{
	struct ktimeval32 val32 = {
		.tv_sec = val.tv_sec,
		.tv_usec = val.tv_usec,
	};
	return val32;
}

static inline
struct ktimeval ktimeval32_to_ktimeval(struct ktimeval32 val32)
{
	struct ktimeval val = {
		.tv_sec = val32.tv_sec,
		.tv_usec = val32.tv_usec,
	};
	return val;
}

static inline
struct ktimespec timeunit_to_ktimespec(struct hmk_timeunit_s unit)
{
	struct ktimespec ret = {
		.tv_sec = hmk_timeunit_sec_of(unit),
		.tv_nsec = hmk_timeunit_nsec_of(unit),
	};
	return ret;
}

static inline
struct hmk_timeunit_s ktimespec_to_timeunit(struct ktimespec spec)
{
	struct hmk_timeunit_s ret = hmk_timeunit_sns((hmk_u64_t)spec.tv_sec, spec.tv_nsec);
	return ret;
}

static inline
struct ktimeval timeunit_to_ktimeval(struct hmk_timeunit_s unit)
{
	struct ktimeval ret = {
		.tv_sec = hmk_timeunit_sec_of(unit),
		.tv_usec = hmk_timeunit_usec_of(unit),
	};
	return ret;
}

static inline
struct hmk_timeunit_s ktimeval_to_timeunit(struct ktimeval val)
{
	struct hmk_timeunit_s ret = hmk_timeunit_sns((hmk_u64_t)val.tv_sec,
						     (hmk_u64_t)(val.tv_usec * HMK_TIMEUNIT_NSEC_PER_USEC));
	return ret;
}

static inline
struct ktimezone_s timezone_to_ktimezone(struct hmk_timezone_s tz)
{
	struct ktimezone_s ret = {
		.tz_minuteswest = tz.tz_minuteswest,
		.tz_dsttime = tz.tz_dsttime,
	};
	return ret;
}

static inline u64 ktimespec_to_ns(struct ktimespec kts)
{
	struct hmk_timeunit_s ret = ktimespec_to_timeunit(kts);
	return hmk_timeunit_of(ret);
}

static inline
int ktimespec_check(struct ktimespec kts)
{
	int err = E_HM_OK;

	if (kts.tv_nsec < 0 || kts.tv_nsec >= (long long)HMK_TIMEUNIT_NSEC_PER_SEC || kts.tv_sec < 0) {
		err = E_HM_INVAL;
	}

	return err;
}

static inline
int nanosleep_request_check(struct ktimespec kts)
{
	int err = ktimespec_check(kts);
	return err;
}

static inline
int timerfd_request_check(struct ktimespec kts)
{
	int err = ktimespec_check(kts);
	return err;
}

static inline
bool tcb_is_32bit(struct tcb_s *caller)
{
	struct actv_s *caller_actv = tcb_curr_actv_of_nolock(caller);
	struct arch_uctx *caller_uctx = actv_uctx_of(caller_actv);
	bool ret = arch_uctx_is_ucontext_32bit(caller_uctx);
	return ret;
}

#endif

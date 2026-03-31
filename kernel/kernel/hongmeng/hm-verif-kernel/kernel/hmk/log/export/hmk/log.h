/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: log
 * Author: Huawei OS Kernel Lab
 * Create: Tue May  7 11:24:13 2024
 */
#ifndef HMK_LOG_H
#define HMK_LOG_H

#include "log/log.h"
#include <hmkernel/logtag.h>

#ifndef log_fmt
#define log_fmt(fmt) fmt
#endif

#ifndef __log_tag_fmt
#define __log_tag_fmt
#endif

#define __log_fmt(fmt) __log_tag_fmt log_fmt(fmt)

#define hmk_debug(fmt, args...)			_hmk_log_maybe_nolock(false, _HMK_LOG_DEBUG, __log_fmt(fmt), ##args)
#define hmk_info(fmt, args...)			_hmk_log_maybe_nolock(false, _HMK_LOG_INFO, __log_fmt(fmt), ##args)
#define hmk_error(fmt, args...)			_hmk_log_maybe_nolock(false, _HMK_LOG_ERROR, __log_fmt(fmt), ##args)
#define hmk_warn(fmt, args...)			_hmk_log_maybe_nolock(false, _HMK_LOG_WARN, __log_fmt(fmt), ##args)
#define hmk_panic(fmt, args...)			_hmk_log_maybe_nolock(false, _HMK_LOG_PANIC, __log_fmt(fmt), ##args)

#define hmk_debug_nolock(fmt, args...)		_hmk_log_maybe_nolock(true, _HMK_LOG_DEBUG, __log_fmt(fmt), ##args)
#define hmk_info_nolock(fmt, args...)			_hmk_log_maybe_nolock(true, _HMK_LOG_INFO, __log_fmt(fmt), ##args)
#define hmk_error_nolock(fmt, args...)		_hmk_log_maybe_nolock(true, _HMK_LOG_ERROR, __log_fmt(fmt), ##args)
#define hmk_warn_nolock(fmt, args...)			_hmk_log_maybe_nolock(true, _HMK_LOG_WARN, __log_fmt(fmt), ##args)
#define hmk_panic_nolock(fmt, args...)		_hmk_log_maybe_nolock(true, _HMK_LOG_PANIC, __log_fmt(fmt), ##args)

#define hmk_log_sec_key(sec_key)		" " #sec_key "=%ld"
#define hmk_log_sec_value(sec_value)		(long)(sec_value)
#define hmk_log_timeunit_key(timeunit_key)	" " #timeunit_key "=%ld.%09ld"
#define hmk_log_timeunit_value(timeunit_value) \
	(long)hmk_timeunit_sec_of(timeunit_value), (long)hmk_timeunit_nsec_of(timeunit_value)

#define hmk_log(category, msg, fmt...)		hmk_info(category ": " msg fmt)

#define hmk_time_log0(categroy, msg) \
	do { \
		struct hmk_timereal_s curr_rtc_unit = {0}; \
		hmk_time_rtc_time_read_nolock(&curr_rtc_unit); \
		hmk_log(categroy, \
			msg, \
			hmk_log_sec_key(curr_rtc)"\n", \
			hmk_log_sec_value(hmk_timeunit_sec_of(hmk_timereal_of(curr_rtc_unit)))); \
	} while(0)

#define hmk_time_log1(categroy, msg, real_unit_value) \
	do { \
		struct hmk_timereal_s curr_rtc_unit = {0}; \
		hmk_time_rtc_time_read_nolock(&curr_rtc_unit); \
		struct hmk_timeboot_s boot_unit_value = hmk_time_mono_to_boot(hmk_time_real_to_mono(real_unit_value)); \
		hmk_log(categroy, \
			msg, \
			hmk_log_sec_key(curr_rtc) \
			hmk_log_timeunit_key(real_unit_value) \
			hmk_log_timeunit_key(boot_unit)"\n", \
			hmk_log_sec_value(hmk_timeunit_sec_of(hmk_timereal_of(curr_rtc_unit))), \
			hmk_log_timeunit_value(hmk_timereal_of(real_unit_value)), \
			hmk_log_timeunit_value(hmk_timeboot_of(boot_unit_value))); \
	} while(0)

#define hmk_time_log2(category, msg, real_unit_value1, real_unit_value2) \
	do { \
		struct hmk_timereal_s curr_rtc = {0}; \
		hmk_time_rtc_time_read_nolock(&curr_rtc); \
		struct hmk_timeboot_s boot_unit1 = hmk_time_mono_to_boot(hmk_time_real_to_mono(real_unit_value1)); \
		struct hmk_timeboot_s boot_unit2 = hmk_time_mono_to_boot(hmk_time_real_to_mono(real_unit_value2)); \
		hmk_log(category, \
			msg, \
			hmk_log_sec_key(curr_rtc) \
			hmk_log_timeunit_key(real_unit_value1) \
			hmk_log_timeunit_key(boot_unit) \
			hmk_log_timeunit_key(real_unit_value2) \
			hmk_log_timeunit_key(boot_unit)"\n", \
			hmk_log_sec_value(hmk_timeunit_sec_of(hmk_timereal_of(curr_rtc))), \
			hmk_log_timeunit_value(hmk_timereal_of(real_unit_value1)), \
			hmk_log_timeunit_value(hmk_timeboot_of(boot_unit1)), \
			hmk_log_timeunit_value(hmk_timereal_of(real_unit_value2)), \
			hmk_log_timeunit_value(hmk_timeboot_of(boot_unit2))); \
	} while(0)

#endif

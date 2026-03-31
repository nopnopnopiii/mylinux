/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: log
 * Author: Huawei OS Kernel Lab
 * Create: Tue May  7 12:19:55 2024
 */

#include <hmk/log/log.h>

#include <stdarg.h>
#include <lib/klog.h>

static
enum klog_level klog_level_convert(enum _hmk_log_level_e level)
{
	enum klog_level ret = KLOG_PANIC;
	switch (level) {
	case _HMK_LOG_DEBUG:
		ret = KLOG_DEBUG;
		break;
	case _HMK_LOG_INFO:
		ret = KLOG_INFO;
		break;
	case _HMK_LOG_WARN:
		ret = KLOG_WARN;
		break;
	case _HMK_LOG_ERROR:
		ret = KLOG_ERROR;
		break;
	case _HMK_LOG_PANIC:
		ret = KLOG_PANIC;
		break;
	default:
		ret = KLOG_PANIC;
		break;
	}
	return ret;
}

void _hmk_log(bool nolock, enum _hmk_log_level_e level, const char *fmt, ...)
{
	va_list args;
	enum klog_level klv = klog_level_convert(level);

	va_start(args, fmt);
	__klog_vprintf(nolock, klv, fmt, args);
	va_end(args);
}

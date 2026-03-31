/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: _log
 * Author: Huawei OS Kernel Lab
 * Create: Tue May  7 12:09:17 2024
 */
#ifndef HMK_LOG_LOG_H
#define HMK_LOG_LOG_H

#include <hmkernel/compiler.h>

enum _hmk_log_level_e {
	_HMK_LOG_DEBUG,
	_HMK_LOG_INFO,
	_HMK_LOG_WARN,
	_HMK_LOG_ERROR,
	_HMK_LOG_PANIC,
};

#define _hmk_codeinfo_fmt			"[%s:%d] "
#define _hmk_codeinfo				__func__, __LINE__

extern __printf(3, 0)
void _hmk_log(bool nolock, enum _hmk_log_level_e level, const char *fmt, ...);

#define _hmk_log_maybe_nolock(nolock, level, fmt, ...) \
	_hmk_log(nolock, level, fmt, ##__VA_ARGS__)

#endif

/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#ifndef __HTP_KLE_TIMER_H__
#define __HTP_KLE_TIMER_H__

#include <timer_mgr/htp_timer.h>

#define HTP_PROBE_RETRY	6
#define HTP_DEFAULT_KEEPALIVE_TIME (30 * 60 * HZ) /* 30 minutes */
#define HTP_KEEPALIVE_INTVL	((unsigned)(HZ / 2))
#define HTP_RTO_MAX	((unsigned)(20 * HZ))

extern const struct timer_handler_ops htp_keep_alive_timer_ops;

void htp_set_keepalive(struct sock *sk, int val);
#endif /* __htp_KLE_TIMER_H__ */
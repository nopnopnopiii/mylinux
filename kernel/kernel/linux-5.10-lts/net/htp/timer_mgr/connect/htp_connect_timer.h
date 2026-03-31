/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#ifndef __HTP_CONNECT_TIMER_H__
#define __HTP_CONNECT_TIMER_H__

#include <timer_mgr/htp_timer.h>

extern const struct timer_handler_ops htp_connect_timer_ops;

#define HTP_RETRY	15
#define HTP_SYN_RETRY	6
#define HTP_PROBE_RETRY	6

#define HTP_RTO_MIN	((unsigned)(HZ / 5))
#define HTP_TIMEOUT_INIT (HTP_RTO_MIN * 2)

#define HTP_CONNECT_TIMER_RETRANS		1
#define HTP_CONNECT_TIMER_FIN		2
#define HTP_CONNECT_TIMER_CLOSE		3

#endif /* __HTP_CONNECT_TIMER_H__ */
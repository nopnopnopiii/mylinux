/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#ifndef __HTP_SOCK_COOKIE_H__
#define __HTP_SOCK_COOKIE_H__

#include <htp_common.h>

#define HTP_SYNCOOKIE_AGE	3
#define HTP_SYNCOOKIE_PERIOD	(10 * HZ)

u32 htp_create_syn_cookie(const struct ethhdr *eth, const struct htphdr *htph);

struct sock *htp_get_cookie_sock(struct sock *sk, const struct sk_buff *skb);
#endif /* __HTP_SOCK_MANAGER_H__ */
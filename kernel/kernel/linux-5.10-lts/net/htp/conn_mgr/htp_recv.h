/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#ifndef __HTP_RECV_H__
#define __HTP_RECV_H__

#include <htp_common.h>

void htp_conn_rcv(struct sock *sk, struct sk_buff *skb, const struct htphdr *htph);
#endif /* __HTP_RECV_H__ */
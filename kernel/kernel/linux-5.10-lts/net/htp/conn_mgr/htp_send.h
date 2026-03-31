/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#ifndef __HTP_SEND_H__
#define __HTP_SEND_H__

#include <net/sock.h>

int htp_send_syn(struct sock *sk);

void htp_send_fin(struct sock *sk, gfp_t priority);
void htp_send_finack(struct sock *sk, gfp_t priority);
void htp_send_reset(struct sock *sk, u32 seq, u32 ack_seq, gfp_t priority);
void htp_send_handshake(struct sock *sk, u32 seq, u32 ack_seq);
void htp_send_synack(struct sock *sk, u32 seq, u32 ack_seq);
#endif /* __HTP_SEND_H__ */
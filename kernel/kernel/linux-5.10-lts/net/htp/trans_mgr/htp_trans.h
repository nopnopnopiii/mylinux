/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#ifndef __HTP_TRANS_H__
#define __HTP_TRANS_H__

#include <linux/netdevice.h>
#include <linux/skbuff.h>
#include <linux/socket.h>
#include <net/sock.h>
#include <state/htp_state.h>

int htp_transmit_skb(struct sock *sk, struct sk_buff *skb);
int htp_sendmsg(struct sock *sk, struct msghdr *msg, size_t len);
int htp_sendmsg_locked(struct sock *sk, struct msghdr *msg, size_t len);
int htp_process_rcvskb(struct sk_buff *skb, hskb_flag_t *flag);

#ifdef LOOPBACK_DEV
int htp_loopback_rcvskb(struct sk_buff *skb, struct net_device *a, struct packet_type *b, struct net_device *c);
#endif

int htp_l2_do_rcv(struct sock *sk, struct sk_buff *skb);
int htp_backlog_rcv(struct sock *sk, struct sk_buff *skb);
int htp_recv_queue(struct sock *sk, struct msghdr *msg, size_t len, u16 *copied_skb);
int htp_recvmsg(struct sock *sk, struct msghdr *msg, size_t len, int noblock, int flags, int *addr_len);
#endif /* __HTP_TRANS_H__ */
/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#ifndef __HTP_SOCK_H__
#define __HTP_SOCK_H__

#include <linux/skbuff.h>
#include <linux/socket.h>
#include <net/sock.h>

#define HTP_DEFAULT_MSG_SIZE (4196416) // 4MB + 64 Bytes
#define HTP_DEFAULT_MSS (1436)
#define HTP_MAX_RECV_BUFFER_SIZE (8 * 1024)
#define HTP_MAX_NACK_QUEUE_SIZE (8 * 1024)
#define HTP_SND_BUF_SIZE (8 * 1000 * 1000)

#if LINUX_VERSION_CODE >= KERNEL_VERSION(5,10,0)
#define HTP_NAME_ADDR struct sockaddr *uaddr
#else
#define HTP_NAME_ADDR struct sockaddr *uaddr, int *uaddr_len
#endif

#define HTP_WRITE_QUEUE_HEAD(sk) skb_peek(&(sk)->sk_write_queue)
extern atomic_t htp_socket_num;

/* provide the departure time in us unit */
static inline u64 htp_skb_timestamp_us(const struct sk_buff *skb)
{
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5,10,0)
	return div_u64(skb->skb_mstamp_ns, NSEC_PER_USEC);
#else
	return skb->skb_mstamp;
#endif
}

struct htp_cong_config {
	u32 init_cwnd; /* valid if positive */
	u32 cong_avoid_ratio; /* valid if positive */
};

int htp_init_sock(struct sock *sk);
int htp_init_sock_base(struct sock *sk);
int htp_sock_getname(struct socket *sock, HTP_NAME_ADDR, int peer);

unsigned int htp_sock_poll(struct file *file, struct socket *sock, poll_table *wait);

void htp_done(struct sock *sk);
void htp_destroy_sock(struct sock *sk);
void htp_stream_kill_queues(struct sock *sk);
#endif /* __HTP_SOCK_H__ */

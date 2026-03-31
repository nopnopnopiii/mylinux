/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#include <htp.h>
#include <pkt_process/htp_packet.h>
#include <sock_mgr/htp_sock.h>
#include <trans_mgr/htp_trans.h>
#include <timer_mgr/connect/htp_connect_timer.h>

#include "htp_conn.h"
#include "htp_send.h"

void htp_send_fin(struct sock *sk, gfp_t priority)
{
	if (sk == NULL) {
		htp_err("htp send fin param is null");
		return;
	}
	struct sk_buff *skb = NULL;
	struct htp_sock *hsk = HTP_SK(sk);
	if (htp_state_load(sk) == TCP_LAST_ACK) {
		skb = HTP_WRITE_QUEUE_HEAD(sk);
	} else {
		skb = hsk_walloc_skb(sk, 0, priority);
		if (unlikely(!skb)) {
			htp_sk_err(hsk, "alloc_skb failed\n");
			return;
		}
		htp_init_nondata_skb(skb, hsk->write_seq++, HTPHDR_TYPE_FIN, 0, 0);

		__skb_header_release(skb);
		__skb_queue_tail(&sk->sk_write_queue, skb);
	}
	struct sk_buff *oskb = NULL;
	skb = htp_clone_skb_for_transmit(skb, 1, (__force gfp_t)0, &oskb);
	if (skb == NULL) {
		htp_sk_err(hsk, "htp_clone_skb_for_transmit failed\n");
		return;
	}
	skb_orphan(skb);
	htp_init_nondata_skb(oskb, hsk->write_seq++, HTPHDR_TYPE_FIN, 0, 0);
	htp_transmit_skb(sk, skb);
	htp_sk_info(hsk, "htp_send_fin and seq is %u\n", HTP_SKB_CB(skb)->seq);
}

void htp_send_finack(struct sock *sk, gfp_t priority)
{
	if (sk == NULL) {
		htp_err("htp send fin ack param is null");
		return;
	}
	struct sk_buff *skb = NULL;
	struct htp_sock *hsk = HTP_SK(sk);
	skb = hsk_walloc_skb(sk, 0, priority);
	if (unlikely(!skb))
		return;
	htp_init_nondata_skb(skb, hsk->write_seq++, HTPHDR_TYPE_FIN_ACK, 0, 0);
	htp_transmit_skb(sk, skb);
	htp_sk_info(hsk, "htp_send_finack and seq is %u\n", HTP_SKB_CB(skb)->seq);
}

void htp_send_reset(struct sock *sk, u32 seq, u32 ack_seq, gfp_t priority)
{
	if (sk == NULL) {
		htp_err("htp send reset param is null");
		return;
	}
	int state = sk->sk_state;
	struct sk_buff *skb = NULL;
	struct htp_sock *hsk = HTP_SK(sk);
	if (unlikely(state == TCP_LISTEN && hsk->dst_mac[0] == '\0')) {
		return;
	}
	htp_sk_debug(hsk, "send reset\n");
	/* We are not putting this on the write queue, so
	 * htp_transmit_skb() will set the ownership to this
	 * sock.
	 */
	skb = alloc_skb(MAX_HTP_HEADER, priority);
	if (unlikely(!skb)) {
		htp_sk_err(hsk, "alloc_skb failed\n");
		return;
	}
	/* Reserve space for headers and prepare control bits. */
	skb_reserve(skb, MAX_HTP_HEADER);
	htp_init_nondata_skb(skb, seq, HTPHDR_TYPE_RST, 0, 0);
	/* Send it off, this clears delayed acks for us. */
	htp_transmit_skb(sk, skb);
}

void htp_send_handshake(struct sock *sk, u32 seq, u32 ack_seq)
{
	if (sk == NULL) {
		htp_err("htp send handshake param is null");
		return;
	}
	struct sk_buff *skb = NULL;
	struct htp_sock *hsk = HTP_SK(sk);
	int clone_it = 0;

	if (htp_state_load(sk) == TCP_SYN_SENT) {
		skb = HTP_WRITE_QUEUE_HEAD(sk);
		clone_it = 1;
		struct sk_buff *oskb = NULL;
		skb = htp_clone_skb_for_transmit(skb, 1, (__force gfp_t)0, &oskb);
		if (skb == NULL)
			return;
		skb_orphan(skb);
		htp_init_nondata_skb(oskb, seq, HTPHDR_TYPE_HANDSHAKE, 0, ack_seq);
		HTP_SKB_CB(oskb)->mss = hsk->mss;
		HTP_SKB_CB(oskb)->max_msg_size = hsk->max_msg_size >> HTP_MSG_SHIFT;
	} else {
		/* We are not putting this on the write queue, so
		 * htp_transmit_skb() will set the ownership to this
		 * sock.
		 */
		skb = hsk_walloc_skb(sk, 0, sk->sk_allocation);
		if (unlikely(!skb))
			return;
	}
	htp_init_nondata_skb(skb, seq, HTPHDR_TYPE_HANDSHAKE, 0, ack_seq);
	HTP_SKB_CB(skb)->mss = hsk->mss;
	HTP_SKB_CB(skb)->max_msg_size = hsk->max_msg_size >> HTP_MSG_SHIFT;

	/* Send it off, this clears delayed acks for us. */
	htp_transmit_skb(sk, skb);
	if (clone_it) {
		hsk->connect_timer.pend = HTP_CONNECT_TIMER_RETRANS;
		hsk->connect_timer.timeout = jiffies + hsk->connect_timer.rto;
		sk_reset_timer(sk, &hsk->connect_timer.timer, hsk->connect_timer.timeout);
	}
}

void htp_send_synack(struct sock *sk, u32 seq, u32 ack_seq) //这段逻辑是复用的
{
	if (sk == NULL) {
		htp_err("htp send synack param is null");
		return;
	}
	struct sk_buff *skb = NULL;
	struct htp_sock *hsk = HTP_SK(sk);
	skb = hsk_walloc_skb(sk, 0, sk->sk_allocation);
	if (unlikely(!skb))
		return;
	htp_init_nondata_skb(skb, seq, HTPHDR_TYPE_SYN_ACK, 0, ack_seq);
	HTP_SKB_CB(skb)->mss = hsk->mss;
	HTP_SKB_CB(skb)->max_msg_size = hsk->max_msg_size >> HTP_MSG_SHIFT;
	/* Send it off, this clears delayed acks for us. */
	htp_transmit_skb(sk, skb);
	htp_sk_info(hsk, "htp_send_synack and ack is %u\n", ack_seq);
}

int htp_send_syn(struct sock *sk)
{
	if (sk == NULL) {
		htp_err("htp send syn param is null");
		return -EINVAL;
	}
	struct sk_buff *skb = NULL;
	struct htp_sock *hsk = HTP_SK(sk);
	int err;
	skb = hsk_walloc_skb(sk, 0, sk->sk_allocation);
	if (unlikely(!skb))
		return -ENOBUFS;
	hsk->write_seq = prandom_u32();
	htp_sk_info(hsk, "send syn and write_seq %u\n", hsk->write_seq);
	hsk->rcv_nxt = 0;
	htp_init_nondata_skb(skb, hsk->write_seq++, HTPHDR_TYPE_SYN, 0, 0);
	__skb_header_release(skb);
	__skb_queue_tail(&sk->sk_write_queue, skb);
	struct sk_buff *oskb = NULL;
	skb = htp_clone_skb_for_transmit(skb, 1, sk->sk_allocation, &oskb);
	if (skb == NULL)
		return -ENOBUFS;
	skb_orphan(skb);
	/* Send it off, this clears delayed acks for us. */
	err = htp_transmit_skb(sk, skb);
	hsk->connect_timer.pend = HTP_CONNECT_TIMER_RETRANS;
	hsk->connect_timer.rto = HTP_RTO_MIN;
	hsk->connect_timer.timeout = jiffies + hsk->connect_timer.rto;
	sk_reset_timer(sk, &hsk->connect_timer.timer, hsk->connect_timer.timeout);
	return 0;
}

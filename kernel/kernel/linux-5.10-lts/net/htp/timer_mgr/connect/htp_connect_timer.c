/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#include <conn_mgr/htp_conn.h>
#include <pkt_process/htp_packet.h>
#include <trans_mgr/htp_trans.h>
#include <sock_mgr/htp_sock.h>

#include "htp_connect_timer.h"

int htp_retransmit_skb(struct sock *sk, struct sk_buff *skb)
{
	if (sk == NULL || skb == NULL) {
		return -EINVAL;
	}
	int err;
	struct htp_sock *hsk = HTP_SK(sk);
	struct htp_skb_cb *mcb = HTP_SKB_CB(skb);
	htp_sk_err(hsk, "htp_retransmit_skb and type is %d \n", mcb->type);
	struct sk_buff *oskb = NULL;
	skb = htp_clone_skb_for_transmit(skb, 1, GFP_ATOMIC, &oskb);
	if (skb == NULL)
		return -ENOBUFS;
	skb_orphan(skb);
	err = htp_transmit_skb(sk, skb);
	return err;
}

static void htp_retransmit_timer(struct sock *sk, int pend_type)
{
	struct htp_sock *hsk = HTP_SK(sk);
	struct sk_buff *skb = NULL;
	if (hsk->connect_timer.retransmits >= HTP_RETRY ||
		(sk->sk_state == TCP_SYN_SENT &&
		hsk->connect_timer.retransmits >= HTP_SYN_RETRY) ||
		((sk->sk_state == TCP_FIN_WAIT1 || sk->sk_state == TCP_LAST_ACK) &&
		hsk->connect_timer.retransmits >= HTP_PROBE_RETRY)) {
		htp_sk_debug(hsk, "stop timer \n");
		htp_write_err(sk);
		return;
	}
	skb = HTP_WRITE_QUEUE_HEAD(sk);
	if (skb == NULL) {
		htp_sk_err(hsk, "skb null  \n");
		htp_write_err(sk);
		return;
	}
	if (htp_retransmit_skb(sk, skb) > 0) {
		htp_sk_debug(hsk, "htp_retransmit_skb success \n");
	}
	hsk->connect_timer.retransmits++;
	hsk->connect_timer.timeout = jiffies + hsk->connect_timer.rto;
	sk_reset_timer(sk, &hsk->connect_timer.timer, hsk->connect_timer.timeout);
}

void htp_connect_timer_handler(struct sock *sk)
{
	if (sk == NULL) {
		return;
	}
	struct htp_sock *hsk = HTP_SK(sk);
	htp_sk_debug(hsk, "htp_connect_timer_handler \n");
	if (time_after(hsk->connect_timer.timeout, jiffies)) {
		sk_reset_timer(sk, &hsk->connect_timer.timer, hsk->connect_timer.timeout);
		goto out;
	}
	switch (hsk->connect_timer.pend) {
	case HTP_CONNECT_TIMER_RETRANS:
		htp_retransmit_timer(sk, HTP_CONNECT_TIMER_RETRANS);
		break;
	case HTP_CONNECT_TIMER_FIN:
		htp_retransmit_timer(sk, HTP_CONNECT_TIMER_FIN);
		break;
	case HTP_CONNECT_TIMER_CLOSE:
		htp_done(sk);
		break;
	default:
		break;
	}
out:
	sk_mem_reclaim(sk);
}

static void htp_connect_timer(htp_timer_ptr data)
{
	struct sock *sk = (struct sock *)container_of((struct timer_list *)data, struct htp_sock, connect_timer.timer);
	struct htp_sock *hsk = HTP_SK(sk);
	htp_sk_err(hsk, "htp_connect_timer\n");
	bh_lock_sock(sk);
	if (!sock_owned_by_user(sk)) {
		htp_connect_timer_handler(sk);
	} else {
		/* delegate our work to htp_release_cb() */
		if (!test_and_set_bit(HTP_WRITE_TIMER_DEFERRED, &sk->sk_tsq_flags))
			sock_hold(sk);
	}
	bh_unlock_sock(sk);
	sock_put(sk);
}

void htp_init_connect_timer(struct sock *sk)
{
	if (sk == NULL) {
		return;
	}
	struct htp_sock *hsk = HTP_SK(sk);
	htp_setup_timer(&hsk->connect_timer.timer, htp_connect_timer);
}

void htp_destroy_connect_timer(struct sock *sk)
{
	if (sk == NULL) {
		return;
	}
	struct htp_sock *hsk = HTP_SK(sk);
	sk_stop_timer(sk, &hsk->connect_timer.timer);
}

const struct timer_handler_ops htp_connect_timer_ops = {
	.init		= htp_init_connect_timer,
	.destroy	= htp_destroy_connect_timer,
};
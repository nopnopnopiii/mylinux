/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#include <htp_common.h>
#include <trans_mgr/htp_trans.h>
#include <conn_mgr/htp_send.h>
#include <timer_mgr/connect/htp_connect_timer.h>

#define HTP_MAX_SKB_TRUESIZE (64 * 1024)
static int htp_add_backlog(struct sock *sk, struct sk_buff *skb)
{
	u32 limit = sk->sk_rcvbuf + sk->sk_sndbuf;
	limit += HTP_MAX_SKB_TRUESIZE;
	return sk_add_backlog(sk, skb, limit);
}

static void htp_established_state_do_recv(struct sock *sk, struct sk_buff *skb, hskb_flag_t *flag)
{
	if (sk == NULL || skb == NULL || flag == NULL) {
		htp_err("htp established do recv sock is null\n");
		return;
	}
	if (sock_owned_by_user(sk)) {
		if (htp_add_backlog(sk, skb)) {
			htp_sk_err(htp_sk(sk), "htp_add_backlog fail\n");
			sk_drops_add(sk, skb);
		}
		*flag = HSKB_ADD_BACKLOG;
		htp_info("add backlog skb len : %u\n", skb->len);
	} else {
		(void)htp_l2_do_rcv(sk, skb);
		*flag = HSKB_ADD_NORMAL;
	}
}

static void htp_established_state_close(struct sock *sk, long timeout)
{
	if (sk == NULL) {
		htp_err("htp established close sock is null\n");
		return;
	}
	struct htp_sock *hsk = htp_sk(sk);
	sk->sk_shutdown = SHUTDOWN_MASK;
	htp_set_state(sk, hsock_state_fin_wait1);
	hsk->connect_timer.retransmits = 0;
	hsk->connect_timer.pend = HTP_CONNECT_TIMER_FIN;
	hsk->connect_timer.rto = HTP_RTO_MIN;
	hsk->connect_timer.timeout = jiffies + hsk->connect_timer.rto;
	sk_reset_timer(sk, &hsk->connect_timer.timer, hsk->connect_timer.timeout);
	htp_send_fin(sk, sk->sk_allocation);
	sk_stream_wait_close(sk, timeout);
}

const struct hsock_state hsock_state_established = {
	.state = HSOCK_STATE_ESTABLISHED,
	.stat_func.do_recv = htp_established_state_do_recv,
	.stat_func.listen = htp_base_state_listen,
	.stat_func.close = htp_established_state_close,
	.stat_func.accept = htp_base_state_accept,
	.stat_func.bind = htp_base_state_bind,
	.stat_func.connect = htp_base_state_connect,
	.recv_pkg_type = 0
};
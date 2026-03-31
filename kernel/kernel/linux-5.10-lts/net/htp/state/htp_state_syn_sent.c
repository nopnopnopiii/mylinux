/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#include <pkt_process/htp_packet.h>
#include <conn_mgr/htp_recv.h>
#include <sock_mgr/htp_sock.h>

static void htp_syn_sent_state_do_recv(struct sock *sk, struct sk_buff *skb, hskb_flag_t *flag)
{
	if (sk == NULL || skb == NULL) {
		htp_err("htp syn sent do recv sock is null\n");
		return;
	}
	(void)flag;
	struct htp_sock *hsk = htp_sk(sk);
	struct htphdr *htph = (struct htphdr *)skb->data;
	skb_reset_transport_header(skb);
	htp_split_htph(sk, skb, htph);
	hsk->rcv_tstamp = HTP_JIFFIERS32;
	htp_conn_rcv(sk, skb, htph);
}

static void htp_syn_sent_state_close(struct sock *sk, long timeout)
{
	if (sk == NULL) {
		htp_err("htp syn sent close sock is null\n");
		return;
	}
	sk->sk_shutdown = SHUTDOWN_MASK;
	htp_done(sk);
	sk_stream_wait_close(sk, timeout);
}

const struct hsock_state hsock_state_syn_sent = {
	.state = HSOCK_STATE_SYN_SENT,
	.stat_func.do_recv = htp_syn_sent_state_do_recv,
	.stat_func.listen = htp_base_state_listen,
	.stat_func.close = htp_syn_sent_state_close,
	.stat_func.accept = htp_base_state_accept,
	.stat_func.bind = htp_base_state_bind,
	.stat_func.connect = htp_base_state_connect,
	.recv_pkg_type = 0
};
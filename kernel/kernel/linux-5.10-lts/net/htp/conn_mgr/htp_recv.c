/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#include <htp.h>
#include <addr_mgr/htp_addr.h>
#include <pkt_process/htp_packet.h>
#include <sock_mgr/htp_sock.h>
#include <sock_mgr/htp_sock_cookie.h>
#include <timer_mgr/connect/htp_connect_timer.h>
#include <trans_mgr/htp_trans.h>

#include "htp_conn.h"
#include "htp_recv.h"
#include "htp_send.h"

static void htp_rcv_synack(struct sock *sk, struct sk_buff *skb, const struct htphdr *htph)
{
	if (sk->sk_state != TCP_ESTABLISHED) {
		htp_sk_err(HTP_SK(sk), "htp_rcv_synack state not match\n");
		return;
	}
	struct htp_sock *hsk = (struct htp_sock *)sk;
	skb = skb_dequeue(&sk->sk_write_queue);
	if (skb != NULL) 
		HTP_WMEM_FREE_SKB(sk, skb);
	htp_destroy_timer(sk, HTP_CONNECT_TIMER);
}

static void htp_rcv_syn(struct sock *sk, struct sk_buff *skb,
	const struct htphdr *htph)
{
	if (sk->sk_state != TCP_LISTEN)
		return;
	u32 isn;
	bool is_loopback = false;
	struct ethhdr *eth = eth_hdr(skb);
	struct htp_sock *hsk = HTP_SK(sk);
	if (sk_acceptq_is_full(sk)) {
		htp_sk_err(hsk, "sk_acceptq_is_full %u\n", sk->sk_ack_backlog);
		htp_send_reset(sk, hsk->write_seq, hsk->rcv_nxt, GFP_ATOMIC | __GFP_NOWARN);
		return;
	}
#ifdef LOOPBACK_DEV
	struct net_device *dev = NULL;
	dev = dev_get_by_mac(sk, eth->h_source);
	if (dev) {
		dev_put(dev);
		is_loopback = true;
	}
#endif
	htp_sk_debug(hsk, "htp_rcv_syn %d and send handshake\n", HTP_SKB_CB(skb)->seq);
	isn = htp_create_syn_cookie(eth, htph); // 4元组生成的cookie，作为回包的序号
	if (memcpy_s(hsk->dst_mac, ETH_ALEN, eth->h_source, ETH_ALEN) != EOK) {
		htp_sk_err(hsk, "memcpy_s error\n");
		return;
	}
	hsk->dst_port = htph->src;
	hsk->is_loopback = is_loopback;
	htp_send_handshake(sk, isn, HTP_SKB_CB(skb)->seq + 1);
}

static int htp_syn_sent_rcv_check(struct sock *sk, const struct sk_buff *skb)
{
	struct htp_sock *hsk = HTP_SK(sk);
	struct htp_skb_cb *mcb = HTP_SKB_CB(skb);
	u16 recv_mss = mcb->mss;
	u32 recv_msg_size = mcb->max_msg_size << HTP_RECV_MSG_SIZE_OFFSET;
	u32 ack = mcb->ack_seq;
	hsk->rcv_nxt = mcb->seq + 1;

	if (hsk->write_seq != mcb->ack_seq) {
		htp_sk_info(hsk, "ack_seq invalid ack %u and send seq is %u",
			ack, hsk->write_seq);
		return -1;
	}
	if (mcb->type != HTPHDR_TYPE_HANDSHAKE) {
		htp_sk_info(hsk, "recv unexpect type %u\n", mcb->type);
		return -1;
	}
	if (recv_mss < HTP_MIN_MSS) {
		htp_sk_info(hsk, "mss should at least %d\n", HTP_MIN_MSS);
		htp_reset(sk);
		return -1;
	}
	if (!recv_msg_size) {
		htp_sk_info(hsk, "recv_msg_size should be set\n");
		htp_reset(sk);
		return -1;
	}
	if (hsk->mss > recv_mss)
		hsk->mss = recv_mss;
	if (hsk->max_msg_size > recv_msg_size)
		hsk->max_msg_size = recv_msg_size;
	if (sk->sk_sndbuf < (hsk->max_msg_size << 1)) {
		sk->sk_sndbuf = hsk->max_msg_size << 1;
		sk->sk_rcvbuf = sk->sk_sndbuf;
	}
	htp_sk_debug(hsk, "max_msg_size %u sk_sndbuf %u\n", hsk->max_msg_size, sk->sk_sndbuf);
	return 0;
}

static int htp_syn_sent_rcv(struct sock *sk, struct sk_buff *skb)
{
	struct htp_sock *hsk = HTP_SK(sk);
	if (htp_syn_sent_rcv_check(sk, skb))
		return 0;
	htp_sk_info(hsk, "htp_syn_sent_rcv, set ESTABLISHED, send handshake and seq is %u\n",
		hsk->write_seq - 1);
	local_bh_disable();
	hsk->send_seq = hsk->write_seq;
	htp_send_handshake(sk, hsk->write_seq - 1, hsk->rcv_nxt);
	local_bh_enable();

	htp_set_state(sk, hsock_state_established);
	if (sock_flag(sk, SOCK_KEEPOPEN))
		sk_reset_timer(sk, &sk->sk_timer, jiffies + hsk->keepalive_time);
	WRITE_ONCE(hsk->copied_seq, hsk->rcv_nxt);
	if (!sock_flag(sk, SOCK_DEAD)) {
		sk->sk_state_change(sk);
		sk_wake_async(sk, SOCK_WAKE_IO, POLL_OUT);
	}
	return 0;
}

static struct sock *htp_accept_queue_add(struct sock *sk, struct sock *nsk)
{
	struct htp_sock *hsk = (struct htp_sock *)sk;
	htp_sk_debug(HTP_SK(sk), "htp_accept_queue_add status is %d\n", sk->sk_state);
	spin_lock(&hsk->accept_queue.lock);
	if (unlikely(sk->sk_state != TCP_LISTEN)) {
		nsk = NULL;
	} else {
		list_add_tail(&((struct htp_sock *)nsk)->req_node, &hsk->accept_queue.accept);
		sk_acceptq_added(sk);
		htp_sk_debug(hsk, "sk_ack_backlog %d\n", sk->sk_ack_backlog);
	}
	spin_unlock(&hsk->accept_queue.lock);
	return nsk;
}

static void do_error_clean_nsk(struct sock *sk, struct sock *nsk)
{
	struct htp_sock *hsk = (struct htp_sock *)sk;
	bh_lock_sock(nsk);
	
	spin_lock(&hsk->accept_queue.lock);
	list_del(&((struct htp_sock *)nsk)->req_node);
	sk_acceptq_removed(sk);
	spin_unlock(&hsk->accept_queue.lock);
	htp_sk_debug(hsk, "htp_accept_queue_del status is %d\n", nsk->sk_state);

	nsk->sk_prot->disconnect(nsk, O_NONBLOCK);
	sock_orphan(nsk);
	nsk->sk_prot->destroy(nsk);
	sock_put(nsk);
	bh_unlock_sock(nsk);

	sock_set_flag(nsk, SOCK_DEAD);
	htp_done(nsk);
	return;
}

static void htp_listen_rcv_ack(struct sock *sk, struct sk_buff *skb)
{
	struct sock *nsk = NULL;
	u16 recv_mss = HTP_SKB_CB(skb)->mss;
	u32 recv_msg_size = HTP_SKB_CB(skb)->max_msg_size << HTP_RECV_MSG_SIZE_OFFSET;
	if (recv_mss < HTP_MIN_MSS) {
		htp_sk_err(HTP_SK(sk), "mss should at least %d\n", HTP_MIN_MSS);
		return;
	}
	if (!recv_msg_size) {
		htp_sk_err(HTP_SK(sk), "recv_msg_size should set\n");
		return;
	}
	nsk = htp_get_cookie_sock(sk, skb);
	if (!nsk) {
		htp_send_reset(sk, HTP_SK(sk)->write_seq, HTP_SK(sk)->rcv_nxt, GFP_ATOMIC | __GFP_NOWARN);
		return;
	}
	if (!htp_accept_queue_add(sk, nsk)) {
		htp_sk_err(HTP_SK(sk), "htp_accept_queue_add error\n");
		if (sk->sk_prot == NULL || sk->sk_prot->disconnect == NULL || sk->sk_prot->destroy == NULL) {
			return;
		}
		nsk->sk_prot->disconnect(nsk, O_NONBLOCK);
		sock_orphan(nsk);
		nsk->sk_prot->destroy(nsk);
		sock_put(nsk);
		bh_unlock_sock(nsk);

		sock_set_flag(nsk, SOCK_DEAD);
		htp_done(nsk);
		return;
	}
	/* the lock and ref is in htp_get_cookie_sock() */
	bh_unlock_sock(nsk);
	struct htp_sock *hsk = (struct htp_sock *)nsk;

	if (htp_init_sock_base(nsk)) {
		htp_sk_err(hsk, "htp_init_sock_base error\n");
		do_error_clean_nsk(sk, nsk);
		return;
	}
	
	if (sock_flag(nsk, SOCK_KEEPOPEN)) {
		hsk = HTP_SK(nsk);
		sk_reset_timer(nsk, &nsk->sk_timer, jiffies + hsk->keepalive_time);
	}
	local_bh_disable();
	htp_send_synack(nsk, hsk->write_seq - 1, hsk->rcv_nxt - 1);
	local_bh_enable();
	sock_put(nsk);
	htp_sk_info(hsk, "set server ESTABLISHED and send synack\n");
	if (!sock_flag(sk, SOCK_DEAD))
		sk->sk_data_ready(sk);
}

static void htp_establish_rcv_handshake(struct sock *sk, struct sk_buff *skb)
{
	struct htphdr *htph = HTP_HDR(skb);
	struct htp_sock *hsk = (struct htp_sock *)sk;
	if (htph->seq == hsk->rcv_nxt - 1 && htph ->ack_seq == hsk->write_seq) {
		local_bh_disable();
		htp_send_handshake(sk, hsk->write_seq - 1, hsk->rcv_nxt - 1);
		local_bh_enable();
	}
}

static void htp_rcv_handshake(struct sock *sk, struct sk_buff *skb,
	const struct htphdr *htph)
{
	(void)htph;
	if(sk->sk_state == TCP_SYN_SENT) {
		htp_syn_sent_rcv(sk, skb);
	} else if (sk->sk_state == TCP_LISTEN) {
		htp_listen_rcv_ack(sk, skb);
	} else if (sk->sk_state == TCP_ESTABLISHED) {
		htp_establish_rcv_handshake(sk, skb);
	} else {
		htp_sk_err(HTP_SK(sk), "htp_rcv_handshake state not match\n");
	}
}

static void htp_rcv_probe(struct sock *sk, const struct htphdr *htph)
{
	struct htp_sock *hsk = HTP_SK(sk);
	if (sk->sk_state != TCP_ESTABLISHED || (sk->sk_shutdown & RCV_SHUTDOWN)) {
		return;
	}
	if (htph->packtype == HTPHDR_TYPE_SYN_ACK) { // 识别为发送端收到接收端返回的保活ack
		hsk->keepalive_probes = 0;
		sk_reset_timer(sk, &sk->sk_timer, jiffies + hsk->keepalive_time); // 重置保活定时器
		htp_sk_debug(hsk, "recv probe ack seq is %u\n", be32_to_cpu(htph->seq));
		return;
	}
	if ((sk->sk_shutdown & SEND_SHUTDOWN)) {
		return; // send shutdown 时不能回探测包的ack
	}
	struct sk_buff *ack_skb = hsk_walloc_skb(sk, 0, sk->sk_allocation);
	if (unlikely(!ack_skb)) {
		htp_sk_err(hsk, "alloc_skb failed\n");
		return;
	}
	uint32_t send_seq = prandom_u32();
	htp_init_nondata_skb(ack_skb, send_seq, HTPHDR_TYPE_SYN_ACK, 1, htph->seq + 1);
	htp_transmit_skb(sk, ack_skb);
	sk_reset_timer(sk, &sk->sk_timer, jiffies + hsk->keepalive_time); // 重置保活定时器
	htp_sk_debug(hsk, "recv probe seq is %u, send probe ack seq is %u\n", be32_to_cpu(htph->seq), send_seq);
}

static void htp_rcv_fin(struct sock *sk)
{
	if (sk->sk_state == TCP_LISTEN)
		return;
	struct htp_sock *hsk = HTP_SK(sk);
	sk->sk_shutdown |= RCV_SHUTDOWN;
	sock_set_flag(sk, SOCK_DONE);
	switch (sk->sk_state) {
	case TCP_ESTABLISHED:
		/* Move to CLOSE_WAIT */
        htp_sk_info(hsk, "htp_rcv_fin, send FIN and move to LAST_ACK state\n");
		htp_send_fin(sk, sk_gfp_mask(sk, GFP_ATOMIC));
		htp_set_state(sk, hsock_state_last_ack);
		sk->sk_shutdown |= SEND_SHUTDOWN;
		hsk->connect_timer.retransmits = 0;
		hsk->connect_timer.pend = HTP_CONNECT_TIMER_FIN;
		hsk->connect_timer.rto = HTP_RTO_MIN;
		hsk->connect_timer.timeout = jiffies + hsk->connect_timer.rto;
		sk_reset_timer(sk, &hsk->connect_timer.timer, hsk->connect_timer.timeout);
		break;
	case TCP_LAST_ACK:
		htp_send_fin(sk, sk_gfp_mask(sk, GFP_ATOMIC));
		break;
	case TCP_FIN_WAIT1:
		htp_set_state(sk, hsock_state_fin_wait2);
		htp_send_finack(sk, sk_gfp_mask(sk, GFP_ATOMIC));
		hsk->connect_timer.pend = HTP_CONNECT_TIMER_CLOSE;
		hsk->connect_timer.rto = HTP_TIMEOUT_INIT;
		hsk->connect_timer.timeout = jiffies + hsk->connect_timer.rto * 2;
		sk_reset_timer(sk, &hsk->connect_timer.timer, hsk->connect_timer.timeout);
		break;
	case TCP_FIN_WAIT2:
		htp_send_finack(sk, sk_gfp_mask(sk, GFP_ATOMIC));
		break;
	default:
		htp_sk_err(hsk, "Impossible, sk->sk_state=%d\n", sk->sk_state);
		break;
	}
	if (!sock_flag(sk, SOCK_DEAD)) {
		sk->sk_state_change(sk);
		/* Do not send POLL_HUP for half duplex close. */
		if (sk->sk_shutdown == SHUTDOWN_MASK || sk->sk_state == TCP_CLOSE)
			sk_wake_async(sk, SOCK_WAKE_WAITD, POLL_HUP);
		else
			sk_wake_async(sk, SOCK_WAKE_WAITD, POLL_IN);
	}
}

static void htp_rcv_reset_handle(struct sock *sk, struct sk_buff *skb,
	const struct htphdr *htph)
{
	htp_reset(sk);
}

static void htp_rcv_finack_handle(struct sock *sk, struct sk_buff *skb,
	const struct htphdr *htph)
{
	htp_done(sk);
}

static void htp_rcv_fin_handle(struct sock *sk, struct sk_buff *skb,
	const struct htphdr *htph)
{
	htp_rcv_fin(sk);
}

typedef void (*htp_rcv_func)(struct sock *sk, struct sk_buff *skb, const struct htphdr *htph);

static htp_rcv_func htp_rcv_funcs[] = {
	[HTPHDR_TYPE_SYN] = htp_rcv_syn,
	[HTPHDR_TYPE_HANDSHAKE] = htp_rcv_handshake,
	[HTPHDR_TYPE_SYN_ACK] = htp_rcv_synack,
	[HTPHDR_TYPE_FIN] = htp_rcv_fin_handle,
	[HTPHDR_TYPE_RST] = htp_rcv_reset_handle,
	[HTPHDR_TYPE_FIN_ACK] = htp_rcv_finack_handle,
};

void htp_conn_rcv(struct sock *sk, struct sk_buff *skb,
	const struct htphdr *htph)
{
	if (sk == NULL || skb == NULL || htph == NULL) {
		htp_err("htp connect rcv param is null");
		return;
	}
	struct htp_skb_cb *cb = HTP_SKB_CB(skb);
	if (cb->flags & HTPHDR_PROBE) {
		htp_rcv_probe(sk, htph);
	} else {
		if (htph->packtype >= ARRAY_SIZE(htp_rcv_funcs)) {
			htp_sk_err(HTP_SK(sk), "htp_conn_rcv packtype : %u out of range\n", htph->packtype);
			goto clean;
		}
		htp_rcv_func func = htp_rcv_funcs[htph->packtype];
		if (func) {
			func(sk, skb, htph);
		} else {
			htp_sk_err(HTP_SK(sk), "htp_conn_rcv packtype : %u not match\n", htph->packtype);
		}
	}
clean :
	htp_drop(sk, skb);
}

/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#include <htp.h>
#include <conn_mgr/htp_conn.h>
#include <conn_mgr/htp_send.h>
#include <pkt_process/htp_packet.h>
#include <sub_protocol/htp_fltp.h>
#include <sock_mgr/htp_sock.h>
#include <trans_mgr/htp_trans.h>

#include "htp_kle_timer.h"

static void htp_send_probe(struct sock *sk)
{
	struct sk_buff *skb = NULL;
	struct htp_sock *hsk = HTP_SK(sk);
	if (htp_state_load(sk) == TCP_CLOSE || ((sk->sk_shutdown & RCV_SHUTDOWN) && (sk->sk_shutdown & SEND_SHUTDOWN)))
		return;
 
	skb = hsk_walloc_skb(sk, 0, sk->sk_allocation);
	if (unlikely(!skb)) {
		htp_sk_err(hsk, "alloc_skb failed\n");
		/* 稍后重试 保活定时器 触发 */
		sk_reset_timer(sk, &sk->sk_timer, jiffies + 1);
		return;
	}
	uint32_t send_seq = prandom_u32();
	htp_init_nondata_skb(skb, send_seq, HTPHDR_TYPE_DEFAULT, 1, 0);
	htp_transmit_skb(sk, skb);
	htp_sk_debug(hsk, "send probe seq is: %u\n", send_seq);
}

static bool check_kle_should_send_prob(struct sock *sk)
{
	struct htp_sock *hsk = HTP_SK(sk);
	if (sock_owned_by_user(sk)) {
		sk_reset_timer(sk, &sk->sk_timer, jiffies + 1);	 /* 用户态 则稍后重试 */
		return false;
	}
	/* 如果sock 处于listen 则说明连接不存在 不需要保活 */
	if (sk->sk_state == TCP_LISTEN) {
		return false;
	}
	/* 处于终态 确认终态 是否包含 FIN_WAIT1 FIN_WAIT2 LAST_CHECK （记录日志并关闭连接）*/
	if ((1 << sk->sk_state) & (TCPF_FIN_WAIT1 | TCPF_FIN_WAIT2 | TCPF_LAST_ACK)) {
		htp_sk_info(hsk, "keepalive expire on state %u\n", sk->sk_state);
		htp_done(sk);   /* 关闭连接 */
		return false;
	}
	/* 检查sock选项是否开启保活机制 若默认保活 则不进行检查 */
	if (!sock_flag(sk, SOCK_KEEPOPEN) || (1 << sk->sk_state) & (TCPF_CLOSE | TCPF_SYN_SENT)) {
		return false;
	}
	return true;
}

static void htp_keep_alive_timer(htp_timer_ptr data)
{
	struct sock *sk = (struct sock *)container_of((struct timer_list *)data, struct htp_sock, inet.sk.sk_timer);
	struct htp_sock *hsk = HTP_SK(sk);
	u32 elapsed; /* 存储时间差 */
	bh_lock_sock(sk);
	
	if (!check_kle_should_send_prob(sk)) {
		goto out;
	}
	/* 如果还有未确认数据包 或发送队列还有数据要发送 则重置定时器 */
    bool flag = false;
    int ret = fltp_interface_stream_get_nackqueue_flag(sk, &flag);
    if (ret == FLTP_SUCCESS && !flag) {
		elapsed = hsk->keepalive_time;
		goto resched;
	}
	/* 其他情况下 检查是否需要保活 (保活计时器超时) */
	elapsed = HTP_JIFFIERS32 - hsk->rcv_tstamp;
	if (elapsed >= hsk->keepalive_time) {
		if (hsk->keepalive_probes >= HTP_PROBE_RETRY) {
			/* 保活发送的ack包次数大于阈值 则重置连接 并关闭 */
			htp_sk_debug(hsk, "keepalive_probes %u exceed, reset connection\n", hsk->keepalive_probes);
			htp_send_reset(sk, hsk->write_seq, hsk->rcv_nxt, GFP_ATOMIC | __GFP_NOWARN);
			htp_write_err(sk);
			goto out;
		}
		htp_sk_debug(hsk, "send keepalive_probes %u\n", hsk->keepalive_probes);
		htp_send_probe(sk);
		elapsed = min(HTP_KEEPALIVE_INTVL << hsk->keepalive_probes, HTP_RTO_MAX);
		hsk->keepalive_probes++;
	} else {
		elapsed = hsk->keepalive_time - elapsed;
	}
resched:
	sk_reset_timer(sk, &sk->sk_timer, jiffies + elapsed);
out:
	bh_unlock_sock(sk);
	sock_put(sk);
}

void htp_set_keepalive(struct sock *sk, int val)
{
	if (sk == NULL) {
		htp_err("htp set keepalive sk is null");
		return;
	}
	if ((1 << sk->sk_state) & (TCPF_CLOSE | TCPF_LISTEN))
		return;
	if (val && !sock_flag(sk, SOCK_KEEPOPEN))
		sk_reset_timer(sk, &sk->sk_timer, jiffies + HTP_SK(sk)->keepalive_time);
	else if (!val)
		sk_stop_timer(sk, &sk->sk_timer);
}

void htp_init_keep_alive_timer(struct sock *sk)
{
	if (sk == NULL) {
		return;
	}
	struct htp_sock *hsk = HTP_SK(sk);
	hsk->keepalive_time = HTP_DEFAULT_KEEPALIVE_TIME;
	htp_setup_timer(&sk->sk_timer, htp_keep_alive_timer);
	htp_sk_debug(hsk, "init keep alive timer\n");
}

void htp_destroy_keep_alive_timer(struct sock *sk)
{
	if (sk == NULL) {
		return;
	}
	struct htp_sock *hsk = HTP_SK(sk);
	sk_stop_timer(sk, &sk->sk_timer);
	htp_sk_debug(hsk, "destroy keep alive timer\n");
}

const struct timer_handler_ops htp_keep_alive_timer_ops = {
	.init		= htp_init_keep_alive_timer,
	.destroy	= htp_destroy_keep_alive_timer,
};
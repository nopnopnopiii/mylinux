
/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#include <htp.h>
#include <addr_mgr/htp_addr.h>
#include <conn_mgr/htp_conn.h>
#include <conn_mgr/htp_recv.h>
#include <pkt_process/htp_packet.h>
#include <sub_protocol/htp_fltp.h>
#include <sock_mgr/htp_sock.h>
#include <sock_mgr/htp_sock_manager.h>
#include <fltp_interface.h>

#include "htp_trans.h"

uint64_t getcurtime(void)
{
	struct timespec64 ts;
	ktime_get_real_ts64(&ts);
	return ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

int htp_sendmsg(struct sock *sk, struct msghdr *msg, size_t len)
{
	if (sk == NULL || msg == NULL) {
		htp_err("htp send msg param is null");
		return -EINVAL;
	}
	int ret;
	lock_sock(sk);
	struct htp_sock *hsk = HTP_SK(sk);
	htp_sk_info(HTP_SK(sk), "sendmsg seq : %u time : %lu \n", hsk->write_seq, getcurtime());
	ret = htp_sendmsg_locked(sk, msg, len);
	release_sock(sk);
	return ret;
}

static int htp_sendmsg_do_error(struct sock *sk, unsigned int msg_flags, int copied, int err)
{
	struct htp_sock *hsk = HTP_SK(sk);
	int r_err;
	htp_sk_err(hsk, "do_error err %d\n", err);
	if (copied)
		return 0;
	r_err = sk_stream_error(sk, msg_flags, err);
	return r_err;
}

static int htp_sendmsg_wait(struct sock *sk, unsigned int msg_flags, long *timeo)
{
	int err;
	if ((1 << sk->sk_state) & (~TCPF_ESTABLISHED)) {
		err = sk_stream_wait_connect(sk, timeo); 
		if (err)
			err = htp_sendmsg_do_error(sk, msg_flags, 0, err);
		if (err)
			return err;
	}
	if (!sk_stream_memory_free(sk)) {
		htp_sk_debug(HTP_SK(sk), "wait_for_sndbuf\n");
		set_bit(SOCK_NOSPACE, &sk->sk_socket->flags);
		return sk_stream_wait_memory(sk, timeo);
	}
	return 0;
}

void gen_default_dcb(struct sock *sk, struct sk_buff *skb, int copy)
{
	if (sk == NULL || skb == NULL) {
		return;
	}
	struct htp_sock *hsk = HTP_SK(sk);
	struct htp_skb_cb *dcb = HTP_SKB_CB(skb);
	htp_sk_debug(hsk, "before dcb seq : %d, hsk write_seq : %d \n", dcb->seq, hsk->write_seq);
	dcb->seq = hsk->write_seq++;
	htp_sk_debug(hsk, "dcb seq : %d, hsk write_seq : %d \n", dcb->seq, hsk->write_seq);
	dcb->ack_seq = hsk->rcv_nxt;
	dcb->mss = hsk->mss;
	dcb->type = HTPHDR_TYPE_DEFAULT;
	dcb->flags = 0;
	dcb->opt_flags = 0;
	dcb->sacked = 0;
	dcb->packet_len = copy;
}

int htp_sendmsg_locked(struct sock *sk, struct msghdr *msg, size_t len)
{
	if (sk == NULL || msg == NULL) {
		return -EINVAL;
	}
	struct htp_sock *hsk = HTP_SK(sk);
	if (len > hsk->max_msg_size) {
		htp_err("msg is too long len : %u max_msg_size : %u\n", len, hsk->max_msg_size);
		return -EINVAL;
	}
	int copy;
	int copied = 0;
	long timeo = sock_sndtimeo(sk, msg->msg_flags & MSG_DONTWAIT);
	int err = htp_sendmsg_wait(sk, msg->msg_flags, &timeo); 
	if (err)
		return err;
	err = -EPIPE;
	if (sk->sk_err || (sk->sk_shutdown & SEND_SHUTDOWN))
		return err;
	while (msg_data_left(msg)) {
		copy = min_t(int, msg_data_left(msg), hsk->mss);
		struct sk_buff *skb = hsk_walloc_skb(sk, copy, sk->sk_allocation);
		if (unlikely(!skb)) {
			htp_sk_err(hsk, "malloc skb fail\n");
			return copied;
		}
		err = skb_add_data_nocache(sk, skb, &msg->msg_iter, copy);
		if (err) {
			htp_sk_err(hsk, "add data nocache fail\n");
			kfree_skb(skb);
			return copied;
		}
		gen_default_dcb(sk, skb, copy);
		htp_set_htph_for_transmit(skb, sk);
		htp_set_mach_for_transmit(skb, sk);
#ifdef LOOPBACK_DEV
		skb->dev = htp_odev_get(hsk);
#endif
		struct htphdr *htph = HTP_HDR(skb);
		err = hsk->send_msg(sk, skb);
		if (err) {
			htp_sk_err(hsk, "send msg fail\n");
			kfree_skb(skb);
			hsk->write_seq--;
			return copied;
		}
		copied += copy;
	}
	htp_sk_info(hsk, "send msg len %d\n", copied);
	return copied;
}

static int htp_rcv_check(struct sk_buff *skb)
{
	struct htphdr *htph = NULL;
	u8 htph_len;
	u16 payload_len;
	htp_debug("------ recv skb len %u-------\n", skb->len);
	if (!pskb_may_pull(skb, HTP_HLEN_MIN)) {
		htp_debug("pskb_may_pull failed, head len %u\n", skb_headlen(skb));
		return -EINVAL;
	}
	htph = (struct htphdr *)skb->data;
	htph_len = HTP_HL_GET(htph);
	payload_len = ntohs(htph->len);
	if (unlikely(htph->ver != 1)) {
		htp_debug("htph->ver %u unmatch\n", htph->ver);
		return -EINVAL;
	}
	if (unlikely(htph->proto)) {
		htp_debug("htph->proto %u unmatch\n", htph->proto);
		return -EINVAL;
	}
	if (unlikely(htph->packtype > HTPHDR_TYPE_MAX)) {
		htp_debug("htph->type %u ussupport\n", htph->packtype);
		return -EINVAL;
	}
	if (unlikely(htph->prottype >= HTP_PROT_MAX)) {
		htp_debug("htph->type %u ussupport\n", htph->prottype);
		return -EINVAL;
	}

	if (unlikely(htph_len < HTP_HLEN_MIN)) {
		htp_debug("htph_len %u\n", htph_len);
		return -EINVAL;
	}
	if (unlikely(!pskb_may_pull(skb, htph_len))) {
		htp_debug("pskb_may_pull fail htph_len %u\n", htph_len);
		return -EINVAL;
	}
	if (unlikely((htph_len + payload_len) > skb->len)) {
		htp_debug("htph_len %u payload_len %u\n", htph_len, payload_len);
		return -EINVAL;
	} else if (unlikely((htph_len + payload_len) < skb->len)) {
		__skb_trim(skb, htph_len + payload_len);
	}
	return 0;
}

int htp_l2_do_rcv(struct sock *sk, struct sk_buff *skb)
{
	if (sk == NULL || skb == NULL) {
		htp_err("htp do rcv param is null");
		return -EINVAL;
	}
	int ret = 0;
	struct sk_buff *cur_skb = skb;
	struct htp_sock *hsk = HTP_SK(sk);
	struct htphdr *htph = (struct htphdr *)cur_skb->data;
	skb_reset_transport_header(cur_skb);
	htp_split_htph(sk, cur_skb, htph);

	hsk->rcv_tstamp = HTP_JIFFIERS32;
	struct htp_skb_cb *cb = HTP_SKB_CB(cur_skb);
	if (cb->type == HTPHDR_TYPE_SYN || cb->type == HTPHDR_TYPE_HANDSHAKE || cb->type == HTPHDR_TYPE_FIN || 
		cb->type == HTPHDR_TYPE_RST || cb->type == HTPHDR_TYPE_SYN_ACK ||
		cb->type == HTPHDR_TYPE_FIN_ACK || unlikely(cb->flags & HTPHDR_PROBE)) {
		cb->packet_type = HTPCB_PKT_TYPE_CONNECT;
		htp_conn_rcv(sk, cur_skb, htph);
	} else {
		cb->packet_type = HTPCB_PKT_TYPE_DATA;
	}
	return ret;
}

static void dcb_set_pkt_type(struct htp_skb_cb *cb)
{
	if (cb->type == HTPHDR_TYPE_SYN || cb->type == HTPHDR_TYPE_HANDSHAKE || cb->type == HTPHDR_TYPE_FIN || 
		cb->type == HTPHDR_TYPE_RST || cb->type == HTPHDR_TYPE_SYN_ACK ||
		cb->type == HTPHDR_TYPE_FIN_ACK || unlikely(cb->flags & HTPHDR_PROBE)) {
		cb->packet_type = HTPCB_PKT_TYPE_CONNECT;
	} else {
		cb->packet_type = HTPCB_PKT_TYPE_DATA;
	}
}

int htp_backlog_rcv(struct sock *sk, struct sk_buff *skb)
{
	if (sk == NULL || skb == NULL) {
		htp_err("htp backlog rcv param is null");
		return -EINVAL;
	}
	struct sk_buff *cur_skb = skb;
	struct htp_sock *hsk = HTP_SK(sk);
	struct htphdr *htph = (struct htphdr *)cur_skb->data;
	skb_reset_transport_header(cur_skb);
	htp_split_htph(sk, cur_skb, htph);
	hsk->rcv_tstamp = HTP_JIFFIERS32;

	struct htp_skb_cb *cb = HTP_SKB_CB(cur_skb);
	dcb_set_pkt_type(cb);
	htp_info("htp backlog rcv seq : %u time : %lu, skb len : %u, packet_type : %u\n", 
			 cb->seq, getcurtime(), skb->len, cb->packet_type);

	if (cb->packet_type == HTPCB_PKT_TYPE_DATA) {
		fltp_backlog_recv_process(sk, cur_skb);
	} else if (cb->packet_type == HTPCB_PKT_TYPE_CONNECT) {
		htp_conn_rcv(sk, cur_skb, htph);
	} else {
		htp_err("backlog rcv failed\n");
	}
    return 0;
}

#define HTP_MAX_SKB_TRUESIZE (64 * 1024)

static int htp_add_backlog(struct sock *sk, struct sk_buff *skb)
{
	u32 limit = sk->sk_rcvbuf + sk->sk_sndbuf;
	limit += HTP_MAX_SKB_TRUESIZE;
	return sk_add_backlog(sk, skb, limit);
}

static bool is_kthread_should_stop(void)
{
	return (current->flags & PF_KTHREAD) && kthread_should_stop();
}

static int htp_recvmsg_wait(struct sock *sk, long timeo)
{
	struct sk_buff *last = NULL;
	struct sk_buff_head *sk_queue = &sk->sk_receive_queue;
	struct htp_sock *hsk = HTP_SK(sk);
	int error;
	if (sk->sk_state == TCP_LISTEN)
		return -ENOTCONN;
	if (!skb_queue_empty(sk_queue))
		return 0;
	error = sock_error(sk);
	if (error)
		return error;
	if ((sk->sk_shutdown & RCV_SHUTDOWN) && skb_queue_empty(sk_queue))
		return -EPIPE;
	else if (sk->sk_state == TCP_CLOSE)
		return -ENOTCONN;
	while (skb_queue_empty(sk_queue)) {
		if (!timeo)
			return -EAGAIN;
		if (signal_pending(current)) {
			htp_sk_err(HTP_SK(sk), "signal_pending true");
			error = timeo ? sock_intr_errno(timeo) : -EAGAIN;
			return error;
		}
		last = skb_peek_tail(sk_queue);
		sk_wait_data(sk, &timeo, last);
		if (sock_flag(sk, SOCK_DONE) || (sk->sk_shutdown & RCV_SHUTDOWN)) {
			if (skb_peek(sk_queue))
				break;
			else
				return -EPIPE;
		}
		if (sk->sk_err)
			return sock_error(sk);
	}
	return 0;
}

static void htp_recvmsg_addr(struct sock *sk, struct sockaddr_htp *sin, int *addr_len)
{
	sin->sa_family = AF_INET;
	sin->port = HTP_SK(sk)->dst_port;
	sin->type = HTP_ADDR_TYPE_MAC;
	if (memcpy_s(sin->mac.addr, ETH_ALEN, HTP_SK(sk)->dst_mac, ETH_ALEN) != EOK) {
		htp_err("memcpy_s failed");
	}
	*addr_len = sizeof(*sin);
}

int htp_recvmsg(struct sock *sk, struct msghdr *msg, size_t len, int noblock, int flags, int *addr_len)
{
	if (sk == NULL || msg == NULL || addr_len == NULL) {
		htp_err("htp recv msg param is null");
		return -EINVAL;
	}
	int err;
	int copied = 0;
	u16 copied_skb = 0;
	long timeo = sock_rcvtimeo(sk, noblock);
	DECLARE_SOCKADDR(struct sockaddr_htp *, sin, msg->msg_name);
	struct htp_sock *hsk = HTP_SK(sk);

	if (unlikely(len <= 0))
		return -EINVAL;
	lock_sock(sk);
	err = htp_recvmsg_wait(sk, timeo);
	if (err) {
		release_sock(sk);
		htp_sk_err(hsk, "error %d\n", err);
		return err;
	}
	copied = hsk->recv_queue(sk, msg, len, &copied_skb);
	release_sock(sk);
	/* Copy the address. */
	if (copied > 0 && sin)
		htp_recvmsg_addr(sk, sin, addr_len);
	htp_sk_debug(hsk, "copied %d\n", copied);
	return copied;
}

static void htp_recv_skb_from_queue(struct sock *sk, int *copied, u16 *copied_skb, size_t len, struct msghdr *msg)
{
	struct sk_buff *skb = NULL;
	struct sk_buff *tmp = NULL;
	struct htp_sock *hsk = HTP_SK(sk);
	skb_queue_walk_safe(&sk->sk_receive_queue, skb, tmp) {
		struct htp_skb_cb *dcb = HTP_SKB_CB(skb);
		u32 offset = hsk->copied_seq - dcb->seq;
		u8 type = dcb->type;
		if (offset >= skb->len) {
			if (type == HTPHDR_TYPE_FIN) {
				*copied = *copied ? : -EPIPE;
				goto found_fin_ok;
			}
			htp_sk_err(hsk, "skb seq %u type %u offset %u bigger than len %u\n", dcb->seq, type, offset, skb->len);
			break;
		}
		unsigned long used = min_t(unsigned long, skb->len - offset, len);
		if ((*copied + used) > hsk->max_msg_size)
			break;
		int err = skb_copy_datagram_msg(skb, offset, msg, used);
		if (err) {
			htp_sk_err(hsk, "skb_copy_datagram_msg failed err %d\n", err);
			if (!(*copied))
				*copied = -EFAULT;
			break;
		}
		*copied += used;
		len -= used;
		htp_sk_debug(hsk, "skb seq %u len : %u, copied %d len %lu used %lu\n", dcb->seq, skb->len, *copied, len, used);
		if (used + offset < skb->len) {
			WRITE_ONCE(hsk->copied_seq, hsk->copied_seq + used);
			break;
		}
		WRITE_ONCE(hsk->copied_seq, dcb->seq + 1);
found_fin_ok:
		*copied_skb += 1;
		sk_eat_skb(sk, skb);
		if (type == HTPHDR_TYPE_FIN) {
			WRITE_ONCE(hsk->copied_seq, hsk->copied_seq + 1);
			break;
		}
		if ((type == HTPHDR_TYPE_MSG_END) || len <= 0)
			break;
	}
}

int htp_recv_queue(struct sock *sk, struct msghdr *msg, size_t len, u16 *copied_skb)
{
	if (sk == NULL || msg == NULL || copied_skb == NULL)
		return 0;
	int copied = 0;
	unsigned long flags;
	spin_lock_irqsave(&sk->sk_receive_queue.lock, flags);
	htp_recv_skb_from_queue(sk, &copied, copied_skb, len, msg);
	spin_unlock_irqrestore(&sk->sk_receive_queue.lock, flags);
	return copied;
}

int htp_transmit_skb(struct sock *sk, struct sk_buff *skb)
{
	struct htp_sock *hsk = HTP_SK(sk);
	// set htp header
	htp_set_htph_for_transmit(skb, sk); 
	htp_set_mach_for_transmit(skb, sk);
#ifdef LOOPBACK_DEV
	skb->dev = htp_odev_get(hsk);
#endif
	htp_debug("hsk : src_port : %u, dst_port : %u\n", hsk->src_port, hsk->dst_port);
	int ret = hsk->send_msg(sk, skb);
#ifdef LOOPBACK_DEV
	dev_put(hsk->dev);
#endif
	if (ret < 0) {
		HTP_WMEM_FREE_SKB(sk, skb);
	}
	return ret;
}

int htp_process_rcvskb(struct sk_buff *skb, hskb_flag_t *flag)
{
    if (skb == NULL) {
        htp_err("skb is NULL \n");
        return NET_RX_SUCCESS;
    }

    skb_reset_mac_header(skb);
	struct sock *sk = NULL;
	struct htphdr *htph = NULL;
	__skb_pull(skb, ETH_HLEN);
	if (htp_rcv_check(skb))
		goto discard_it;
	htph = (struct htphdr *)skb->data;
	sk = htp_get_sock(skb, htph->dst, htph->src);
	struct htp_sock *hsk = HTP_SK(sk);
	if (sk == NULL || hsk->htp_proto != htph->prottype || htp_state_load(sk) == TCP_CLOSE) {
		htp_debug("can not find sock by port %u:%u\n", htph->src, htph->dst);
		goto discard_it;
	}
	local_bh_disable();
	bh_lock_sock_nested(sk);
	hsk->hstate.stat_func.do_recv(sk, skb, flag);
	bh_unlock_sock(sk);
	local_bh_enable();
	sock_put(sk);
	return NET_RX_SUCCESS;
discard_it:
	*flag = HSKB_DROP;
	kfree_skb(skb);
	return NET_RX_SUCCESS;
}

#ifdef LOOPBACK_DEV
int htp_loopback_rcvskb(struct sk_buff *skb, struct net_device *a, struct packet_type *b, struct net_device *c)
{
	hskb_flag_t flag = HSKB_ADD_NORMAL;
	htp_debug("loopback recv skb\n");
	htp_process_rcvskb(skb, &flag);
	/* 如果进了backlog */
	if (flag == HSKB_ADD_BACKLOG) {
		return NET_RX_SUCCESS;
	}

	struct htphdr *htph = HTP_HDR(skb);
	struct sock *sk = htp_get_sock(skb, htph->dst, htph->src);
	if (sk == NULL) {
		htp_debug("loopback can not find sock by port %u:%u, recv failed\n", htph->src, htph->dst);
		return NET_RX_DROP;
	}
	/* 正常接收逻辑 这里只会接收到loopback发的数据包 */
	struct htp_skb_cb *cb = HTP_SKB_CB(skb);
	if (cb->packet_type == HTPCB_PKT_TYPE_DATA) {
		htp_info("recv loopback data pkt seq : %u time : %lu, skb len : %u, packet_type : %u\n",
			cb->seq, getcurtime(), skb->len, cb->packet_type);
		fltp_backlog_recv_process(sk, skb);
	}
	return NET_RX_SUCCESS;
}
#endif
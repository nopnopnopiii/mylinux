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
#include <pkt_process/htp_packet.h>
#include <trans_mgr/htp_trans.h>
#include <sub_protocol/htp_fltp.h>

#include "htp_sock.h"
#include "htp_sock_manager.h"

#define HTP_SND_BUF_SIZE (8 * 1000 * 1000)
atomic_t htp_socket_num = ATOMIC_INIT(0);

void htp_stream_kill_queues(struct sock *sk)
{
	if (sk == NULL) {
		htp_err("sk is null\n");
		return;
	}
	/* First the read buffer. */
	skb_queue_purge(&sk->sk_receive_queue);
	/* Account for returned memory. */
	sk_mem_reclaim(sk);
}

int htp_init_sock_base(struct sock *sk)
{
	int ret = 0;
	htp_init_timer(sk, HTP_CONNECT_TIMER);
	htp_init_timer(sk, HTP_KEEPALIVE_TIMER);
	struct htp_sock *hsk = (struct htp_sock *)sk;
	hsk->recv_queue = htp_recv_queue;
	hsk->is_destroy = false;
	switch (hsk->htp_proto) {
		case HTP_FLTP:
		{
			ret = init_subprotocol_fltp(hsk);
			break;
		}
		default:
			htp_sk_info(HTP_SK(sk), "htp init sock proto no ok\n");
			ret = -EINVAL;
	}
	return ret;
}

void htp_done(struct sock *sk)
{
	if (sk == NULL || sk->sk_prot == NULL || sk->sk_prot->unhash == NULL || sk->sk_prot->destroy == NULL) {
		return;
	}
	sk->sk_prot->unhash(sk);
	htp_put_port(sk);
	htp_set_state(sk, hsock_state_close);
	htp_write_queue_purge(sk);
	htp_destroy_timer(sk, HTP_CONNECT_TIMER); //调用定时器的相关处理
	htp_destroy_timer(sk, HTP_KEEPALIVE_TIMER);
	htp_destroy_timer(sk, HTP_RETRANS_TIMER);
	sk->sk_shutdown = SHUTDOWN_MASK;
	if (!sock_flag(sk, SOCK_DEAD)) {
		htp_sk_info(HTP_SK(sk), "sock is not dead\n");
		sk->sk_state_change(sk);
	} else {
		htp_sk_info(HTP_SK(sk), "release the sk 1 ref %u\n", refcount_read(&sk->sk_refcnt));
		sk->sk_prot->destroy(sk);
		htp_stream_kill_queues(sk);
		htp_sk_info(HTP_SK(sk), "release the sk 2 ref %u\n", refcount_read(&sk->sk_refcnt));
		sock_put(sk);
	}
}

int htp_init_sock(struct sock *sk)
{
	struct htp_sock *hsk = (struct htp_sock *)sk;

	sk->sk_sndbuf = HTP_SND_BUF_SIZE;
	sk->sk_rcvbuf = sk->sk_sndbuf;
	hsk->max_msg_size = HTP_DEFAULT_MSG_SIZE;
	hsk->mss = HTP_DEFAULT_MSS;
	sk->sk_userlocks |= (SOCK_SNDBUF_LOCK | SOCK_RCVBUF_LOCK);
	sk->sk_state = TCP_CLOSE;
	hsk->hstate = hsock_state_close;
	if (htp_init_sock_base(sk)) {
		htp_sk_err(hsk, "htp init sock base fail\n");
		return -EINVAL;
	}
	htp_sk_info(hsk, "htp socket create\n");
	return 0;
}

void htp_destroy_sock(struct sock *sk)
{
	if (sk == NULL) {
		htp_err("htp destroy sk is null");
		return;
	}
	struct htp_sock *hsk = (struct htp_sock *)sk;
	if (hsk->is_destroy) {
		return;
	}
	hsk->is_destroy = true;
	htp_sk_info(hsk, "destroy\n");
	switch (hsk->htp_proto) {
		case HTP_FLTP:
		{
			struct fltp_sock *fsk = (struct fltp_sock *)sk;
			fltp_interface_stream_delete(fsk->stream);
			atomic_dec(&htp_socket_num);
			int i = atomic_read(&htp_socket_num);
			if (i <= 0) {
				fltp_interface_coord_delete();
			}
			break;
		}
		default:
			htp_sk_info(HTP_SK(sk), "htp des sock proto no ok\n");
	}
	htp_destroy_timer(sk, HTP_KEEPALIVE_TIMER);
	htp_destroy_timer(sk, HTP_CONNECT_TIMER);
	htp_destroy_timer(sk, HTP_RETRANS_TIMER);
	htp_write_queue_purge(sk);
	htp_stream_kill_queues(sk);
	sk_mem_reclaim(sk);
	sk->sk_send_head = NULL;
	htp_put_port(sk);
	sk->sk_wmem_queued = 0;
	sk->sk_forward_alloc = 0;
	htp_sk_info(htp_sk(sk), "htp destroy final\n");
}

static unsigned int htp_poll_mask_std(struct sock *sk)
{
	unsigned int mask = 0;
	const struct htp_sock *hsk = HTP_SK(sk);
	if (!skb_queue_empty_lockless(&sk->sk_receive_queue))
		mask |= POLLIN | POLLRDNORM;
	if (!(sk->sk_shutdown & SEND_SHUTDOWN)) {
		/* writable? */
		if (hsk->is_writeable(sk)) {
			mask |= POLLOUT | POLLWRNORM;
		} else {
			sk_set_bit(SOCKWQ_ASYNC_NOSPACE, sk);
			set_bit(SOCK_NOSPACE, &sk->sk_socket->flags);
			smp_mb__after_atomic();
			if (hsk->is_writeable(sk))
				mask |= EPOLLOUT | EPOLLWRNORM;
		}
	} else {
		mask |= POLLOUT | POLLWRNORM;
	}
	return mask;
}

unsigned int htp_sock_poll(struct file *file, struct socket *sock, poll_table *wait)
{
	if (sock == NULL) {
		htp_err("sock poll param is null");
		return 0;
	}
	unsigned int mask = 0;
	struct sock *sk = sock->sk;
	if (sk == NULL) {
		htp_err("sock get fail");
		return 0;
	}
	const struct htp_sock *hsk = HTP_SK(sk);
	unsigned char state;
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5,10,0)
	sock_poll_wait(file, sock, wait);
#else
	sock_poll_wait(file, sk_sleep(sk), wait);
#endif
	state = htp_state_load(sk);
	if (state == TCP_LISTEN)
		return list_empty(&hsk->accept_queue.accept) ? 0 :
			(POLLIN | POLLRDNORM);
	if (sk->sk_shutdown == SHUTDOWN_MASK || state == TCP_CLOSE)
		mask |= POLLHUP;
	if (sk->sk_shutdown & RCV_SHUTDOWN)
		mask |= POLLIN | POLLRDNORM | POLLRDHUP;
	if (state != TCP_SYN_SENT)
		mask |= htp_poll_mask_std(sk);

	/* This barrier is coupled with smp_wmb() in htp_reset() */
	smp_rmb();
	if (sk->sk_err || !skb_queue_empty_lockless(&sk->sk_error_queue))
		mask |= POLLERR;
	return mask;
}

int htp_sock_getname(struct socket *sock, HTP_NAME_ADDR, int peer)
{
	if (sock == NULL) {
		htp_err("sock getname sock is null");
		return -ENOTCONN;
	}
	struct sock *sk = sock->sk;
	if (sk == NULL) {
		htp_err("sock get fail");
		return -ENOTCONN;
	}
	struct htp_sock *hsk = HTP_SK(sk);
	struct sockaddr_htp *addr = (struct sockaddr_htp *)uaddr;
	(void)memset_s(addr, sizeof(*addr), 0, sizeof(*addr));
	addr->sa_family = AF_INET;
	addr->type = HTP_ADDR_TYPE_MAC;
	if (peer) {
		if (!hsk->dst_port ||
			(((1 << sk->sk_state) & (TCPF_CLOSE | TCPF_SYN_SENT)) &&
			 peer == 1))
			return -ENOTCONN;
		addr->port = hsk->dst_port;
		if (memcpy_s(addr->mac.addr, ETH_ALEN, hsk->dst_mac, ETH_ALEN) != EOK) {
			htp_err("memcpy_s dst mac err");
			return -EFAULT;
		}
	} else {
		addr->port = hsk->src_port;
		if (memcpy_s(addr->mac.addr, ETH_ALEN, hsk->src_mac, ETH_ALEN) != EOK) {
			htp_err("memcpy_s src mac err");
			return -EFAULT;
		}
	}
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5,10,0)
	return sizeof(*addr);
#else
	*uaddr_len = sizeof(*addr);
	return 0;
#endif
}
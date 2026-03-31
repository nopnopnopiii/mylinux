/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#include <addr_mgr/htp_addr.h>
#include <conn_mgr/htp_send.h>
#include <sock_mgr/htp_sock_manager.h>

static int htp_close_state_listen(struct sock *sk, int backlog)
{
	if (sk == NULL) {
		htp_err("htp close listen sock is null\n");
		return -EINVAL;
	}
	struct htp_sock *hsk = htp_sk(sk);
	int err = -EINVAL;
	if (!hsk->src_port)
		goto out;
	spin_lock_init(&hsk->accept_queue.lock);
	INIT_LIST_HEAD(&hsk->accept_queue.accept);
	htp_set_state(sk, hsock_state_listen);
	if (sk->sk_prot == NULL || sk->sk_prot->hash == NULL) {
		goto out;
	}
	err = sk->sk_prot->hash(sk);
	if (unlikely(err))
		goto out;
	sk->sk_ack_backlog = 0;
	sk->sk_max_ack_backlog = backlog;
	err = 0;
out:
	htp_sk_debug(hsk, "listen return %d\n", err);
	return err;
}

static int htp_close_state_bind(struct sock *sk, struct sockaddr *uaddr, int addr_len)
{
	if (sk == NULL || uaddr == NULL) {
		htp_err("htp close bind sock is null\n");
		return -EINVAL;
	}
	struct sockaddr_htp *addr = (struct sockaddr_htp *)uaddr;
	struct htp_sock *hsk = (struct htp_sock *)sk;
	struct inet_sock *inet = (struct inet_sock *)sk;
	int err = -EINVAL;

	if (hsk->src_port)
		return err;

	err = htp_bind_set_addr(sk, addr);
	if (err)
		return err;

	htp_sk_debug(hsk, "try to bind to mac "MACFMT" port:%u\n", MACDATA(hsk->src_mac), addr->port);
	/* Make sure we are allowed to bind here. */
	if (sk->sk_prot == NULL || sk->sk_prot->get_port == NULL) {
		return err;
	}
	err = sk->sk_prot->get_port(sk, addr->port);
	if (err != 0) {
		(void)memset_s(hsk->src_mac, sizeof(hsk->src_mac), 0, sizeof(hsk->src_mac));
		htp_err("get_port %u return err %d\n", addr->port, err);
		return err;
	}

	inet->inet_num = hsk->src_port;
	inet->inet_sport = htons(inet->inet_num);
	inet->inet_dport = 0;
	if (!htp_mac_any(hsk->src_mac, ETH_ALEN))
		sk->sk_userlocks |= SOCK_BINDADDR_LOCK;
	if (hsk->src_port)
		sk->sk_userlocks |= SOCK_BINDPORT_LOCK;

	return 0;
}

static int htp_close_state_connect(struct sock *sk, struct sockaddr *uaddr, int addr_len)
{
	if (sk == NULL || uaddr == NULL) {
		htp_err("htp close connect sock is null\n");
		return -EINVAL;
	}
	struct sockaddr_htp *addr = (struct sockaddr_htp *)uaddr;
	struct htp_sock *hsk = (struct htp_sock *)sk;
	int err;

	if (!hsk->src_port) {
		htp_err("no bind\n");
		return -EADDRNOTAVAIL;
	}

	htp_connect_set_raddr(sk, addr);
	hsk->dst_port = addr->port;

	htp_set_state(sk, hsock_state_syn_sent);
	if (sk->sk_prot == NULL || sk->sk_prot->hash == NULL) {
		return -EINVAL;
	}
	err = sk->sk_prot->hash(sk);
	if (unlikely(err)) {
		hsk->dst_port = 0;
		htp_set_state(sk, hsock_state_close);
		htp_sk_err(hsk, "connect err EADDRNOTAVAIL\n");
		return err;
	}

	err = htp_send_syn(sk);
	if (unlikely(err)) {
		hsk->dst_port = 0;
		if (sk->sk_prot == NULL || sk->sk_prot->unhash == NULL) {
			return -EINVAL;
		}
		sk->sk_prot->unhash(sk);
		htp_set_state(sk, hsock_state_close);
		htp_sk_err(hsk, "send syn fail, connect err %d\n", err);
		return err;
	}
	return 0;
}

static void htp_close_state_close(struct sock *sk, long timeout)
{
	if (sk == NULL) {
		htp_err("htp close close sock is null\n");
		return;
	}
	sk->sk_shutdown = SHUTDOWN_MASK;
}

const struct hsock_state hsock_state_close = {
	.state = HSOCK_STATE_CLOSE,
	.stat_func.do_recv = htp_base_state_do_recv,
	.stat_func.listen = htp_close_state_listen,
	.stat_func.close = htp_close_state_close,
	.stat_func.accept = htp_base_state_accept,
	.stat_func.bind = htp_close_state_bind,
	.stat_func.connect = htp_close_state_connect,
	.recv_pkg_type = 0
};
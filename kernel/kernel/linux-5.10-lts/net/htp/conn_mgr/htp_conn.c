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
#include <sock_mgr/htp_sock_manager.h>
#include <timer_mgr/connect/htp_connect_timer.h>

#include "htp_send.h"
#include "htp_conn.h"

int htp_connect(struct sock *sk, struct sockaddr *uaddr, int addr_len)
{
	if (sk == NULL || uaddr == NULL) {
		htp_err("htp connect param is null");
		return -EINVAL;
	}
	struct sockaddr_htp *addr = (struct sockaddr_htp *)uaddr;
	struct htp_sock *hsk = (struct htp_sock *)sk;
	int err;
	err = htp_addr_check_and_cov(addr, addr_len);
	if (err)
		return err;
	htp_sk_info(hsk, "trigger htp_connect");
	return hsk->hstate.stat_func.connect(sk, uaddr, addr_len); 
}

void htp_reset(struct sock *sk)
{
	if (sk == NULL) {
		htp_err("htp reset is null");
		return;
	}
	struct htp_sock *hsk = (struct htp_sock *)sk;
	htp_sk_debug(hsk, "recv reset on state %u\n", sk->sk_state);
	switch (sk->sk_state) {
	case TCP_SYN_SENT:
		sk->sk_err = ECONNREFUSED;
		break;
	case TCP_CLOSE:
		return;
	default:
		sk->sk_err = ECONNRESET;
	}
	/* This barrier is coupled with smp_rmb() in htp_sock_poll() */
	smp_wmb();
	sk_mem_reclaim(sk);
	sk->sk_send_head = NULL;
	htp_done(sk);

	if (!sock_flag(sk, SOCK_DEAD))
		sk->sk_error_report(sk);
}

int htp_bind(struct sock *sk, struct sockaddr *uaddr, int addr_len)
{
	if (sk == NULL || uaddr == NULL) {
		htp_err("htp bind param is null");
		return -EINVAL;
	}
	struct sockaddr_htp *addr = (struct sockaddr_htp *)uaddr;
	struct htp_sock *hsk = (struct htp_sock *)sk;
	int err;
	err = htp_addr_check_and_cov(addr, addr_len);
	if (err)
		return err;
	lock_sock(sk);
	err = hsk->hstate.stat_func.bind(sk, uaddr, addr_len);
	release_sock(sk);
	return err;
}

static struct sock *htp_reqsk_remove(struct htp_sock *hsk)
{
	struct htp_sock *req  = NULL;
	spin_lock_bh(&hsk->accept_queue.lock);
	req = list_first_entry_or_null(&hsk->accept_queue.accept,
		struct htp_sock, req_node);
	if (req) {
		sk_acceptq_removed((struct sock *)hsk);
		list_del(&req->req_node);
		htp_sk_debug(hsk, "sk_ack_backlog %d\n", ((struct sock *)hsk)->sk_ack_backlog);
	}
	spin_unlock_bh(&hsk->accept_queue.lock);
	return (struct sock *)req;
}

struct sock *htp_accept(struct sock *sk, int flags, int *err, bool kern)
{
	if (sk == NULL || err == NULL) {
		htp_err("htp accept param is null");
		return NULL;
	}
	struct htp_sock *hsk = HTP_SK(sk);
	struct sock *newsk = NULL;
	lock_sock(sk);
	newsk = hsk->hstate.stat_func.accept(sk, flags, err, kern);
	release_sock(sk);
	htp_sk_debug(hsk, "accept return %d\n", *err);
	return newsk;
}

int htp_sock_listen(struct socket *sock, int backlog)
{
	int err = -EINVAL;
	if (sock == NULL) {
		htp_err("sock listen sock is null");
		return err;
	}
	struct sock *sk = sock->sk;
	if (sk == NULL) {
		htp_err("sock get fail");
		return err;
	}
	struct htp_sock *hsk = HTP_SK(sk);
	lock_sock(sk);
	if (sock->state != SS_UNCONNECTED)
		goto out;
	err = hsk->hstate.stat_func.listen(sk, backlog);
out:
	release_sock(sk);
	htp_sk_debug(hsk, "listen return %d\n", err);
	return err;
}

static void htp_prepare_close(struct sock *sk, u8 state)
{
	/* Now socket is owned by kernel and we acquire BH lock
	 *  to finish close. No need to check for user refs.
	 */
	local_bh_disable();
	bh_lock_sock(sk);
	/* Have we already been destroyed by a softirq or backlog? */
	if (state != TCP_CLOSE && sk->sk_state == TCP_CLOSE)
		goto out;
	if (sk->sk_state == TCP_CLOSE) {
		if (sk->sk_prot == NULL || sk->sk_prot->destroy == NULL) {
			goto out;
		}
		sk->sk_prot->destroy(sk);
		htp_stream_kill_queues(sk);
		sock_put(sk);
	}
out:
	bh_unlock_sock(sk);
	local_bh_enable();
}

void htp_listen_close(struct sock *sk)
{
	if (sk == NULL) {
		htp_err("htp listen close sock is null");
		return;
	}
	struct htp_sock *hsk = (struct htp_sock *)sk;
	struct sock *req = NULL;
	htp_set_state(sk, hsock_state_close);
	while ((req = htp_reqsk_remove(hsk)) != NULL) {
		local_bh_disable();
		bh_lock_sock(req);
		WARN_ON(sock_owned_by_user(req));
		sock_hold(req);
		req->sk_prot->disconnect(req, O_NONBLOCK);
		sock_orphan(req);
		req->sk_prot->destroy(req);
		sock_put(req);
		bh_unlock_sock(req);
		local_bh_enable();
		sock_put(req);
		cond_resched();
	}
	WARN_ON_ONCE(sk->sk_ack_backlog);
	htp_sk_debug(hsk, "server closed\n");
}

void htp_close(struct sock *sk, long timeout)
{
	if (sk == NULL) {
		htp_err("htp close sock is null");
	}
	u8 state;
	struct htp_sock *hsk = HTP_SK(sk);
	lock_sock(sk);
	hsk->hstate.stat_func.close(sk, timeout);
	state = sk->sk_state;
	sock_hold(sk);
	sock_orphan(sk);
	release_sock(sk);
	htp_prepare_close(sk, state);
	sock_put(sk);
}

int htp_disconnect(struct sock *sk, int timeout)
{
	if (sk == NULL) {
		htp_err("htp disconnect param is null");
		return -EINVAL;
	}
	int old_state = sk->sk_state;
	struct htp_sock *hsk = (struct htp_sock *)sk;

	htp_sk_debug(hsk, "disconnect\n");
	htp_send_reset(sk, hsk->write_seq, hsk->rcv_nxt, GFP_ATOMIC | __GFP_NOWARN);
	/* Change state AFTER socket is unhashed to avoid closed
	 * socket sitting in hash tables.
	 */
	if (old_state != TCP_CLOSE)
		htp_set_state(sk, hsock_state_close);
	sk->sk_err = ESHUTDOWN;
	htp_destroy_timer(sk, HTP_CONNECT_TIMER);
	htp_destroy_timer(sk, HTP_RETRANS_TIMER);
	htp_destroy_timer(sk, HTP_KEEPALIVE_TIMER);
	htp_write_queue_purge(sk);
	sk_mem_reclaim(sk);
	sk->sk_send_head = NULL;
	if (sk->sk_frag.page)
		htp_sk_warn(hsk, "htp should not using sk_frag\n");
	sk->sk_error_report(sk);
	return 0;
}

void htp_write_err(struct sock *sk)
{
	if (sk == NULL) {
		htp_err("htp write err sock is null");
		return;
	}
	sk->sk_err = sk->sk_err_soft ? : ETIMEDOUT;
	htp_sk_info(HTP_SK(sk), "sk_err %d\n", sk->sk_err);
	sk->sk_error_report(sk);
	sk->sk_send_head = NULL;
	htp_done(sk);
}
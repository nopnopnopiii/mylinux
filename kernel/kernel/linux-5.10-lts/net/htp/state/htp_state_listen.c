/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#include <pkt_process/htp_packet.h>
#include <conn_mgr/htp_recv.h>
#include <conn_mgr/htp_conn.h>

static int htp_listen_state_listen(struct sock *sk, int backlog)
{
	if (sk == NULL) {
		htp_err("htp listen listen sock is null\n");
		return -EINVAL;
	}
	struct htp_sock *hsk = htp_sk(sk);
	int err = -EINVAL;

	if (!hsk->src_port)
		goto out;

	sk->sk_max_ack_backlog = backlog;
	err = 0;

out:
	htp_sk_debug(hsk, "listen return %d\n", err);
	return err;
}

static void htp_listen_state_do_recv(struct sock *sk, struct sk_buff *skb, hskb_flag_t *flag)
{
	if (sk == NULL || skb == NULL) {
		htp_err("htp listen do recv sock is null\n");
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

static int htp_accept_wait(struct sock *sk, long timeo)
{
	struct htp_sock *hsk = htp_sk(sk);
	DEFINE_WAIT(wait);
	int err;

	for (;;) {
		prepare_to_wait_exclusive(sk_sleep(sk), &wait, TASK_INTERRUPTIBLE);
		release_sock(sk);
		if (list_empty(&hsk->accept_queue.accept))
			timeo = schedule_timeout(timeo);
		sched_annotate_sleep();
		lock_sock(sk);
		if (!list_empty(&hsk->accept_queue.accept)) {
			err = 0;
			break;
		}
		if (signal_pending(current)) {
			err = sock_intr_errno(timeo);
			break;
		}
		if (!timeo) {
			err = -EAGAIN;
			break;
		}
	}
	finish_wait(sk_sleep(sk), &wait);
	return err;
}

static struct sock *htp_reqsk_remove(struct htp_sock *hsk)
{
	struct htp_sock *req = NULL;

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

static struct sock* htp_listen_state_accept(struct sock *sk, int flags, int *err, bool kern)
{
	if (sk == NULL || err == NULL) {
		htp_err("htp listen accept sock is null\n");
		return NULL;
	}
	struct htp_sock *hsk = htp_sk(sk);
	struct sock *newsk = NULL;

	if (list_empty(&hsk->accept_queue.accept)) {
		long timeo = sock_rcvtimeo(sk, flags & O_NONBLOCK);
		if (!timeo) {
			*err = -EAGAIN;
			goto out;
		}

		*err = htp_accept_wait(sk, timeo);
		if (*err)
			goto out;
	}
	newsk = htp_reqsk_remove(hsk);
	*err = 0;
out:
	htp_sk_debug(hsk, "accept return %d\n", *err);
	return newsk;
}

static void htp_listen_state_close(struct sock *sk, long timeout)
{
	if (sk == NULL) {
		htp_err("htp listen close sock is null\n");
		return;
	}
	(void)timeout;
	htp_listen_close(sk);
}

const struct hsock_state hsock_state_listen = {
	.state = HSOCK_STATE_LISTEN,
	.stat_func.do_recv = htp_listen_state_do_recv,
	.stat_func.listen = htp_listen_state_listen,
	.stat_func.close = htp_listen_state_close,
	.stat_func.accept = htp_listen_state_accept,
	.stat_func.bind = htp_base_state_bind,
	.stat_func.connect = htp_base_state_connect,
	.recv_pkg_type = 0
};
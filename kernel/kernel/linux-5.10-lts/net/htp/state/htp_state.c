/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#include <htp.h>
#include <htp_common.h>
#include <sock_mgr/htp_sock_manager.h>

void htp_base_state_do_recv(struct sock *sk, struct sk_buff *skb, hskb_flag_t *flag)
{
	if (sk == NULL) {
		htp_err("base state do recv fail sock is null\n");
		return;
	}
	(void)skb;
	(void)flag;
	htp_sk_err(htp_sk(sk), "htp sock state is %d, no func for do_recv\n", htp_sk(sk)->hstate.state);
}

int htp_base_state_listen(struct sock *sk, int backlog)
{
	if (sk == NULL) {
		htp_err("base state listen fail sock is null\n");
		return -EINVAL;
	}
	(void)backlog;
	htp_sk_err(htp_sk(sk), "htp sock state is %d, no func for listen\n", htp_sk(sk)->hstate.state);
	return -EINVAL;
}

void htp_base_state_close(struct sock *sk, long timeout)
{
	if (sk == NULL) {
		htp_err("base state close fail sock is null\n");
		return;
	}
	(void)timeout;
	htp_sk_err(htp_sk(sk), "htp sock state is %d, no func for close\n", htp_sk(sk)->hstate.state);
}

struct sock* htp_base_state_accept(struct sock *sk, int flags, int *err, bool kern)
{
	if (sk == NULL) {
		htp_err("base state accept fail sock is null\n");
		return NULL;
	}
	(void)flags;
	(void)err;
	(void)kern;
	htp_sk_err(htp_sk(sk), "htp sock state is %d, no func for accept\n", htp_sk(sk)->hstate.state);
	return NULL;
}

int htp_base_state_bind(struct sock *sk, struct sockaddr *uaddr, int addr_len)
{
	if (sk == NULL) {
		htp_err("base state bind fail sock is null\n");
		return -EINVAL;
	}
	(void)uaddr;
	(void)addr_len;
	htp_sk_err(htp_sk(sk), "htp sock state is %d, no func for bind\n", htp_sk(sk)->hstate.state);
	return -EINVAL;
}

int htp_base_state_connect(struct sock *sk, struct sockaddr *uaddr, int addr_len)
{
	if (sk == NULL) {
		htp_err("base state connect fail sock is null\n");
		return -EINVAL;
	}
	(void)uaddr;
	(void)addr_len;
	htp_sk_err(htp_sk(sk), "htp sock state is %d, no func for connect\n", htp_sk(sk)->hstate.state);
	return -EINVAL;
}

void htp_set_state(struct sock *sk, const struct hsock_state new_state)
{
	if (sk == NULL) {
		htp_err("Set state fail sock is null\n");
		return;
	}
	switch (new_state.state) {
		case TCP_CLOSE:
			if (sk->sk_prot == NULL || sk->sk_prot->unhash == NULL) {
				return;
			}
			sk->sk_prot->unhash(sk);
			htp_put_port(sk);
			break;
		default:
			htp_sk_debug(htp_sk(sk), "htp_set_state into default\n");
	}
	htp_sk_debug(htp_sk(sk), "htp sock old state is %d, new state is %d\n", sk->sk_state, new_state.state);
	htp_state_store(sk, new_state.state);
	htp_sk(sk)->hstate = new_state;
}

hsock_state_t htp_get_state(struct sock *sk)
{
	if (sk == NULL) {
		htp_err("Get state fail sock is null\n");
		return HSOCK_STATE_MAX_STATES;
	}
	return sk->sk_state;
}

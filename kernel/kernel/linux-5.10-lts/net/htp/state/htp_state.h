/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#ifndef __HTP_STATE_H__
#define __HTP_STATE_H__

#include <linux/skbuff.h>
#include <net/inet_sock.h>

typedef enum {
	HSOCK_STATE_ESTABLISHED = 1,
	HSOCK_STATE_SYN_SENT,
	HSOCK_STATE_SYN_RECV,
	HSOCK_STATE_FIN_WAIT1,
	HSOCK_STATE_FIN_WAIT2,
	HSOCK_STATE_TIME_WAIT,
	HSOCK_STATE_CLOSE,
	HSOCK_STATE_CLOSE_WAIT,
	HSOCK_STATE_LAST_ACK,
	HSOCK_STATE_LISTEN,
	HSOCK_STATE_CLOSING,
	HSOCK_STATE_NEW_SYN_RECV,
	HSOCK_STATE_MAX_STATES
} hsock_state_t;

typedef enum {
	HSKB_ADD_BACKLOG,
	HSKB_ADD_NORMAL,
	HSKB_DROP
} hskb_flag_t;

void htp_base_state_do_recv(struct sock *sk, struct sk_buff *skb, hskb_flag_t *flag);
int htp_base_state_listen(struct sock *sk, int backlog);
void htp_base_state_close(struct sock *sk, long timeout);
struct sock* htp_base_state_accept(struct sock *sk, int flags, int *err, bool kern);
int htp_base_state_bind(struct sock *sk, struct sockaddr *uaddr, int addr_len);
int htp_base_state_connect(struct sock *sk, struct sockaddr *uaddr, int addr_len);

struct hsock_state_func {
	void (*do_recv)(struct sock *sk, struct sk_buff *skb, hskb_flag_t *flag);
	int (*listen)(struct sock *sk, int backlog);
	void (*close)(struct sock *sk, long timeout);
	struct sock* (*accept)(struct sock *sk, int flags, int *err, bool kern);
	int (*bind)(struct sock *sk, struct sockaddr *uaddr, int addr_len);
	int (*connect)(struct sock *sk, struct sockaddr *uaddr, int addr_len);
};

struct hsock_state {
	hsock_state_t state;
	struct hsock_state_func stat_func;
	uint16_t recv_pkg_type;
};

extern const struct hsock_state hsock_state_close;
extern const struct hsock_state hsock_state_syn_sent;
extern const struct hsock_state hsock_state_established;
extern const struct hsock_state hsock_state_fin_wait1;
extern const struct hsock_state hsock_state_fin_wait2;
extern const struct hsock_state hsock_state_last_ack;
extern const struct hsock_state hsock_state_listen;

void htp_set_state(struct sock *sk, const struct hsock_state new_state);
hsock_state_t htp_get_state(struct sock *sk);

#endif /* __HTP_STATE_H__ */
/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#ifndef __HTP_CONN_H__
#define __HTP_CONN_H__

#include <linux/socket.h>
#include <net/sock.h>

#define VTP_CONN_ID	1

#define HTP_RTT_RECORD_MAX			  300
#define HTP_RECV_MSG_SIZE_OFFSET		10

#define HTP_INIT_CWND 128

int htp_bind(struct sock *sk, struct sockaddr *uaddr, int addr_len);
int htp_connect(struct sock *sk, struct sockaddr *uaddr, int addr_len);
int htp_sock_listen(struct socket *sock, int backlog);
int htp_disconnect(struct sock *sk, int timeout);

void htp_close(struct sock *sk, long timeout);
void htp_reset(struct sock *sk);
void htp_write_err(struct sock *sk);
void htp_listen_close(struct sock *sk);

struct sock *htp_accept(struct sock *sk, int flags, int *err, bool kern);

#endif /* _HTP_CONN_H */

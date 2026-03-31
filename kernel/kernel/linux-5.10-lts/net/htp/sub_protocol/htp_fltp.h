/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#ifndef __HTP_FLTP_H__
#define __HTP_FLTP_H__

#include <fltp_interface.h>
#include <htp_common.h>

struct fltp_sock {
	/* inet_connection_sock has to be the first member of htp_sock */
	struct htp_sock inet;
	struct fltp_stream_handle* stream;
};

bool fltp_is_writable(struct sock *sk);

int htp_init_sock_fltp(struct sock *sk);
int init_subprotocol_fltp(struct htp_sock *hsk);

void parse_fltp_sack(struct sock *sk, const unsigned char *ptr, struct htp_skb_cb *cb);
#endif /* __HTP_FLTP_H__ */
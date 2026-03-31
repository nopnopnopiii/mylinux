/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#include <sock_mgr/htp_sock.h>
#include <trans_mgr/htp_trans.h>

#include "htp_fltp.h"

int htp_init_sock_fltp(struct sock *sk)
{
	if (sk == NULL) {
		htp_err("htp init sock is null");
		return -EPERM;
	}
	struct htp_sock *hsk = HTP_SK(sk);
	hsk->htp_proto = HTP_FLTP;
	return htp_init_sock(sk);
}

bool fltp_is_writable(struct sock * sk)
{
	if (sk == NULL) {
		htp_err("fltp is writable sock is null");
		return -EPERM;
	}
	struct fltp_sock *flk = (struct fltp_sock *)sk;
    bool flag = false;
    int ret = fltp_interface_stream_get_nackqueue_flag(sk, &flag);
    if (ret == FLTP_SUCCESS && !flag) {
		return true;
	} else {
		return false;
	}
}

static int sack_number = 0;

void parse_fltp_sack(struct sock *sk, const unsigned char *ptr, struct htp_skb_cb *cb)
{
	if (sk == NULL || ptr == NULL || cb == NULL) {
		htp_err("parse fltp sack sock is null");
		return;
	}
	unsigned char *p = (unsigned char*)ptr;
	struct htp_sock *hsk = (struct htp_sock *)sk;
	hsk->recv_sack.block_count = get_unaligned_be16(p);
	if (hsk->recv_sack.block_count > SACK_BLOCK_SIZE) {
		htp_warn("sack size toot large %u\n", hsk->recv_sack.block_count);
		cb->sacked = 0;
		return;
	}
	cb->sacked = hsk->recv_sack.block_count;
	p += sizeof(hsk->recv_sack.block_count);
	htp_debug("sack number is : %u, sack block_count is : %u", ++sack_number, hsk->recv_sack.block_count);
	for (int i = 0; i < hsk->recv_sack.block_count; i++) {
		hsk->recv_sack.blocks[i].start = get_unaligned_be32(p);
		p += sizeof(hsk->recv_sack.blocks[i].start);
		hsk->recv_sack.blocks[i].end = get_unaligned_be32(p);
		p += sizeof(hsk->recv_sack.blocks[i].end);
		htp_debug("sack block_number : %u, start : %u, end :%u\n", i, hsk->recv_sack.blocks[i].start, 
				  hsk->recv_sack.blocks[i].end);
	}
}

int init_subprotocol_fltp(struct htp_sock *hsk)
{
	if (hsk == NULL) {
		htp_err("init sub protocol fail sock is null");
		return -EINVAL;
	}
	int value = atomic_read(&htp_socket_num);
	if (!value) {
		if (fltp_interface_coord_create()) {
			htp_sk_err(hsk, "fltp_interface_coord_create fail");
			return -ENOMEM;
		}
	}
	atomic_inc(&htp_socket_num);
	hsk->send_msg = fltp_interface_stream_input_data;
	hsk->is_writeable = fltp_is_writable;

	struct fltp_stream_attr_params  vsp_stream_attr_params = {
		HTP_MAX_RECV_BUFFER_SIZE,
		HTP_MAX_NACK_QUEUE_SIZE,
	};
	struct fltp_sock *fsk = (struct fltp_sock *)hsk;
	fsk->stream = fltp_interface_stream_create(&vsp_stream_attr_params);
	if (fsk->stream == NULL) {
		htp_sk_err(hsk, "fltp_interface_stream_create fail");
		return -ENOMEM;
	}
	return 0;
}
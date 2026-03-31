/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#include <dfx/htp_log.h>

#include "connect/htp_connect_timer.h"
#include "keepalive/htp_kle_timer.h"

static const struct timer_handler_ops *timer_handler_list[] = {
	&htp_retrans_timer_ops,
	&htp_keep_alive_timer_ops,
	&htp_connect_timer_ops,
	NULL,
};

void htp_init_timer(struct sock *sk, u8 timer_type)
{
	if (sk == NULL || timer_type >= HTP_MAX_TIMER || timer_type < 0) {
		htp_err("timer type is error");
		return;
	}
	/* Only process if socket is not in use. */
	bh_lock_sock(sk);
	timer_handler_list[timer_type]->init(sk);
	bh_unlock_sock(sk);
}

void htp_destroy_timer(struct sock *sk, u8 timer_type)
{
	if (sk == NULL || timer_type >= HTP_MAX_TIMER || timer_type < 0) {
		htp_err("timer type is error");
		return;
	}
	timer_handler_list[timer_type]->destroy(sk);
}
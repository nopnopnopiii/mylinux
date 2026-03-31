/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#ifndef __HTP_H__
#define __HTP_H__

#include <linux/module.h>
#include <linux/version.h>
#include <linux/init.h>
#include <linux/inetdevice.h>
#include <linux/printk.h>
#include <linux/swap.h>
#include <linux/slab.h>
#include <linux/sched/signal.h>
#include <linux/signal.h>

#include <net/net_namespace.h>
#include <net/inet_hashtables.h>
#include <net/protocol.h>
#include <net/addrconf.h>
#include <net/inet_common.h>
#include <net/inet_sock.h>
#include <net/arp.h>
#include <asm/unaligned.h>
#include <securec.h>
#include <dfx/htp_log.h>

#define HTP_MIN_MSS 512
#define HTP_MSG_SHIFT 10

#define MAX_HTP_HEADER	(64 + MAX_HEADER)

static inline void htp_state_store(struct sock *sk, unsigned char newstate)
{
	smp_store_release(&sk->sk_state, newstate);
}

static inline unsigned char htp_state_load(const struct sock *sk)
{
	/* state change might impact lockless readers. */
	return smp_load_acquire(&sk->sk_state);
}

static inline u32 htp_stamp_us_delta(u64 t1, u64 t0)
{
	return max_t(s64, t1 - t0, 0);
}

static inline bool before(__u32 seq1, __u32 seq2)
{
	return (__s32)(seq1 - seq2) < 0;
}

#define after(seq2, seq1) before(seq1, seq2)

#endif /* __HTP_H__ */

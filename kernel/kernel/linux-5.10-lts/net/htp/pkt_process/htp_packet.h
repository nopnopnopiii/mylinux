/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#ifndef __HTP_PACKET_H__
#define __HTP_PACKET_H__

#include <htp_common.h>

#define HTP_HLEN_MIN sizeof(struct htphdr)
#define HTP_HL_GET(hdr) ((__u8)((hdr)->hdl << 2))
#define HTP_HL_SET(hdr, size) ((hdr)->hdl = ((size) >> 2))
#define HTPOLEN_MAX (60 - HTP_HLEN_MIN)

#define HTP_FLTP_HLEN 4

#define HTPHDR_TYPE_DEFAULT 0
#define HTPHDR_TYPE_SYN 1
#define HTPHDR_TYPE_HANDSHAKE 2
#define HTPHDR_TYPE_FIN 3
#define HTPHDR_TYPE_RST 4
#define HTPHDR_TYPE_MSG_END 5
#define HTPHDR_TYPE_SYN_ACK 6
#define HTPHDR_TYPE_FIN_ACK 7
#define HTPHDR_TYPE_MAX HTPHDR_TYPE_FIN_ACK

#define HTPCB_PKT_TYPE_DEFAULT 0
#define HTPCB_PKT_TYPE_LOOPBACK 1
#define HTPCB_PKT_TYPE_DATA 2
#define HTPCB_PKT_TYPE_CONNECT 3

#define HTP_WMEM_FREE_SKB(sk, skb) sk_wmem_free_skb((sk), (skb))

#define HTPOPT_NOP 1 /* Padding */
#define HTPOPT_MSS 2 /* Segment size negotiating */
#define HTPOPT_FLAGS 3 /* Extended flags */
#define HTPOPT_MSG_SIZE 4 /* Msg size negotiating, the unit is 1K(1024bytes) */
#define HTPOPT_SACK 5 /* SACK Block */
#define HTP_OPT_OFFSET_8 8
#define HTP_OPT_OFFSET_16 16
#define HTP_OPT_OFFSET_24 24
#define HTPOLEN_SACK_BASE 2
#define HTPOLEN_SACK_BASE_ALIGNED 4
#define HTPOLEN_SACK_PERBLOCK 8
#define HTPOLEN_MSS 4
#define HTPOLEN_MSG_SIZE 4
#define HTPOLEN_SACK_BASE_SIZE 4
#define HTPOLEN_FLAGS 4
#define HTPOPT_FLAG_REC 0x01
#define HTPHDR_RTX 0x10
#define HTPHDR_PROBE 0x01
#define ETH_P_HTP 0xEADF
#define VSP_DEADER 64
#define MAX_BLOCK_COUNT 4

static inline void htp_drop(struct sock *sk, struct sk_buff *skb)
{
	sk_drops_add(sk, skb);
	__kfree_skb(skb);
}

void htp_split_htph(struct sock *sk, struct sk_buff *skb, struct htphdr *htph);
void htp_init_nondata_skb(struct sk_buff *skb, u32 seq, u8 type, u8 flags, u32 ackseq);
void htp_write_queue_purge(struct sock *sk);

struct sk_buff *htp_clone_skb_for_transmit(struct sk_buff *skb, int clone_it,
	gfp_t gfp_mask, struct sk_buff **oskb);
#endif /* __HTP_PACKET_H__ */
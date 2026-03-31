/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#include <htp.h>
#include <sub_protocol/htp_fltp.h>

#include "htp_packet.h"

#define ALIGIN_SIZE_4 4
#define HTP_BASE_OPTION_LEN 2

static void hsk_forced_mem_schedule(struct sock *sk, int size)
{
	int amt;
	if (size <= sk->sk_forward_alloc)
		return;
	amt = sk_mem_pages(size);
	sk->sk_forward_alloc += amt * SK_MEM_QUANTUM;
	sk_memory_allocated_add(sk, amt);
}

struct sk_buff *hsk_walloc_skb(struct sock *sk, int size, gfp_t gfp)
{
	if (sk == NULL || sk->sk_prot == NULL) {
		return NULL;
	}
	struct sk_buff *skb = NULL;
	int max_header = sk->sk_prot->max_header;
	int tot_size;

	tot_size = ALIGN(size + max_header, ALIGIN_SIZE_4);
	skb = alloc_skb_fclone(tot_size, gfp);
	if (likely(skb)) {
		hsk_forced_mem_schedule(sk, skb->truesize);
		skb_reserve(skb, max_header);
		/*
		 * Make sure that we have exactly size bytes
		 * available to the caller, no more, no less.
		 */
		skb->reserved_tailroom = skb->end - skb->tail - size;
		return skb;
	} else {
		htp_sk_err(HTP_SK(sk), "alloc_skb_fclone failed\n");
		sk_stream_moderate_sndbuf(sk);
	}
	return NULL;
}

static u8 htp_get_out_options(struct htp_sock *hsk, struct sk_buff *skb, __u8 *opts)
{
	if (hsk == NULL || skb == NULL || opts == NULL) {
		return 0;
	}
	u8 size = 0;
	u8 avail_num_sacks;
	struct htp_skb_cb *dcb = HTP_SKB_CB(skb);
	*opts = 0;
	if (unlikely(dcb->type == HTPHDR_TYPE_HANDSHAKE)) {
		*opts |= 1 << HTPOPT_MSS;
		size += HTPOLEN_MSS;
		*opts |= 1 << HTPOPT_MSG_SIZE;
		size += HTPOLEN_MSG_SIZE;
	}
	if (unlikely(dcb->sacked != 0 && hsk->sack.block_count > 0 && hsk->sack.block_count <= MAX_BLOCK_COUNT)) {
		*opts |= 1 << HTPOPT_SACK;
		size += HTPOLEN_SACK_BASE_SIZE +
			hsk->sack.block_count * HTPOLEN_SACK_PERBLOCK;
	}
	return size;
}

static void htp_set_htph_ver_flag(struct htphdr *htph, struct htp_sock *hsk, struct htp_skb_cb *dcb)
{
	htph->ver = 1;
	htph->proto = 0;

	htph->prottype = hsk->htp_proto;
	htph->packtype = dcb->type;
	if (dcb->flags & HTPHDR_PROBE) {
		htph->flags = 1;
	}

	htph->src = hsk->src_port;
	htph->dst = hsk->dst_port;
	htph->seq = htonl(dcb->seq);
	htph->ack_seq = htonl(dcb->ack_seq);
	htph->len = htons(dcb->packet_len);
	htph->win = htons(hsk->rcv_wnd);
}

static int send_sack_number = 0;

static void htp_options_write(__be32 *ptr, struct htp_sock *hsk,
	const struct sk_buff *skb, const __u8 *opts)
{
	struct htp_skb_cb *dcb = HTP_SKB_CB(skb);
	if (*opts & (1 << HTPOPT_MSS))
		*ptr++ = htonl((HTPOPT_MSS << HTP_OPT_OFFSET_24) |
					(HTPOLEN_MSS << HTP_OPT_OFFSET_16) |
					dcb->mss);
	if (*opts & (1 << HTPOPT_MSG_SIZE))
		*ptr++ = htonl((HTPOPT_MSG_SIZE << HTP_OPT_OFFSET_24) |
					(HTPOLEN_MSG_SIZE << HTP_OPT_OFFSET_16) |
					dcb->max_msg_size);
	if (*opts & (1 << HTPOPT_FLAGS))
		*ptr++ = htonl((HTPOPT_FLAGS  << HTP_OPT_OFFSET_24) |
					(HTPOLEN_FLAGS << HTP_OPT_OFFSET_16) |
					(dcb->opt_flags));
	if (*opts & (1 << HTPOPT_SACK)) {
		*ptr++ = htonl((HTPOPT_SACK  << HTP_OPT_OFFSET_24) |
					((HTPOLEN_SACK_BASE_SIZE +
					hsk->sack.block_count * HTPOLEN_SACK_PERBLOCK)  << HTP_OPT_OFFSET_16) |
					hsk->sack.block_count);
		int i = 0;
		htp_sk_debug(hsk, "send sack number is : %u", ++send_sack_number);
		for (i = 0; i < hsk->sack.block_count; ++i) {
			*ptr++ = htonl(hsk->sack.blocks[i].start);
			*ptr++ = htonl(hsk->sack.blocks[i].end);
			htp_sk_debug(hsk, "send sack block %d %u~%u\n", i,
				hsk->sack.blocks[i].start, hsk->sack.blocks[i].end);
		}
	}
}

void htp_set_htph_for_transmit(struct sk_buff *skb, struct sock *sk)
{
	if (skb == NULL || sk == NULL) {
		return;
	}
	struct htp_sock *hsk = (struct htp_sock *)sk;
	struct htp_skb_cb *dcb = NULL;
	struct htphdr *htph = NULL;
	__u8 opts;
	u8 optlen;
	u8 prolen = 0;
	dcb = HTP_SKB_CB(skb);
	optlen = htp_get_out_options(hsk, skb, &opts);
	switch (hsk->htp_proto) {
	case HTP_FLTP:
		prolen = HTP_FLTP_HLEN;
		break;
	default:
		htp_sk_info(HTP_SK(sk), "htp set htph for transmit proto no ok\n");
	}
	skb_push(skb, HTP_HLEN_MIN + prolen + optlen);
	skb_reset_transport_header(skb);
	htph = (struct htphdr *)skb_transport_header(skb);
	(void)memset_s(htph, sizeof(struct htphdr), 0, sizeof(struct htphdr));
	htp_set_htph_ver_flag(htph, hsk, dcb);
	HTP_HL_SET(htph, HTP_HLEN_MIN + prolen + optlen);
	htp_options_write((__be32 *)((__u8 *)(htph + 1) + prolen), hsk, skb, &opts);
}

void htp_set_mach_for_transmit(struct sk_buff *skb, struct sock *sk)
{
	if (skb == NULL || sk == NULL) {
		return;
	}
	struct htp_sock *hsk = (struct htp_sock *)sk;
	skb_push(skb, ETH_HLEN);
	skb_reset_mac_header(skb);
	struct ethhdr *eth = eth_hdr(skb);
	if (memcpy_s(eth->h_source, ETH_ALEN, hsk->src_mac, ETH_ALEN) != EOK) {
		htp_err("htp set src mac for transmit memcpy_s failed\n");
	}
	if (memcpy_s(eth->h_dest, ETH_ALEN, hsk->dst_mac, ETH_ALEN) != EOK) {
		htp_err("htp set dst mac for transmit memcpy_s failed\n");
	}
	eth->h_proto = htons(ETH_P_HTP);
	skb->protocol = htons(ETH_P_HTP);
	skb->priority = sk->sk_priority;
}

static void parse_sack(struct sock *sk, const unsigned char *ptr, struct htp_skb_cb *cb)
{
	struct htp_sock *hsk = (struct htp_sock *)sk;
	if (hsk->htp_proto == HTP_FLTP)
		parse_fltp_sack(sk, ptr, cb);
}

static void htp_parse_options(struct sock *sk, const struct sk_buff *skb, const struct htphdr *htph)
{
	struct htp_skb_cb *cb = HTP_SKB_CB(skb);
	int length = cb->hdlen - sizeof(struct htphdr);
	int opcode;
	int opsize;
	u8 prolen = 0;
	const unsigned char *ptr = (const unsigned char *)(htph + 1);
	if (htph->prottype == HTP_FLTP) {
		prolen = HTP_FLTP_HLEN;
	}
	ptr += prolen;
	length -= prolen;
	while (length) {
		opcode = *ptr++;
		if (opcode == HTPOPT_NOP) {
			length--;
			continue;
		}
		opsize = *ptr++;
		if (opsize < HTP_BASE_OPTION_LEN)
			return;
		if (opsize > length)
			return;
		switch (opcode) {
		case HTPOPT_MSS:
			if (opsize == HTPOLEN_MSS && cb->type == HTPHDR_TYPE_HANDSHAKE)
				cb->mss = get_unaligned_be16(ptr);
			break;
		case HTPOPT_FLAGS:
			if (opsize == HTPOLEN_FLAGS)
				cb->opt_flags = get_unaligned_be16(ptr);
			break;
		case HTPOPT_MSG_SIZE:
			if (opsize == HTPOLEN_MSG_SIZE && cb->type == HTPHDR_TYPE_HANDSHAKE)
				cb->max_msg_size = get_unaligned_be16(ptr);
			break;
		case HTPOPT_SACK:
			if ((opsize >= (HTPOLEN_SACK_BASE_SIZE + HTPOLEN_SACK_PERBLOCK)) &&
				!((opsize - HTPOLEN_SACK_BASE_SIZE) % HTPOLEN_SACK_PERBLOCK))
				parse_sack(sk, ptr, cb);
			break;
		default:
			htp_warn("unsupport option %u\n", opcode);
			break;
		}
		ptr += opsize - HTP_BASE_OPTION_LEN;
		length -= opsize;
	}
}

void htp_split_htph(struct sock *sk, struct sk_buff *skb, struct htphdr *htph)
{
	if (skb == NULL || sk == NULL || htph == NULL) {
		return;
	}
	struct htp_skb_cb *dcb = HTP_SKB_CB(skb);
	dcb->type = htph->packtype;
	dcb->flags = 0;
	if (htph->flags == 1)
		dcb->flags |= HTPHDR_PROBE;
	dcb->seq = ntohl(htph->seq);
	dcb->ack_seq = ntohl(htph->ack_seq);
	dcb->packet_len = ntohs(htph->len);
	dcb->packet_type = HTPCB_PKT_TYPE_DEFAULT;
	dcb->hdlen = HTP_HL_GET(htph);
	htp_parse_options(sk, skb, htph);
	__skb_pull(skb, dcb->hdlen);
}

struct sk_buff *htp_clone_skb_for_transmit(struct sk_buff *skb, int clone_it,
	gfp_t gfp_mask, struct sk_buff **oskb)
{
	if (skb == NULL || oskb == NULL) {
		return NULL;
	}
	*oskb = NULL;
	if (clone_it) {
		*oskb = skb;
		if (unlikely(skb_cloned(skb)))
			skb = pskb_copy(skb, gfp_mask);
		else
			skb = skb_clone(skb, gfp_mask);
		if (unlikely(!skb)) {
			htp_err("htp_transmit_skb clone_it failed\n");
			return NULL;
		}
	}
	return skb;
}

void htp_init_nondata_skb(struct sk_buff *skb, u32 seq, u8 type, u8 flags, u32 ackseq)
{
	if (skb == NULL) {
		return;
	}
	struct htp_skb_cb *mcb = HTP_SKB_CB(skb);
	mcb->flags = flags;
	mcb->seq = seq;
	mcb->type = type;
	mcb->ack_seq = ackseq;
}

void htp_write_queue_purge(struct sock *sk)
{
	if (sk == NULL) {
		return;
	}
	struct sk_buff *skb = NULL;
	while ((skb = __skb_dequeue(&sk->sk_write_queue)) != NULL)
		HTP_WMEM_FREE_SKB(sk, skb);
}
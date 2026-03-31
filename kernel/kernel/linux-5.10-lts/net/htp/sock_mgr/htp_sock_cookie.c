/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#include <htp.h>
#include <pkt_process/htp_packet.h>

#include "htp_sock_cookie.h"
#include "htp_sock_manager.h"
#include "htp_sock.h"

#define SMAC_ALIGN_OFFSET1 6
#define SMAC_ALIGN_OFFSET2 7

static siphash_key_t syncookie_secret __read_mostly;

static u32 htp_cookie_hash(const unsigned char *smac,
				const unsigned char *dmac,
				__be16 sport, __be16 dport, u32 sseq)
{
	struct {
		u8 smac_align[ETH_ALEN + 2];
		u8 dmac_align[ETH_ALEN + 2];
		u32 sseq;
		__be16 sport;
		__be16 dport;
	} __aligned(SIPHASH_ALIGNMENT) combined;

	net_get_random_once(&syncookie_secret, sizeof(syncookie_secret));
	if (memcpy_s(combined.smac_align, ETH_ALEN, smac, ETH_ALEN) != EOK) {
		htp_err("memcpy_s smac failed\n");
	}
	combined.smac_align[SMAC_ALIGN_OFFSET1] = 0;
	combined.smac_align[SMAC_ALIGN_OFFSET2] = 0;
	if (memcpy_s(combined.dmac_align, ETH_ALEN, dmac, ETH_ALEN) != EOK) {
		htp_err("memcpy_s dmac failed\n");
	}
	combined.dmac_align[SMAC_ALIGN_OFFSET1] = 0;
	combined.dmac_align[SMAC_ALIGN_OFFSET2] = 0;

	combined.sseq = sseq;
	combined.sport = sport;
	combined.dport = dport;
	return siphash(&combined, offsetofend(typeof(combined), dport),
		&syncookie_secret);
}

static inline u32 htp_cookie_time(void)
{
	u64 val = get_jiffies_64();

	do_div(val, HTP_SYNCOOKIE_PERIOD);
	return val;
}

static bool htp_check_syn_cookie(const struct ethhdr *eth, const struct htphdr *htph)
{
	if (eth == NULL || htph == NULL) {
		htp_err("eth or htph is null\n");
		return false;
	}
	u32 cookie = ntohl(htph->ack_seq) - 1;
	u32 diff;
	u32 count = htp_cookie_time();

	u32 seq = htp_cookie_hash(eth->h_source, eth->h_dest, htph->src,
				  htph->dst, ntohl(htph->seq)) + count;

	if (seq < cookie) 
		return false;
	diff = seq - cookie;
	if (diff >= HTP_SYNCOOKIE_AGE)
		return false;

	return true;
}

static int htp_setup_newsk(struct sock *newsk, const struct sock *sk,
	const struct sk_buff *skb)
{
	const struct ethhdr *eth = eth_hdr(skb);
	const struct htphdr *htph = HTP_HDR(skb);
	u16 recv_mss = HTP_SKB_CB(skb)->mss;
	u32 recv_msg_size = HTP_SKB_CB(skb)->max_msg_size << HTP_MSG_SHIFT;
	struct htp_sock *hsk = HTP_SK(newsk);

	if (memcpy_s(hsk->src_mac, ETH_ALEN, eth->h_dest, ETH_ALEN) != EOK) {
		htp_err("memcpy_s src_mac failed\n");
        return -ENOMEM;
	}
	if (memcpy_s(hsk->dst_mac, ETH_ALEN, eth->h_source, ETH_ALEN) != EOK) {
		htp_err("memcpy_s dst_mac failed\n");
        return -ENOMEM;
	}
	hsk->src_port = htph->dst;
	hsk->dst_port = htph->src;
	htp_set_state(newsk, hsock_state_established);
	INIT_LIST_HEAD(&hsk->accept_queue.accept);
	if (hsk->mss > recv_mss)
		hsk->mss = recv_mss;
	if (hsk->max_msg_size > recv_msg_size)
		hsk->max_msg_size = recv_msg_size;
	if (newsk->sk_sndbuf < (hsk->max_msg_size << 1)) {
		newsk->sk_sndbuf = hsk->max_msg_size << 1;
		newsk->sk_rcvbuf = newsk->sk_sndbuf;
	}
	newsk->sk_userlocks |= (SOCK_SNDBUF_LOCK | SOCK_RCVBUF_LOCK);
	/* listeners have SOCK_RCU_FREE, not the children */
	sock_reset_flag(newsk, SOCK_RCU_FREE);

	if (memcmp(hsk->dst_mac, hsk->src_mac, ETH_ALEN) == 0)
		hsk->is_loopback = true;

	hsk->rcv_nxt = ntohl(htph->seq) + 1; /* What we want to receive next */
	WRITE_ONCE(hsk->copied_seq, hsk->rcv_nxt);
	hsk->write_seq = ntohl(htph->ack_seq); /* Tail(+1) of data held in htp send buffer */
	hsk->send_seq = hsk->write_seq;
	return 0;
}

u32 htp_create_syn_cookie(const struct ethhdr *eth, const struct htphdr *htph)
{
	if (eth == NULL || htph == NULL) {
		htp_err("eth or htph is null\n");
		return 0;
	}
	u32 count = htp_cookie_time();
	return (htp_cookie_hash(eth->h_source, eth->h_dest, htph->src, htph->dst,
		ntohl(htph->seq)) + count);
}

struct sock *htp_get_cookie_sock(struct sock *sk, const struct sk_buff *skb)
{
	if (sk == NULL || skb == NULL) {
		htp_err("sk or skb is null\n");
		return NULL;
	}
	struct sock *newsk = NULL;
	const struct ethhdr *eth = eth_hdr(skb);
	const struct htphdr *htph = HTP_HDR(skb);
	int err;

	if (unlikely(!htp_check_syn_cookie(eth, htph))) {
		htp_sk_err(HTP_SK(sk), "server htp_check_syn_cookie failed\n");
		return NULL;
	}

	if (sk_acceptq_is_full(sk)) {
		htp_sk_err(HTP_SK(sk), "sk_acceptq_is_full\n");
		return NULL;
	}

	newsk = sk_clone_lock(sk, GFP_ATOMIC);
	if (!newsk) {
		htp_sk_err(HTP_SK(sk), "sk_clone_lock failed\n");
		return NULL;
	}

	if (htp_setup_newsk(newsk, sk, skb) < 0) {
		htp_sk_info(HTP_SK(newsk), "htp_setup_newsk failed\n");
		goto cleanup;
	}

	htp_inherit_port(newsk);
	if (!newsk->sk_prot || !newsk->sk_prot->hash) {
		htp_sk_info(HTP_SK(newsk), "sk_prot or hash is NULL\n");
		goto cleanup;
	}
	err = newsk->sk_prot->hash(newsk);
	if (unlikely(err)) {
		htp_sk_info(HTP_SK(newsk), "hash failed: %d\n", err);
		goto cleanup;
	}

	htp_sk_debug(HTP_SK(newsk), "new socket connected\n");
	return newsk;

cleanup:
	bh_unlock_sock(newsk);
	sock_put(newsk);
	sock_set_flag(newsk, SOCK_DEAD);
	htp_done(newsk);
	return NULL;
}
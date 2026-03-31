/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#ifndef __HTP_COMMON_H__
#define __HTP_COMMON_H__

#include <securec.h>
#include <dfx/htp_log.h>
#include <state/htp_state.h>
#include <timer_mgr/htp_timer.h>

#define SACK_BLOCK_SIZE 4
#define HTP_JIFFIERS32 ((u32)jiffies)

#define HTP_SKB_CB(__skb) ((struct htp_skb_cb *)&((__skb)->cb[0]))
#define HTP_SK(sk) ((struct htp_sock *)(sk))
#define htp_sk(sk) ((struct htp_sock *)(sk))
#define HTP_HDR(skb) (struct htphdr *)skb_transport_header(skb)
#define htp_hdr(skb) (struct htphdr *)skb_transport_header(skb)

struct ack_block {
	uint32_t start;
	uint32_t end;
};

struct sack_info
{
	uint16_t block_count;
	struct ack_block blocks[SACK_BLOCK_SIZE];
};

enum htp_protocol {
	HTP_FLTP = 0,
	HTP_PROT_MAX
};

struct htp_sock {
	/* inet_connection_sock has to be the first member of htp_sock */
	struct inet_sock inet;
	enum htp_protocol htp_proto;
	int (*recv_queue)(struct sock *sk, struct msghdr *msg, size_t len, u16 *copied_skb);
	unsigned char src_mac[ETH_ALEN];
	unsigned char dst_mac[ETH_ALEN];
	__u8 src_port;
	__u8 dst_port;
	u8 is_loopback : 1,
		unused : 7;
	u32 rcv_nxt; // 接收ack的序号，仅连接使用，传输阶段的确认窗口当前是传输维护
	u32 max_msg_size;
	u32 write_seq; // 建联的序号
	u16 mss;
	u32 send_seq; // 发送的序号
	u16 rcv_wnd; // 对应cb 中的win字段，用于窗口控制
	u32 copied_seq; // 对端的起始序号，连接阶段需要初始化，传输会使用到
	u32 keepalive_time;
	u8  keepalive_probes;
	u32 rcv_tstamp;
	struct hsock_state hstate;
#ifdef LOOPBACK_DEV
	struct net_device *dev;
#endif
	union {
		/* for htp TCP_LISTEN sock */
		struct {
			spinlock_t lock;
			struct list_head accept;
		} accept_queue;
		/* for htp TCP_NEW_SYN_RECV sock */
		struct list_head req_node;
	};
	struct {
		struct timer_list timer;
		__u8 pend : 7,
			frto : 1;
		__u8 retransmits;
		__u8 backoff;
		__u8 probes;
		__u32 rto;
		unsigned long	timeout;
	} connect_timer;

	// 消息处理函数
	int (*send_msg)(struct sock *sk, struct sk_buff *skb);
	bool (*is_writeable)(struct sock *sk);
	struct sack_info sack;
	struct sack_info recv_sack;
	struct rtx_timer_handler rtx_timer; // 重传定时器
	bool is_destroy;
};

struct htphdr {
#if defined(__LITTLE_ENDIAN_BITFIELD)
	__u8 hdl : 4,
		proto : 2,
		ver : 2;
	__u8 flags : 2,
		packtype : 3,
		prottype : 3;
#elif defined(__BIG_ENDIAN_BITFIELD)
	__u8 ver : 2,
		proto : 2,
		hdl : 4;
	__u8 prottype : 3,
		packtype : 3,
		flags : 2;
#else
#error	"Adjust your <asm/byteorder.h> defines"
#endif
	__u8 src;
	__u8 dst;
	__be32 seq;
	__be32 ack_seq;
	__be16 len;
	__be16 win;
};

struct htp_skb_cb {
	__u32 seq; /* Starting sequence number */
	__u32 ack_seq; /* Sequence number ACK'd */
	__u16 mss; /* mss */
	__u16 max_msg_size; /* msg size in the handshake */
	__u16 win; /* window size in packets */
	__u8 type; /* HTP header type. */
	__u8 flags; /* HTP header flags. */
	__u16 opt_flags; /* HTP header flags in HTPOPT_FLAGS option */
	__u8 hdlen; /* HTP header length. */
	__u8 sacked; /* State flags for SACK/FACK. */
	__u16 packet_len; /* Packet len. */
	__u8 packet_type; /* Packet type. data = 1 or connection = 2*/
};

uint64_t getcurtime(void);

void htp_set_htph_for_transmit(struct sk_buff *skb, struct sock *sk);
void htp_set_mach_for_transmit(struct sk_buff *skb, struct sock *sk);

extern int htp_process_rcvskb(struct sk_buff *skb, hskb_flag_t *flag);

struct sock* htp_get_sock(const struct sk_buff *skb, u16 dport, u16 sport);
struct sock* htp_get_sock_by_port(u16 dport, u16 sport);
struct sk_buff *hsk_walloc_skb(struct sock *sk, int size, gfp_t gfp);
#endif /* __HTP_COMMON_H__ */
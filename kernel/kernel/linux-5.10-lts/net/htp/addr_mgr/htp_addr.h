/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#ifndef __HTP_ADDR_H__
#define __HTP_ADDR_H__

#include <htp_common.h>

#define IPV6_ADDR_V4MAPPED_IDX 3
#define HTP_ADDR_TYPE_MAC 0
#define HTP_ADDR_TYPE_IPV4 1
#define HTP_ADDR_TYPE_IPV6 2

struct mac_addr {
	unsigned char addr[ETH_ALEN];
	unsigned char pad[6]; /* the inet framework need size of addr >= 16 */
};

struct ip_addr {
	__be32	addr;
	unsigned char pad[8]; /* the inet framework need size of addr >= 16 */
};

struct ip6_addr {
	u32 flow_info; /* IPv6 flow information */
	unsigned char addr[16]; /* IPv6 address */
	u32 scope_id; /* IPv6 scope-id */
};

struct sockaddr_htp {
	sa_family_t sa_family;
	u8 port;
	u8 type;
	union {
		struct mac_addr mac;
		struct ip_addr ip;
		struct ip6_addr ip6;
	};
};

int htp_addr_check_and_cov(struct sockaddr_htp *addr, int addr_len);
int htp_bind_set_addr(struct sock *sk, struct sockaddr_htp *addr);

void htp_connect_set_raddr(struct sock *sk, struct sockaddr_htp *addr);

#ifdef LOOPBACK_DEV
struct net_device *htp_odev_get(struct htp_sock *hsk);
struct net_device *dev_get_by_mac(struct sock *sk, unsigned char *addr);
#endif
#endif /* __HTP_ADDR_H__ */
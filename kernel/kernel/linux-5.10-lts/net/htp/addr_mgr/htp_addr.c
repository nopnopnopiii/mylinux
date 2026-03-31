/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#include <htp.h>
#include <sock_mgr/htp_sock_manager.h>

#include "htp_addr.h"

static bool htp_addr_v6_any(struct sockaddr_htp *addr)
{
	for (size_t i = 0; i < sizeof(addr->ip6.addr); i++) {
		if (addr->ip6.addr[i])
			return false;
	}
	return true;
}

static int htp_dev_match_mac(struct sock *sk, unsigned char *mac)
{
	struct net_device *dev = NULL;
	struct in_device *ind = NULL;
	struct in_ifaddr *ina = NULL;
	rcu_read_lock();
	struct net *net = sock_net(sk);
	for_each_netdev_rcu(net, dev) {
		if (dev == NULL) {
			continue;
		}
		ind = in_dev_get(dev);
		if (!ind)
			continue;
		for (ina = (struct in_ifaddr *)ind->ifa_list; ina != NULL; ina = ina->ifa_next) {
			if (memcmp(dev->dev_addr, mac, ETH_ALEN)== 0) {
				in_dev_put(ind);
				rcu_read_unlock();
				return 0;
			}
		}
		in_dev_put(ind);
	}
	rcu_read_unlock();
	return -1;
}

static int htp_dev_get_mac_by_inetaddr(struct sock *sk, __be32 ifa_local, unsigned char *mac)
{
	struct net_device *dev = NULL;
	struct in_device *ind = NULL;
	struct in_ifaddr *ina = NULL;
	rcu_read_lock();
	struct net *net = sock_net(sk);
	for_each_netdev_rcu(net, dev) {
		if (dev == NULL) {
			continue;
		}
		ind = in_dev_get(dev);
		if (!ind)
			continue;
		for (ina = (struct in_ifaddr *)ind->ifa_list; ina != NULL; ina = ina->ifa_next) {
			if (ina->ifa_address == ifa_local) {
				memcpy_s(mac, ETH_ALEN, dev->dev_addr, ETH_ALEN);
				in_dev_put(ind);
				rcu_read_unlock();
				return 0;
			}
		}
		in_dev_put(ind);
	}
	rcu_read_unlock();
	return -1;
}

static int htp_dev_get_mac_by_inet6addr(struct sock *sk, const unsigned char *addr, 
										u32 scope, unsigned char *mac)
{
	struct net_device *dev = NULL;
	struct inet6_dev *ind = NULL;
	struct inet6_ifaddr *ina = NULL;
	rcu_read_lock();
	struct net *net = sock_net(sk);
	for_each_netdev_rcu(net, dev) {
		if (dev == NULL || dev->ifindex != scope)
			continue;
		ind = in6_dev_get(dev);
		if (!ind)
			continue;
		read_lock_bh(&ind->lock);
		list_for_each_entry(ina, &ind->addr_list, if_list) {
			if (ina->scope == IFA_LINK &&
				memcmp(addr, ina->addr.s6_addr, sizeof(ina->addr.s6_addr)) == 0) {
				memcpy_s(mac, ETH_ALEN, dev->dev_addr, ETH_ALEN);
				read_unlock_bh(&ind->lock);
				in6_dev_put(ind);
				rcu_read_unlock();
				return 0;
			}
		}
		read_unlock_bh(&ind->lock);
		in6_dev_put(ind);
	}
	rcu_read_unlock();
	return -1;
}

static void htp_addr_v4mapped_cov(struct sockaddr_htp *addr)
{
	struct in6_addr in6;
	if (memcpy_s(in6.s6_addr, sizeof(in6.s6_addr), addr->ip6.addr, sizeof(addr->ip6.addr)) != EOK) {
		htp_err("memcpy_s failed\n");
		return;
	}
	if (ipv6_addr_v4mapped(&in6)) {
		addr->sa_family = AF_INET;
		addr->type = HTP_ADDR_TYPE_IPV4;
		addr->ip.addr = in6.s6_addr32[IPV6_ADDR_V4MAPPED_IDX];
	}
}

int htp_addr_check_and_cov(struct sockaddr_htp *addr, int addr_len)
{
	if (addr == NULL) {
		htp_err("invalid addr is null\n");
		return -EAFNOSUPPORT;
	}
	if (addr->sa_family != AF_INET && addr->sa_family != AF_INET6) {
		htp_err("invalid addr family %u\n", addr->sa_family);
		return -EAFNOSUPPORT;
	}
	if (addr->sa_family == AF_INET6 && addr_len < sizeof(struct sockaddr_htp)) {
		htp_err("addr_len %d less than sockaddr_htp %u\n",
				addr_len, sizeof(struct sockaddr_htp));
		return -EINVAL;
	}
	if (addr->sa_family == AF_INET && addr_len < sizeof(struct sockaddr)) {
		htp_err("addr_len %d less than sockaddr %u\n",
				addr_len, sizeof(struct sockaddr));
		return -EINVAL;
	}
	if ((addr->sa_family == AF_INET && addr->type != HTP_ADDR_TYPE_IPV4 && addr->type != HTP_ADDR_TYPE_MAC) ||
		(addr->sa_family == AF_INET6 && addr->type != HTP_ADDR_TYPE_IPV6 && addr->type != HTP_ADDR_TYPE_MAC)) {
		htp_err("sa_family %u unmatch addr->type %u\n", addr->sa_family, addr->type);
		return -EINVAL;
	}
	if (addr->sa_family == AF_INET6)
		htp_addr_v4mapped_cov(addr);
	if ((addr->type == HTP_ADDR_TYPE_IPV4 && !addr->ip.addr) ||
		(addr->type == HTP_ADDR_TYPE_IPV6 && htp_addr_v6_any(addr))) {
		htp_err("invalid addr\n");
		return -EINVAL;
	}
	return 0;
}

void htp_connect_set_raddr(struct sock *sk, struct sockaddr_htp *addr)
{
	if (sk == NULL || addr == NULL) {
		htp_err("set addr sock is null\n");
		return;
	}
	struct htp_sock *hsk = (struct htp_sock *)sk;
	struct inet_sock *inet = (struct inet_sock *)sk;
	if (addr->type == HTP_ADDR_TYPE_MAC) {
		if (memcpy_s(hsk->dst_mac, ETH_ALEN, addr->mac.addr, ETH_ALEN) != EOK) {
			htp_err("memcpy_s failed\n");
		}
		if (memcmp(hsk->dst_mac, hsk->src_mac, ETH_ALEN) == 0)
			goto loopback;
	} else if (addr->type == HTP_ADDR_TYPE_IPV4) {
		if (htp_dev_get_mac_by_inetaddr(sk, addr->ip.addr, hsk->dst_mac)) {
			inet->inet_dport = htons((u16)addr->port); 
			inet->inet_daddr = addr->ip.addr;
		} else if (memcmp(hsk->dst_mac, hsk->src_mac, ETH_ALEN) == 0) {
			goto loopback;
		}
	} else { /*  must be HTP_ADDR_TYPE_IPV6 */
		if (htp_dev_get_mac_by_inet6addr(sk, addr->ip6.addr, addr->ip6.scope_id, hsk->dst_mac)) {
			inet->inet_dport = htons((u16)addr->port);
			inet->inet_daddr = 0;
			if (memcpy_s(hsk->inet.sk.sk_v6_daddr.s6_addr, sizeof(hsk->inet.sk.sk_v6_daddr.s6_addr),
				addr->ip6.addr, sizeof(addr->ip6.addr)) != EOK) {
				htp_err("memcpy_s failed\n");
			}
		} else if (memcmp(hsk->dst_mac, hsk->src_mac, ETH_ALEN) == 0) {
loopback:
			htp_sk_info(hsk, "mac "MACFMT"is_loopback\n", MACDATA(hsk->dst_mac));
			hsk->is_loopback = true;
		}
	}
}

#ifdef LOOPBACK_DEV
static struct net_device *dev_get_by_mac_rcu(struct sock *sk, const unsigned char *addr)
{
	struct net_device *dev = NULL;
	struct net *net = sock_net(sk);
	for_each_netdev_rcu(net, dev) {
		if (dev != NULL && memcmp(addr, dev->dev_addr, ETH_ALEN) == 0) {
			htp_debug("dev_get_by_addr "MACFMT", index: %d\n", MACDATA(addr), dev->ifindex);
			return dev;
		}
	}
	return NULL;
}

struct net_device *dev_get_by_mac(struct sock *sk, unsigned char *addr)
{
	if (addr == NULL) {
		return NULL;
	}
	struct net_device *dev = NULL;
	rcu_read_lock();
	dev = dev_get_by_mac_rcu(sk, addr);
	if (dev && (dev->flags & IFF_UP))
		dev_hold(dev);
	else
		dev = NULL;
	rcu_read_unlock();
	return dev;
}

struct net_device *htp_odev_get(struct htp_sock *hsk)
{
	if (hsk == NULL) {
		return NULL;
	}
	struct net_device *dev = NULL;
	rcu_read_lock();
	dev = rcu_dereference(hsk->dev);
	if (likely(dev && (dev->flags & IFF_UP)))
		dev_hold(dev);
	else
		dev = NULL;
	rcu_read_unlock();
	return dev;
}
#endif

int htp_bind_set_addr(struct sock *sk, struct sockaddr_htp *addr)
{
	if (sk == NULL || addr == NULL) {
		htp_err("bind set addr sock is null\n");
		return -EINVAL;
	}
	struct htp_sock *hsk = (struct htp_sock *)sk;
	struct inet_sock *inet = (struct inet_sock *)sk;
	if (addr->type == HTP_ADDR_TYPE_MAC) {
		if (htp_mac_any(addr->mac.addr, ETH_ALEN)) {
			htp_err("mac addr is not set\n");
			return -EADDRNOTAVAIL;
		}
		if (htp_dev_match_mac(sk, addr->mac.addr)) {
			htp_err("htp_dev_match_mac failed\n");
			return -EINVAL;
		}
		if (memcpy_s(hsk->src_mac, ETH_ALEN, addr->mac.addr, ETH_ALEN) != EOK) {
			htp_err("memcpy_s failed\n");
			return -EINVAL;
		}
		inet->inet_daddr = 0;
		inet->inet_rcv_saddr = inet->inet_saddr = 0;
	} else if (addr->type == HTP_ADDR_TYPE_IPV4) {
		if (htp_dev_get_mac_by_inetaddr(sk, addr->ip.addr, hsk->src_mac)) {
			htp_err("dev_get_mac_by_inetaddr failed\n");
			return -EINVAL;
		}
		inet->inet_daddr = 0;
		inet->inet_rcv_saddr = inet->inet_saddr = addr->ip.addr;
	} else { /* It could only be HTP_ADDR_TYPE_IPV6 */
		if (htp_dev_get_mac_by_inet6addr(sk, addr->ip6.addr, addr->ip6.scope_id, hsk->src_mac)) {
			htp_err("dev_get_mac_by_inet6addr failed\n");
			return -EINVAL;
		}
		if (memcpy_s(hsk->inet.sk.sk_v6_rcv_saddr.s6_addr, sizeof(hsk->inet.sk.sk_v6_rcv_saddr.s6_addr),
			addr->ip6.addr, sizeof(addr->ip6.addr)) != EOK) {
				htp_err("memcpy_s failed\n");
				return -EINVAL;
		}
	}
	return 0;
}

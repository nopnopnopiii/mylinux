/*
* Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
* Description: HDPE Socket Constant Conversion
* Author: 2012 CSPL
* Create: Wed May 14 16:45:00 2025
*/

#include <libhmhdpe/hdpe_socket.h>
#include <netinet/in.h>
#include <hmnet/hm_netlink.h>
#include <hmnet/hm_vsock.h>
 
#define SOCKET                        15
#define TCP_SOCKET                    16
#define UDP_SOCKET                    17
#define RAWIP_SOCKET                  18
#define NETLINK_SOCKET                21
#define PACKET_SOCKET                 22
#define KEY_SOCKET                    23
#define UNIX_STREAM_SOCKET            24
#define UNIX_DGRAM_SOCKET             25
#define NETLINK_ROUTE_SOCKET          31
#define NETLINK_TCPDIAG_SOCKET        32
#define NETLINK_NFLOG_SOCKET          33
#define NETLINK_XFRM_SOCKET           34
#define NETLINK_SELINUX_SOCKET        35
#define NETLINK_ISCSI_SOCKET          36
#define NETLINK_AUDIT_SOCKET          37
#define NETLINK_FIB_LOOKUP_SOCKET     38
#define NETLINK_CONNECTOR_SOCKET      39
#define NETLINK_NETFILTER_SOCKET      40
#define NETLINK_DNRT_SOCKET           41
#define NETLINK_KOBJECT_UEVENT_SOCKET 43
#define NETLINK_GENERIC_SOCKET        44
#define NETLINK_SCSITRANSPORT_SOCKET  45
#define NETLINK_RDMA_SOCKET           46
#define NETLINK_CRYPTO_SOCKET         47
#define APPLETALK_SOCKET              48
#define DCCP_SOCKET                   51
#define VSOCK_SOCKET                  85

#ifndef IPPROTO_MINTP
#define IPPROTO_MINTP 200
#endif

struct type_socket {
	int type;
	uint32_t socket;
};

static const struct type_socket unix_socket[] = {
	{SOCK_STREAM,			UNIX_STREAM_SOCKET},
	{SOCK_SEQPACKET,		UNIX_STREAM_SOCKET},
	{SOCK_DGRAM,			UNIX_DGRAM_SOCKET},
	{SOCK_RAW,			UNIX_DGRAM_SOCKET},
};

static const struct type_socket netlink_socket[] = {
	{NETLINK_ROUTE,			NETLINK_ROUTE_SOCKET},
	{NETLINK_SOCK_DIAG,		NETLINK_TCPDIAG_SOCKET},
	{NETLINK_NFLOG,			NETLINK_NFLOG_SOCKET},
	{NETLINK_XFRM,			NETLINK_XFRM_SOCKET},
	{NETLINK_ISCSI,			NETLINK_ISCSI_SOCKET},
	{NETLINK_AUDIT,			NETLINK_AUDIT_SOCKET},
	{NETLINK_FIB_LOOKUP,	NETLINK_FIB_LOOKUP_SOCKET},
	{NETLINK_CONNECTOR,		NETLINK_CONNECTOR_SOCKET},
	{NETLINK_NETFILTER,		NETLINK_NETFILTER_SOCKET},
	{NETLINK_DNRTMSG,		NETLINK_DNRT_SOCKET},
	{NETLINK_KOBJECT_UEVENT,	NETLINK_KOBJECT_UEVENT_SOCKET},
	{NETLINK_GENERIC,		NETLINK_GENERIC_SOCKET},
	{NETLINK_SCSITRANSPORT,		NETLINK_SCSITRANSPORT_SOCKET},
	{NETLINK_RDMA,			NETLINK_RDMA_SOCKET},
	{NETLINK_CRYPTO,		NETLINK_CRYPTO_SOCKET},
};

static uint32_t type_to_socket(int type, const struct type_socket *map, size_t size)
{
	size_t i = 0;
	for (i = 0; i < size / sizeof(struct type_socket); ++i) {
		if (type == map[i].type) {
			return map[i].socket;
		}
	}
	return NETLINK_SOCKET;
}

static uint32_t inet_socket(int type, int protocol)
{
	uint32_t rc = SOCKET;
	switch (type) {
		case SOCK_STREAM:
		case SOCK_SEQPACKET:
			if ((protocol == IPPROTO_IP) || (protocol == IPPROTO_TCP)) {
				rc = TCP_SOCKET;
				break;
			} else {
				rc = RAWIP_SOCKET;
				break;
			}
		case SOCK_DGRAM:
			if ((protocol == IPPROTO_IP) || (protocol == IPPROTO_UDP)) {
				rc = UDP_SOCKET;
				break;
			} else if (protocol == IPPROTO_MINTP) {
				rc = TCP_SOCKET;
				break;
			} else {
				rc = RAWIP_SOCKET;
				break;
			}
		case SOCK_DCCP:
			rc = DCCP_SOCKET;
			break;
		default:
			rc = RAWIP_SOCKET;
			break;
	}
	return rc;
}

uint32_t get_hdpe_socket_key(int domain, int type, int protocol)
{
	uint32_t rc = SOCKET;
	switch (domain) {
		case AF_UNIX:
			rc = type_to_socket(type, unix_socket, sizeof(unix_socket));
			break;
		case AF_INET:
		case AF_INET6:
			rc = inet_socket(type, protocol);
			break;
		case AF_PACKET:
			rc = PACKET_SOCKET;
			break;
		case AF_NETLINK:
			rc = type_to_socket(type, netlink_socket, sizeof(netlink_socket));
			break;
		case AF_KEY:
			rc = KEY_SOCKET;
			break;
		case AF_APPLETALK:
			rc = APPLETALK_SOCKET;
			break;
		case AF_VSOCK:
			rc = VSOCK_SOCKET;
			break;
		default:
			break;
	}
	return rc;
}

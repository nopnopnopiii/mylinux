/*
* Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
* Description: HDPE net hooks
* Author: 2012 CSPL
* Create: Wed May 14 16:45:00 2025
*/

#include <generated/hmsd/hook/net/seharmony.h>
#include <libhmhdpe/hdpe.h>
#include <libhmhdpe/hdpe_cache.h>
#include <libhmhdpe/hdpe_def.h>
#include <libhmhdpe/hdpe_service.h>
#include <libhmhdpe/hdpe_match.h>
#include <libhmhdpe/hdpe_evaluator.h>
#include <libhmhdpe/hdpe_socket.h>
#include <libsec/chk.h>
#include <libsec/component.h>
#include <libsec/module.h>
#include <libsysif/sysmgr/api.h>
#include <intapi/security/hdpe.h>

static inline void build_hdpe_net_ctx(hdpe_context_t *ctx, encaps_bitarray_t encaps_bitarray, uint32_t socket,
							   uint32_t socket_value)
{
	ctx->shared.proc_psl = actvcall_hmcall_sec_get_psl();
	ctx->type = HDPE_CONTEXT_NETWORK;
	ctx->shared.encaps_bitarray[0] = encaps_bitarray.bit0;
	ctx->shared.encaps_bitarray[1] = encaps_bitarray.bit1;
	ctx->context.hdpe_net_ctx.socket = socket;
	ctx->context.hdpe_net_ctx.socket_value = socket_value;
}

static int _hdpe_check_socket(uint32_t op, const struct sec_chk_cred *cred, uint32_t socket_key, uint32_t socket_value)
{
	int ret = E_HM_ACCES;
#ifdef CONFIG_SECURITY_HDPE
	int hdpe_mode = actvcall_hmcall_sec_get_hdpe_mode();
	if (hdpe_mode == HDPE_MODE_OFF) {
		hm_info("hdpe_mode is 0, _hdpe_check_socket return E_HM_ACCES\n");
		return E_HM_ACCES;
	}
#endif
	encaps_bitarray_t encaps_bitarray = {0};
	ret = get_encaps_bitarray(cred, &encaps_bitarray);
	if (ret != E_HM_OK) {
		return E_HM_ACCES;
	}
	if (encaps_bitarray.bit0 == 0 && encaps_bitarray.bit1 == 0) {
		return E_HM_ACCES;
	}

	hdpe_context_t ctx = {0};
	build_hdpe_net_ctx(&ctx, encaps_bitarray, socket_key, socket_value);
	ret = hdpe_evaluate(op, &ctx);
	return ret;
}

static int hdpe_check_socket(uint32_t op, const struct sec_chk_cred *cred, ux_socket_t *sock, int socket_value)
{
	int domain = sock->sk->socket_domain;
	int type = sock->sk->type;
	int protocol = sock->sk->socket_protocol;
	uint32_t socket_key = get_hdpe_socket_key(domain, type, protocol);
	return _hdpe_check_socket(op, cred, socket_key, socket_value);
}

static int hdpe_check_socket_create(const struct sec_chk_cred *cred, int domain, int type, int protocol)
{
	uint32_t socket_key = get_hdpe_socket_key(domain, type, protocol);
	return _hdpe_check_socket(OP_SOCKET_CREATE, cred, socket_key, 0);
}

static int hdpe_check_socket_bind(const struct sec_chk_cred *cred, ux_socket_t *sock,
								  const struct sockaddr *address, socklen_t addrlen)
{
	UNUSED(address, addrlen);
	return hdpe_check_socket(OP_SOCKET_BIND, cred, sock, 0);
}

static int hdpe_check_socket_connect(const struct sec_chk_cred *cred, ux_socket_t *sock,
									 const struct sockaddr *address, socklen_t addrlen)
{
	UNUSED(address, addrlen);
	return hdpe_check_socket(OP_SOCKET_CONNECT, cred, sock, 0);
}

static int hdpe_check_socket_sendmsg(const struct sec_chk_cred *cred, ux_socket_t *sock)
{
	return hdpe_check_socket(OP_SOCKET_SENDMSG, cred, sock, 0);
}

static int hdpe_check_socket_recvmsg(const struct sec_chk_cred *cred, ux_socket_t *sock)
{
	return hdpe_check_socket(OP_SOCKET_RECVMSG, cred, sock, 0);
}

static int hdpe_check_socket_setsockopt(const struct sec_chk_cred *cred, ux_socket_t *sock)
{
	return hdpe_check_socket(OP_SOCKET_SETOPT, cred, sock, 0);
}

static int hdpe_check_socket_getsockopt(const struct sec_chk_cred *cred, ux_socket_t *sock)
{
	return hdpe_check_socket(OP_SOCKET_GETOPT, cred, sock, 0);
}

static int hdpe_check_socket_ioctl(const struct sec_chk_cred *cred, ux_socket_t *sock, int cmd)
{
	return hdpe_check_socket(OP_SOCKET_IOCTL, cred, sock, cmd);
}

static int hdpe_check_unix_stream_connect(ux_sock_t *sock, ux_sock_t *other, ux_sock_t *newsk)
{
	UNUSED(sock, other, newsk);
	int ret = E_HM_ACCES;
	return ret;
}

SEC_DEFINE_COMPONENT(net, hdpe,
	sec_define_chk_method(socket_create, hdpe_check_socket_create),
	sec_define_chk_method(socket_bind, hdpe_check_socket_bind),
	sec_define_chk_method(socket_connect, hdpe_check_socket_connect),
	sec_define_chk_method(socket_sendmsg, hdpe_check_socket_sendmsg),
	sec_define_chk_method(socket_recvmsg, hdpe_check_socket_recvmsg),
	sec_define_chk_method(socket_setsockopt, hdpe_check_socket_setsockopt),
	sec_define_chk_method(socket_getsockopt, hdpe_check_socket_getsockopt),
	sec_define_chk_method(socket_ioctl, hdpe_check_socket_ioctl),
	sec_define_hook_method(unix_stream_connect, hdpe_check_unix_stream_connect),
);

#define ENABLE_SEC_MOD_HDPE
#include <generated/hmsd/module/net/seharmony.h>

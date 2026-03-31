/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#include <htp.h>
#include <htp_common.h>

#include "htp_sock_opt.h"

#define MAX_HTP_KEEPIDLE 32767
#define CP_MAX_VAL 255

typedef int (*htp_setsockopt_hander)(struct sock *sk, sockptr_t optval, unsigned int optlen);

static int htp_copy_int_from_sockptr(sockptr_t optval, unsigned int optlen, int *val)
{
	if (optlen >= sizeof(int)) {
		if (copy_from_sockptr(val, optval, sizeof(int)))
			return -EFAULT;
	} else if (optlen >= sizeof(char)) {
		unsigned char ucval;
		if (copy_from_sockptr(&ucval, optval, sizeof(ucval)))
			return -EFAULT;
		*val = (int) ucval;
	} else {
		return -EINVAL;
	}

	return 0;
}

static int htp_copy_int_to_user(char __user *optval, int __user *optlen, int val, int len)
{
	if (len < sizeof(int) && len > 0 && val >= 0 && val <= CP_MAX_VAL) {
		unsigned char ucval = (unsigned char)val;
		len = 1;
		if (put_user(len, optlen))
			return -EFAULT;
		if (copy_to_user(optval, &ucval, 1))
			return -EFAULT;
	} else {
		len = min_t(unsigned int, sizeof(int), len);
		if (put_user(len, optlen))
			return -EFAULT;
		if (copy_to_user(optval, &val, len))
			return -EFAULT;
	}
	return 0;
}

static int htp_setsockopt_keepidle(struct sock *sk, sockptr_t optval, unsigned int optlen)
{
	struct htp_sock *hsk = HTP_SK(sk);
	int ret;
	int val;
	ret = htp_copy_int_from_sockptr(optval, optlen, &val);
	if (ret)
		return ret;
	if (val < 1 || val > MAX_HTP_KEEPIDLE) {
		htp_sk_info(hsk, "keepalive inval %d\n", val);
		return -EINVAL;
	}
	hsk->keepalive_time = val * HZ;
	htp_sk_info(hsk, "set keepalive_time %u\n", hsk->keepalive_time);
	if (sock_flag(sk, SOCK_KEEPOPEN) &&
		!((1 << sk->sk_state) &
		  (TCPF_CLOSE | TCPF_LISTEN))) {
		u32 elapsed = HTP_JIFFIERS32 - hsk->rcv_tstamp;
		if (hsk->keepalive_time > elapsed)
			elapsed = hsk->keepalive_time - elapsed;
		else
			elapsed = 0;
		sk_reset_timer(sk, &sk->sk_timer, jiffies + elapsed);
	}
	return 0;
}

static htp_setsockopt_hander setsockopt_handle[] = {
	htp_setsockopt_keepidle, /* HTP_KEEPIDLE */
	NULL,
};

int htp_setsockopt(struct sock *sk, int level, int optname, sockptr_t optval, unsigned int optlen)
{
	if (sk == NULL) {
		htp_err("htp setopt sk is null");
		return -EINVAL;
	}
	int err = 0;
	struct htp_sock *hsk = (struct htp_sock *)sk;
	htp_setsockopt_hander handle;
	if (level != SOL_HTP)
		return -ENOPROTOOPT;
	if (optname <= 0 || optname > ARRAY_SIZE(setsockopt_handle)) {
		htp_sk_info(hsk, "optname %d not supported\n", optname);
		return -ENOPROTOOPT;
	}
	lock_sock(sk);
	handle = setsockopt_handle[optname - 1];
	if (handle)
		err = handle(sk, optval, optlen);
	else
		err = -ENOPROTOOPT;
	release_sock(sk);
	htp_sk_debug(hsk, "setsockopt %d ret %d\n", optname, err);
	return err;
}

static int htp_getsockopt_keepidle(struct sock *sk, char __user *optval, int __user *optlen)
{
	if (!access_ok(optlen, sizeof(int))) {
		return -EFAULT;
	}

	int val, len;
	struct htp_sock *hsk = (struct htp_sock *)sk;
	if (get_user(len, optlen))
		return -EFAULT;
	
	if (optval == NULL) {
		if (put_user(sizeof(int), optlen))
			return -EFAULT;
		return 0;
	}

	if (len < 0 || !access_ok(optval, len)) {
		return -EFAULT;
	}

	if (len < sizeof(int)) {
		put_user(sizeof(int), optlen);
		return -EINVAL;
	}
	len = sizeof(int);
	val = hsk->keepalive_time / HZ;
	return htp_copy_int_to_user(optval, optlen, val, len);
}

typedef int (*htp_getsockopt_hander)(struct sock *sk, char __user *optval, int __user *optlen);

static htp_getsockopt_hander getsockopt_handle[] = {
	htp_getsockopt_keepidle, /* HTP_KEEPIDLE */
	NULL,
};

int htp_getsockopt(struct sock *sk, int level, int optname, char __user *optval,
			int __user *optlen)
{
	if (sk == NULL) {
		htp_err("htp getopt sk is null");
		return -EINVAL;
	}
	int err;
	htp_getsockopt_hander handle;
	if (level != SOL_HTP)
		return -ENOPROTOOPT;
	if (optname <= 0 || optname > ARRAY_SIZE(getsockopt_handle)) {
		htp_sk_info(HTP_SK(sk), "optname %d not supported\n", optname);
		return -ENOPROTOOPT;
	}
	lock_sock(sk);
	handle = getsockopt_handle[optname - 1];
	if (handle)
		err = handle(sk, optval, optlen);
	else
		err = -ENOPROTOOPT;
	release_sock(sk);
	return err;
}
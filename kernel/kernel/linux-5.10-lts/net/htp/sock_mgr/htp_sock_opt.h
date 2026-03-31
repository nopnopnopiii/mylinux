/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#ifndef __HTP_OPT_H__
#define __HTP_OPT_H__

#include <net/sock.h>

#define HTP_KEEPIDLE 1
#define SOL_HTP 300

int htp_setsockopt(struct sock *sk, int level, int optname, sockptr_t optval, unsigned int optlen);
int htp_getsockopt(struct sock *sk, int level, int optname, char __user *optval, int __user *optlen);
#endif /* __HTP_OPT_H__ */
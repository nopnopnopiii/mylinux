/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#ifndef __HTP_SOCK_MANAGER_H__
#define __HTP_SOCK_MANAGER_H__

#include <linux/proc_fs.h>
#include <linux/skbuff.h>
#include <net/sock.h>

struct htp_sock_list {
	spinlock_t		lock;
	u16			rand_port;
	struct hlist_head	 bind;
	struct hlist_nulls_head listening;
	struct hlist_nulls_head established;
};

bool htp_mac_any(unsigned char *mac, int len);

void htp_sock_manager_init(void);
void htp_put_port(struct sock *sk);
void htp_inherit_port(struct sock *sk);
void htp_lib_unhash(struct sock *sk);
void htp_sock_manager_exit(void);

int htp_lib_hash(struct sock *sk);
int htp_get_port(struct sock *sk, unsigned short port);

#ifdef CONFIG_PROC_FS
int htp_proc_init_net(struct net *net);

void htp_proc_exit_net(struct net *net);
#endif /* CONFIG_PROC_FS */
#endif /* __HTP_SOCK_MANAGER_H__ */
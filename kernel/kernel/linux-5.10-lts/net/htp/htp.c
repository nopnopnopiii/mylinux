/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#include <htp.h>
#include <conn_mgr/htp_conn.h>
#include <sock_mgr/htp_sock.h>
#include <sock_mgr/htp_sock_manager.h>
#include <sock_mgr/htp_sock_opt.h>
#include <sub_protocol/htp_fltp.h>
#include <trans_mgr/htp_trans.h>
#include <timer_mgr/keepalive/htp_kle_timer.h>

long sysctl_htp_mem[3] __read_mostly;
int sysctl_htp_rmem_min __read_mostly;
int sysctl_htp_wmem_min __read_mostly;
atomic_long_t htp_memory_allocated;
int sysctl_htp_debug __read_mostly = LOGLEVEL_INFO;
int sysctl_htp_queue __read_mostly = -1;
int sysctl_htp_ack_timer __read_mostly = 4;
int sysctl_htp_disable __read_mostly = 0;
int htp_limit_output_bytes __read_mostly = 2000000;
int htp_slow_start_after_idle = 1;
#ifdef CONFIG_PROC_FS
static bool g_htp_proc_init = false;
#endif /* CONFIG_PROC_FS */
static struct ctl_table_header *g_htp_ctl_table = NULL;

#define ETH_P_HTP 0xEADF

#ifndef IPPROTO_HTP
#define IPPROTO_HTP 201
#endif

static void htp_mem_init(void)
{
	unsigned long limit;
	limit = nr_free_buffer_pages() / 8;
	limit = max(limit, 128UL);
	sysctl_htp_mem[0] = limit / 4 * 3;
	sysctl_htp_mem[1] = limit;
	sysctl_htp_mem[2] = sysctl_htp_mem[0] * 2;

	sysctl_htp_rmem_min = SK_MEM_QUANTUM;
	sysctl_htp_wmem_min = SK_MEM_QUANTUM;
}

static int htp_ioctl(struct sock *sk, int cmd, unsigned long arg)
{
	(void)sk;
	(void)cmd;
	(void)arg;
	htp_info("htp ioctl not support");
	return -EOPNOTSUPP;
}

static int htp_read_sock(struct sock *sk, read_descriptor_t *desc, sk_read_actor_t recv_actor)
{
	(void)sk;
	(void)desc;
	(void)recv_actor;
	htp_info("htp read sock not support");
	return -EOPNOTSUPP;
}

static int htp_sendpage_locked(struct sock *sk, struct page *page, int offset, size_t size, int flags)
{
	return (int)sock_no_sendpage_locked(sk, page, offset, size, flags);
}

static struct pernet_operations htp_net_ops = {
	.init = htp_proc_init_net,
	.exit = htp_proc_exit_net,
};

static int htp_proc_init(void)
{
	return register_pernet_subsys(&htp_net_ops);
}

static void htp_release_cb(struct sock *sk)
{
	htp_info("htp release cb");
}

static int htp_abort(struct sock *sk, int err)
{
	(void)err;
	htp_info("htp abort");
	return 0;
}

static struct ctl_table net_core_htp[] = {
	{
		.procname		= "htp_debug",
		.data			= &sysctl_htp_debug,
		.maxlen			= sizeof(int),
		.mode			= 0644,
		.proc_handler	= proc_dointvec,
	},
	{
		.procname		= "htp_queue",
		.data			= &sysctl_htp_queue,
		.maxlen			= sizeof(int),
		.mode			= 0644,
		.proc_handler	= proc_dointvec,
	},
	{
		.procname		= "htp_ack_timer",
		.data			= &sysctl_htp_ack_timer,
		.maxlen			= sizeof(int),
		.mode			= 0644,
		.proc_handler	= proc_dointvec,
	},
	{
		.procname		= "htp_limit_output_bytes",
		.data			= &htp_limit_output_bytes,
		.maxlen			= sizeof(int),
		.mode			= 0644,
		.proc_handler	= proc_dointvec,
	},
	{
		.procname		= "htp_disable",
		.data			= &sysctl_htp_disable,
		.maxlen			= sizeof(int),
		.mode			= 0644,
		.proc_handler	= proc_dointvec,
	},
	{
		.procname		= "htp_slow_start_after_idle",
		.data			= &htp_slow_start_after_idle,
		.maxlen			= sizeof(int),
		.mode			= 0644,
		.proc_handler	= proc_dointvec
	},
	{}
};

static struct proto htp_prot = {
	.name			= "HTP",
	.owner			= THIS_MODULE,
	.close			= htp_close,
	.connect		= htp_connect,
	.bind			= htp_bind,
	.disconnect		= htp_disconnect,
	.accept			= htp_accept,
	.ioctl			= htp_ioctl,
	.destroy		= htp_destroy_sock,
	.setsockopt		= htp_setsockopt,
	.getsockopt		= htp_getsockopt,
	.keepalive		= htp_set_keepalive,
	.recvmsg		= htp_recvmsg,
	.sendmsg		= htp_sendmsg,
	.backlog_rcv	= htp_backlog_rcv,
	.release_cb		= htp_release_cb,
	.hash			= htp_lib_hash,
	.unhash			= htp_lib_unhash,
	.get_port		= htp_get_port,
	.memory_allocated	= &htp_memory_allocated,
	.sysctl_mem		= sysctl_htp_mem,
	.sysctl_wmem	= &sysctl_htp_wmem_min,
	.sysctl_rmem	= &sysctl_htp_rmem_min,
	.max_header		= MAX_HTP_HEADER,
	.obj_size		= sizeof(struct htp_sock),
	.slab_flags		= SLAB_TYPESAFE_BY_RCU,
	.h.hashinfo		= NULL,
	.no_autobind	= true,
	.diag_destroy	= htp_abort,
};

static const struct proto_ops htp_ops = {
	.family			= PF_INET,
	.owner			= THIS_MODULE,
	.release		= inet_release,
	.bind			= inet_bind,
	.connect		= inet_stream_connect,
	.socketpair		= sock_no_socketpair,
	.accept			= inet_accept,
	.getname		= htp_sock_getname,
	.poll			= htp_sock_poll,
	.ioctl			= inet_ioctl,
	.listen			= htp_sock_listen,
	.shutdown		= inet_shutdown,
	.setsockopt		= sock_common_setsockopt,
	.getsockopt		= sock_common_getsockopt,
	.sendmsg		= inet_sendmsg,
	.sendmsg_locked	= htp_sendmsg_locked,
	.recvmsg		= inet_recvmsg,
	.mmap			= sock_no_mmap,
	.sendpage		= sock_no_sendpage,
	.sendpage_locked = htp_sendpage_locked,
	.read_sock		= htp_read_sock,
	.set_peek_off	= sk_set_peek_off,
};

static struct inet_protosw htp_protosw = {
	.type		= SOCK_DGRAM,
	.protocol	= IPPROTO_HTP,
	.prot		= &htp_prot,
	.ops		= &htp_ops,
	.flags		= 0
};

#ifdef LOOPBACK_DEV
static struct packet_type htp_packet_type __read_mostly = {
	.type = cpu_to_be16(ETH_P_HTP),
	.func = htp_loopback_rcvskb,
};
#endif

static int32_t __init htp_mod_init(void)
{
	htp_prot.init  = htp_init_sock_fltp;
	htp_prot.obj_size =  sizeof(struct fltp_sock);
	int rc = proto_register(&htp_prot, 1);
	if (rc) {
		htp_err("Cannot register htp protocol ret %d\n", rc);
		return rc;
	}
	htp_sock_manager_init();
	inet_register_protosw(&htp_protosw);
#ifdef LOOPBACK_DEV
	dev_add_pack(&htp_packet_type);
#endif
	htp_mem_init();
	g_htp_ctl_table = register_net_sysctl(&init_net, "net/core", net_core_htp);
	if (!g_htp_ctl_table)
		htp_warn("register_net_sysctl failed\n");
#ifdef CONFIG_PROC_FS
	rc = htp_proc_init(); 
	if (rc)
		htp_warn("htp_proc_init failed\n");
	else
		g_htp_proc_init = true;
#endif /* CONFIG_PROC_FS */

	htp_info("mod init success\n");
	return 0;
}

static void __exit htp_mod_exit(void)
{
	htp_sock_manager_exit();
	inet_unregister_protosw(&htp_protosw);
	proto_unregister(&htp_prot);
	htp_info("mod exit success\n");
}

module_init(htp_mod_init)
module_exit(htp_mod_exit)
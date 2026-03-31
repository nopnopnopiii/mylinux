/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#include <htp.h>
#include <htp_common.h>
#include <addr_mgr/htp_addr.h>

#include "htp_sock.h"
#include "htp_sock_manager.h"

#define HTP_PORT_MAX 255

static struct htp_sock_list htp_sock_manager;

void htp_sock_manager_init(void)
{
	spin_lock_init(&htp_sock_manager.lock);
	htp_sock_manager.rand_port = 1;
	INIT_HLIST_HEAD(&htp_sock_manager.bind);
	INIT_HLIST_NULLS_HEAD(&htp_sock_manager.listening, 0);
	INIT_HLIST_NULLS_HEAD(&htp_sock_manager.established, 0);
}

bool htp_mac_any(unsigned char *mac, int len)
{
	if (mac == NULL) {
		htp_err("mac is null\n");
		return false;
	}
	for (int i = 0; i < len; i++) {
		if (mac[i])
			return false;
	}
	return true;
}

static bool htp_port_used(unsigned char *mac, unsigned short port)
{
	struct sock *sk = NULL;
	sk_for_each_bound(sk, &htp_sock_manager.bind) {
		struct htp_sock *hsk = (struct htp_sock *)sk;
		if (hsk->src_port == port && (htp_mac_any(hsk->src_mac, ETH_ALEN) ||
			htp_mac_any(mac, ETH_ALEN) ||
			!memcmp(hsk->src_mac, mac, ETH_ALEN)))
			return true;
	}
	return false;
}

void htp_put_port(struct sock *sk)
{
	if (sk == NULL) {
		htp_err("htp put port sock is null");
		return;
	}
	struct htp_sock *hsk = (struct htp_sock *)sk;
	if (!hsk->src_port)
		return;

	htp_sk_info(hsk, "try to release port\n");
	spin_lock_bh(&htp_sock_manager.lock);
	if (!hsk->src_port) {
		spin_unlock_bh(&htp_sock_manager.lock);
		return;
	}
	__sk_del_bind_node(sk);
	hsk->src_port = 0;
	spin_unlock_bh(&htp_sock_manager.lock);
}

int htp_get_port(struct sock *sk, unsigned short port)
{
	if (sk == NULL) {
		htp_err("htp unhash sock is null");
		return -EINVAL;
	}
	int error;
	struct htp_sock *hsk = (struct htp_sock *)sk;
	htp_info("try to bind to port %u\n", port);

	if (port > HTP_PORT_MAX)
		return -EINVAL;

	spin_lock_bh(&htp_sock_manager.lock);
#ifdef LOOPBACK_DEV
	hsk->dev = dev_get_by_mac(sk, hsk->src_mac);
	dev_put(hsk->dev);
#endif
	if (port) {
		if (htp_port_used(hsk->src_mac, port)) {
			error = -EADDRINUSE;
		} else {
			hsk->src_port = (__u8)port;
			sk_add_bind_node(sk, &htp_sock_manager.bind);
			error = 0;
		}
	} else {
		int i = 0;
		while (htp_port_used(hsk->src_mac, htp_sock_manager.rand_port)) {
			htp_sock_manager.rand_port++;
			if (htp_sock_manager.rand_port > HTP_PORT_MAX)
				htp_sock_manager.rand_port = 1;
			/* htp spoort HTP_PORT_MAX connects, this help avoid endless loop */
			if (++i > HTP_PORT_MAX) {
				error = -EADDRINUSE;
				spin_unlock_bh(&htp_sock_manager.lock);
				return error;
			}
		}
		hsk->src_port = htp_sock_manager.rand_port;
		sk_add_bind_node(sk, &htp_sock_manager.bind);
		error = 0;
	}

	spin_unlock_bh(&htp_sock_manager.lock);
	return error;
}

void htp_inherit_port(struct sock *sk)
{
	if (sk == NULL) {
		htp_err("htp_inherit_port sock is null");
		return;
	}
	struct htp_sock *hsk = (struct htp_sock *)sk;
	if (!hsk->src_port)
		return;
	spin_lock_bh(&htp_sock_manager.lock);
	sk_add_bind_node(sk, &htp_sock_manager.bind);
	spin_unlock_bh(&htp_sock_manager.lock);
}

static bool htp_skb_match_estab(struct htp_sock *hsk, const unsigned char *h_dest,
	const unsigned char *h_source, unsigned short dport, unsigned short sport)
{
	if (memcmp(hsk->src_mac, h_dest, ETH_ALEN))
		return false;

	if (((struct sock *)hsk)->sk_state != TCP_SYN_SENT || !htp_mac_any(hsk->dst_mac, ETH_ALEN)) {
		if (memcmp(hsk->dst_mac, h_source, ETH_ALEN)) {
			htp_debug("hsk->dst_mac not fit\n");
			return false;
		}
	}

	if (hsk->src_port != dport || hsk->dst_port != sport) {
		htp_debug("hsk->src_port is %u: , dport is : %u\n", hsk->src_port, dport);
		htp_debug("hsk->dst_port is %u: , sport is : %u\n", hsk->dst_port, sport);
		return false;
	}

	return true;
}

int htp_lib_hash(struct sock *sk)
{
	if (sk == NULL) {
		htp_err("htp hash sock is null");
		return -EINVAL;
	}
	struct hlist_nulls_head *nulls_head = NULL;
	if (sk->sk_state == TCP_CLOSE)
		return -EINVAL;

	WARN_ON(!sk_unhashed(sk));
	spin_lock_bh(&htp_sock_manager.lock);
	if (sk->sk_state != TCP_LISTEN) {
		struct sock *osk = NULL;
		const struct hlist_nulls_node *node = NULL;
		sk_nulls_for_each_rcu(osk, node, &htp_sock_manager.established) {
			struct htp_sock *hsk = (struct htp_sock *)sk;
			struct htp_sock *ohsk = (struct htp_sock *)osk;

			if (unlikely(htp_skb_match_estab(ohsk, hsk->src_mac, hsk->dst_mac,
				hsk->src_port, hsk->dst_port))) {
				spin_unlock_bh(&htp_sock_manager.lock);
				return -EINVAL;
			}
		}
		nulls_head = &htp_sock_manager.established;
	} else {
		nulls_head = &htp_sock_manager.listening;
		sock_set_flag(sk, SOCK_RCU_FREE);
	}

	__sk_nulls_add_node_rcu(sk, nulls_head);
	spin_unlock_bh(&htp_sock_manager.lock);
	return 0;
}

void htp_lib_unhash(struct sock *sk)
{
	if (sk == NULL) {
		htp_err("htp unhash sock is null");
		return;
	}
	if (sk_unhashed(sk))
		return;

	spin_lock_bh(&htp_sock_manager.lock);
	__sk_nulls_del_node_init_rcu(sk);
	spin_unlock_bh(&htp_sock_manager.lock);
}

struct sock* htp_get_sock(const struct sk_buff *skb, u16 dport, u16 sport)
{
	if (skb == NULL) {
		htp_err("skb is null\n");
		return NULL;
	}
	struct sock *sk = NULL;
	const struct ethhdr *eth = eth_hdr(skb);
	if (eth) {
		htp_debug("eth h_dest : %s", eth->h_dest);
		htp_debug("eth h_src : %s", eth->h_source);
	} else {
		htp_debug("htp eth is NULL");
	}
	const struct hlist_nulls_node *node = NULL;

	if (!dport || !sport)
		return NULL;

	sk_nulls_for_each_rcu(sk, node, &htp_sock_manager.established) {
		struct htp_sock *hsk = (struct htp_sock *)sk;
		htp_debug("hsk src_mac: "MACFMT" src_port: %u established\n", MACDATA(hsk->src_mac), hsk->src_port);
		htp_debug("hsk dst_mac: "MACFMT" dst_port: %u established\n", MACDATA(hsk->dst_mac), hsk->dst_port);
		if (likely(htp_skb_match_estab(hsk, eth->h_dest, eth->h_source,
			dport, sport))) {
			if (unlikely(!refcount_inc_not_zero(&sk->sk_refcnt)))
				return NULL;
			if (unlikely(!htp_skb_match_estab(hsk, eth->h_dest, eth->h_source,
				dport, sport))) {
				sock_put(sk);
				return NULL;
			}
			return sk;
		}
	}

	sk_nulls_for_each_rcu(sk, node, &htp_sock_manager.listening) {
		struct htp_sock *hsk = (struct htp_sock *)sk;
		htp_debug("hsk src_mac: "MACFMT" listening\n", MACDATA(hsk->src_mac));
		htp_debug("hsk dst_mac: "MACFMT" listening\n", MACDATA(hsk->dst_mac));
		if (memcmp(hsk->src_mac, eth->h_dest, ETH_ALEN))
			continue;
		if (hsk->src_port != dport)
			continue;
		if (unlikely(!refcount_inc_not_zero(&sk->sk_refcnt)))
			return NULL;
		return sk;
	}

	return NULL;
}

struct sock* htp_get_sock_by_port(u16 dport, u16 sport)
{
	struct sock *sk = NULL;
	const struct hlist_nulls_node *node = NULL;
	if (!dport || !sport)
		return NULL;
	sk_nulls_for_each_rcu(sk, node, &htp_sock_manager.established) {
		struct htp_sock *hsk = (struct htp_sock *)sk;
		if (hsk->src_port == sport && hsk->dst_port == dport) {
			return sk;
		}
	}

	sk_nulls_for_each_rcu(sk, node, &htp_sock_manager.listening) {
		struct htp_sock *hsk = (struct htp_sock *)sk;
		if (hsk->src_port == sport && hsk->dst_port == dport) {
			return sk;
		}
	}

	return NULL;
}

void htp_sock_manager_exit(void)
{
}

#ifdef CONFIG_PROC_FS
enum htp_seq_states {
	HTP_SEQ_STATE_LISTENING,
	HTP_SEQ_STATE_ESTABLISHED,
};

struct htp_iter_state {
	struct seq_net_private	p;
	enum htp_seq_states		state;
	int						offset;
	int						num;
	loff_t					last_pos;
};

static void *htp_listening_get_next(struct seq_file *seq, void *cur)
{
	struct htp_iter_state *st = seq->private;
	struct sock *sk = cur;

	if (!sk) {
		spin_lock_bh(&htp_sock_manager.lock);
		sk = sk_nulls_head(&htp_sock_manager.listening);
		st->offset = 0;
	} else {
		++st->num;
		++st->offset;
		sk = sk_nulls_next(sk);
	}

	if (sk)
		return sk;
	spin_unlock_bh(&htp_sock_manager.lock);
	st->offset = 0;
	return NULL;
}

static void *htp_established_get_first(struct seq_file *seq)
{
	struct htp_iter_state *st = seq->private;
	struct sock *sk = NULL;

	st->offset = 0;
	spin_lock_bh(&htp_sock_manager.lock);
	sk = sk_nulls_head(&htp_sock_manager.established);
	if (sk)
		return sk;

	spin_unlock_bh(&htp_sock_manager.lock);
	return NULL;
}

static void *htp_established_get_next(struct seq_file *seq, void *cur)
{
	struct sock *sk = cur;
	struct htp_iter_state *st = seq->private;

	++st->num;
	++st->offset;
	sk = sk_nulls_next(sk);
	if (sk)
		return sk;

	spin_unlock_bh(&htp_sock_manager.lock);
	return NULL;
}

static void *htp_listening_get_idx(struct seq_file *seq, loff_t *pos)
{
	struct htp_iter_state *st = seq->private;
	void *rc = NULL;

	st->offset = 0;
	rc = htp_listening_get_next(seq, NULL);

	while (rc && *pos) {
		rc = htp_listening_get_next(seq, rc);
		--*pos;
	}
	return rc;
}

static void *htp_established_get_idx(struct seq_file *seq, loff_t pos)
{
	void *rc = htp_established_get_first(seq);
	while (rc && pos) {
		rc = htp_established_get_next(seq, rc);
		--pos;
	}
	return rc;
}

static void *htp_seek_last_pos(struct seq_file *seq)
{
	struct htp_iter_state *st = seq->private;
	int offset = st->offset;
	int orig_num = st->num;
	void *rc = NULL;

	switch (st->state) {
	case HTP_SEQ_STATE_LISTENING:
		rc = htp_listening_get_next(seq, NULL);
		while (offset-- && rc)
			rc = htp_listening_get_next(seq, rc);
		if (rc)
			break;
		st->state = HTP_SEQ_STATE_ESTABLISHED;
		fallthrough;
	case HTP_SEQ_STATE_ESTABLISHED:
		rc = htp_established_get_first(seq);
		while (offset-- && rc)
			rc = htp_established_get_next(seq, rc);
	}

	st->num = orig_num;
	return rc;
}

static void *htp_get_idx(struct seq_file *seq, loff_t pos)
{
	void *rc = NULL;
	struct htp_iter_state *st = seq->private;

	st->state = HTP_SEQ_STATE_LISTENING;
	rc = htp_listening_get_idx(seq, &pos);
	if (!rc) {
		st->state = HTP_SEQ_STATE_ESTABLISHED;
		rc = htp_established_get_idx(seq, pos);
	}

	return rc;
}

static void *htp_seq_start(struct seq_file *seq, loff_t *pos)
{
	struct htp_iter_state *st = seq->private;
	void *rc = NULL;

	if (*pos && *pos == st->last_pos) {
		rc = htp_seek_last_pos(seq);
		if (rc)
			goto out;
	}

	st->state = HTP_SEQ_STATE_LISTENING;
	st->num = 0;
	st->offset = 0;
	rc = *pos ? htp_get_idx(seq, *pos - 1) : SEQ_START_TOKEN;

out:
	st->last_pos = *pos;
	return rc;
}

static void htp_seq_show_sock(struct sock *sk, struct seq_file *f, int i)
{
	const struct htp_sock *hsk = HTP_SK(sk);
	const unsigned char *s = &hsk->src_mac[0];
	const unsigned char *d = &hsk->dst_mac[0];

	seq_printf(f, "%4d: %02X:%02X:%02X:%02X:%02X:%02X_%02X %02X:%02X:%02X:%02X:%02X:%02X_%02X ",
		i, s[0], s[1], s[2], s[3], s[4], s[5], hsk->src_port,
		d[0], d[1], d[2], d[3], d[4], d[5], hsk->dst_port);
}

#define TMPSZ 150

static int htp_seq_show(struct seq_file *seq, void *v)
{
	struct htp_iter_state *st = NULL;
	seq_setwidth(seq, TMPSZ - 1);
	if (v == SEQ_START_TOKEN) {
		seq_puts(seq, "  sl  local_address rem_address   st tx_queue "
			   "rx_queue tr tm->when retrnsmt   uid  probes "
			   "inode ref sk rto ca_state cpu_id snd_cwnd snd_ssthresh");
		goto out;
	}
	st = seq->private;
	htp_seq_show_sock(v, seq, st->num);
out:
	seq_pad(seq, '\n');
	return 0;
}

static void *htp_seq_next(struct seq_file *seq, void *v, loff_t *pos)
{
	struct htp_iter_state *st = seq->private;
	void *rc = NULL;

	if (v == SEQ_START_TOKEN) {
		rc = htp_get_idx(seq, 0);
		goto out;
	}

	switch (st->state) {
	case HTP_SEQ_STATE_LISTENING:
		rc = htp_listening_get_next(seq, v);
		if (!rc) {
			st->state = HTP_SEQ_STATE_ESTABLISHED;
			st->offset = 0;
			rc = htp_established_get_first(seq);
		}
		break;
	case HTP_SEQ_STATE_ESTABLISHED:
		rc = htp_established_get_next(seq, v);
		break;
	}
out:
	++*pos;
	st->last_pos = *pos;
	return rc;
}

static void htp_seq_stop(struct seq_file *seq, void *v)
{
	struct htp_iter_state *st = seq->private;

	switch (st->state) {
	case HTP_SEQ_STATE_LISTENING:
		if (v != SEQ_START_TOKEN)
			spin_unlock_bh(&htp_sock_manager.lock);
		break;
	case HTP_SEQ_STATE_ESTABLISHED:
		if (v)
			spin_unlock_bh(&htp_sock_manager.lock);
		break;
	}
}

static int htp_stat_show(struct seq_file *seq, void *v)
{
	if (seq == NULL || v == NULL) {
		htp_err("htp stat show seq or v is null\n");
		return -EINVAL;
	}
	seq_printf(seq, "htp stat show\n");
	return 0;
}

static const struct seq_operations htp_seq_ops = {
	.show		= htp_seq_show,
	.start		= htp_seq_start,
	.next		= htp_seq_next,
	.stop		= htp_seq_stop,
};

struct htp_seq_afinfo {
	sa_family_t family;
};

static struct htp_seq_afinfo htp_seq_afinfo = {
	.family	= AF_INET,
};

int htp_proc_init_net(struct net *net)
{
	if (net == NULL) {
		return -ENOMEM;
	}
	/* 0444 is -r--r--r-- */
	if (!proc_create_net_data("htp", 0444, net->proc_net, &htp_seq_ops,
			sizeof(struct htp_iter_state), &htp_seq_afinfo))
		return -ENOMEM;
	if (!proc_create_net_single("htp_stat", 0444, net->proc_net, htp_stat_show, NULL)) {
		remove_proc_entry("htp", net->proc_net);
		return -ENOMEM;
	}
	return 0;
}

void htp_proc_exit_net(struct net *net)
{
	if (net == NULL) {
		return;
	}
	remove_proc_entry("htp", net->proc_net);
	remove_proc_entry("htp_stat", net->proc_net);
}

#endif /* CONFIG_PROC_FS */
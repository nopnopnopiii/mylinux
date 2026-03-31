/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 */
#include "chat_engine.h"
#include "chat_engine_prefetch.h"

#include <linux/in.h>
#include <linux/jiffies.h>
#include <linux/netfilter_ipv4.h>
#include <net/inet_sock.h>
#include <net/tcp.h>
#include <net/udp.h>
#include <net/ipv6.h>
#include <net/tcp_states.h>
#include <net/inet_hashtables.h>
#include <net/inet6_hashtables.h>
#include "securec.h"

#ifdef CONFIG_LIBLINUX
#include "../../../samples/ldk/libdh_linux.h"
#endif

#include "../smartcom_netlink.h"

#undef HWLOG_TAG
#define HWLOG_TAG chat_engine
HWLOG_REGIST();

static spinlock_t g_chat_engine_infos_cache_lock;
static struct chat_engine_app_info g_chat_engine_app_info[CHAT_ENGINE_MAX_APP_NUM];

static spinlock_t g_chat_engine_sk_cache_lock;
struct chat_engine_sk_flow g_chat_engine_sk_flow[CHAT_ENGINE_MAX_KEY_SK_NUM];

struct chat_engine_stat_infos_list g_chat_engine_stat_infos[CHAT_ENGINE_NET_INTERFACE_MAX];

static unsigned long g_chat_engine_start_time = 0;

static inline bool chat_engine_is_valid_uid(uid_t uid)
{
	/* if uid less than 100 * 20000, it is not a normal app */
	return (uid >= UID_APP);
}

static void chat_engine_clear_all_data(void)
{
	memset_s(g_chat_engine_app_info, sizeof(struct chat_engine_app_info) * CHAT_ENGINE_MAX_APP_NUM,
                    0, sizeof(struct chat_engine_app_info) * CHAT_ENGINE_MAX_APP_NUM);
    memset_s(g_chat_engine_sk_flow, sizeof(struct chat_engine_sk_flow) * CHAT_ENGINE_MAX_KEY_SK_NUM,
                    0, sizeof(struct chat_engine_sk_flow) * CHAT_ENGINE_MAX_KEY_SK_NUM);
    memset_s(g_chat_engine_stat_infos, sizeof(struct chat_engine_stat_infos_list) * CHAT_ENGINE_NET_INTERFACE_MAX,
                    0, sizeof(struct chat_engine_stat_infos_list) * CHAT_ENGINE_NET_INTERFACE_MAX);
}

static void chat_engine_report_slow_info(struct chat_engine_slow_info *slow_info)
{
    smartcom_logi("chat engine report slow info");
	smartcom_send_msg2daemon(NETLINK_SMARTCOM_KD_CHAT_ENGINE_SLOW_INFO, (const void *)slow_info,
            sizeof(struct chat_engine_slow_info));
    return;
}

static bool chat_engine_set_slow_info(struct chat_engine_sk_flow *sk_flow, uint32_t len, uint32_t delay)
{
    struct chat_engine_slow_info *slow_info;
    if (len == 0 || delay == 0 || !sk_flow)
        return false;
    slow_info->tran_large_delay = delay;
    slow_info->large_delay_cnt = 1;
    if (sk_flow->interface == CHAT_ENGINE_WEB_DS_NET_INTERFACE) {
        slow_info->interface = 0;
    } else {
        slow_info->interface = 1;
    }
    if (sk_flow->l3proto == AF_INET) {
        slow_info->ip_type = 0;
    } else {
        slow_info->ip_type = 1;
    }
    slow_info->service_type = sk_flow->service_type;
    slow_info->paylaod_len = len;
    chat_engine_report_slow_info(slow_info);
    return true;
}

static bool chat_engine_check_thread_name(struct chat_engine_flow_feature *flow_feature, uint8_t protocol, uint8_t *id)
{
    uint32_t i;
    char comm[CHAT_ENGINE_MAX_THREAD_NAME_LEN];
#ifdef CONFIG_LIBLINUX
    current_thread_name_fill(comm, CHAT_ENGINE_MAX_THREAD_NAME_LEN);
#endif
    for (i = 0; i < CHAT_ENGINE_MAX_SERVICE_FLOW_NUM; i++) {
        if (flow_feature[i].l4protocol == CHAT_ENGINE_PROTOCOL_INVAILD)
            return false;
        if (strncmp(flow_feature[i].thread_name, comm, CHAT_ENGINE_MAX_THREAD_NAME_LEN) == 0 &&
            flow_feature[i].l4protocol == protocol) {
            *id = i;
            smartcom_logi("flow_feature[%d] thread name: %s", i, flow_feature[i].thread_name);
            return true;
        }
    }
    return false;
}

static inline bool chat_engine_is_ipv6_sock(struct sock *sk)
{
 	return ((sk->sk_family == AF_INET6 &&
 		!((u32)ipv6_addr_type(&sk->sk_v6_rcv_saddr) &
 		IPV6_ADDR_MAPPED)) ? true : false);
}

static uint8_t chat_engine_hash3_v4(uint32_t dst, uint32_t dport, uint32_t sport)
{
 	uint32_t hash;
 
 	hash = dst + dport + sport;
 	hash = hash + hash / CHAT_ENGINE_HASH_MAX + hash / CHAT_ENGINE_HASH_MAX_16_BIT +
 		hash / CHAT_ENGINE_HASH_MAX_24_BIT;
 	hash = hash % CHAT_ENGINE_HASH_MAX;
 	return (uint8_t) hash;
}

static uint8_t chat_engine_hash3_v6(struct in6_addr dst, uint32_t dport, uint32_t sport)
{
 	uint32_t hash;
 
 	hash = dst.s6_addr32[CHAT_ENGINE_IPV6_ADDR_P1] + dst.s6_addr32[CHAT_ENGINE_IPV6_ADDR_P2] +
 		dst.s6_addr32[CHAT_ENGINE_IPV6_ADDR_P3] + dst.s6_addr32[CHAT_ENGINE_IPV6_ADDR_P4] +
 		dport + sport;
 	hash = hash + hash / CHAT_ENGINE_HASH_MAX + hash / CHAT_ENGINE_HASH_MAX_16_BIT +
 		hash / CHAT_ENGINE_HASH_MAX_24_BIT;
 	hash = hash % CHAT_ENGINE_HASH_MAX;
 	return (uint8_t) hash;
}

static uint8_t chat_engine_get_hash_cnt(struct sock *pst_sock)
{
 	uint8_t hash_cnt;
 
 	if (chat_engine_is_ipv6_sock(pst_sock)) {
        hash_cnt = chat_engine_hash3_v6(pst_sock->sk_v6_daddr,
 			pst_sock->sk_dport, pst_sock->sk_num);
    } else {
        hash_cnt = chat_engine_hash3_v4(pst_sock->sk_daddr,
 			pst_sock->sk_dport, pst_sock->sk_num);
    }
 	return hash_cnt;
}

static void chat_engine_set_sk_flow(uint8_t id, struct sock *pst_sock, uint32_t type,
                        uint8_t is_acc, uint8_t interface)
{
    uint8_t i;
    uid_t uid;
    if (!pst_sock)
        return;
    uid = pst_sock->sk_uid.val;
    i = chat_engine_get_hash_cnt(pst_sock);
    smartcom_logi("uid[%u] hash[%d] sport[%u]", uid, i, pst_sock->sk_num);
    spin_lock_bh(&g_chat_engine_sk_cache_lock);
    if (g_chat_engine_sk_flow[i].uid == 0) {
        g_chat_engine_sk_flow[i].uid = uid;
        g_chat_engine_sk_flow[i].l4proto = pst_sock->sk_protocol;
        g_chat_engine_sk_flow[i].l3proto = pst_sock->sk_family;
        g_chat_engine_sk_flow[i].sport = pst_sock->sk_num;
        g_chat_engine_sk_flow[i].interface = interface;
        g_chat_engine_sk_flow[i].service_type = type;
        g_chat_engine_sk_flow[i].is_acc = is_acc;
        g_chat_engine_sk_flow[i].flow_feature_id = id;
    }
    spin_unlock_bh(&g_chat_engine_sk_cache_lock);
}

static struct sock *chat_engine_get_suit_sk(struct sk_buff *skb)
{
	struct sock *sk = NULL;
    struct net_device *dev = NULL;
	if (skb == NULL || skb_dst(skb) == NULL || skb_dst(skb)->dev == NULL)
		return NULL;
	sk = skb_to_full_sk(skb);
	if (sk == NULL || (!sk_fullsock(sk)))
		return NULL;

	if (sk->sk_protocol != IPPROTO_TCP)
		return NULL;

    if (sk->sk_state != TCP_SYN_SENT && sk->sk_state != TCP_ESTABLISHED)
 		return NULL;

	return sk;
}

uint8_t chat_engine_get_network_interface_from_skb(struct sk_buff *skb)
{
    uint8_t interface_type;
    struct net_device *dev = NULL;
    if (!skb || skb_dst(skb) == NULL || skb_dst(skb)->dev == NULL) {
        return 0;
    }
    dev = skb_dst(skb)->dev;
    interface_type = 0;
    if (strncmp(dev->name, CHAT_ENGINE_WEB_DS_NET, CHAT_ENGINE_WEB_DS_NET_LEN) == 0) {
        interface_type = CHAT_ENGINE_WEB_DS_NET_INTERFACE;
    } else if (strncmp(dev->name, CHAT_ENGINE_WLAN_NET, CHAT_ENGINE_WEB_DS_NET_LEN) == 0) {
        interface_type = CHAT_ENGINE_WLAN_NET_INTERFACE;
    }
    return interface_type;
}

static bool chat_engine_is_target_thread(struct sock *pst_sock, uid_t uid, uint8_t *service_type,
                    uint8_t *is_acc, uint8_t *id)
{
    uint8_t i, j;
    struct chat_engine_app_info *app_info = NULL;
    struct chat_engine_flow_feature *app_flow = NULL;
    spin_lock_bh(&g_chat_engine_infos_cache_lock);
    for (i = 0; i < CHAT_ENGINE_MAX_APP_NUM; i++) {
        if (g_chat_engine_app_info[i].uid == uid) {
            break;
        }
    }
    if (i >= CHAT_ENGINE_MAX_APP_NUM) {
        spin_unlock_bh(&g_chat_engine_infos_cache_lock);
        return false;
    }
    app_info = &g_chat_engine_app_info[i];
    for (j = 0; j < CHAT_ENGINE_MAX_SERVICE_POLICY_NUM; j++) {
        *is_acc = app_info->service_policy[j].action;
        app_flow = app_info->service_policy[j].flow_feature;
        if (chat_engine_check_thread_name(app_flow, pst_sock->sk_protocol, id)) {
            break;
        }
    }
    if (j >= CHAT_ENGINE_MAX_SERVICE_POLICY_NUM) {
        spin_unlock_bh(&g_chat_engine_infos_cache_lock);
        return false;
    }
    if (*is_acc == CHAT_ENGINE_APP_ACC || (*is_acc && app_info->is_foregound)) {
        *is_acc = CHAT_ENGINE_APP_ACC;
    } else {
        *is_acc = 0;
    }
    *service_type = app_info->service_policy[j].service_type;
    spin_unlock_bh(&g_chat_engine_infos_cache_lock);
    return true;
}

static bool chat_engine_is_target_flow(struct sock *pst_sock, uid_t sock_uid, uint8_t interface)
{
    uint8_t service_type, is_acc, hash_cnt, feature_id;
    if (!pst_sock || !chat_engine_is_valid_uid(sock_uid))
        return false;
    hash_cnt = chat_engine_get_hash_cnt(pst_sock);
    spin_lock_bh(&g_chat_engine_sk_cache_lock);
    if (g_chat_engine_sk_flow[hash_cnt].uid == sock_uid &&
        g_chat_engine_sk_flow[hash_cnt].sport == pst_sock->sk_num) {
        spin_unlock_bh(&g_chat_engine_sk_cache_lock);
        return true;
    }
    spin_unlock_bh(&g_chat_engine_sk_cache_lock);

    if(!chat_engine_is_target_thread(pst_sock, sock_uid, &service_type, &is_acc, &feature_id))
        return false;

    if (is_acc == CHAT_ENGINE_APP_ACC) {
#ifdef CONFIG_HW_HIGH_PRIORITY_LABEL
        smartcom_logi("start accelerate, uid[%u] sport[%u] dev_if[%d] family[%u]", sock_uid,
 			pst_sock->sk_num, interface, pst_sock->sk_family);
        chat_engine_init_app_type(pst_sock);
        chat_engine_set_app_type(pst_sock, is_acc);
#endif
    }

    chat_engine_set_sk_flow(feature_id, pst_sock, service_type, is_acc, interface);
    return true;
}

static u32 chat_engine_get_transport_hdr_len(const struct sk_buff *skb, u8 proto)
{
	if (proto == IPPROTO_UDP)
		return sizeof(struct udphdr);

	return tcp_hdrlen(skb);
}

static u32 chat_engine_get_parse_len(const struct sk_buff *skb, u8 proto)
{
	u32 parse_len = 0;
	u32 hdr_len = chat_engine_get_transport_hdr_len(skb, proto);
	if (skb->len > skb_transport_offset(skb) + hdr_len)
		parse_len = skb->len - skb_transport_offset(skb) - hdr_len;
	return parse_len;
}

static bool chat_engine_is_zero_lineare_room(const struct sk_buff *skb, u8 proto)
{
	if (skb_is_nonlinear(skb) &&
		(skb_headlen(skb) == skb_transport_offset(skb) + chat_engine_get_transport_hdr_len(skb, proto)))
		return true;

	return false;
}

static u8 *chat_engine_get_payload_addr(const struct sk_buff *skb,
	u8 proto, u8 **vaddr, u32 *parse_len)
{
	const skb_frag_t *frag = NULL;
	struct page *page = NULL;
	u8 *payload = NULL;
	if (skb == NULL || vaddr == NULL || parse_len == NULL)
		return payload;

	if (chat_engine_is_zero_lineare_room(skb, proto)) {
		frag = &skb_shinfo(skb)->frags[0];
		page = skb_frag_page(frag);
		*vaddr = kmap_atomic(page);
#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 4, 0)
		payload = *vaddr + frag->page_offset;
#else
		payload = *vaddr + skb_frag_off(frag);
#endif
		*parse_len = skb_frag_size(frag);
	} else {
		payload = skb_transport_header(skb) + chat_engine_get_transport_hdr_len(skb, proto);
		*parse_len = chat_engine_get_parse_len(skb, proto);
	}
	return payload;
}

static void chat_engine_unmap_vaddr(u8 *vaddr)
{
	if (vaddr)
		kunmap_atomic(vaddr);
}

static bool chat_engine_is_key_payload(char *payload, struct chat_engine_key_payload *keypload)
{
    uint8_t i, j;
    int len = 0;

    if (!keypload || !payload)
        return false;
    for (i = 0; i < CHAT_ENGINE_MAX_KEY_PAYLOAD_NUM; i++) {
        len = strlen(keypload[i].payload);
        if (len == 0)
            return false;
        for (j = 0; j < CHAT_ENGINE_PAYLOAD_MIN_LEN - len; j++) {
            if (strncmp(&payload[j], keypload[i].payload, len) == 0) {
                return true;
            }
        }
    }
    return false;
}

static bool chat_engine_is_key_payload_from_uid(char *payload, uid_t uid, uint8_t id, uint8_t service, uint8_t type)
{
    uint8_t i, j;
    struct chat_engine_app_info *app_info = NULL;
    struct chat_engine_key_payload *key_payload = NULL;
    if (id >= CHAT_ENGINE_MAX_SERVICE_FLOW_NUM)
        return false;
    spin_lock_bh(&g_chat_engine_infos_cache_lock);
    for (i = 0; i < CHAT_ENGINE_MAX_APP_NUM; i++) {
        if (g_chat_engine_app_info[i].uid == uid) {
            break;
        }
    }
    if (i >= CHAT_ENGINE_MAX_APP_NUM) {
        spin_unlock_bh(&g_chat_engine_infos_cache_lock);
        return false;
    }
    app_info = &g_chat_engine_app_info[i];
    for (j = 0; j < CHAT_ENGINE_MAX_SERVICE_POLICY_NUM; j++) {
        if (app_info->service_policy[j].service_type == service) {
            break;
        }
    }
    if (j >= CHAT_ENGINE_MAX_SERVICE_POLICY_NUM) {
        spin_unlock_bh(&g_chat_engine_infos_cache_lock);
        return false;
    }
    if (type == APP_UPLINK_TPYE) {
        key_payload = app_info->service_policy[j].flow_feature[id].ul_key_payload;
    } else {
        key_payload = app_info->service_policy[j].flow_feature[id].dl_key_payload;
    }
    if (chat_engine_is_key_payload(payload, key_payload)) {
        spin_unlock_bh(&g_chat_engine_infos_cache_lock);
        return true;
    }
    spin_unlock_bh(&g_chat_engine_infos_cache_lock);
    return false;
}

static void chat_engine_set_key_payload_to_sk_flow(uint8_t num, u32 ack_num, uint32_t len)
{
    int i;
    for (i = 0; i < CHAT_ENGINE_MAX_KEY_SKB_COUNT; i++) {
        if (g_chat_engine_sk_flow[num].uplink_flow[i].expect_type != 0)
            continue;
        smartcom_logi("set uplink hash[%u] key skb  expect ack num %u", num, ack_num);
        g_chat_engine_sk_flow[num].uplink_flow[i].expect_type = 1;
        g_chat_engine_sk_flow[num].uplink_flow[i].ts = jiffies;
        g_chat_engine_sk_flow[num].uplink_flow[i].expect_ack_num = ack_num;
        g_chat_engine_sk_flow[num].uplink_flow[i].payload_len = len;
        return;
    }
}

static void chat_engine_check_key_payload_to_sk_flow(uint8_t num, u32 ack_num)
{
    int i;
    int64_t keyflow_delay;
    uint32_t len;
    for (i = 0; i < CHAT_ENGINE_MAX_KEY_SKB_COUNT; i++) {
        if (g_chat_engine_sk_flow[num].uplink_flow[i].expect_type != 0 &&
            g_chat_engine_sk_flow[num].uplink_flow[i].expect_ack_num == ack_num) {
            keyflow_delay = jiffies - g_chat_engine_sk_flow[num].uplink_flow[i].ts;
            smartcom_logi("flow hash[%u] key skb ack num [%u] delay %u", num, ack_num, keyflow_delay);
            if (keyflow_delay > 0) {
                g_chat_engine_sk_flow[num].keyflow_total_delay += keyflow_delay * CHAT_ENGINE_JIFFIES_TO_MS;
                g_chat_engine_sk_flow[num].keyflow_total_tx++;
            }
            if (keyflow_delay > CHAT_ENGINE_KEY_PAYLOAD_LARGE_DELAY) {
                len = g_chat_engine_sk_flow[num].uplink_flow[i].payload_len;
                g_chat_engine_sk_flow[num].slow_total_delay += keyflow_delay * CHAT_ENGINE_JIFFIES_TO_MS;
                g_chat_engine_sk_flow[num].slow_count++;
            }
            g_chat_engine_sk_flow[num].uplink_flow[i].expect_type = 0;
            return;
        }
    }
}
static void chat_engine_is_acc_skb(uint8_t is_acc, struct sk_buff *skb, uint8_t interface)
{
    if (is_acc != CHAT_ENGINE_APP_ACC || !skb)
        return;
    skb->priority = 6; /* set priority vo*/
    if (interface == CHAT_ENGINE_WLAN_NET_INTERFACE) {
        skb->mark = 0x5a; /*wifi vip mark*/
    }
    return;
}

static unsigned int chat_engine_hook_local_out(void *ops, struct sk_buff *skb, const struct nf_hook_state *state)
{
    struct sock *sk = NULL;
    uint8_t i, net_interface, is_key_payload, feature_id, service_type;
    uid_t uid;
    u8 *vaddr = NULL;
    u8 *payload = NULL;
    u32 payloadlen = 0, tcp_seq;
    struct tcphdr *tcp = NULL;
	if (skb == NULL || skb->sk == NULL)
		return NF_ACCEPT;
    sk = chat_engine_get_suit_sk(skb);
    net_interface = chat_engine_get_network_interface_from_skb(skb);
	if (!sk || (sk->sk_family != AF_INET && sk->sk_family != AF_INET6))
		return NF_ACCEPT;
    uid = sk->sk_uid.val;
    if (!chat_engine_is_target_flow(sk, uid, net_interface))
        return NF_ACCEPT;
    i = chat_engine_get_hash_cnt(sk);
    if (!spin_trylock_bh(&g_chat_engine_sk_cache_lock))
        return NF_ACCEPT;
    if (g_chat_engine_sk_flow[i].uid != uid) {
        spin_unlock_bh(&g_chat_engine_sk_cache_lock);
        return NF_ACCEPT;
    }
    chat_engine_is_acc_skb(g_chat_engine_sk_flow[i].is_acc, skb, net_interface);
    feature_id = g_chat_engine_sk_flow[i].flow_feature_id;
    service_type = g_chat_engine_sk_flow[i].service_type;
    tcp = tcp_hdr(skb);
    if (!tcp || tcp->psh != 1) {
        spin_unlock_bh(&g_chat_engine_sk_cache_lock);
        return NF_ACCEPT;
    }
    payload = chat_engine_get_payload_addr(skb, IPPROTO_TCP, &vaddr, &payloadlen); // need unmap_vaddr
    if (payloadlen == 0 || payloadlen < CHAT_ENGINE_PAYLOAD_MIN_LEN || payload == NULL) {
        chat_engine_unmap_vaddr(vaddr);
        spin_unlock_bh(&g_chat_engine_sk_cache_lock);
        return NF_ACCEPT;
    }
    is_key_payload = chat_engine_is_key_payload_from_uid(payload, uid, feature_id, service_type, APP_UPLINK_TPYE);
    chat_engine_unmap_vaddr(vaddr);
    if (is_key_payload) {
        tcp_seq = ntohl(tcp->seq);
        chat_engine_set_key_payload_to_sk_flow(i, tcp_seq + payloadlen, payloadlen);
    }
    spin_unlock_bh(&g_chat_engine_sk_cache_lock);
    return NF_ACCEPT;
}

static bool chat_engine_skb_has_target_flow(struct sock *pst_sock, uid_t sock_uid)
{
    uint8_t hash_cnt;
    if (!pst_sock || !chat_engine_is_valid_uid(sock_uid))
        return false;
    hash_cnt = chat_engine_get_hash_cnt(pst_sock);
    spin_lock_bh(&g_chat_engine_sk_cache_lock);
    if (g_chat_engine_sk_flow[hash_cnt].uid == sock_uid &&
        g_chat_engine_sk_flow[hash_cnt].sport == pst_sock->sk_num) {
        spin_unlock_bh(&g_chat_engine_sk_cache_lock);
        return true;
    }
    spin_unlock_bh(&g_chat_engine_sk_cache_lock);
    return false;
}

static unsigned int chat_engine_hook_local_in(void *ops, struct sk_buff *skb, const struct nf_hook_state *state)
{
    struct sock *sk = NULL;
    uint8_t i, net_interface, is_key_payload, feature_id, service_type;
    uid_t uid;
    struct tcphdr *tcp = NULL;
    u8 *vaddr = NULL;
    u8 *payload = NULL;
    u32 payloadlen = 0, tcp_ack;
	if (skb == NULL || skb->sk == NULL)
		return NF_ACCEPT;
    sk = chat_engine_get_suit_sk(skb);
    net_interface = chat_engine_get_network_interface_from_skb(skb);
	if (!sk || (sk->sk_family != AF_INET && sk->sk_family != AF_INET6))
		return NF_ACCEPT;
    uid = sk->sk_uid.val;
    i = chat_engine_get_hash_cnt(sk);
    if (!chat_engine_skb_has_target_flow(sk, uid))
        return NF_ACCEPT;
    tcp = tcp_hdr(skb);
    feature_id = g_chat_engine_sk_flow[i].flow_feature_id;
    service_type = g_chat_engine_sk_flow[i].service_type;
    if (!tcp || tcp->syn == 1 || tcp->ack != 1 || !spin_trylock_bh(&g_chat_engine_sk_cache_lock))
        return NF_ACCEPT;
    if (tcp->psh == 1) {
        payload = chat_engine_get_payload_addr(skb, IPPROTO_TCP, &vaddr, &payloadlen); // need unmap_vaddr
        if (payloadlen == 0 || payloadlen < CHAT_ENGINE_PAYLOAD_MIN_LEN || payload == NULL) {
            chat_engine_unmap_vaddr(vaddr);
            spin_unlock_bh(&g_chat_engine_sk_cache_lock);
            return NF_ACCEPT;
        }
        is_key_payload = chat_engine_is_key_payload_from_uid(payload, uid,
                                        feature_id, service_type, APP_DOWNLINK_TPYE);
        chat_engine_unmap_vaddr(vaddr);
        if (is_key_payload) {
            tcp_ack = ntohl(tcp->ack_seq);
            chat_engine_check_key_payload_to_sk_flow(i, tcp_ack);
        }
    }
    spin_unlock_bh(&g_chat_engine_sk_cache_lock);
    return NF_ACCEPT;
}

static struct nf_hook_ops net_hooks[] = {
	{
		.hook = chat_engine_hook_local_out,
		.pf = NFPROTO_IPV4,
		.hooknum = NF_INET_LOCAL_OUT,
		.priority = NF_IP_PRI_FILTER + 1,
	},
	{
		.hook = chat_engine_hook_local_out,
		.pf = NFPROTO_IPV6,
		.hooknum = NF_INET_LOCAL_OUT,
		.priority = NF_IP_PRI_FILTER + 1,
	},
	{
		.hook = chat_engine_hook_local_in,
		.pf = NFPROTO_IPV4,
		.hooknum = NF_INET_LOCAL_IN,
		.priority = NF_IP_PRI_FILTER + 1,
	},
	{
		.hook = chat_engine_hook_local_in,
		.pf = NFPROTO_IPV6,
		.hooknum = NF_INET_LOCAL_IN,
		.priority = NF_IP_PRI_FILTER + 1,
	},
};

void smartcom_chat_engine_init(void)
{
    int ret;
	spin_lock_init(&g_chat_engine_infos_cache_lock);
    spin_lock_init(&g_chat_engine_sk_cache_lock);
	chat_engine_clear_all_data();
    ret = nf_register_net_hooks(&init_net, net_hooks, ARRAY_SIZE(net_hooks));
	if (ret) {
		smartcom_loge("chat_engine register hook error ret=%d", ret);
	}
    g_chat_engine_start_time = jiffies;
    chat_engine_prefetch_init();
}

void smartcom_chat_engine_deinit(void)
{
    chat_engine_clear_all_data();
    chat_engine_prefetch_deinit();
}

static bool chat_engine_flow_feature_valid(struct chat_engine_flow_feature *flow_feature)
{
    uint32_t i;
    for (i = 0; i < CHAT_ENGINE_MAX_SERVICE_FLOW_NUM; i++) {
        if (flow_feature[i].l4protocol < CHAT_ENGINE_PROTOCOL_INVAILD) {
            smartcom_loge("protocol[%d] error , %u", flow_feature[i].l4protocol);
            return false;
        }
    }
    return true;
}

static bool chat_engine_app_info_valid(struct chat_engine_app_info *app_info)
{
    uint32_t i;
    if (!app_info || !chat_engine_is_valid_uid(app_info->uid)) {
 		smartcom_loge("input error or uid[%u] error", app_info->uid);
 		return false;
    }
    for (i = 0; i < CHAT_ENGINE_MAX_SERVICE_POLICY_NUM; i++) {
        if (app_info->service_policy[i].service_type > CHAT_ENGINE_MAX_SERVICE_TYPE) {
            smartcom_loge("service type error, %u", app_info->service_policy[i].service_type);
            return false;
        }
        if (app_info->service_policy[i].action > CHAT_ENGINE_MAX_ACTION_TYPE) {
            smartcom_loge("action error, %u", app_info->service_policy[i].action);
            return false;
        }
        if(!chat_engine_flow_feature_valid(app_info->service_policy[i].flow_feature))
            return false;
    }
    return true;
}

static void chat_engine_hex_to_string(char *hex, uint32_t length, char *str)
{
    uint32_t i;
    char *p, *p2;
    if (str == NULL || length == 0) {
        smartcom_loge("input error!");
        return;
    }
    for (i = 0; i < length; i += CHAT_ENGINE_NUM_TWO) {
        p = hex + i;
        p2 = p + 1;
        if (*p > '9') {
            *p += CHAT_ENGINE_NUM_NINE;
        }
        if (*p2 > '9') {
            *p2 += CHAT_ENGINE_NUM_NINE;
        }
        *(str + i / CHAT_ENGINE_NUM_TWO) = (*p2 & 0x0f) | ((*p & 0x0f) << CHAT_ENGINE_NUM_FOUR);
    }
}

static void chat_engine_set_app_info_from_key_payload(struct chat_engine_key_payload *dst_payload,
                        struct chat_engine_key_payload *src_payload)
{
    uint32_t i, len;
    errno_t err;
    char str[CHAT_ENGINE_MAX_PAYLOAD_LEN];
    if (!dst_payload || !src_payload) {
        smartcom_loge("payload is null");
        return;
    }
    for (i = 0; i < CHAT_ENGINE_MAX_KEY_PAYLOAD_NUM; i++) {
        len = strlen(src_payload[i].payload);
        if (len == 0)
            continue;
        chat_engine_hex_to_string(src_payload[i].payload, len, str);
        err = memcpy_s(dst_payload[i].payload, CHAT_ENGINE_MAX_PAYLOAD_LEN,
                                    str, CHAT_ENGINE_MAX_PAYLOAD_LEN);
        if (err != EOK)
 		    smartcom_loge("copy payload: %s fail", src_payload[i].payload);
    }
}

static void chat_engine_set_app_info_from_flow_feature(uint32_t num, uint32_t policy_num,
                            struct chat_engine_flow_feature *flow_feature)
{
    struct chat_engine_flow_feature *app_flow = NULL;
    uint32_t i;
    errno_t err;
    if (!flow_feature || num >= CHAT_ENGINE_MAX_APP_NUM || policy_num >= CHAT_ENGINE_MAX_SERVICE_POLICY_NUM) {
        smartcom_loge("input param is error");
        return;
    }
    app_flow = g_chat_engine_app_info[num].service_policy[policy_num].flow_feature;

    for (i = 0; i < CHAT_ENGINE_MAX_SERVICE_FLOW_NUM; i++) {
        if (flow_feature[i].l4protocol == CHAT_ENGINE_PROTOCOL_INVAILD)
            return;
        app_flow[i].l4protocol = flow_feature[i].l4protocol;
        err = memcpy_s(app_flow[i].thread_name, CHAT_ENGINE_MAX_THREAD_NAME_LEN,
                                    flow_feature[i].thread_name, CHAT_ENGINE_MAX_THREAD_NAME_LEN);
        smartcom_logi("set l4protocol[%d] thread name[%s]", flow_feature[i].l4protocol, flow_feature[i].thread_name);
        if (err != EOK)
 		    smartcom_loge("copy thread name: %s fail", flow_feature[i].thread_name);
        chat_engine_set_app_info_from_key_payload(app_flow[i].ul_key_payload, flow_feature[i].ul_key_payload);
        chat_engine_set_app_info_from_key_payload(app_flow[i].dl_key_payload, flow_feature[i].dl_key_payload);
    }
}

static void chat_engine_set_app_info_from_app_policy(uint32_t num, struct chat_engine_service_policy *service_policy)
{
    uint32_t i;
    if (!service_policy || num >= CHAT_ENGINE_MAX_APP_NUM) {
        smartcom_loge("policy is null, or invalid app num or policy num");
        return;
    }
    for (i = 0; i < CHAT_ENGINE_MAX_SERVICE_POLICY_NUM; i++) {
        if (service_policy[i].service_type == 0)
            return;
        g_chat_engine_app_info[num].service_policy[i].service_type = service_policy[i].service_type;
        g_chat_engine_app_info[num].service_policy[i].action = service_policy[i].action;
        smartcom_logi("set action[%d]", service_policy[i].action);
        chat_engine_set_app_info_from_flow_feature(num, i, service_policy[i].flow_feature);
    }
    return;
}

static void chat_engine_clear_stat_infos(void)
{
    int i, j;
    for (i = 0; i < CHAT_ENGINE_NET_INTERFACE_MAX; i++) {
        for (j = 0; j < CHAT_ENGINE_MAX_APP_NUM; j++) {
            memset_s(g_chat_engine_stat_infos[i].report_app_stat[j].service_stat,
                    sizeof(struct chat_engine_stat_info) * CHAT_ENGINE_MAX_SERVICE_TYPE,
                    0, sizeof(struct chat_engine_stat_info) * CHAT_ENGINE_MAX_SERVICE_TYPE);
        }
    }
}

static void chat_engine_report(void)
{
	unsigned long cur_time = 0;
    cur_time = jiffies;
    if (g_chat_engine_start_time != 0 && cur_time > g_chat_engine_start_time + CHAT_ENGINE_CHECK_TIME) {
        g_chat_engine_start_time = jiffies;
    } else {
        smartcom_logi("chat engine report is not time!");
        return;
    }
    smartcom_logi("chat engine report");
	smartcom_send_msg2daemon(NETLINK_SMARTCOM_KD_CHAT_ENGINE_STAT_INFO, (const void *)g_chat_engine_stat_infos,
            sizeof(struct chat_engine_stat_infos_list) * CHAT_ENGINE_NET_INTERFACE_MAX);
    chat_engine_clear_stat_infos();
    return;
}

static void chat_engine_set_stat_info(uid_t uid)
{
    int i, j;
    for (i = 0; i < CHAT_ENGINE_NET_INTERFACE_MAX; i++) {
        for (j = 0; j < CHAT_ENGINE_MAX_APP_NUM; j++) {
            if (g_chat_engine_stat_infos[i].report_app_stat[j].uid == uid)
                return;
        }
    }
    for (i = 0; i < CHAT_ENGINE_NET_INTERFACE_MAX; i++) {
        for (j = 0; j < CHAT_ENGINE_MAX_APP_NUM; j++) {
            if (g_chat_engine_stat_infos[i].report_app_stat[j].uid == 0) {
                g_chat_engine_stat_infos[i].report_app_stat[j].uid = uid;
                break;
            }
        }
    }
    return;
}

static void chat_engine_start(const uint8_t *data, uint16_t len)
{
    struct chat_engine_app_info *app_info = NULL;
    uint32_t i;
    if (!data || (len != sizeof(struct chat_engine_app_info))) {
        smartcom_loge("input len error expect: %zu, real: %u", sizeof(struct chat_engine_app_info), len);
        return;
    }
    app_info = (struct chat_engine_app_info *)data;
 	if (!chat_engine_app_info_valid(app_info))
 		return;
    chat_engine_set_stat_info(app_info->uid);
    spin_lock_bh(&g_chat_engine_infos_cache_lock);
    for (i = 0; i < CHAT_ENGINE_MAX_APP_NUM; i++) {
        if (g_chat_engine_app_info[i].uid == app_info->uid) {
            smartcom_logi("uid[%u] policy is exist", app_info->uid);
            spin_unlock_bh(&g_chat_engine_infos_cache_lock);
            return;
        }
    }
    for (i = 0; i < CHAT_ENGINE_MAX_APP_NUM; i++) {
        if (g_chat_engine_app_info[i].uid == 0) {
            g_chat_engine_app_info[i].uid = app_info->uid;
            g_chat_engine_app_info[i].is_foregound = app_info->is_foregound;
            chat_engine_set_app_info_from_app_policy(i, app_info->service_policy);
            smartcom_logi("uid[%u] set policy sucess, is_foregound %d", app_info->uid, app_info->is_foregound);
            spin_unlock_bh(&g_chat_engine_infos_cache_lock);
            chat_engine_report();
            return;
        }
    }
    spin_unlock_bh(&g_chat_engine_infos_cache_lock);
    smartcom_loge("uid[%u] set policy failed", app_info->uid);
    return;
}

static void chat_engine_clear_app_info(uint32_t num)
{
    if (num >= CHAT_ENGINE_MAX_APP_NUM)
        return;
	memset_s(&g_chat_engine_app_info[num], sizeof(struct chat_engine_app_info),
                    0, sizeof(struct chat_engine_app_info));
}

static void chat_engine_stop(const uint8_t *data, uint16_t len)
{
    uint32_t i;
    uid_t *uid = NULL;
    if (!data || (len != sizeof(uid_t))) {
        smartcom_loge("input len error expect: %zu, real: %u", sizeof(uid_t), len);
        return;
    }
    uid = (uid_t *)data;
    smartcom_logi("input uid[%u]", *uid);
    spin_lock_bh(&g_chat_engine_infos_cache_lock);
    for (i = 0; i < CHAT_ENGINE_MAX_APP_NUM; i++) {
        if (g_chat_engine_app_info[i].uid == *uid) {
            chat_engine_clear_app_info(i);
            smartcom_logi("uid[%u] app info clear", *uid);
            break;
        }
    }
    spin_unlock_bh(&g_chat_engine_infos_cache_lock);
    chat_engine_report();
}

static void chat_engine_update(const uint8_t *data, uint16_t len)
{
    uint32_t i;
    struct chat_engine_update_app__info *app_info = NULL;
    if (!data || (len != sizeof(struct chat_engine_update_app__info))) {
        smartcom_loge("input len error expect: %zu, real: %u",
                        sizeof(struct chat_engine_update_app__info), len);
        return;
    }
    app_info = (struct chat_engine_update_app__info *)data;
    spin_lock_bh(&g_chat_engine_infos_cache_lock);
    for (i = 0; i < CHAT_ENGINE_MAX_APP_NUM; i++) {
        if (g_chat_engine_app_info[i].uid == app_info->uid) {
            g_chat_engine_app_info[i].is_foregound = app_info->is_foregound;
            smartcom_logi("update uid[%u] foregound info: %d", app_info->uid, app_info->is_foregound);
            break;
        }
    }
    spin_unlock_bh(&g_chat_engine_infos_cache_lock);
}

void smartcom_chat_engine_event_process(int32_t event, uint8_t *pdata, uint16_t len)
{
    smartcom_logi("received message: %d", event);
    switch (event) {
	case NETLINK_SMARTCOM_DK_CHAT_ENGINE_START:
		chat_engine_start(pdata, len);
		break;
	case NETLINK_SMARTCOM_DK_CHAT_ENGINE_STOP:
		chat_engine_stop(pdata, len);
		break;
	case NETLINK_SMARTCOM_DK_CHAT_ENGINE_UPDATE:
		chat_engine_update(pdata, len);
		break;
	case NETLINK_SMARTCOM_DK_CHAT_ENGINE_PREFETCH_START:
		chat_engine_prefetch_start(pdata, len);
		break;
	case NETLINK_SMARTCOM_DK_CHAT_ENGINE_PREFETCH_STOP:
		chat_engine_prefetch_stop(pdata, len);
		break;
	default:
		break;
	}
}

static void chat_engine_clear_sk_flow(uint8_t num)
{
	memset_s(&g_chat_engine_sk_flow[num], sizeof(struct chat_engine_sk_flow),
                    0, sizeof(struct chat_engine_sk_flow));
}

static void chat_engine_record_stat_infos(struct chat_engine_stat_info *stat_info,
                struct chat_engine_sk_flow *sk_flow)
{
    if (!sk_flow || !stat_info)
        return;
    if (sk_flow->l3proto == AF_INET) {
        stat_info->app_pkg_count_v4 += sk_flow->keyflow_total_tx;
        stat_info->app_large_delay_count_v4 += sk_flow->slow_count;
        stat_info->app_total_delay_v4 += sk_flow->keyflow_total_delay;
        stat_info->app_large_total_delay_v4 += sk_flow->slow_total_delay;
        stat_info->flow_cnt_v4++;
    } else if (sk_flow->l3proto == AF_INET6) {
        stat_info->app_pkg_count_v6 += sk_flow->keyflow_total_tx;
        stat_info->app_large_delay_count_v6 += sk_flow->slow_count;
        stat_info->app_total_delay_v6 += sk_flow->keyflow_total_delay;
        stat_info->app_large_total_delay_v6 += sk_flow->slow_total_delay;
        stat_info->flow_cnt_v6++;
    }
}

void smartcom_chat_engine_tcp_fallback(struct sock *sk, int state)
{
    uint8_t oldstate = 0;
    uid_t uid;
    uint8_t hash_cnt, i, service_type, interface;
    struct chat_engine_stat_info *tmp;
	if (sk == NULL || (!sk_fullsock(sk)))
		return;
	if (sk->sk_protocol != IPPROTO_TCP)
		return;
    oldstate = sk->sk_state;
    if ((oldstate == TCP_ESTABLISHED && state != TCP_ESTABLISHED) ||
        (oldstate == TCP_SYN_SENT && state != TCP_ESTABLISHED)) {
        uid = sk->sk_uid.val;
        hash_cnt = chat_engine_get_hash_cnt(sk);
        spin_lock_bh(&g_chat_engine_sk_cache_lock);
        if (g_chat_engine_sk_flow[hash_cnt].uid != uid ||
            g_chat_engine_sk_flow[hash_cnt].sport != sk->sk_num ||
            g_chat_engine_sk_flow[hash_cnt].interface == 0 ||
            g_chat_engine_sk_flow[hash_cnt].interface > CHAT_ENGINE_WLAN_NET_INTERFACE) {
            spin_unlock_bh(&g_chat_engine_sk_cache_lock);
            return;
        }
        if (oldstate == TCP_SYN_SENT) {
            chat_engine_clear_sk_flow(hash_cnt);
            spin_unlock_bh(&g_chat_engine_sk_cache_lock);
            return;
        }
        smartcom_logi("uid[%u] hash[%d] is close", uid, hash_cnt);
        interface = g_chat_engine_sk_flow[hash_cnt].interface;
        for (i = 0; i < CHAT_ENGINE_MAX_APP_NUM; i++) {
            if (g_chat_engine_stat_infos[interface - 1].report_app_stat[i].uid == uid) {
                service_type = g_chat_engine_sk_flow[hash_cnt].service_type;
                tmp = &(g_chat_engine_stat_infos[interface - 1].report_app_stat[i].service_stat[service_type]);
                chat_engine_record_stat_infos(tmp, &(g_chat_engine_sk_flow[hash_cnt]));
            }
        }
        chat_engine_clear_sk_flow(hash_cnt);
        spin_unlock_bh(&g_chat_engine_sk_cache_lock);
    }
    return;
}
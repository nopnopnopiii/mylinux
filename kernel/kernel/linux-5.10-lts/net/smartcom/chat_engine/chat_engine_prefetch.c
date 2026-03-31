/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 */
#include "chat_engine_prefetch.h"
#include "chat_engine.h"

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
#include <linux/time.h>

#ifdef CONFIG_LIBLINUX
#include "../../../samples/ldk/libdh_linux.h"
#endif

#include "../smartcom_netlink.h"

#undef HWLOG_TAG
#define HWLOG_TAG chat_engine_prefetch
HWLOG_REGIST();

static spinlock_t g_chat_engine_prefetch_sk;
struct chat_engine_prefetch_sk_flow g_chat_engine_prefetch_sk_flow[CHAT_ENGINE_PREFETCH_MAX_SK_NUM];

struct chat_engine_prefetch_stat_infos_list g_chat_engine_prefetch_info[CHAT_ENGINE_NET_INTERFACE_MAX];

static inline bool chat_engine_prefetch_is_valid_uid(uid_t uid)
{
	/* if uid less than 100 * 20000, it is not a normal app */
	return (uid >= UID_APP);
}

static void chat_engine_prefetch_set_key_flow(uid_t uid, uint8_t net_interface, uint32_t sport,
                uint8_t thread_type, uint32_t dport)
{
    int i;
    if (!chat_engine_prefetch_is_valid_uid(uid) || net_interface > CHAT_ENGINE_NET_INTERFACE_MAX)
        return;
    for (i = 0; i < CHAT_ENGINE_PREFETCH_MAX_SK_NUM; i++) {
        if (g_chat_engine_prefetch_sk_flow[i].uid == uid && g_chat_engine_prefetch_sk_flow[i].sport == sport)
            break;
        if (g_chat_engine_prefetch_sk_flow[i].uid == 0 && g_chat_engine_prefetch_sk_flow[i].sport == 0) {
            g_chat_engine_prefetch_sk_flow[i].uid = uid;
            g_chat_engine_prefetch_sk_flow[i].interface = net_interface;
            g_chat_engine_prefetch_sk_flow[i].sport = sport;
            g_chat_engine_prefetch_sk_flow[i].dport = dport;
            g_chat_engine_prefetch_sk_flow[i].thread_type = thread_type;
            break;
        }
    }
    return;
}

static void chat_engine_prefetch_check_target_thread(uid_t uid, uint8_t net_interface,
                    uint32_t sport, uint32_t dport)
{
    uint32_t i;
    char comm[CHAT_ENGINE_MAX_THREAD_NAME_LEN];
#ifdef CONFIG_LIBLINUX
    current_thread_name_fill(comm, CHAT_ENGINE_MAX_THREAD_NAME_LEN);
#endif
    if (strncmp(CHAT_ENGINE_PREFETCH_THREAD_NAME_ONE, comm, CHAT_ENGINE_MAX_THREAD_NAME_LEN) == 0) {
        smartcom_logi("longnetlink uid[%u] sport[%u] netinterface[%d] dport[%u]", uid, sport, net_interface, dport);
        chat_engine_prefetch_set_key_flow(uid, net_interface, sport, CHAT_ENGINE_PREFETCH_THREAD_TYPE_LONG, dport);
    } else if (strncmp(CHAT_ENGINE_PREFETCH_THREAD_NAME_TWO, comm, CHAT_ENGINE_MAX_THREAD_NAME_LEN) == 0) {
        smartcom_logi("shortnetlink uid[%u] sport[%u] netinterface[%d] dport[%u]", uid, sport, net_interface, dport);
        chat_engine_prefetch_set_key_flow(uid, net_interface, sport, CHAT_ENGINE_PREFETCH_THREAD_TYPE_SHROT, dport);
    }
    return;
}

static uint8_t chat_engine_prefetch_get_deley_level(int64_t delay)
{
    uint8_t level = 0;
    if (delay < 50) { /* delay in 500ms */
        level = CHAT_ENGINE_PREFETCH_DELAY_LEVEL_ZERO;
    } else if (delay >= 50 && delay < 100) { /* delay from 500ms to 1000ms */
        level = CHAT_ENGINE_PREFETCH_DELAY_LEVEL_ONE;
    } else if (delay >= 100 && delay < 200) { /* delay from 1000ms to 2000ms */
        level = CHAT_ENGINE_PREFETCH_DELAY_LEVEL_TWO;
    } else if (delay >= 200 && delay < 500) { /* delay from 2000ms to 5000ms */
        level = CHAT_ENGINE_PREFETCH_DELAY_LEVEL_THREE;
    } else if (delay >= 500 && delay < 1000) { /* delay from 5000ms to 10000ms */
        level = CHAT_ENGINE_PREFETCH_DELAY_LEVEL_FOUR;
    } else if (delay >= 1000 && delay < 1500) { /* delay from 10000ms to 15000ms */
        level = CHAT_ENGINE_PREFETCH_DELAY_LEVEL_FIVE;
    } else { /* delay more than 15000ms */
        level = CHAT_ENGINE_PREFETCH_DELAY_LEVEL_SIX;
    }
    return level;
}

static void chat_engine_prefetch_set_skb_to_flow(struct chat_engine_prefetch_sk_flow *flow, u32 tcp_ack)
{
    int64_t delay;
    uint8_t delay_level = 0;
    if (!flow)
        return;
    if (flow->first_ack_num != 0) {
        delay = jiffies - flow->time;
        delay_level = chat_engine_prefetch_get_deley_level(delay);
        smartcom_logi("delay[%u]", delay);
        if (tcp_ack > flow->last_ack_num) {
            flow->last_ack_num = tcp_ack;
        } else {
            flow->skb_stat[delay_level].err_count++;
        }
        flow->skb_stat[delay_level].recv_count++;
    } else {
        flow->first_ack_num = tcp_ack;
        flow->fisrt_pkg_time = jiffies;
        smartcom_logi("fisrt_pkg_time[%lu]", flow->fisrt_pkg_time);
    }
    flow->time = jiffies;
    smartcom_logi("uid[%u] port[%u] skb ack num [%u] time[%lu]", flow->uid, flow->sport, tcp_ack, flow->time);
}

static void chat_engine_prefetch_is_target_skb(uid_t uid, uint32_t sport, u32 tcp_ack, uint32_t dport)
{
    int i;
    int64_t delay;
    uint8_t delay_level = 0;
    for (i = 0; i < CHAT_ENGINE_PREFETCH_MAX_SK_NUM; i++) {
        if (g_chat_engine_prefetch_sk_flow[i].uid == uid && g_chat_engine_prefetch_sk_flow[i].sport == sport &&
            g_chat_engine_prefetch_sk_flow[i].dport == dport) {
            chat_engine_prefetch_set_skb_to_flow(&g_chat_engine_prefetch_sk_flow[i], tcp_ack);
            break;
        }
    }
    return;
}

static bool chat_engine_prefetch_is_target_uid(uid_t uid)
{
    int i, j;
    if (!chat_engine_prefetch_is_valid_uid(uid)) {
        return false;
    }
    for (i = 0; i < CHAT_ENGINE_NET_INTERFACE_MAX; i++) {
        for (j = 0; j < CHAT_ENGINE_PREFETCH_MAX_APP_NUM; j++) {
            if (g_chat_engine_prefetch_info[i].report_app_stat[j].uid == uid) {
                return true;
            }
        }
    }
    return false;
}

static unsigned int chat_engine_prefetch_hook_local_out(void *ops, struct sk_buff *skb,
                                const struct nf_hook_state *state)
{
    struct sock *sk = NULL;
    struct tcphdr *tcp = NULL;
    uint8_t net_interface;
    uid_t uid;
    u32 tcp_ack;
	if (skb == NULL || skb->sk == NULL || skb_dst(skb) == NULL || skb_dst(skb)->dev == NULL)
		return NF_ACCEPT;
    sk = skb_to_full_sk(skb);
	if (sk == NULL || (!sk_fullsock(sk)) || sk->sk_protocol != IPPROTO_TCP)
		return NF_ACCEPT;
    net_interface = chat_engine_get_network_interface_from_skb(skb);
    uid = sk->sk_uid.val;
    tcp = tcp_hdr(skb);
    if (!tcp)
        return NF_ACCEPT;
    if (!spin_trylock_bh(&g_chat_engine_prefetch_sk))
        return NF_ACCEPT;
    if (!chat_engine_prefetch_is_target_uid(uid)) {
        spin_unlock_bh(&g_chat_engine_prefetch_sk);
        return NF_ACCEPT;
    }
    if (tcp->syn == 1 || tcp->psh == 1) {
        chat_engine_prefetch_check_target_thread(uid, net_interface, sk->sk_num, ntohs(sk->sk_dport));
    } else if (tcp->ack == 1 && tcp->psh != 1 && tcp->rst != 1) {
        tcp_ack = ntohl(tcp->ack_seq);
        chat_engine_prefetch_is_target_skb(uid, sk->sk_num, tcp_ack, ntohs(sk->sk_dport));
    }
    spin_unlock_bh(&g_chat_engine_prefetch_sk);
    return NF_ACCEPT;
}

static struct nf_hook_ops prefetch_net_hooks[] = {
	{
		.hook = chat_engine_prefetch_hook_local_out,
		.pf = NFPROTO_IPV4,
		.hooknum = NF_INET_LOCAL_OUT,
		.priority = NF_IP_PRI_FILTER + 1,
	},
	{
		.hook = chat_engine_prefetch_hook_local_out,
		.pf = NFPROTO_IPV6,
		.hooknum = NF_INET_LOCAL_OUT,
		.priority = NF_IP_PRI_FILTER + 1,
	},
};

static void chat_engine_prefetch_clear_uid_data(uid_t uid)
{
    int i, j;
    for (i = 0; i < CHAT_ENGINE_NET_INTERFACE_MAX; i++) {
        for (j = 0; j < CHAT_ENGINE_PREFETCH_MAX_APP_NUM; j++) {
            if (g_chat_engine_prefetch_info[i].report_app_stat[j].uid == uid) {
                memset_s(&(g_chat_engine_prefetch_info[i].report_app_stat[j]),
                    sizeof(struct chat_engine_prefetch_stat_infos),
                    0, sizeof(struct chat_engine_prefetch_stat_infos));
            }
        }
    }
}

static void chat_engine_prefetch_clear_all_data(void)
{
	memset_s(g_chat_engine_prefetch_sk_flow,
            sizeof(struct chat_engine_prefetch_sk_flow) * CHAT_ENGINE_PREFETCH_MAX_SK_NUM,
            0, sizeof(struct chat_engine_prefetch_sk_flow) * CHAT_ENGINE_PREFETCH_MAX_SK_NUM);
    memset_s(g_chat_engine_prefetch_info,
            sizeof(struct chat_engine_prefetch_stat_infos_list) * CHAT_ENGINE_NET_INTERFACE_MAX,
            0, sizeof(struct chat_engine_prefetch_stat_infos_list) * CHAT_ENGINE_NET_INTERFACE_MAX);
}

static void chat_engine_prefetch_set_skb_stat_info(struct chat_engine_prefetch_skb_stat *src,
                        struct chat_engine_prefetch_skb_stat *dst)
{
    int i;
    if (!src || !dst)
        return;
    for (i = 0; i < CHAT_ENGINE_PREFETCH_DELAY_LEVEL; i++) {
        dst[i].recv_count += src[i].recv_count;
        dst[i].err_count += src[i].err_count;
    }
    return;
}

static void chat_engine_prefetch_set_report_info(struct chat_engine_prefetch_sk_flow *flow)
{
    uid_t uid;
    uint8_t interface, thread_type;
    int i;
    uint64_t end_time, current_time;
    struct chat_engine_prefetch_skb_stat *src_skb_stat;
    struct chat_engine_prefetch_skb_stat *dst_skb_stat;
    if (!flow)
        return;
    interface = flow->interface - 1;
    thread_type = flow->thread_type;
    uid = flow->uid;
    if (interface >= CHAT_ENGINE_NET_INTERFACE_MAX)
        return;
    for (i = 0; i < CHAT_ENGINE_PREFETCH_MAX_APP_NUM; i++) {
        if (uid == g_chat_engine_prefetch_info[interface].report_app_stat[i].uid) {
            src_skb_stat = flow->skb_stat;
            current_time = flow->time;
            if (thread_type == CHAT_ENGINE_PREFETCH_THREAD_TYPE_LONG && flow->last_ack_num != 0) {
                g_chat_engine_prefetch_info[interface].report_app_stat[i].long_rcv_payLoad +=
                    flow->last_ack_num - flow->first_ack_num;
                end_time = g_chat_engine_prefetch_info[interface].report_app_stat[i].long_end_time;
                g_chat_engine_prefetch_info[interface].report_app_stat[i].long_end_time =
                                current_time > end_time ? current_time : end_time;

                dst_skb_stat = g_chat_engine_prefetch_info[interface].report_app_stat[i].long_skb_stat;
                chat_engine_prefetch_set_skb_stat_info(src_skb_stat, dst_skb_stat);
            } else if (thread_type == CHAT_ENGINE_PREFETCH_THREAD_TYPE_SHROT && flow->last_ack_num != 0) {
                g_chat_engine_prefetch_info[interface].report_app_stat[i].short_rcv_payLoad +=
                    flow->last_ack_num - flow->first_ack_num;
                end_time = g_chat_engine_prefetch_info[interface].report_app_stat[i].short_end_time;
                g_chat_engine_prefetch_info[interface].report_app_stat[i].short_end_time =
                            current_time > end_time ? current_time : end_time;
                dst_skb_stat = g_chat_engine_prefetch_info[interface].report_app_stat[i].short_skb_stat;
                chat_engine_prefetch_set_skb_stat_info(src_skb_stat, dst_skb_stat);
            }
            break;
        }
    }
    return;
}

static bool chat_engine_prefetch_update_app_info(struct chat_engine_prefetch_stat_infos *report_app_stat,
    struct chat_engine_prefetch_stat_infos *report_info, uint64_t timer)
{
    if (report_app_stat->long_rcv_payLoad > 0 && timer != ULONG_MAX && timer > report_app_stat->start_time) {
        int64_t delay = timer - report_app_stat->start_time;
        uint8_t delay_level = chat_engine_prefetch_get_deley_level(delay);
        smartcom_logi("timer[%lu] delay[%u] delay_level [%u]", timer, delay, delay_level);
        report_app_stat->long_skb_stat[delay_level].recv_count++;
    }
    if (memcpy_s(report_info,
            sizeof(struct chat_engine_prefetch_stat_infos),
            report_app_stat,
            sizeof(struct chat_engine_prefetch_stat_infos)) == 0) {
        smartcom_logi("uid[%u] start_time[%lu] longpload[%lu] shortpayload[%lu] ltime[%lu] stime[%lu]",
            report_info->uid,
            report_info->start_time,
            report_info->long_rcv_payLoad,
            report_info->short_rcv_payLoad,
            report_info->long_end_time,
            report_info->short_end_time);
        return true;
    }
    return false;
}
static void chat_engine_prefetch_send_app_info(uid_t uid, uint64_t timer)
{
    uint32_t i, j;
    int ret;
    struct chat_engine_prefetch_stat_infos report_info[CHAT_ENGINE_NET_INTERFACE_MAX];
    for (i = 0; i < CHAT_ENGINE_NET_INTERFACE_MAX; i++) {
        for (j = 0; j < CHAT_ENGINE_PREFETCH_MAX_APP_NUM; j++) {
            struct chat_engine_prefetch_stat_infos report_app_stat = g_chat_engine_prefetch_info[i].report_app_stat[j];
            if (report_app_stat.uid == uid &&
                chat_engine_prefetch_update_app_info(&report_app_stat, &(report_info[i]), timer)) {
                break;
            }
        }
    }
    chat_engine_prefetch_clear_uid_data(uid);
    smartcom_logi("chat engine prefetch report");
	smartcom_send_msg2daemon(NETLINK_SMARTCOM_KD_CHAT_ENGINE_PREFETCH_STAT_INFO, (const void *)report_info,
            sizeof(struct chat_engine_prefetch_stat_infos) * CHAT_ENGINE_NET_INTERFACE_MAX);
}

void chat_engine_prefetch_init(void)
{
    int ret;
    spin_lock_init(&g_chat_engine_prefetch_sk);
    chat_engine_prefetch_clear_all_data();
    ret = nf_register_net_hooks(&init_net, prefetch_net_hooks, ARRAY_SIZE(prefetch_net_hooks));
	if (ret) {
		smartcom_loge("chat_engine prefetch register hook error ret=%d", ret);
	}
}

void chat_engine_prefetch_start(const uint8_t *data, uint16_t len)
{
    uint32_t i, j;
    uid_t *uid = NULL;
    if (!data || (len != sizeof(uid_t))) {
        smartcom_loge("input len error expect: %zu, real: %u", sizeof(uid_t), len);
        return;
    }
    uid = (uid_t *)data;
    if (!chat_engine_prefetch_is_valid_uid(uid)) {
        smartcom_logi("input error uid[%u]", *uid);
        return;
    }
    spin_lock_bh(&g_chat_engine_prefetch_sk);
    for (i = 0; i < CHAT_ENGINE_PREFETCH_MAX_SK_NUM; i++) {
        if (g_chat_engine_prefetch_sk_flow[i].uid == *uid) {
            memset_s(&g_chat_engine_prefetch_sk_flow[i], sizeof(struct chat_engine_prefetch_sk_flow),
                    0, sizeof(struct chat_engine_prefetch_sk_flow));
        }
    }
    spin_unlock_bh(&g_chat_engine_prefetch_sk);
    for (i = 0; i < CHAT_ENGINE_NET_INTERFACE_MAX; i++) {
        for (j = 0; j < CHAT_ENGINE_PREFETCH_MAX_APP_NUM; j++) {
            if (g_chat_engine_prefetch_info[i].report_app_stat[j].uid == *uid) {
                memset_s(&(g_chat_engine_prefetch_info[i].report_app_stat[j]),
                    sizeof(struct chat_engine_prefetch_stat_infos),
                    0, sizeof(struct chat_engine_prefetch_stat_infos));
            }
        }
    }
    for (i = 0; i < CHAT_ENGINE_NET_INTERFACE_MAX; i++) {
        for (j = 0; j < CHAT_ENGINE_PREFETCH_MAX_APP_NUM; j++) {
            if (g_chat_engine_prefetch_info[i].report_app_stat[j].uid == 0) {
                g_chat_engine_prefetch_info[i].report_app_stat[j].uid = *uid;
                g_chat_engine_prefetch_info[i].report_app_stat[j].start_time = jiffies;
                smartcom_logi("input uid[%u] start time[%lu]",
                            *uid, g_chat_engine_prefetch_info[i].report_app_stat[j].start_time);
                break;
            }
        }
    }
}

void chat_engine_prefetch_stop(const uint8_t *data, uint16_t len)
{
    uint32_t i;
    uid_t *uid = NULL;
    if (!data || (len != sizeof(uid_t))) {
        smartcom_loge("input len error expect: %zu, real: %u", sizeof(uid_t), len);
        return;
    }
    uid = (uid_t *)data;
    if (!chat_engine_prefetch_is_valid_uid(uid)) {
        smartcom_logi("input error uid[%u]", *uid);
        return;
    }
    smartcom_logi("input uid[%u]", *uid);
    spin_lock_bh(&g_chat_engine_prefetch_sk);
    uint64_t timer = ULONG_MAX;
    for (i = 0; i < CHAT_ENGINE_PREFETCH_MAX_SK_NUM; i++) {
        if (g_chat_engine_prefetch_sk_flow[i].uid == *uid) {
            if (g_chat_engine_prefetch_sk_flow[i].fisrt_pkg_time != 0) {
                timer = min(g_chat_engine_prefetch_sk_flow[i].fisrt_pkg_time, timer);
            }
            chat_engine_prefetch_set_report_info(&g_chat_engine_prefetch_sk_flow[i]);
            memset_s(&g_chat_engine_prefetch_sk_flow[i], sizeof(struct chat_engine_prefetch_sk_flow),
                    0, sizeof(struct chat_engine_prefetch_sk_flow));
        }
    }
    chat_engine_prefetch_send_app_info(*uid, timer);
    spin_unlock_bh(&g_chat_engine_prefetch_sk);
    return;
}

void chat_engine_prefetch_deinit(void)
{
	chat_engine_prefetch_clear_all_data();
}
/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 */
#ifndef _CHAT_ENGINE_H
#define _CHAT_ENGINE_H

#include <net/sock.h>
#include <linux/socket.h>
#include <linux/in.h>
#include <linux/in6.h>
#include <linux/netdevice.h>
#include <linux/spinlock.h>

#include "smartcom/smartcom.h"
#include "chat_engine_prefetch.h"
#include "../smartcom_utils.h"

#define CHAT_ENGINE_NUM_TWO 2
#define CHAT_ENGINE_NUM_FOUR 4
#define CHAT_ENGINE_NUM_NINE 9
#define CHAT_ENGINE_HASH_MAX 64
#define CHAT_ENGINE_HASH_MAX_16_BIT 65535
#define CHAT_ENGINE_HASH_MAX_24_BIT 16777216
#define CHAT_ENGINE_IPV6_ADDR_P1 0
#define CHAT_ENGINE_IPV6_ADDR_P2 1
#define CHAT_ENGINE_IPV6_ADDR_P3 2
#define CHAT_ENGINE_IPV6_ADDR_P4 3
#define CHAT_ENGINE_APP_ACC 1
#define CHAT_ENGINE_PROTOCOL_INVAILD (-1)
#define CHAT_ENGINE_MAX_APP_NUM 4
#define CHAT_ENGINE_MAX_SIZE  15
#define CHAT_ENGINE_MAX_SERVICE_POLICY_NUM 4
#define CHAT_ENGINE_MAX_SERVICE_FLOW_NUM 4
#define CHAT_ENGINE_MAX_SERVICE_TYPE 8
#define CHAT_ENGINE_MAX_ACTION_TYPE 8
#define CHAT_ENGINE_MAX_THREAD_NAME_LEN 16
#define CHAT_ENGINE_MAX_KEY_PAYLOAD_NUM 4
#define CHAT_ENGINE_MAX_PAYLOAD_LEN 16
#define CHAT_ENGINE_MAX_KEY_SKB_COUNT 64
#define CHAT_ENGINE_MAX_KEY_SK_NUM 64
#define CHAT_ENGINE_TCP_BITMAP 0x01
#define CHAT_ENGINE_UDP_BITMAP 0x02
#define CHAT_ENGINE_WEB_DS_NET "rmnet"
#define CHAT_ENGINE_WEB_DS_NET_LEN 5
#define CHAT_ENGINE_WEB_DS_NET_INTERFACE 1
#define CHAT_ENGINE_WLAN_NET "wlan0"
#define CHAT_ENGINE_WLAN_NET_INTERFACE 2
#define CHAT_ENGINE_NET_INTERFACE_MAX 2
#define CHAT_ENGINE_PAYLOAD_MIN_LEN 20
#define CHAT_ENGINE_KEY_PAYLOAD_LARGE_DELAY 300
#define CHAT_ENGINE_CHECK_TIME (12 * 60 * 60 * HZ)
#define CHAT_ENGINE_JIFFIES_TO_MS 10

#ifdef CONFIG_HW_HIGH_PRIORITY_LABEL
#define chat_engine_set_app_type(sk, value) \
 	{ \
 		(sk)->__sk_common.skc_hwdpi_mark |= (value << 8); \
 	}

#define chat_engine_init_app_type(sk) \
 	{ \
 	    (sk)->__sk_common.skc_hwdpi_mark &= (0xFFFF00FF); \
 	}
#endif

typedef enum {
    APP_UPLINK_TPYE = 1,
    APP_DOWNLINK_TPYE
 } smartcom_chat_engine_dir_type;

struct chat_engine_key_payload {
    char payload[CHAT_ENGINE_MAX_PAYLOAD_LEN];
};

struct chat_engine_flow_feature {
    char thread_name[CHAT_ENGINE_MAX_THREAD_NAME_LEN];
    int16_t l4protocol;
    struct chat_engine_key_payload ul_key_payload[CHAT_ENGINE_MAX_KEY_PAYLOAD_NUM];
    struct chat_engine_key_payload dl_key_payload[CHAT_ENGINE_MAX_KEY_PAYLOAD_NUM];
};

struct chat_engine_service_policy {
    uint8_t service_type;
    uint8_t action;
    struct chat_engine_flow_feature flow_feature[CHAT_ENGINE_MAX_SERVICE_FLOW_NUM];
};

struct chat_engine_app_info {
    uid_t uid;
    uint8_t is_foregound;
    struct chat_engine_service_policy service_policy[CHAT_ENGINE_MAX_SERVICE_POLICY_NUM];
};

struct chat_engine_update_app__info {
    uid_t uid;
    uint8_t is_foregound;
};

struct chat_engine_uplink_flow {
    uint64_t ts;
    uint8_t expect_type;
    uint32_t expect_ack_num;
    uint32_t payload_len;
};

struct chat_engine_sk_flow {
    uid_t uid;
    uint8_t l3proto;
    uint8_t l4proto;
    uint8_t interface;
    uint32_t sport;
    uint8_t service_type;
    uint8_t is_acc;
    uint8_t flow_feature_id;
    struct chat_engine_uplink_flow uplink_flow[CHAT_ENGINE_MAX_KEY_SKB_COUNT]; /*key skb param*/
    uint64_t keyflow_total_delay;  /*send key skb total delay*/
    uint64_t keyflow_total_tx;  /*send key skb num*/
    uint64_t slow_count;  /*send key skb large delay count*/
    uint64_t slow_total_delay;  /*send large delay skb total delay*/
    uint64_t slow_first_ts;  /*send first key skb timestamp*/
};

struct chat_engine_stat_info {
    uint64_t app_pkg_count_v4; /*send skb num on ipv4*/
    uint64_t app_large_delay_count_v4; /*send large delay skb num on ipv4*/
    uint64_t app_total_delay_v4; /*send skb total delay on ipv4*/
    uint64_t app_large_total_delay_v4; /*send large delay skb total delay on ipv4*/
    uint32_t flow_cnt_v4;
    uint64_t app_pkg_count_v6; /*send skb num on ipv6*/
    uint64_t app_large_delay_count_v6; /*send large delay skb num on ipv6*/
    uint64_t app_total_delay_v6; /*send large delay skb num on ipv6*/
    uint64_t app_large_total_delay_v6; /*send large delay skb total delay on ipv6*/
    uint32_t flow_cnt_v6;
    uint64_t tx_avg_v4; /*Upload avg data size per sk on ipv4*/
    uint64_t tx_avg_v6; /*Upload avg data size per sk on ipv6*/
    uint64_t tx_large_delay_v4; /*Upload avg large delay data size per sk on ipv4*/
    uint64_t tx_large_delay_v6; /*Upload avg large delay data size per sk on ipv6*/
};

struct chat_engine_stat_infos {
    int uid;
    struct chat_engine_stat_info service_stat[CHAT_ENGINE_MAX_SERVICE_TYPE];
};

struct chat_engine_stat_infos_list {
    struct chat_engine_stat_infos report_app_stat[CHAT_ENGINE_MAX_APP_NUM];
};

struct chat_engine_slow_info {
    uint64_t tran_large_delay;
    uint64_t large_delay_cnt;
    uint32_t interface;
    uint32_t ip_type;
    uint32_t service_type;
    uint64_t paylaod_len;
};

void smartcom_chat_engine_init(void);

void smartcom_chat_engine_deinit(void);

void smartcom_chat_engine_event_process(int32_t event, uint8_t *pdata, uint16_t len);

void smartcom_chat_engine_tcp_fallback(struct sock *sk, int state);

uint8_t chat_engine_get_network_interface_from_skb(struct sk_buff *skb);
#endif  /* _CHAT_ENGINE_H */
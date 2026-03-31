/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 */
#ifndef _CHAT_ENGINE_PREFETCH_H
#define _CHAT_ENGINE_PREFETCH_H

#include "chat_engine.h"
#include <net/sock.h>
#include <linux/socket.h>
#include <linux/in.h>
#include <linux/in6.h>
#include <linux/netdevice.h>
#include <linux/spinlock.h>

#define CHAT_ENGINE_PREFETCH_THREAD_NAME_ONE "mars::stn::lonk"
#define CHAT_ENGINE_PREFETCH_THREAD_NAME_TWO "mars::newsync.w"
#define CHAT_ENGINE_PREFETCH_MAX_SK_NUM 32
#define CHAT_ENGINE_PREFETCH_THREAD_TYPE_LONG 1
#define CHAT_ENGINE_PREFETCH_THREAD_TYPE_SHROT 2
#define CHAT_ENGINE_PREFETCH_MAX_APP_NUM 4
#define CHAT_ENGINE_PREFETCH_TIME (30 * HZ)
#define CHAT_ENGINE_PREFETCH_DELAY_LEVEL_ZERO 0
#define CHAT_ENGINE_PREFETCH_DELAY_LEVEL_ONE 1
#define CHAT_ENGINE_PREFETCH_DELAY_LEVEL_TWO 2
#define CHAT_ENGINE_PREFETCH_DELAY_LEVEL_THREE 3
#define CHAT_ENGINE_PREFETCH_DELAY_LEVEL_FOUR 4
#define CHAT_ENGINE_PREFETCH_DELAY_LEVEL_FIVE 5
#define CHAT_ENGINE_PREFETCH_DELAY_LEVEL_SIX 6
#define CHAT_ENGINE_PREFETCH_DELAY_LEVEL 7

struct chat_engine_prefetch_skb_stat {
    uint32_t recv_count;
    uint32_t err_count;
};

struct chat_engine_prefetch_sk_flow {
    uid_t uid;
    uint8_t interface;
    uint8_t thread_type;
    uint32_t sport;
    uint32_t dport;
    uint64_t first_ack_num;
    uint64_t last_ack_num;
    uint64_t time; /* Previous skb time */
    uint64_t fisrt_pkg_time;
    struct chat_engine_prefetch_skb_stat skb_stat[CHAT_ENGINE_PREFETCH_DELAY_LEVEL];
};

struct chat_engine_prefetch_stat_infos {
    int uid;
    uint64_t start_time;
    uint64_t long_rcv_payLoad;
    uint64_t short_rcv_payLoad;
    uint64_t long_end_time;
    uint64_t short_end_time;
    struct chat_engine_prefetch_skb_stat long_skb_stat[CHAT_ENGINE_PREFETCH_DELAY_LEVEL];
    struct chat_engine_prefetch_skb_stat short_skb_stat[CHAT_ENGINE_PREFETCH_DELAY_LEVEL];
};

struct chat_engine_prefetch_stat_infos_list {
    struct chat_engine_prefetch_stat_infos report_app_stat[CHAT_ENGINE_PREFETCH_MAX_APP_NUM];
};

void chat_engine_prefetch_init(void);
void chat_engine_prefetch_start(const uint8_t *data, uint16_t len);
void chat_engine_prefetch_stop(const uint8_t *data, uint16_t len);
void chat_engine_prefetch_deinit(void);
#endif  /* _CHAT_ENGINE_PREFETCH_H */
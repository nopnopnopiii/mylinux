// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
 *
 * Network and Application-driven Transport Augmentation (NATA):
 * TCP transmission acceleration.
 * Authors: yuhui
 */
#ifndef _INET_NATA_TCP_ACCEL_H
#define _INET_NATA_TCP_ACCEL_H
#if defined(CONFIG_TCP_NATA_ACCEL)
#include <net/sock.h>

enum nata_tcp_accel_close {
	NATA_TCP_ACCEL_CLOSE_CONGEST = 0,
	NATA_TCP_ACCEL_CLOSE_SWITCH = 1,
	NATA_TCP_ACCEL_CLOSE_CONFIG = 2
};

enum nata_tcp_accel_stage {
	NATA_TCP_ACCEL_STAGE_SSTHRESH = 0,
	NATA_TCP_ACCEL_STAGE_CONG_AVOID= 1
};

struct nata_tm {
	int tm_sec;
	int tm_min;
	int tm_hour;
	int tm_mday;
	int tm_mon;
	long tm_year;
};

struct nata_tcp_accel_info {
	struct nata_tm start_time;
	struct nata_tm end_time;
	uid_t uid;
	u32 duration;
	enum nata_tcp_accel_close reason;
	bool valid;
};

typedef void (*nata_tcp_report_callback)(struct nata_tcp_accel_info *info);
int nata_tcp_accel_reg_report(nata_tcp_report_callback report);

int nata_tcp_accel_config(bool accel_flag, uid_t uid, enum nata_tcp_accel_close reason);
bool nata_tcp_accel_check(struct sock *sk);
void nata_tcp_accel_proc(struct sock *sk, enum nata_tcp_accel_stage stage);

#endif /* CONFIG_TCP_NATA_ACCEL */
#endif /* _INET_NATA_TCP_ACCEL_H */
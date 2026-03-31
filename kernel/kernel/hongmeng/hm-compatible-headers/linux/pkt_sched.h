/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024. All rights reserved.
 * Description: Compat for linux/pkt_sched.h
 * Author: Huawei OS Kernel Lab
 * Create: Thu Jan 18 04:17:10 2024
 */

#ifndef __LINUX_PKT_SCHED_H
#define __LINUX_PKT_SCHED_H

#include <linux/const.h>
#include <linux/types.h>

/* NETSIM */
struct tc_netsim_qopt {
	__u64	duration;
	__u32   limit;
};

struct tc_netsim_latency {
	__u64	lower;
	__u64	upper;
	__u32	distribution;
};

struct tc_netsim_loss {
	__u32	lower;
	__u32	upper;
	__u32	distribution;
};

struct tc_netsim_bandwidth {
	__u64	lower;
	__u64	upper;
	__u32	distribution;
};

enum {
	NETSIM_MIN,
	NETSIM_RANDOM,
	NETSIM_LINEAR_INC,
	NETSIM_LINEAR_DEC,
	NETSIM_RANDOM_DIST,
	NETSIM_MAX,
};

enum {
	TCA_NETSIM_UNSPEC,
	TCA_NETSIM_LATENCY,
	TCA_NETSIM_LATENCY_DIST,
	TCA_NETSIM_LOSS,
	TCA_NETSIM_LOSS_DIST,
	TCA_NETSIM_BANDWIDTH,
	TCA_NETSIM_BANDWIDTH_DIST,
	__TCA_NETSIM_MAX,
};

#define TCA_NETSIM_MAX (__TCA_NETSIM_MAX - 1)

#define NETSIM_DIST_SCALE 32768
#define NETSIM_DIST_MAX 16384

#endif

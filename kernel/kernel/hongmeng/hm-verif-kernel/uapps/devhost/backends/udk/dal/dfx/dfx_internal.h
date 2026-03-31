/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: udk dfx header.
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr 21 16:55:50 2025
 */

#ifndef __UDK_DFX_INTERNAL_H__
#define __UDK_DFX_INTERNAL_H__
#include <udk/lib/dlist.h>
#include <udk/workqueue.h>

#include <libalgo/rb_htable.h>

/* udk dfx framework */
#define JOB_PERIOD_SEC(x) (1ULL * MSEC_PER_SEC * x)

struct udk_dfx_comp {
	struct dlist_node list;
	struct udk_delayed_work work;

	const char *name;
	uint64_t job_period; /* ms */

	int (*sysfs_create)(void);
	int (*stats_reaper)(char *buf, size_t len);
	void (*trigger_job)(void);
	void (*send_cmd)(int cmd_id);
};

typedef int (*dfx_htable_foreach_func)(struct rbt_hnode *, void *);
int udk_dfx_htable_foreach(struct easy_htable *htable, dfx_htable_foreach_func f, void *args);

int udk_dfx_comp_register(struct udk_dfx_comp *dfx_comp);
int udk_dfx_mm_init(void);

#endif
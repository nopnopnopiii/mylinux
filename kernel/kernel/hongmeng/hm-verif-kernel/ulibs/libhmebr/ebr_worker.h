/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Head files for ebr_worker
 * Author: Huawei OS Kernel Lab
 * Create: Thu Mar 13 12:47:09 2025
 */

#ifndef ULIBS_LIBHMEBR_EBR_WORKER_H
#define ULIBS_LIBHMEBR_EBR_WORKER_H

#include <libhmebr/ebr.h>
#include <libhmsync/raw_mutex.h>
#include <libhmsync/raw_thread.h>
#include <libhmsync/raw_thread_cond.h>

#ifndef UNUSED
#define UNUSED(x) ((void)(x))
#endif

enum worker_state {
	EBR_WORKER_STOP,
	EBR_WORKER_START,
};

struct ebr_call {
	/* mutex lock for call_cond */
	struct raw_mutex call_lock;
	/* semaphore for recycle */
	struct raw_thread_cond call_cond;
};

struct ebr_wthread {
	raw_thread_t ebr_worker_wtid;
	/* START when worker thread create and STOP when reset thread */
	enum worker_state state;
};

struct ebr_dlist {
	/* mutex lock for es_head */
	struct raw_mutex es_dlist_lock;
	/* linked list for registered es */
	struct dlist_node es_head;
};

struct ebr_worker_mgr {
	struct ebr_dlist dlist_mgr;
	struct ebr_wthread wthread_mgr;
	struct ebr_call call_mgr;
	bool inited;
};

struct triggered_es {
	struct epoch_set *es;
	struct dlist_node node;
};

void ebr_do_reset_worker_thread(void);
#endif

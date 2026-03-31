/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Tracepoint of wq
 * Author: Huawei OS Kernel Lab
 * Create: Thu May 29 11:08:30 2025
 */
#include <libstrict/strict.h>
#include <hmkernel/barrier.h>
#include <hmkernel/compiler.h>
#include <libhmtrace_ng/hmtrace.h>

#ifdef CONFIG_HMPROBE
static __thread bool tppmgr_tp_func_running = false;

static inline void set_tp_func_running(bool running)
{
	tppmgr_tp_func_running = running;
}

static inline bool is_tp_func_running(void)
{
	return tppmgr_tp_func_running;
}
#endif

#include <lib/trace/tracepoint.h>
MAKE_TRACEPOINT_GROUP_STR(libhmwq);

COPY_TRACE_ARGS_DEFN_x(1);
COPY_TRACE_ARGS_DEFN_x(2);
COPY_TRACE_ARGS_DEFN_x(3);
COPY_TRACE_ARGS_DEFN_x(4);
COPY_TRACE_ARGS_DEFN_x(5);
COPY_TRACE_ARGS_DEFN_x(6);
COPY_TRACE_ARGS_DEFN_x(7);
COPY_TRACE_ARGS_DEFN_x(8);
COPY_TRACE_ARGS_DEFN_x(9);
COPY_TRACE_ARGS_DEFN_x(10);
COPY_TRACE_ARGS_DEFN_x(11);
COPY_TRACE_ARGS_DEFN_x(12);

#define TRACE_INCLUDE_FILE <libhmwq/trace_list.h>
#include <lib/trace/define_trace.h>


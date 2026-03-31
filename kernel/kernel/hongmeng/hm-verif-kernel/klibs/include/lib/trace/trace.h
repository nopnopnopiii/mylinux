/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description: Interface of trace
 * Author: Huawei OS Kernel Lab
 * Create: Mon Dec 25 08:47:55 2023
 */
#ifndef KLIBS_TRACE_H
#define KLIBS_TRACE_H

#include <hmkernel/types.h>
#include <hmkernel/compiler.h>
#include <lib/trace/trace_misc.h>

#ifdef __HOST_LLT__
extern struct trace_savedstring_buffer_s savedstring_buffer;
#endif

int trace_add_tp_string(char *str, long key, unsigned int *str_id);
int trace_init_tp_string(bool reset_buffer);

#ifdef CONFIG_TRACE_EVENT_FILTER_PID
/*
 * The caller must ensure that the value of taskinfo_addr is not INVALID_VADDR.
 */
static inline bool trace_ignore_this_event(unsigned int cpu)
{
	struct trace_saved_taskinfo_s *taskinfo =
		(struct trace_saved_taskinfo_s *)hm_trace_shm_saved_taskinfo_addr_of();
	return __read_once(taskinfo->ignore_pid[cpu]);
}

/*
 * The caller must ensure that the value of taskinfo_addr is not INVALID_VADDR.
 */
static inline void trace_set_ignore_event(unsigned int cpu, bool val)
{
	struct trace_saved_taskinfo_s *taskinfo =
		(struct trace_saved_taskinfo_s *)hm_trace_shm_saved_taskinfo_addr_of();
	__write_once(taskinfo->ignore_pid[cpu], val);
}

/*
 * The caller must ensure that the value of taskinfo_addr is not INVALID_VADDR.
 */
static inline bool is_trace_filter_pid_flag_enable(void)
{
	struct trace_saved_taskinfo_s *taskinfo =
		(struct trace_saved_taskinfo_s *)hm_trace_shm_saved_taskinfo_addr_of();
	return __read_once(taskinfo->filter_pid_flag);
}

/*
 * The caller must ensure that the value of taskinfo_addr is not INVALID_VADDR.
 */
static inline void trace_set_filter_pid_flag(bool val)
{
	struct trace_saved_taskinfo_s *taskinfo =
		(struct trace_saved_taskinfo_s *)hm_trace_shm_saved_taskinfo_addr_of();
	__write_once(taskinfo->filter_pid_flag, val);
}
#endif /* CONFIG_TRACE_EVENT_FILTER_PID */
#endif /* KLIBS_TRACE_H */

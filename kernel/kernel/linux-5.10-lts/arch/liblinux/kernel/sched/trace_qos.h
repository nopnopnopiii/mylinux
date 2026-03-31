// SPDX-License-Identifier: GPL-2.0-only
#undef TRACE_SYSTEM
#define TRACE_SYSTEM sched

#if !defined(_LIBLINUX_TRACE_QOS_H) || defined(TRACE_HEADER_MULTI_READ)
#define _LIBLINUX_TRACE_QOS_H

#include <linux/tracepoint.h>

TRACE_EVENT(sched_qos_enqueue,
	TP_PROTO(
		struct task_struct *src,
		struct task_struct *dts,
		unsigned long long src_cref,
		unsigned long long dts_cref,
		int lock_type
	),
	TP_ARGS(src, dts, src_cref, dts_cref, lock_type),
	TP_STRUCT__entry(
		__array(char,	src_comm,	TASK_COMM_LEN)
		__array(char,	dts_comm,	TASK_COMM_LEN)
		__field(unsigned long long,	src_cref)
		__field(unsigned long long,	dts_cref)
		__field(unsigned int,	lock_type)
		__field(unsigned long,	lock)
	),
	TP_fast_assign(
		memcpy(__entry->src_comm, src->comm, TASK_COMM_LEN);
		memcpy(__entry->dts_comm, dts->comm, TASK_COMM_LEN);
		__entry->src_cref = src_cref;
		__entry->dts_cref = dts_cref;
		__entry->lock_type = lock_type;
		__entry->lock = atomic_long_read(&dts->lock);
	),
	TP_printk("src=%s src_cref=0x%lx dts=%s dts_cref=0x%lx lock_type=%d lock=0x%lx",
		__entry->src_comm, __entry->src_cref,
		__entry->dts_comm, __entry->dts_cref,
		__entry->lock_type, __entry->lock)
);

TRACE_EVENT(sched_qos_dequeue,
	TP_PROTO(
		struct task_struct *src,
		unsigned long long src_cref,
		int lock_type
	),
	TP_ARGS(src, src_cref, lock_type),
	TP_STRUCT__entry(
		__array(char,	src_comm,	TASK_COMM_LEN)
		__field(unsigned long long,	src_cref)
		__field(unsigned int,	lock_type)
		__field(unsigned long,	lock)
	),
	TP_fast_assign(
		memcpy(__entry->src_comm, src->comm, TASK_COMM_LEN);
		__entry->src_cref = src_cref;
		__entry->lock_type = lock_type;
		__entry->lock = atomic_long_read(&src->lock);
	),
	TP_printk("src=%s src_cref=0x%lx lock_type=%d lock=0x%lx",
		__entry->src_comm, __entry->src_cref,
		__entry->lock_type, __entry->lock)
);

TRACE_EVENT(sched_qos_jump_list,
	TP_PROTO(
		struct task_struct *task,
		int lock_type,
		uintptr_t lock
	),
	TP_ARGS(task, lock_type, lock),
	TP_STRUCT__entry(
		__array(char,	task_comm,	TASK_COMM_LEN)
		__field(unsigned int,	lock_type)
		__field(uintptr_t,	lock)
	),
	TP_fast_assign(
		memcpy(__entry->task_comm, task->comm, TASK_COMM_LEN);
		__entry->lock_type = lock_type;
		__entry->lock = lock;
	),
	TP_printk("task=%s lock_type=%d lock=0x%lx",
		__entry->task_comm, __entry->lock_type, __entry->lock)
);
#endif /* _LIBLINUX_TRACE_QOS_H */

#undef TRACE_INCLUDE_PATH
#define TRACE_INCLUDE_PATH .

#undef TRACE_INCLUDE_FILE
#define TRACE_INCLUDE_FILE trace_qos

/* This part must be outside protection */
#include <trace/define_trace.h>

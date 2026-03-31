/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Tracepoint of workqueue
 * Author: Huawei OS Kernel Lab
 * Create: Thu May 29 11:08:30 2025
 */
#ifdef PAC_FWCFI_SYSSERVICE
#include <lib/pac.h>
#endif
#include <libhmwq/workqueue.h>
#include <libhmelf/vsymbol.h>
#include <hongmeng/types.h>
#include <hmkernel/activation/local_area.h>

TRACE_EVENT(libhmwq, workqueue_queue_work,
	TP_PROTO(struct work_s *, work, char *, wq_name, const char *, type),
	TP_ARGS(work, wq_name, type),
	TP_FIELD(
		__array(char, func_name, SYM_FUNC_NAME_SIZE)
		__array(char, wq_name, WORKQUEUE_NAME_LEN)
		__array(char, type, EVENT_NAME_LEN)
		__field(void *, function)
	),
	TP_ASSIGN(
		struct vsymbol_info info = {0};
		void *uentry = ptr_to_type(work->func, void *);
#ifdef PAC_FWCFI_SYSSERVICE
		uentry = PAC_FECFI_XPAC(uentry);
#endif
		unsigned long func_addr = ptr_to_type(uentry, unsigned long);
		int err = hm_elf_lookup_vsymbol_by_addr(func_addr, &info);
		if (err == E_HM_OK) {
			strncpy_s(__entry->func_name, SYM_FUNC_NAME_SIZE, info.sname, SYM_FUNC_NAME_SIZE - 1);
		} else {
			strncpy_s(__entry->func_name, SYM_FUNC_NAME_SIZE, "Unknown", SYM_FUNC_NAME_SIZE - 1);
		}
		strncpy_s(__entry->wq_name, WORKQUEUE_NAME_LEN, wq_name, WORKQUEUE_NAME_LEN - 1);
		strncpy_s(__entry->type, EVENT_NAME_LEN, (char *)type, EVENT_NAME_LEN - 1);
		__entry->function = ptr_to_type(work->func, void *);
	),
	TP_PRINT("func name=[%s] function=[%p] workqueue name=[%s] type=[%s work]",
		 __entry->func_name, __entry->function, __entry->wq_name, __entry->type)
)

TRACE_EVENT(libhmwq, workqueue_execute_work,
	TP_PROTO(unsigned long, func_addr, char *, worker_name, pid_t, tid,
		 pid_t, pid, const char *, event, struct vsymbol_info *, info),
	TP_ARGS(func_addr, worker_name, tid, pid, event, info),
	TP_FIELD(
		__array(char, func_name, SYM_FUNC_NAME_SIZE)
		__array(char, worker_name, WORKQUEUE_NAME_LEN)
		__field(pid_t, tid)
		__field(pid_t, pid)
		__field(void *, function)
		__array(char, event, EVENT_NAME_LEN)
	),
	TP_ASSIGN(
		int err = E_HM_OK;
		if (info->sname == NULL) {
			err = hm_elf_lookup_vsymbol_by_addr(func_addr, info);
		}
		if (err == E_HM_OK) {
			strncpy_s(__entry->func_name, SYM_FUNC_NAME_SIZE, info->sname, SYM_FUNC_NAME_SIZE - 1);
		} else {
			strncpy_s(__entry->func_name, SYM_FUNC_NAME_SIZE, "Unknown", SYM_FUNC_NAME_SIZE - 1);
		}
		strncpy_s(__entry->worker_name, WORKQUEUE_NAME_LEN, worker_name, WORKQUEUE_NAME_LEN - 1);
		strncpy_s(__entry->event, EVENT_NAME_LEN, (char *)event, EVENT_NAME_LEN - 1);
		__entry->tid = tid;
		__entry->pid = pid;
		__entry->function = ptr_to_type(func_addr, void *);
	),
	TP_PRINT("tid=[%d] pid=[%d] func name=[%s] function=[%p] worker name=[%s] event=[%s]",
		 __entry->tid, __entry->pid, __entry->func_name, __entry->function,
		 __entry->worker_name, __entry->event)
)

/*
 * hwqos_common.h
 *
 * Qos schedule declaration
 *
 * Copyright (c) 2022-2022 Huawei Technologies Co., Ltd.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 */

#ifndef HWQOS_COMMON_H
#define HWQOS_COMMON_H

#include <linux/types.h>
#include <hwqos_sched/hwqos_sysctl.h>

enum QOS_BIT_MAP {
	QOS_TRANS_BIT0 = 0x0001, // bit:0 is allow trans qos
	QOS_INSERT_QUEUE_BIT1 = 0x0002, // bit:1 is allow insert queue
	QOS_VIP_POLICY_BIT2 = 0x0004, // bit:2 is vip policy, 1 means vip, 0 default
	QOS_UCLAMP_BIT3 = 0x0008, // bit:3 is allow uclamp set
	QOS_BIT_MAX,
};

enum DYNAMIC_QOS_VALUE {
	VALUE_QOS_INVALID = -1,
	VALUE_QOS_L0 = 0,
	VALUE_QOS_L1,
	VALUE_QOS_L2,
	VALUE_QOS_L3,
	VALUE_QOS_L4,
	VALUE_QOS_L5,
	VALUE_QOS_L6,
	VALUE_QOS_L7,
	VALUE_QOS_L8,
	VALUE_QOS_L9,
};

enum DYNAMIC_QOS_OPERATION {
	QOS_PROC_FORK = 0,
	QOS_SET_PROCESS,
	QOS_SET_THREAD,
	QOS_MUTEX_LIST_ADD,
	QOS_RWSEM_LIST_ADD,
	QOS_ENQUEUE,
	QOS_DEQUEUE,
	QOS_ENQUEUE_SET_POLICY_FAIL,
	QOS_DEQUEUE_SET_POLICY_FAIL,
	QOS_SET_THREAD_POLICY_FAIL,
	QOS_SET_MIN_UCLAMP,
	QOS_SET_MAX_UCLAMP,
	QOS_SET_PROC_POLICY_FAIL,
	QOS_SET_NAP_THREAD_PRIO,
	QOS_RESTORE_NAP_THREAD_PRIO,
	QOS_MAX,
};

enum DYNAMIC_VIP_PRIO_VALUE {
	VALUE_VIP_PRIO_INVALID = 0,
	VALUE_VIP_PRIO_L1 = 1,
	VALUE_VIP_PRIO_L2,
	VALUE_VIP_PRIO_L3,
	VALUE_VIP_PRIO_L4,
	VALUE_VIP_PRIO_L5,
	VALUE_VIP_PRIO_L6,
	VALUE_VIP_PRIO_L7,
	VALUE_VIP_PRIO_L8,
	VALUE_VIP_PRIO_L9,
	VALUE_VIP_PRIO_L10,
	VALUE_VIP_PRIO_MAX,
};

enum DYNAMIC_QOS_TYPE {
	DYNAMIC_QOS_BINDER = 0,
	DYNAMIC_QOS_RWSEM,
	DYNAMIC_QOS_MUTEX,
	DYNAMIC_QOS_FUTEX,
	DYNAMIC_QOS_ASYNC_BINDER,
	DYNAMIC_QOS_TYPE_MAX,
};

struct task_struct;

/*
 * For the following functions, the memory to which the task struct pointer points
 * must not be released. Otherwise, concurrent access security issues may occur.
 */
void qos_sched_proc_fork_inherit_dispose(struct task_struct *task, unsigned long clone_flags);
int get_proc_qos(struct task_struct *task);
int get_thread_qos(struct task_struct *task);
int get_rt_task_qos(struct task_struct *task, bool is_use_for_rt);
int get_task_qos(struct task_struct *task);
bool is_qos_valid(int qos);
bool is_config_map_allow(uint32_t qos, uint32_t bit_type);
void set_qos_by_tid(struct task_struct *task, int qos);
void set_qos_by_pid(struct task_struct *task, int qos);
bool dynamic_qos_async_binder(struct task_struct *task, struct task_struct *from);
void dynamic_qos_deque_async_binder(struct task_struct *task);
int qos_enqueue(struct task_struct *tar, struct task_struct *cur, unsigned int type);
int qos_dequeue(struct task_struct *cur, unsigned int type);
bool is_binder_priority_to_set(struct task_struct *task, int desired_prio, bool verify);

#endif

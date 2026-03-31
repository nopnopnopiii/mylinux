/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef __LIBLINUX_HWQOS_RWSEM_H__
#define __LIBLINUX_HWQOS_RWSEM_H__

#define rwsem_qos_enqueue __rwsem_qos_enqueue
#define rwsem_qos_dequeue __rwsem_qos_dequeue
#include_next <hwqos_sched/hwqos_rwsem.h>
#undef rwsem_qos_enqueue
#undef rwsem_qos_dequeue

void rwsem_qos_enqueue(struct task_struct *owner, struct task_struct *task, struct rw_semaphore *sem);
void rwsem_qos_dequeue(struct task_struct *task, struct rw_semaphore *sem);

#endif /* __LIBLINUX_HWQOS_RWSEM_H__ */

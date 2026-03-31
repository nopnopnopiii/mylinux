/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef __LIBLINUX_HWQOS_MUTEX_H__
#define __LIBLINUX_HWQOS_MUTEX_H__

#define mutex_qos_enqueue __mutex_qos_enqueue
#define mutex_qos_dequeue __mutex_qos_dequeue
#include_next <hwqos_sched/hwqos_mutex.h>
#undef mutex_qos_enqueue
#undef mutex_qos_dequeue

void mutex_qos_enqueue(struct task_struct *owner, struct task_struct *task, struct mutex *lock);
void mutex_qos_dequeue(struct task_struct *task, struct mutex *lock);

#endif /* __LIBLINUX_HWQOS_MUTEX_H__ */

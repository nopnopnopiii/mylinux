// SPDX-License-Identifier: GPL-2.0-only
#include <hwqos_sched/hwqos_mutex.h>
#include <hwqos_sched/hwqos_rwsem.h>

#include "trace_qos.h"

#define __LOCK_MUTEX	1
#define __LOCK_RWSEM	2

static int __qos_get(struct task_struct *task)
{
	int qos = (int)liblinux_pal_thread_get_qos();
	task->qos = qos;
	return qos;
}

#define QOS_LIST_ADD(lock_type)							\
static bool __##lock_type##_list_add(struct task_struct *task,			\
				     struct list_head *entry,			\
				     struct list_head *head)			\
{										\
	struct list_head *pos = NULL;						\
	struct list_head *n = NULL;						\
	struct lock_type##_waiter *waiter = NULL;				\
	if (!task || !entry || !head)						\
		return false;							\
	if (task->flags & PF_KTHREAD || __qos_get(task) <= 0) {			\
		list_add_tail(entry, head);					\
		return false;							\
	}									\
	list_for_each_safe(pos, n, head) {					\
		waiter = list_entry(pos, struct lock_type##_waiter, list);	\
		if (waiter->task->qos < task->qos) {				\
			list_add(entry, waiter->list.prev);			\
			return true;						\
		}								\
	}									\
	if (pos == head)							\
		list_add_tail(entry, head);					\
	return false;								\
}

QOS_LIST_ADD(mutex);
QOS_LIST_ADD(rwsem);

static void __qos_enqueue(struct task_struct *owner, struct task_struct *waiter,
			  uintptr_t lock, unsigned int lock_type)
{
	int ret;
	unsigned long seq;
	unsigned long long src_cref;
	unsigned long long dts_cref;

	/* waiter must be actv task with qos */
	if (waiter->flags & PF_KTHREAD || waiter->qos <= 0)
		return;

	do {
		seq = read_seqbegin(&owner->trans_lock);
		if (atomic_long_read(&owner->lock) == 0) {
			write_seqlock(&owner->trans_lock);
			if (atomic_long_read(&owner->lock) == 0) {
				src_cref = task_thread_info(waiter)->thread_handle.tcb_cref;
				dts_cref = task_thread_info(owner)->thread_handle.tcb_cref;

				ret = liblinux_pal_thread_sched_trans(src_cref, dts_cref, false);
				if (ret == 0) {
					atomic_long_set(&owner->lock, lock);
					trace_sched_qos_enqueue(waiter, owner, src_cref, dts_cref, lock_type);
				} else {
					pr_debug("liblinux: task=%s sched_trans failed, src task=%s, ret=%d\n",
						 owner->comm, waiter->comm, ret);
				}
			}
			write_sequnlock(&owner->trans_lock);
			break;
		}
	} while (read_seqretry(&owner->trans_lock, seq));
}

static void __qos_dequeue(struct task_struct *owner, uintptr_t lock, unsigned int lock_type)
{
	int ret;
	unsigned long long src_cref;

	if (atomic_long_read(&owner->lock) == lock) {
		write_seqlock(&owner->trans_lock);
		src_cref = task_thread_info(owner)->thread_handle.tcb_cref;

		ret = liblinux_pal_thread_sched_trans(src_cref, src_cref, true);
		if (ret == 0) {
			trace_sched_qos_dequeue(owner, src_cref, lock_type);
			atomic_long_set(&owner->lock, 0);
		} else {
			pr_warn("liblinux: task=%s sched_trans restore failed, ret=%d\n",
				owner->comm, ret);
		}
		write_sequnlock(&owner->trans_lock);
	}
}

void mutex_qos_list_add(struct task_struct *task, struct list_head *entry, struct list_head *head)
{
	struct mutex *lock;
	bool jumped = __mutex_list_add(task, entry, head);

	if (jumped) {
		lock = container_of(head, struct mutex, wait_list);
		trace_sched_qos_jump_list(task, __LOCK_MUTEX, (uintptr_t)lock);
	}
}

void mutex_qos_enqueue(struct task_struct *owner, struct task_struct *task,
		       struct mutex *lock)
{
	__qos_enqueue(owner, task, (uintptr_t)lock, __LOCK_MUTEX);
}

void mutex_qos_dequeue(struct task_struct *task, struct mutex *lock)
{
	__qos_dequeue(task, (uintptr_t)lock, __LOCK_MUTEX);
}

void rwsem_qos_list_add(struct task_struct *task, struct list_head *entry, struct list_head *head)
{
	struct rw_semaphore *lock;
	bool jumped = __rwsem_list_add(task, entry, head);

	if (jumped) {
		lock = container_of(head, struct rw_semaphore, wait_list);
		trace_sched_qos_jump_list(task, __LOCK_RWSEM, (uintptr_t)lock);
	}
}

void rwsem_qos_enqueue(struct task_struct *owner, struct task_struct *task,
		       struct rw_semaphore *sem)
{
	__qos_enqueue(owner, task, (uintptr_t)sem, __LOCK_RWSEM);
}

void rwsem_qos_dequeue(struct task_struct *task, struct rw_semaphore *sem)
{
	__qos_dequeue(task, (uintptr_t)sem, __LOCK_RWSEM);
}

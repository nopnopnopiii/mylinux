/*
 * hwqos_rwsem.h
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

#ifndef HWQOS_RWSEM_H
#define HWQOS_RWSEM_H

#include <linux/sched.h>
#include <linux/rwsem.h>

struct task_struct;

/*
 * For the following functions, the memory to which the task or owner struct pointer points
 * must not be released. Otherwise, concurrent access security issues may occur.
 */
void rwsem_qos_list_add(struct task_struct *task, struct list_head *entry, struct list_head *head);
void rwsem_qos_enqueue(struct task_struct *owner, struct task_struct *task);
void rwsem_qos_dequeue(struct task_struct *task);
#endif

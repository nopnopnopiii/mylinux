/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: Prototypes for devhost process APIs
 * Author: Huawei OS Kernel Lab
 * Create: Mon July 1 10:04:17 2024
 */
#ifndef __DEVHOST_API_PROCESS_H__
#define __DEVHOST_API_PROCESS_H__

/*
 * CAUSION: This file will be used in linux source,
 *          **DO NOT** include any HMOS headers.
 */
typedef void (*task_exit_notify_fn_t)(unsigned long pid, unsigned long uid);
void devhost_task_exit_notify_register(task_exit_notify_fn_t func);

/* Clearing rref resources cached by devhost when a process exits. */
void devhost_reject_fdtable_rref(unsigned int cnode_idx);

/* Acquire the rref of the cnode_idx process cached by devhost. If devhost is not cached,
 * try require and insert it into the RBT cache.
 */
int devhost_acquire_fdtable_rref(unsigned int cnode_idx, unsigned long long *fdtable_rref);

#endif /* __DEVHOST_API_PROCESS_H__ */

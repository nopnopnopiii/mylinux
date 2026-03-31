/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: devhost apis
 * Author: Huawei OS Kernel Lab
 * Create: Tue Dec 10 17:00:00 2024
 */
#ifndef __DEVHOST_API_UTILS_H__
#define __DEVHOST_API_UTILS_H__

#include <libhmsync/raw_thread.h>

int devhost_raw_thread_create_stack_populate(raw_thread_t *thread,
					     const raw_thread_attr_t *attr,
					     void *(*func)(void *args),
					     void *args);
void devhost_thread_stack_populate(raw_thread_t td);

typedef void (*event_handler_p)(void);
typedef void (*thread_init_p)(void);
int devhost_vtimer_bind(event_handler_p vt_handler, thread_init_p vt_init, rref_t module_rref, unsigned int cpu_mask);

#endif /* __DEVHOST_API_UTILS_H__ */

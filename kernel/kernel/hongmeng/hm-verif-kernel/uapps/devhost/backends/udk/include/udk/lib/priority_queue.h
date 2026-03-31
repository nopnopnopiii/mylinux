/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description: priority queue for UDK
 * Author: Huawei OS Kernel Lab
 * Create: Mon Jun 12 14:56:34 2023
 */

#ifndef _UDK_PRIORITY_QUEUE_H_
#define _UDK_PRIORITY_QUEUE_H_

#include <udk/spinlock.h>

#define UDK_PRIORITY_QUEUE_MAX_CAPACITY 128

typedef int (*udk_priority_queue_cmp_func)(void *, void *);
typedef void (*udk_priority_queue_visit_func)(void *, void *);

struct udk_priority_queue *udk_priority_queue_create(int capacity, udk_priority_queue_cmp_func cmp);
void *udk_priority_queue_push(struct udk_priority_queue *queue, void *item);
void *udk_priority_queue_pop(struct udk_priority_queue *queue);
void udk_priority_queue_destroy(struct udk_priority_queue *queue);
void udk_priority_queue_traverse_sorted(struct udk_priority_queue *queue,
		udk_priority_queue_visit_func visit, void *ctx,
		udk_priority_queue_cmp_func cmp);

#endif

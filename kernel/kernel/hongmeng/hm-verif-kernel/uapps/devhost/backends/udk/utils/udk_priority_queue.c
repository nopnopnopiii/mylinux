/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2021. All rights reserved.
 * Description: Implementation of priority queue in udk
 * Author: Huawei OS Kernel Lab
 * Create: Tue Jul 20 20:24:21 2021
 */
#include <libhwsecurec/securec.h>

#include <udk/iolib.h>
#include <udk/thread.h>
#include <udk/log.h>
#include <udk/errno.h>
#include <udk/lib/priority_queue.h>

struct udk_priority_queue {
	void **data;
	int elem_num;
	int capacity;
	udk_priority_queue_cmp_func cmp;
	struct udk_spinlock queue_lock;
};

struct udk_priority_queue *udk_priority_queue_create(int capacity, udk_priority_queue_cmp_func cmp)
{
	struct udk_priority_queue *queue;

	if (capacity <= 0 || capacity > UDK_PRIORITY_QUEUE_MAX_CAPACITY || cmp == NULL) {
		udk_info("invalid input param, capacity = %d\n", capacity);
		return NULL;
	}

	queue = (struct udk_priority_queue *)udk_malloc(sizeof(struct udk_priority_queue));
	if (queue == NULL) {
		udk_info("queue malloc failed\n");
		return NULL;
	}

	queue->cmp = cmp;
	queue->data = (void **)udk_malloc(capacity * sizeof(void *));
	if (queue->data == NULL) {
		udk_info("data malloc failed\n");
		udk_free(queue);
		return NULL;
	}
	queue->elem_num = 0;
	queue->capacity = capacity;
	udk_spinlock_init(&queue->queue_lock);

	return queue;
}

static void swap(void **first, void **second)
{
	void *temp = *first;
	*first = *second;
	*second = temp;
}

static void heapify_up(struct udk_priority_queue *queue, int index)
{
	while (index > 0) {
		int parent = (index - 1) >> 1;
		if (queue->cmp(queue->data[index], queue->data[parent]) >= 0) {
			break;
		}
		swap(&queue->data[index], &queue->data[parent]);
		index = parent;
	}
}

static void heapify_down(struct udk_priority_queue *queue, int index)
{
	int n;
	int left;
	int right;
	int smallest;

	while ((n = queue->elem_num) > 0) {
		left = (index << 1) + 1;
		right = left + 1;
		smallest = index;
		if (left < n && queue->cmp(queue->data[left], queue->data[smallest]) < 0) {
			smallest = left;
		}
		if (right < n && queue->cmp(queue->data[right], queue->data[smallest]) < 0) {
			smallest = right;
		}
		if (smallest == index) {
			break;
		}
		swap(&queue->data[index], &queue->data[smallest]);
		index = smallest;
	}
}

static void *priority_queue_pop_min(struct udk_priority_queue *queue)
{
	void *out = NULL;

	udk_spinlock_lock(&queue->queue_lock);
	if (queue->elem_num > 0) {
		out = queue->data[0];
		queue->data[0] = queue->data[--queue->elem_num];
		heapify_down(queue, 0);
	}
	udk_spinlock_unlock(&queue->queue_lock);

	return out;
}

void *udk_priority_queue_push(struct udk_priority_queue *queue, void *item)
{
	void *evicted = NULL;

	if (queue == NULL || item == NULL) {
		return NULL;
	}

	udk_spinlock_lock(&queue->queue_lock);
	if (queue->elem_num == queue->capacity) {
		if (queue->cmp(item, queue->data[0]) <= 0) {
			evicted = item;
			goto out_unlock;
		}
		evicted = queue->data[0];
		queue->data[0] = queue->data[--queue->elem_num];
		heapify_down(queue, 0);
	}

	queue->data[queue->elem_num++] = item;
	heapify_up(queue, queue->elem_num - 1);

 out_unlock:
     udk_spinlock_unlock(&queue->queue_lock);
     return evicted;
}

void *udk_priority_queue_pop(struct udk_priority_queue *queue)
{
	return priority_queue_pop_min(queue);
}

void udk_priority_queue_destroy(struct udk_priority_queue *queue)
{
	if (queue == NULL) {
		return;
	}

	if (queue->data != NULL) {
		udk_free(queue->data);
	}
	udk_free(queue);
}

void udk_priority_queue_traverse_sorted(struct udk_priority_queue *queue,
		udk_priority_queue_visit_func visit, void *ctx,
		udk_priority_queue_cmp_func cmp)
{
	void *item;
	struct udk_priority_queue *clone;

	if (queue == NULL || visit == NULL || cmp == NULL) {
		udk_info("invalid input param\n");
		return;
	}

	clone = udk_priority_queue_create(queue->capacity, cmp);
	if (clone == NULL) {
		udk_info("clone failed\n");
		return;
	}

	udk_spinlock_lock(&queue->queue_lock);

	for (int i = 0; i < queue->elem_num; i++) {
		(void)udk_priority_queue_push(clone, queue->data[i]);
	}

	udk_spinlock_unlock(&queue->queue_lock);

	/* as the user may import sleep to the visit function, we can not use spinlock here */
	while ((item = priority_queue_pop_min(clone)) != NULL) {
		visit(item, ctx);
	}

	udk_priority_queue_destroy(clone);
}

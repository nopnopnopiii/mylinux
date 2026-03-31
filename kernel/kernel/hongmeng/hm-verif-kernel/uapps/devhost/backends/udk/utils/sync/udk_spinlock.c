/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Implementations of spinlock in udk
 * Author: Huawei OS Kernel Lab
 * Create: Mon Jan 20 11:49:13 2025
 */

#include <udk/errno.h>
#include <udk/irq.h>
#include <udk/log.h>
#include <udk/spinlock.h>

void udk_spinlock_init(struct udk_spinlock *udk_usl)
{
	if (udk_usl == NULL) {
		udk_error("spinlock is null\n");
		return;
	}

	uspinlock_init(&udk_usl->usl);
}

int udk_spinlock_lock(struct udk_spinlock *udk_usl)
{
	if (udk_usl == NULL) {
		udk_error("spinlock is null\n");
		return -EINVAL;
	}

	/* disable irq */
	udk_local_irq_disable();

	/* return cpu id which disable preempt, and acquire spinlock */
	return uspinlock_lock(&udk_usl->usl);
}

void udk_spinlock_unlock(struct udk_spinlock *udk_usl)
{
	if (udk_usl == NULL) {
		udk_error("spinlock is null\n");
		return;
	}

	/* enable preempt and release spinlock */
	uspinlock_unlock(&udk_usl->usl);

	/* enable irq */
	udk_local_irq_enable();
}

/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Spinlock interfaces of udk
 * Author: Huawei OS Kernel Lab
 * Create: Tue Jan 21 10:12:25 2025
 */

#ifndef __UDK_SPINLOCK_H__
#define __UDK_SPINLOCK_H__

#include <libhmsync/uspinlock.h>

struct udk_spinlock {
	struct uspinlock_s usl;
};

void udk_spinlock_init(struct udk_spinlock *udk_usl);
int udk_spinlock_lock(struct udk_spinlock *udk_usl);
void udk_spinlock_unlock(struct udk_spinlock *udk_usl);

#endif

/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Implementation of user space rwlock
 * Author: Huawei OS Kernel Lab
 * Create: Thu Jul 03 15:32:10 2025
 */
#ifndef ULIBS_INCLUDE_LIBHMSYNC_URWLOCK_H
#define ULIBS_INCLUDE_LIBHMSYNC_URWLOCK_H

#include <hongmeng/types.h>
#include <vsync/rwlock.h>

struct urwlock_s {
	rwlock_t l;
};

#define URWLOCK_INITIALIZER			\
{						\
	.l = RWLOCK_INIT(),			\
}

static inline void urwlock_init(struct urwlock_s *urwl)
{
	rwlock_init(&urwl->l);
}

int urwlock_wrlock(struct urwlock_s *urwl);
void urwlock_wrunlock(struct urwlock_s *urwl);
int urwlock_rdlock(struct urwlock_s *urwl);
void urwlock_rdunlock(struct urwlock_s *urwl);

void disable_urwlock(void);
void enable_urwlock(void);
_Bool is_urwlock_disabled(void);

#endif

/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Implementation of user space rwlock
 * Author: Huawei OS Kernel Lab
 * Create: Thu Jul 03 15:32:03 2025
 */
#include <hongmeng/errno.h>
#include <hongmeng/panic.h>
#include <libhmlog/hmlog.h>
#include <hongmeng/compiler.h>
#include <libhmsync/urwlock.h>
#include <libpreempt/preempt.h>

static int disable_urwlock_flag = 0;
#define DISABLE_MAGIC_NUM 0x55AA
#define urwlock_disabled() (disable_urwlock_flag == DISABLE_MAGIC_NUM)

void disable_urwlock(void)
{
	disable_urwlock_flag = DISABLE_MAGIC_NUM;
}

void enable_urwlock(void)
{
	disable_urwlock_flag = 0;
}

_Bool is_urwlock_disabled(void)
{
	return urwlock_disabled();
}

int urwlock_wrlock(struct urwlock_s *urwl)
{
	if (unlikely(urwlock_disabled())) {
		return preempt_process_cpu_get();
	}

	int cpu = hm_user_preempt_disable();
	BUG_ON(cpu < 0);

	rwlock_write_acquire(&urwl->l);
	return cpu;
}

void urwlock_wrunlock(struct urwlock_s *urwl)
{
	if (unlikely(urwlock_disabled())) {
		return;
	}

	rwlock_write_release(&urwl->l);
	(void)hm_user_preempt_enable();
}

int urwlock_rdlock(struct urwlock_s *urwl)
{
	if (unlikely(urwlock_disabled())) {
		return preempt_process_cpu_get();
	}

	int cpu = hm_user_preempt_disable();
	BUG_ON(cpu < 0);

	rwlock_read_acquire(&urwl->l);
	return cpu;
}

void urwlock_rdunlock(struct urwlock_s *urwl)
{
	if (unlikely(urwlock_disabled())) {
		return;
	}

	rwlock_read_release(&urwl->l);
	(void)hm_user_preempt_enable();
}

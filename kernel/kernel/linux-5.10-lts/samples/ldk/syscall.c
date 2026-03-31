// SPDX-License-Identifier: GPL-2.0
#define KBUILD_MODNAME "ldk"
#include <linux/cred.h>
#include <linux/slab.h>
#include <linux/mutex.h>
#include <linux/string.h>
#include <linux/profile.h>
#include <linux/sched.h>
#include <linux/init_task.h>
#include <linux/fs_struct.h>
#include <linux/mmap_lock.h>
#include <linux/mmu_notifier.h>
#include <linux/sched/mm.h>
#include <asm/mmu_context.h>
#include <linux/hugetlb.h>
#ifdef CONFIG_KEYS
#include <linux/keyctl.h>
#endif
#ifdef CONFIG_NO_HZ_IDLE
#include <linux/tick.h>
#endif
#include <linux/tty.h>

#include <lnxbase/lnxbase.h>
#include <trace/hooks/liblinux.h>
#include <liblinux/internal.h>
#include <liblinux/pal.h>

#include "libdh_linux.h"

extern int hm_actv_local_thread_tid_of(void);
extern int hm_actv_local_thread_pid_of(void);
extern int hm_actv_local_thread_vpid_of(void);
extern unsigned long long hm_actv_local_thread_vskey_of(void);

enum syscall_init_type {
	ACTV_NODAC = 0,
	ACTV_NOMM,
	ACTV_BASIC,

	TCB_NODAC,
	TCB_NOMM,
	TCB_BASIC,

	SYSCALL_INIT_TYPE_NR,
};

enum syscall_init_fn_type {
	SYSCALL_INIT_FN_START = 0,
	SYSCALL_INIT_TCB_CREF = 0,
	SYSCALL_INIT_CRED,
	SYSCALL_INIT_ADDR_LIMIT,
	SYSCALL_INIT_ID,
	SYSCALL_INIT_COMM,
	SYSCALL_INIT_MM,
	SYSCALL_INIT_PRIO,
	SYSCALL_INIT_QOS_INFO,
	SYSCALL_INIT_RESTART_TICK,
	SYSCALL_INIT_COMPAT_FLAGS,
	SYSCALL_INIT_SIGNAL,
	SYSCALL_INIT_CURRENT_STATE,

	SYSCALL_INIT_FN_NR,
};

typedef void (*syscall_init_fn)(struct task_struct *p);

static void syscall_init_tcb_cref(struct task_struct *p)
{
	task_thread_info(p)->thread_handle.tcb_cref = liblinux_pal_thread_sched_cref();
}

static void syscall_init_cred_no_cred(struct task_struct *p)
{
	p->cred = &init_cred;
}

static void syscall_init_addr_limit_user(struct task_struct *p)
{
	(void)p;
	set_fs(USER_DS);
}

static void syscall_init_id(struct task_struct *tsk)
{
	tsk->pid = hm_actv_local_thread_tid_of();
	tsk->tgid = hm_actv_local_thread_pid_of();

	task_thread_info(tsk)->vtgid = hm_actv_local_thread_vpid_of();
}

static void syscall_init_tid(struct task_struct *tsk)
{
	/* ulwt may change tid */
	tsk->pid = hm_actv_local_thread_tid_of();
}

static void syscall_init_comm(struct task_struct *tsk)
{
	current_thread_name_fill(tsk->comm, sizeof(tsk->comm));
}

static void syscall_init_actv_mm(struct task_struct *tsk)
{
	__init_current_mm_info(tsk, hm_actv_local_thread_vskey_of());
}

static void syscall_init_no_mm(struct task_struct *tsk)
{
	tsk->mm = NULL;
}

static void syscall_init_tcb_mm(struct task_struct *tsk)
{
	/* should not init kthread->mm */
	if (tsk->flags & PF_KTHREAD)
		return;
	/* only init tcb mm once */
	if (unlikely(tsk->mm == NULL)) {
		unsigned long long vspace_key = hm_actv_local_thread_vskey_of();
		__init_current_mm_info(tsk, hm_actv_local_thread_vskey_of());
	} else {
		unsigned long long vspace_key = hm_actv_local_thread_vskey_of();
		/* if exec is called, old vspace is destroyed */
		if (unlikely(task_thread_info(tsk)->vspace_key != vspace_key)) {
			tsk->mm = NULL;
			task_thread_info(tsk)->vspace_key = 0ULL;
			__init_current_mm_info(tsk, vspace_key);
		}
	}
}

static void syscall_init_prio(struct task_struct *cur)
{
	int rt_prio;
	int nice;

	liblinux_pal_thread_get_priority(&rt_prio, &nice);
	if (rt_prio > 0) {
		cur->prio = MAX_RT_PRIO - 1 - rt_prio;
		cur->rt_priority = rt_prio;
		cur->static_prio = NICE_TO_PRIO(0);
		cur->normal_prio = cur->prio;
	} else if (rt_prio == 0) {
		cur->prio = NICE_TO_PRIO(nice);
		cur->rt_priority = 0;
		cur->static_prio = cur->prio;
		cur->normal_prio = cur->prio;
	}
}

static void syscall_init_qos_info(struct task_struct *tsk)
{
#ifdef CONFIG_HW_QOS_SCHED
	tsk->qos = -1;
	atomic_long_set(&tsk->lock, 0);
#endif
}

static void syscall_init_restart_tick(struct task_struct *tsk)
{
	(void)tsk;
#ifdef CONFIG_NO_HZ_IDLE
	preempt_disable();
	if (raw_smp_processor_id() != 0 && check_do_timer_none() && tick_nohz_tick_stopped())
		tick_nohz_idle_restart_tick();
	preempt_enable();
#endif
}

static void syscall_init_compat_flags(struct task_struct *tsk)
{
	clear_tsk_thread_flag(tsk, TIF_32BIT);
	if (liblinux_pal_is_compat_client()) {
		set_tsk_thread_flag(tsk, TIF_32BIT);
	}
}

static void syscall_init_reset_signal(struct task_struct *tsk)
{
	clear_tsk_thread_flag(tsk, TIF_SIGPENDING);
	sigemptyset(&tsk->pending.signal);
}

static void syscall_init_current_state_running(struct task_struct *tsk)
{
	__set_current_state(TASK_RUNNING);
}

static syscall_init_fn init_fn[SYSCALL_INIT_TYPE_NR][SYSCALL_INIT_FN_NR] = {
	[ACTV_NODAC] = {
		[SYSCALL_INIT_TCB_CREF] = syscall_init_tcb_cref,
		[SYSCALL_INIT_CRED] = syscall_init_cred_no_cred,
		[SYSCALL_INIT_ADDR_LIMIT] = syscall_init_addr_limit_user,
		[SYSCALL_INIT_ID] = syscall_init_id,
		[SYSCALL_INIT_COMM] = syscall_init_comm,
		[SYSCALL_INIT_MM] = syscall_init_actv_mm,
		[SYSCALL_INIT_PRIO] = syscall_init_prio,
		[SYSCALL_INIT_QOS_INFO] = syscall_init_qos_info,
		[SYSCALL_INIT_RESTART_TICK] = syscall_init_restart_tick,
		[SYSCALL_INIT_COMPAT_FLAGS] = syscall_init_compat_flags,
		[SYSCALL_INIT_SIGNAL] = syscall_init_reset_signal,
		[SYSCALL_INIT_CURRENT_STATE] = syscall_init_current_state_running,
	},
	[ACTV_NOMM] = {
		[SYSCALL_INIT_TCB_CREF] = syscall_init_tcb_cref,
		[SYSCALL_INIT_CRED] = syscall_init_cred_no_cred,
		[SYSCALL_INIT_ADDR_LIMIT] = syscall_init_addr_limit_user,
		[SYSCALL_INIT_ID] = syscall_init_id,
		[SYSCALL_INIT_COMM] = syscall_init_comm,
		[SYSCALL_INIT_MM] = syscall_init_no_mm,
		[SYSCALL_INIT_PRIO] = syscall_init_prio,
		[SYSCALL_INIT_QOS_INFO] = syscall_init_qos_info,
		[SYSCALL_INIT_RESTART_TICK] = syscall_init_restart_tick,
		[SYSCALL_INIT_COMPAT_FLAGS] = syscall_init_compat_flags,
		[SYSCALL_INIT_SIGNAL] = syscall_init_reset_signal,
		[SYSCALL_INIT_CURRENT_STATE] = syscall_init_current_state_running,
	},
	[ACTV_BASIC] = {
		[SYSCALL_INIT_TCB_CREF] = syscall_init_tcb_cref,
		[SYSCALL_INIT_CRED] = syscall_init_cred_no_cred,
		[SYSCALL_INIT_COMPAT_FLAGS] = syscall_init_compat_flags,
	},
	[TCB_NODAC] = {
		[SYSCALL_INIT_TCB_CREF] = syscall_init_tcb_cref, /* cref is schedule tcb, task_struct is effective tcb */
		[SYSCALL_INIT_CRED] = syscall_init_cred_no_cred,
		[SYSCALL_INIT_ADDR_LIMIT] = syscall_init_addr_limit_user,
		[SYSCALL_INIT_ID] = syscall_init_tid,
		[SYSCALL_INIT_COMM] = syscall_init_comm,
		[SYSCALL_INIT_MM] = syscall_init_tcb_mm,
		[SYSCALL_INIT_PRIO] = syscall_init_prio,
		[SYSCALL_INIT_QOS_INFO] = NULL,
		[SYSCALL_INIT_RESTART_TICK] = syscall_init_restart_tick,
		[SYSCALL_INIT_COMPAT_FLAGS] = syscall_init_compat_flags,
		[SYSCALL_INIT_SIGNAL] = syscall_init_reset_signal,
		[SYSCALL_INIT_CURRENT_STATE] = syscall_init_current_state_running,
	},
	[TCB_NOMM] = {
		[SYSCALL_INIT_TCB_CREF] = syscall_init_tcb_cref, /* cref is schedule tcb, task_struct is effective tcb */
		[SYSCALL_INIT_CRED] = syscall_init_cred_no_cred,
		[SYSCALL_INIT_ADDR_LIMIT] = syscall_init_addr_limit_user,
		[SYSCALL_INIT_ID] = syscall_init_tid,
		[SYSCALL_INIT_COMM] = syscall_init_comm,
		[SYSCALL_INIT_MM] = syscall_init_tcb_mm, /* tcb always have an mm */
		[SYSCALL_INIT_PRIO] = syscall_init_prio,
		[SYSCALL_INIT_QOS_INFO] = NULL,
		[SYSCALL_INIT_RESTART_TICK] = syscall_init_restart_tick,
		[SYSCALL_INIT_COMPAT_FLAGS] = syscall_init_compat_flags,
		[SYSCALL_INIT_SIGNAL] = syscall_init_reset_signal,
		[SYSCALL_INIT_CURRENT_STATE] = syscall_init_current_state_running,
	},
	[TCB_BASIC] = {
		[SYSCALL_INIT_TCB_CREF] = syscall_init_tcb_cref, /* cref is schedule tcb, task_struct is effective tcb */
		[SYSCALL_INIT_CRED] = syscall_init_cred_no_cred,
		[SYSCALL_INIT_ADDR_LIMIT] = syscall_init_addr_limit_user,
		[SYSCALL_INIT_COMPAT_FLAGS] = syscall_init_compat_flags,
	},
};

/* when a syscall ctx is setup, additional enter should be used */
static struct task_struct *liblinux_syscall_ctx_setup_enter(void)
{
	struct task_struct *tsk = liblinux_syscall_ctx_setup();

	if (tsk)
		syscall_init_id(tsk);

	return tsk;
}

static void syscall_init(struct task_struct *tsk, enum syscall_init_type type)
{
	unsigned int i;

	for (i = SYSCALL_INIT_FN_START; i < SYSCALL_INIT_FN_NR; i++) {
		syscall_init_fn fn = init_fn[type][i];
		if (fn)
			fn(tsk);
	}
}

void liblinux_syscall_enter_nodac(void)
{
	struct task_struct *tcb_task = liblinux_pal_tcb_task_struct_get();

	if (likely(tcb_task)) {
		raw_set_current(tcb_task);
		syscall_init(current, TCB_NODAC);
	} else {
		/* always set a valid current before any code */
		raw_set_current(liblinux_actv_task_struct_get());
		syscall_init(current, ACTV_NODAC);

		/* create and switch to new current */
		tcb_task = liblinux_syscall_ctx_setup_enter();
		if (likely(tcb_task)) {
			raw_set_current(tcb_task);
			syscall_init(current, TCB_NODAC);
		}
	}
}

void liblinux_syscall_enter_nomm(void)
{
	struct task_struct *tcb_task = liblinux_pal_tcb_task_struct_get();

	if (likely(tcb_task)) {
		raw_set_current(tcb_task);
		syscall_init(current, TCB_NOMM);
	} else {
		raw_set_current(liblinux_actv_task_struct_get());
		syscall_init(current, ACTV_NOMM);

		/* create and switch to new current */
		tcb_task = liblinux_syscall_ctx_setup_enter();
		if (likely(tcb_task)) {
			raw_set_current(tcb_task);
			syscall_init(current, TCB_NOMM);
		}
	}
}

void liblinux_syscall_enter_basic(void)
{
	/* basic enter may be used by idle, cannot do allocation
	 * basic enter may be used by thread/process exit notify, do not use tcb_task */
	raw_set_current(liblinux_actv_task_struct_get());
	syscall_init(current, ACTV_BASIC);
}

#ifdef CONFIG_LIBLINUX_RWSEM_CHECK
/* Put lock_count in TLS to support per-actv check */
static __thread int read_lock_count;
static __thread int write_lock_count;

static void hook_rwsem_write(void *__data, bool is_lock)
{
	if (is_lock) {
		write_lock_count++;
	} else {
		write_lock_count--;
	}
}
INIT_VENDOR_HOOK(ldk_rvh_rwsem_write, hook_rwsem_write);

static void hook_rwsem_read(void *__data, bool is_lock)
{
	if (is_lock) {
		read_lock_count++;
	} else {
		read_lock_count--;
	}
}
INIT_VENDOR_HOOK(ldk_rvh_rwsem_read, hook_rwsem_read);

static void hook_rwsem_downgrade(void *__data, int unused)
{
	write_lock_count--;
	read_lock_count++;
}
INIT_VENDOR_HOOK(ldk_rvh_rwsem_downgrade, hook_rwsem_downgrade);
#endif

void liblinux_syscall_exit(void)
{
	struct task_struct *tsk = current;

	/*
	 * just ignore signal
	 * maybe we should send signal to target tsk?
	 */
	clear_tsk_thread_flag(tsk, TIF_SIGPENDING);

	/*
	 * Always run task_work immediately, because the task_struct is reused
	 * by multiple contexts. The real `current` may switch to other task_struct
	 * or may have exited without notify.
	 */
	clear_tsk_thread_flag(tsk, TIF_NOTIFY_RESUME);

	/*
	 * This barrier pairs with task_work_add()->set_notify_resume() after
	 * hlist_add_head(task->task_works);
	 */
	smp_mb__after_atomic();
	if (unlikely(tsk->task_works))
		task_work_run();

	trace_ldk_rvh_syscall_exit(tsk);

	/*
	 * Restore cred and mm to default.
	 * Place it at the end of the function to ensure it will not be used again.
	 */
	tsk->cred = &init_cred;

	/* Check preempt and irq state, both should be enabled */
	if (!preemptible())
		panic("unexpected preempt state %d irq state %d, caller %pS\n", preempt_count(), irqs_disabled(), raw_get_preempt()->irq_save_caller);
#ifdef CONFIG_LIBLINUX_RWSEM_CHECK
	if ((read_lock_count != 0) || (write_lock_count != 0)) {
		pr_warn("%s: rwsem check failed: read_lock_count=%d, write_lock_count=%d\n",
			__func__, read_lock_count, write_lock_count);
		liblinux_pal_thread_dump(0);
		read_lock_count = 0;
		write_lock_count = 0;
	}
#endif
	raw_set_current(NULL); /* ensure that all path have syscall enter */
}

void liblinux_enter_basic(void)
{
	liblinux_syscall_enter_basic();
}

void liblinux_exit(void)
{
	liblinux_syscall_exit();
}

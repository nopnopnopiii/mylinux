// SPDX-License-Identifier: GPL-2.0-only
#include <linux/init.h>
#include <linux/init_task.h>
#include <linux/fs_struct.h>
#include <linux/utsname.h>
#include <linux/proc_ns.h>
#include <linux/init_task.h>
#include <linux/kasan.h>
#include <linux/kthread.h>
#include <linux/kmemleak.h>
#include <linux/rtmutex.h>
#include <linux/profile.h>
#include <linux/preempt.h>
#include <linux/module.h>
#include <linux/seqlock.h>
#include <linux/task_work.h>
#include <linux/ratelimit.h>
#include <linux/highmem.h>
#include <securec.h>

#include <uapi/linux/sched/types.h>
#include <linux/sched/isolation.h>

#include <trace/hooks/liblinux.h>

#include "sched/core.h"
#include "signal.h"

static __thread struct nsproxy tls_nsproxy __aligned(8);
static __thread struct task_struct tls_task __aligned(8);
static __thread struct actv_preempt_info tls_preempt_info __aligned(8);

/*
 * for ulibs, this will override `hm_user_preempt_disable`.
 * ulibs will hold lock(calling at `actv_threadpool_insert`) before `attr->actv_init`.
 * it will call `hm_user_futex_wait` (`hm_user_preempt_disable`) to goto blocked when
 * get lock failed.
 */
int liblinux_preempt_disable(void)
{
	if (unlikely(raw_get_preempt() == NULL)) {
		tls_preempt_info.preempt = liblinux_pal_preempt_init();
		raw_set_preempt(&tls_preempt_info);
	}
	preempt_disable();
	return raw_smp_processor_id();
}
EXPORT_SYMBOL(liblinux_preempt_disable);


struct task_struct *liblinux_actv_task_struct_get(void)
{
	return &tls_task;
}

enum ctx_type {
	CTX_START_KERNEL = 0,
	CTX_KTHREAD,
	CTX_RAW_THREAD,
	CTX_ACTV,
	CTX_SYSCALL,
	CTX_NR,
};

enum ctx_init_fn_type {
	INIT_FN_START = 0,
	INIT_FN_TASK_COMMON = 0, /* must be first init fn*/
	INIT_FN_TCB_CREF,
	INIT_FN_THREAD_INFO,
	INIT_FN_THREAD_INFO_TLS,
	/* task common depends on thread info */
	INIT_FN_CRED,
	INIT_FN_FLAGS,
	INIT_FN_NSPROXY,

	INIT_FN_SET_CURRENT,
	/* below depends on current */
	INIT_FN_ADDR_LIMIT,
	INIT_FN_HOOK,
	INIT_FN_SIGHAND,
	INIT_FN_USAGE,
	INIT_FN_FS_USER,
	INIT_FN_KMEMLEAK,

	INIT_FN_NR,
};

typedef int (*ctx_init_fn)(struct task_struct *p);
typedef void (*ctx_deinit_fn)(struct task_struct *p);

static int init_fn_tcb_cref(struct task_struct *p)
{
	struct thread_info *ti = task_thread_info(p);
	int ret;

	ti->thread_handle.tcb_cref = liblinux_pal_thread_sched_cref();

	ret = liblinux_pal_tcb_task_struct_set(p);
	if (unlikely(ret != 0 && liblinux_pal_tcb_task_struct_get() != p)) {
		panic("tcb task_struct already set\n");
	}

	return ret;
}

/*actv task should not set tcb task */
static int init_fn_tcb_cref_only(struct task_struct *p)
{
	struct thread_info *ti = task_thread_info(p);

	ti->thread_handle.tcb_cref = liblinux_pal_thread_sched_cref();

	return 0;
}

static int init_fn_thread_info(struct task_struct *p)
{
	struct thread_info *ti = task_thread_info(p);

	ti->umask = 0022;
	return 0;
}

static int init_fn_thread_info_tls(struct task_struct *p)
{
	if (raw_get_preempt() != &tls_preempt_info) {
		tls_preempt_info.preempt = liblinux_pal_preempt_init();
		raw_set_preempt(&tls_preempt_info);
	}
	return 0;
}

static int init_fn_task_common(struct task_struct *p)
{
	memcpy(p, &init_task, sizeof(struct task_struct));
	p->stack = (void *)0x0; /* avoid p->stack be used */
	p->cpus_ptr = &p->cpus_mask;
#ifdef CONFIG_HW_QOS_SCHED
	seqlock_init(&p->trans_lock);
	p->qos = -1;
	atomic_long_set(&p->lock, 0);
#endif
	lockdep_init_task(p);
	spin_lock_init(&p->alloc_lock);
	raw_spin_lock_init(&p->pi_lock);
	return 0;
}

static int init_fn_cred_from_init_cred(struct task_struct *p)
{
	p->cred = get_cred(&init_cred);
	return 0;
}

static int init_fn_flags_no_kthread(struct task_struct *p)
{
	p->flags &= (~(PF_KTHREAD));
	return 0;
}

static int init_fn_nsproxy_tls(struct task_struct *p)
{
	memcpy(&tls_nsproxy, &init_nsproxy, sizeof(struct nsproxy));
	p->nsproxy = &tls_nsproxy;
	/* avoid tls nsproxy get freed */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 6, 0)
	refcount_set(&p->nsproxy->count, 2);
#else
	atomic_set(&(p->nsproxy->count), 2);
#endif
	return 0;
}

extern struct nsproxy *alloc_nsproxy(void);
extern void free_nsproxy(struct nsproxy *ns);

static int init_fn_nsproxy(struct task_struct *p)
{
	p->nsproxy = alloc_nsproxy();
	if (p->nsproxy) {
		memcpy(p->nsproxy, &init_nsproxy, sizeof(struct nsproxy));
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 6, 0)
		refcount_set(&p->nsproxy->count, 1);
#else
		atomic_set(&(p->nsproxy->count), 1);
#endif
		return 0;
	} else {
		return -ENOMEM;
	}
}

static void deinit_fn_nsproxy(struct task_struct *p)
{
	struct nsproxy *ns = p->nsproxy;

	p->nsproxy = NULL;

	free_nsproxy(ns);
}

static int init_fn_set_current_by_pal(struct task_struct *p)
{
	/* offset may not init, do not use raw_set_current */
	int ret = liblinux_pal_thread_set_my_data((void *)p);
	BUG_ON(ret != 0);
	return ret;
}

static int init_fn_addr_limit_user_ds(struct task_struct *p)
{
	(void)p;
	set_fs(USER_DS);
	return 0;
}

static int init_fn_hook_init_task(struct task_struct *p)
{
	trace_ldk_rvh_init_task(p);
	return 0;
}

static int init_fn_sighand_tls(struct task_struct *p)
{
	__init_sighand(p);
	return 0;
}

static int init_fn_sighand(struct task_struct *p)
{
	return __init_sighand_kthread(p);
}

static void deinit_fn_sighand(struct task_struct *p)
{
	__cleanup_sighand(p->sighand);
}

static int init_fn_usage_tls(struct task_struct *p)
{
	/* tls task never drop */
	refcount_set(&p->usage, 2);
	return 0;
}

static int init_fn_usage_kthread(struct task_struct *p)
{
	/*
	 * in linux, the 2 usage is drop when the thread end with do_exit and
	 * when the kernel schedule from this dead thread to another.
	 * currently we simulate the second put in do_exit
	 */
	refcount_set(&p->usage, 2);
	return 0;
}

static int init_fn_usage_uthread(struct task_struct *p)
{
	/* drop when user thread exit */
	refcount_set(&p->usage, 1);
	return 0;
}

static int init_fn_fs_user(struct task_struct *p)
{
	/* `p` who copyed from `init_task` and `spin_lock` depends on `current` */
	spin_lock(&init_task.fs->lock);
	init_task.fs->users++;
	spin_unlock(&init_task.fs->lock);
	return 0;
}

static int init_fn_kmemleak_tls(struct task_struct *p)
{
	/*
	 * The `task_struct` is allocated by TLS, which will be released
	 * when thread exit. So it never leak.
	 */
	kmemleak_alloc(p, sizeof(struct task_struct), 0 /* not leak */, GFP_KERNEL);
	return 0;
}

static ctx_init_fn init_fn[CTX_NR][INIT_FN_NR] = {
	[CTX_START_KERNEL] = {
		[INIT_FN_TASK_COMMON] = init_fn_task_common,
		[INIT_FN_TCB_CREF] = init_fn_tcb_cref,
		[INIT_FN_THREAD_INFO] = init_fn_thread_info,
		[INIT_FN_THREAD_INFO_TLS] = init_fn_thread_info_tls,
		[INIT_FN_CRED] = init_fn_cred_from_init_cred,
		[INIT_FN_FLAGS] = NULL,
		[INIT_FN_NSPROXY] = NULL,
		[INIT_FN_SET_CURRENT] = init_fn_set_current_by_pal,
		[INIT_FN_ADDR_LIMIT] = NULL, /* kernel ds */
		[INIT_FN_HOOK] = NULL, /* thread no need copy from/to user */
		[INIT_FN_SIGHAND] = init_fn_sighand_tls,
		[INIT_FN_USAGE] = init_fn_usage_tls,
		[INIT_FN_FS_USER] = init_fn_fs_user,
		[INIT_FN_KMEMLEAK] = init_fn_kmemleak_tls,

	},
	[CTX_RAW_THREAD] = {
		[INIT_FN_TASK_COMMON] = init_fn_task_common,
		[INIT_FN_TCB_CREF] = init_fn_tcb_cref,
		[INIT_FN_THREAD_INFO] = init_fn_thread_info,
		[INIT_FN_THREAD_INFO_TLS] = init_fn_thread_info_tls,
		[INIT_FN_CRED] = init_fn_cred_from_init_cred,
		[INIT_FN_FLAGS] = NULL,
		[INIT_FN_NSPROXY] = NULL,
		[INIT_FN_SET_CURRENT] = init_fn_set_current_by_pal,
		[INIT_FN_ADDR_LIMIT] = NULL, /* kernel ds */
		[INIT_FN_HOOK] = NULL, /* thread no need copy from/to user */
		[INIT_FN_SIGHAND] = init_fn_sighand_tls,
		[INIT_FN_USAGE] = init_fn_usage_tls,
		[INIT_FN_FS_USER] = init_fn_fs_user,
		[INIT_FN_KMEMLEAK] = init_fn_kmemleak_tls,
	},
	[CTX_ACTV] = {
		[INIT_FN_TASK_COMMON] = init_fn_task_common,
		[INIT_FN_TCB_CREF] = init_fn_tcb_cref_only, /* kmemleak need memory alloc, which may schedule */
		[INIT_FN_THREAD_INFO] = init_fn_thread_info,
		[INIT_FN_THREAD_INFO_TLS] = init_fn_thread_info_tls,
		[INIT_FN_CRED] = NULL,
		[INIT_FN_FLAGS] = init_fn_flags_no_kthread,
		[INIT_FN_NSPROXY] = init_fn_nsproxy_tls,
		[INIT_FN_SET_CURRENT] = init_fn_set_current_by_pal,
		[INIT_FN_ADDR_LIMIT] = NULL, /* no need set addr limit, init in syscall enter */
		[INIT_FN_HOOK] = init_fn_hook_init_task,
		[INIT_FN_SIGHAND] = init_fn_sighand_tls,
		[INIT_FN_USAGE] = init_fn_usage_tls,
		[INIT_FN_FS_USER] = init_fn_fs_user,
		[INIT_FN_KMEMLEAK] = init_fn_kmemleak_tls,
	},
	[CTX_KTHREAD] = {
		[INIT_FN_TASK_COMMON] = init_fn_task_common,
		[INIT_FN_TCB_CREF] = NULL, /* init when thread create */
		[INIT_FN_THREAD_INFO] = init_fn_thread_info,
		[INIT_FN_THREAD_INFO_TLS] = NULL /* init in thread handler */,
		[INIT_FN_CRED] = init_fn_cred_from_init_cred,
		[INIT_FN_FLAGS] = NULL,
		[INIT_FN_NSPROXY] = NULL,
		[INIT_FN_SET_CURRENT] = NULL, /* set in thread heandler */
		[INIT_FN_ADDR_LIMIT] = NULL, /* kernel ds */
		[INIT_FN_HOOK] = NULL, /* thread no need copy from/to user */
		[INIT_FN_SIGHAND] = init_fn_sighand,
		[INIT_FN_USAGE] = init_fn_usage_kthread,
		[INIT_FN_FS_USER] = init_fn_fs_user,
		[INIT_FN_KMEMLEAK] = NULL /* kmemleak auto handled */,
	},
	[CTX_SYSCALL] = {
		[INIT_FN_TASK_COMMON] = init_fn_task_common,
		[INIT_FN_TCB_CREF] = init_fn_tcb_cref,
		[INIT_FN_THREAD_INFO] = init_fn_thread_info,
		[INIT_FN_THREAD_INFO_TLS] = NULL, /* syscall ctx tls always use actv's */
		[INIT_FN_CRED] = init_fn_cred_from_init_cred, /* for lazy init cred */
		[INIT_FN_FLAGS] = init_fn_flags_no_kthread,
		[INIT_FN_NSPROXY] = init_fn_nsproxy,
		[INIT_FN_SET_CURRENT] = NULL, /* set in syscall enter */
		[INIT_FN_ADDR_LIMIT] = init_fn_addr_limit_user_ds,
		[INIT_FN_HOOK] = init_fn_hook_init_task,
		[INIT_FN_SIGHAND] = init_fn_sighand,
		[INIT_FN_USAGE] = init_fn_usage_uthread,
		[INIT_FN_FS_USER] = init_fn_fs_user,
		[INIT_FN_KMEMLEAK] = NULL /* kmemleak auto handled */,
	},
};

static ctx_deinit_fn deinit_fn[CTX_NR][INIT_FN_NR] = {
	[CTX_KTHREAD] = {
		[INIT_FN_SIGHAND] = deinit_fn_sighand,
	},
	[CTX_SYSCALL] = {
		[INIT_FN_SIGHAND] = deinit_fn_sighand,
		[INIT_FN_NSPROXY] = deinit_fn_nsproxy,
	},
};

/* this function will change current */
static int ctx_setup(struct task_struct *p, enum ctx_type type)
{
	unsigned int i;
	int ret = 0;

	for (i = INIT_FN_START; i < INIT_FN_NR; i++) {
		ctx_init_fn fn = init_fn[type][i];
		if (fn) {
			ret = fn(p);
			if (ret)
				break;
		}
	}

	if (ret) {
		for (; i > INIT_FN_START; i--) {
			ctx_deinit_fn fn = deinit_fn[type][i - 1];
			if (fn)
				fn(p);
		}
	}
	return ret;

}

/* setup actv/raw_thread current, liblinux may not initialized, do not use liblinux allocation / current before setting current */
int liblinux_actv_ctx_setup(void)
{
	struct task_struct *p = &tls_task;
	enum ctx_type type;
	int ret;

	if (unlikely(get_current()) != 0)
		return 0;

	type = liblinux_pal_is_thread_ctx() ? CTX_RAW_THREAD : CTX_ACTV;

	ret = ctx_setup(p, type);
	BUG_ON(ret != 0);

	return 0;
}
EXPORT_SYMBOL(liblinux_actv_ctx_setup);

static void put_task_struct_rcu(struct rcu_head *rhp)
{
	struct task_struct *tsk = container_of(rhp, struct task_struct, rcu);
	put_task_struct(tsk);
}

void kernel_thread_cleanup(void *data)
{
	struct task_struct *p = (struct task_struct *)data;
	BUG_ON(p == NULL);

	/* the preempt_key may already be cleared */
	raw_set_preempt(&tls_preempt_info);

	if (p->io_context) {
		exit_io_context(p);
	}

	if (p->flags & PF_KTHREAD) {
		if (unlikely(current->task_works))
			task_work_run();
		put_cred(p->cred);
	}

	if (!is_thread_managed(task_thread_info(p)) && !is_kmap_addr(p)) {
		put_task_struct(p);
	} else {
		call_rcu(&p->rcu, put_task_struct_rcu);
	}
}

/* setup start kernel current, liblinux not initialized, do not use liblinux allocation, do not use current */
void liblinux_start_kernel_ctx_setup(void)
{
	struct task_struct *p = &tls_task;
	int ret;

#ifdef CONFIG_BPF_SYSCALL
	init_task.signal->rlim[RLIMIT_MEMLOCK].rlim_max = RLIM_INFINITY;
	init_task.signal->rlim[RLIMIT_MEMLOCK].rlim_cur = RLIM_INFINITY;
#endif

	ret = ctx_setup(p, CTX_START_KERNEL);
	BUG_ON(ret != 0);
}

/* for ctx_setup of devhost thread */
int liblinux_thread_setup(void)
{
	return liblinux_actv_ctx_setup();
}
EXPORT_SYMBOL(liblinux_thread_setup);

extern struct task_struct *alloc_task_struct(void);
extern void free_task_struct(struct task_struct *tsk);

struct task_struct *liblinux_kthread_task_create(void)
{
	struct task_struct *p;
	int ret;

	p = alloc_task_struct();
	if (!p)
		return NULL;

	ret = ctx_setup(p, CTX_KTHREAD);
	if (ret) {
		free_task_struct(p);
		p = NULL;
	}

	return p;
}

void liblinux_kthread_ctx_setup(void)
{
	struct task_struct *p = raw_get_current();
	init_fn_tcb_cref(p);
	init_fn_thread_info_tls(p);
}

struct task_struct *liblinux_syscall_ctx_setup(void)
{
	struct task_struct *p;
	int ret;

	p = alloc_task_struct();
	if (!p)
		return NULL;

	ret = ctx_setup(p, CTX_SYSCALL);
	if (ret) {
		free_task_struct(p);
		p = NULL;
	}

	return p;
}

void liblinux_thread_exit(void)
{
	struct task_struct *tcb_task = liblinux_pal_tcb_task_struct_get();
	if (tcb_task) {
		/* for user thread, sysmgr won't notify devhost for devhost thread and kthread */
		call_rcu(&tcb_task->rcu, put_task_struct_rcu);
	}
}

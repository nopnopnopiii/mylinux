/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: spincalls
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr 07 03:07:20 2025
 */
#ifndef INTAPI_CTRLMEM_SPINCALLS_H
#define INTAPI_CTRLMEM_SPINCALLS_H

#include <hmkernel/ctrlmem/sysconf.h>
#include <hmkernel/capability.h>

#ifdef CONFIG_KOBJ_THREAD_SPINCALL
void __no_sanitize_cfi
ctrlmem_sysconf_sched_resume_thread(void *kobj_thread, cref_t tcb_cref);
void __no_sanitize_cfi
ctrlmem_sysconf_sched_wake_thread(void *kobj_thread, cref_t tcb_cref);
extern int __no_sanitize_cfi
ctrlmem_sysconf_sched_thread_setattr(void *kobj_thread, cref_t tcb_cref,
					      void *args, unsigned long args_size);
extern int __no_sanitize_cfi
ctrlmem_sysconf_sched_thread_lt_set_conf(void *args, unsigned long args_size);

struct sysarg_thread_stat;
extern int __no_sanitize_cfi
ctrlmem_sysconf_sched_thread_stat(void *kobj_thread, cref_t tcb_cref,
				     unsigned long flag,
				     struct sysarg_thread_stat *stat);
#endif

#ifdef CONFIG_MODULE_PREEMPT
extern int __no_sanitize_cfi
ctrlmem_sysconf_sched_preempt(unsigned int type);
#endif

#endif

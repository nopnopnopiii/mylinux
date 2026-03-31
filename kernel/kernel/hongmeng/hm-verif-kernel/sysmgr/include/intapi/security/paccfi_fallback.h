/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Compatibility handling in the pac cfi scenario
 * Author: Huawei OS Kernel Lab
 * Create: Tue May 13 14:12:36 2025
 */
#ifndef SYSMGR_MEM_PACCFI_FALLBACK_H
#define SYSMGR_MEM_PACCFI_FALLBACK_H

#include <stdint.h>
#include <hmasm/types.h>
#include <hongmeng/errno.h>
#include <libstrict/strict.h>
#include <intapi/signal/signal.h>

struct process_s;
struct thread_s;

#ifndef ILL_ILLPACCFI
#define ILL_ILLPACCFI 0xACAC
#endif

#ifdef CONFIG_PACCFI_FALLBACK
/*
 * PACCFI try fix up insn abort fault
 *
 * @param  process  [I] process which need fix up
 * @param  thread   [I] thread which need fix up
 * @param  far      [I] address which need fix up
 * @return E_HM_OK if the fix up is success, E_HM_FAULT if reject to fix up
 */
int paccfi_try_fixup_iabt(struct process_s *process, struct thread_s *thread, uintptr_t far);

/*
 * PACCFI try fix up pac fault
 *
 * @param  process  [I] process which need fix up
 * @param  thread   [I] thread which need fix up
 * @param  esr      [I] the fault syndrome
 * @return E_HM_OK if the fix up is success, E_HM_FAULT if reject to fix up,
 *         E_HM_AGAIN if the fix up should be performed by loader
 */
int paccfi_try_fixup_fpac(struct process_s *process, struct thread_s *thread, uint64_t esr, uintptr_t far);
 
/*
 * When sigreturn obtains a sigframe with signum=SIGILL and si_code=ILL_ILLPACC, execute hkids_fe_pac directcall.
 *
 * @param  thread   [I] thread which need by hkids_pac module
 * @param  frame    [I] sigframe
 * @return E_HM_OK if the call sucess , E_HM_INVAL if args are invalid
 */
int paccfi_fe_pac_event_from_sigreturn(struct thread_s *thread, struct sigframe *frame);
#else
static inline int paccfi_try_fixup_iabt(struct process_s *process, struct thread_s *thread, uintptr_t far)
{
	UNUSED(process, thread, far);
	return E_HM_FAULT;
}

static inline int paccfi_try_fixup_fpac(struct process_s *process, struct thread_s *thread, uint64_t esr, uintptr_t far)
{
	UNUSED(process, thread, esr, far);
	return E_HM_FAULT;
}
 
static inline int paccfi_fe_pac_event_from_sigreturn(struct thread_s *thread, struct sigframe *frame)
{
	UNUSED(thread, frame);
	return E_HM_FAULT;
}
#endif

#endif

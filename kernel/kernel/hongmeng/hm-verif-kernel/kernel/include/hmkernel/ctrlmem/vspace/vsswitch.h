/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024. All rights reserved.
 * Description: Transfer data between two vspaces
 * Author: Huawei OS Kernel Lab
 * Create: Thu Oct 31 01:57:28 2024
 */

#ifndef HMKERNEL_CTRLMEM_VSPACE_XFER_H
#define HMKERNEL_CTRLMEM_VSPACE_XFER_H

#include <hmasm/mm/vspace.h>

struct ctrlmem_vspace_vsswitch_state_s {
	struct arch_vspace_state_s s;
	bool switched;
};

#define CTRLMEM_VSPACE_VSSWITCH_STATE_INIT { \
	.s = ARCH_VSPACE_STATE_INIT, \
	.switched = false, \
}

/*
 * __ctrlmem_vspace_vsswitch_atomic allow vsswitch a vspace without busy idx. Use
 * CPU reserved ASID for it. MUST call ctrlmem_vspace_vsswitch_atomic_restore to
 * restore original vspace hardware settings before return to userspace.
 * Between __ctrlmem_vspace_vsswitch_atomic and ctrlmem_vspace_vsswitch_atomic_restore,
 * curr vspaces keep unchanged. Kernel doesn't identify these temporary
 * vspaces as curr online vspaces.
 */

void __ctrlmem_vspace_vsswitch_atomic(
		struct ctrlmem_vspace_vsswitch_state_s *state,
		struct ctrlmem_kobj_vspace_s *kobjvs,
		struct ctrlmem_kobj_vspace_s *kobjvs_xact);

static inline void ctrlmem_vspace_vsswitch_atomic(
		struct ctrlmem_vspace_vsswitch_state_s *state,
		struct ctrlmem_kobj_vspace_s *kobjvs)
{
	__ctrlmem_vspace_vsswitch_atomic(state, kobjvs, NULL);
}

void ctrlmem_vspace_vsswitch_atomic_restore(
		const struct ctrlmem_vspace_vsswitch_state_s *state);

#endif

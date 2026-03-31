/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Header for Kernel bin in linear mapping
 * Author: Huawei OS Kernel Lab
 * Create: Thu Jul 24 03:47:37 2025
 */

#ifndef HMKERNEL_PGSTR_KBINLINEAR_H
#define HMKERNEL_PGSTR_KBINLINEAR_H

#include <hmasm/memory.h>

struct klinear_layout_s;

struct kbinlinear_populate_one_segment_s {
	paddr_t st;
	paddr_t ed;
};

#define KBINLINEAR_POPULATE_MAX_NSEGMENTS	16

struct kbinlinear_populate_s {
	struct kbinlinear_populate_one_segment_s segments[KBINLINEAR_POPULATE_MAX_NSEGMENTS];
	unsigned int nsegments;
};

#define KBINLINEAR_POPULATE_ONE_SEGMENT_INIT { \
	.st = ~(paddr_t)0UL, \
	.ed = (paddr_t)0UL, \
}
#define KBINLINEAR_POPULATE_INIT { \
	.segments = { \
		[0 ... KBINLINEAR_POPULATE_MAX_NSEGMENTS - 1] = \
			KBINLINEAR_POPULATE_ONE_SEGMENT_INIT, \
	}, \
	.nsegments = 0U, \
}

extern void pgstrtbl_populate_kbinlinear(struct kbinlinear_populate_s *p, const struct klinear_layout_s *layout);
extern void pgstrtbl_unpopulate_kbinlinear(const struct kbinlinear_populate_s *p);

#endif

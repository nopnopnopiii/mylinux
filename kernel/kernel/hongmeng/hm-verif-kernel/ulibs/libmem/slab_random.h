/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024. All rights reserved.
 * Description: Slab random function declaration
 * Author: Huawei OS Kernel Lab
 * Create: Sat Dec 22 17:16:04 2024
 */
#ifndef _ULIBS_LIBMEM_SLAB_RANDOM_H_
#define _ULIBS_LIBMEM_SLAB_RANDOM_H_

#include <libmem/slab.h>

#include <stdint.h>
#include <libstrict/strict.h>
#include <libmem/memm_slab.h>
#include <libmem/slab_bitmap.h>

struct slab_ator;
struct slab_desc;
#ifdef CONFIG_SLAB_FREELIST_RANDOM

/*
 * create and initialize an random sequence for an ator
 */
void slab_random_seq_create(struct slab_ator *s_ator);

/*
 * free the memory occupied by random sequence in the ator
 */
void slab_random_seq_destroy(struct slab_ator *s_ator);

/*
 * Find a free idx of slot randomly from the free map in a slab page
 */
uint32_t slab_random_fetch_slot_idx(struct slab_ator *s_ator, struct slab_desc *s_desc);

/*
 * initialize the global random sequence
 */
void slab_random_global_seq_init(void);

/*
 * assign the global random sequence to ator
 */
void slab_random_global_seq_assign(struct slab_ator *s_ator);

/*
 * initialize pos and random_offset in slab_desc
 */
void slab_random_desc_init(struct slab_ator *s_ator, struct slab_desc *s_desc);
#else
static inline void slab_random_seq_create(struct slab_ator *s_ator)
{
	UNUSED(s_ator);
}

static inline void slab_random_seq_destroy(struct slab_ator *s_ator)
{
	UNUSED(s_ator);
}

static inline uint32_t slab_random_fetch_slot_idx(struct slab_ator *s_ator, struct slab_desc *s_desc)
{
	return slab_bitmap_find_first_zero(s_desc, s_ator->max_slot_count);
}

static inline void slab_random_global_seq_init(void) {}

static inline void slab_random_global_seq_assign(struct slab_ator *s_ator)
{
	UNUSED(s_ator);
}

static inline void slab_random_desc_init(struct slab_ator *s_ator, struct slab_desc *s_desc)
{
	UNUSED(s_ator);
	UNUSED(s_desc);
}
#endif
#endif /* _ULIBS_LIBMEM_SLAB_RANDOM_H_ */

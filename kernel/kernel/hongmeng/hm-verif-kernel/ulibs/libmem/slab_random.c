/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024. All rights reserved.
 * Description: Implementations for slab random
 * Author: Huawei OS Kernel Lab
 * Create: Sat Dec 22 17:16:04 2024
 */

#include "slab_random.h"
#include <libmem/slab.h>

#include <libmem/memm_slab.h>
#include <libmem/slab_bitmap.h>

/*
 * The maximum allocable count that is the total allocable
 * memory in a slab page divided by the minimum size
 * of the obj,that is SLOT_ALIGN * 2, in g_sized_array
 */
#define MAX_SLAB_OBJ_ALLOC_COUNT ((SLAB_PAGE_SIZE - (uint32_t)sizeof(struct slab_desc)) / (SLOT_ALIGN * 2))
/*
 * Before slab initialized, sysmgr has no ability to
 * dynamically allocate small memory which less than
 * 4096 bytes, so statically reserve an array here for
 * g_sized_slab_ator
 */
static uint8_t g_slab_random_seq[MAX_SLAB_OBJ_ALLOC_COUNT];

static void slab_randomlize_seq(uint8_t *seq, uint32_t size)
{
	uint8_t j, tmp;
	for (uint32_t i = 0; i < size; i++) {
		seq[i] = (uint8_t)i;
	}

	for (uint32_t i = size - 1; i > 0; i--) {
		j = (uint8_t)rand();
		j %= ((uint8_t)i + 1);
		tmp = seq[j];
		seq[j] = seq[i];
		seq[i] = tmp;
	}
}

void slab_random_global_seq_init(void)
{
	slab_randomlize_seq(g_slab_random_seq, MAX_SLAB_OBJ_ALLOC_COUNT);
}

void slab_random_global_seq_assign(struct slab_ator *s_ator)
{
	BUG_ON_D(s_ator == NULL);
	s_ator->random_seq = g_slab_random_seq;
}

void slab_random_seq_create(struct slab_ator *s_ator)
{
	BUG_ON_D(s_ator == NULL);
	s_ator->random_seq = (uint8_t *)malloc(sizeof(uint8_t) * (s_ator->max_slot_count));

	if (s_ator->random_seq == NULL) {
		hm_panic("random_seq is NULL\n");
	}
	slab_randomlize_seq(s_ator->random_seq, s_ator->max_slot_count);
}

void slab_random_seq_destroy(struct slab_ator *s_ator)
{
	BUG_ON_D(s_ator == NULL);
	free(s_ator->random_seq);
	s_ator->random_seq = NULL;
}

uint32_t slab_random_fetch_slot_idx(struct slab_ator *s_ator, struct slab_desc *s_desc)
{
	BUG_ON_D(s_ator == NULL);
	BUG_ON_D(s_desc == NULL);
	uint32_t pos;
	uint32_t idx;

	pos = s_desc->pos;
	idx = slab_bitmap_find_next_zero(s_desc, s_ator->max_slot_count, pos);
	if (idx >= s_ator->max_slot_count) {
		idx = slab_bitmap_find_first_zero(s_desc, s_ator->max_slot_count);
	}
	s_desc->pos = (s_ator->random_seq[idx] + s_desc->random_offset) % s_ator->max_slot_count;
	return idx;
}

void slab_random_desc_init(struct slab_ator *s_ator, struct slab_desc *s_desc)
{
	BUG_ON_D(s_ator == NULL);
	BUG_ON_D(s_desc == NULL);
	s_desc->pos = rand() % s_ator->max_slot_count;
	s_desc->random_offset = rand() % s_ator->max_slot_count;
}

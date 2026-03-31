/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: slab bitmap
 * Author: Huawei OS Kernel Lab
 * Create: Mon May 19 10:10:10 2025
 */

#ifndef _ULIBS_LIBMEM_SLAB_BITMAP_H_
#define _ULIBS_LIBMEM_SLAB_BITMAP_H_

#include <stdint.h>
#include <libmem/slab.h>
#include <libhmsync/bitops.h>
#include <libhwsecurec/securec.h>

#define SLAB_BITMAP_REF_INVALID UINT32_MAX

struct slab_bitmap_mem_ops {
	uint32_t (*slab_bitmap_ref_alloc)(uint32_t size);
	void (*slab_bitmap_ref_free)(uint32_t bitmap_ref);
	uintptr_t (*slab_bitmap_ref_to_ptr)(uint32_t bitmap_ref);
};

#ifdef CONFIG_SLAB_BITMAP_REF
void slab_bitmap_alloc(struct slab_desc *s_desc, uint32_t max_slot_count);
void slab_bitmap_init(struct slab_desc *s_desc, uint32_t max_slot_count);
void slab_bitmap_free(struct slab_desc *s_desc);
int slab_bitmap_set_bit(struct slab_desc *s_desc, uint32_t max_slot_count, uint32_t idx);
int slab_bitmap_clear_bit(struct slab_desc *s_desc, uint32_t max_slot_count, uint32_t idx);
int slab_bitmap_test_bit(struct slab_desc *s_desc, uint32_t max_slot_count, uint32_t idx);
uint32_t slab_bitmap_find_first_zero(struct slab_desc *s_desc, uint32_t max_slot_count);
uint32_t slab_bitmap_find_next_zero(struct slab_desc *s_desc, uint32_t max_slot_count, uint32_t pos);
uint32_t slab_bitmap_find_first_one(struct slab_desc *s_desc, uint32_t max_slot_count);
uint32_t slab_bitmap_find_next_one(struct slab_desc *s_desc, uint32_t max_slot_count, uint32_t pos);
void slab_register_bitmap_mem_ops(struct slab_bitmap_mem_ops *ops);
#else
inline static void slab_bitmap_alloc(struct slab_desc *s_desc, uint32_t max_slot_count)
{
	UNUSED(s_desc, max_slot_count);
}

inline static void slab_bitmap_init(struct slab_desc *s_desc, uint32_t max_slot_count)
{
	UNUSED(max_slot_count);
	mem_zero_a(s_desc->free_map);
}

inline static void slab_bitmap_free(struct slab_desc *s_desc)
{
	UNUSED(s_desc);
}

inline static int slab_bitmap_set_bit(struct slab_desc *s_desc, uint32_t max_slot_count, uint32_t idx)
{
	return raw_bitmap_set_bit(s_desc->free_map, max_slot_count, idx);
}

inline static int slab_bitmap_clear_bit(struct slab_desc *s_desc, uint32_t max_slot_count, uint32_t idx)
{
	return raw_bitmap_clear_bit(s_desc->free_map, max_slot_count, idx);
}

inline static int slab_bitmap_test_bit(const struct slab_desc *s_desc, uint32_t max_slot_count, uint32_t idx)
{
	return raw_bitmap_test_bit(s_desc->free_map, max_slot_count, idx);
}

inline static uint32_t slab_bitmap_find_first_zero(const struct slab_desc *s_desc, uint32_t max_slot_count)
{
	return raw_bitmap_find_first_zero(s_desc->free_map, max_slot_count);
}

inline static uint32_t slab_bitmap_find_next_zero(const struct slab_desc *s_desc, uint32_t max_slot_count, uint32_t pos)
{
	return raw_bitmap_find_next_zero(s_desc->free_map, max_slot_count, pos);
}

inline static uint32_t slab_bitmap_find_first_one(struct slab_desc *s_desc, uint32_t max_slot_count)
{
	return raw_bitmap_find_first_one(s_desc->free_map, max_slot_count);
}

inline static uint32_t slab_bitmap_find_next_one(struct slab_desc *s_desc, uint32_t max_slot_count, uint32_t pos)
{
	return raw_bitmap_find_next_one(s_desc->free_map, max_slot_count, pos);
}

inline static void slab_register_bitmap_mem_ops(struct slab_bitmap_mem_ops *ops)
{
	UNUSED(ops);
}
#endif

#endif


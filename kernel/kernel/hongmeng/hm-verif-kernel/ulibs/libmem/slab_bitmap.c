/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: slab bitmap
 * Author: Huawei OS Kernel Lab
 * Create: Mon May 19 10:10:10 2025
 */

#include <libmem/slab_bitmap.h>
#include <libhmlog/hmlog.h>

static struct slab_bitmap_mem_ops g_slab_bitmap_mem_ops = {
	.slab_bitmap_ref_alloc = NULL,
	.slab_bitmap_ref_free = NULL,
	.slab_bitmap_ref_to_ptr = NULL,
};

void slab_register_bitmap_mem_ops(struct slab_bitmap_mem_ops *ops)
{
	if (ops == NULL || ops->slab_bitmap_ref_alloc == NULL || ops->slab_bitmap_ref_free == NULL ||
		ops->slab_bitmap_ref_to_ptr == NULL) {
		hm_panic("mem ops is null\n");
	}
	g_slab_bitmap_mem_ops.slab_bitmap_ref_alloc = ops->slab_bitmap_ref_alloc;
	g_slab_bitmap_mem_ops.slab_bitmap_ref_free = ops->slab_bitmap_ref_free;
	g_slab_bitmap_mem_ops.slab_bitmap_ref_to_ptr = ops->slab_bitmap_ref_to_ptr;
}

static uint32_t alloc_slab_bitmap_ref(uint32_t size)
{
	if (g_slab_bitmap_mem_ops.slab_bitmap_ref_alloc == NULL) {
		hm_panic("slab bitmap_ref_alloc not register\n");
	}

	uint32_t bitmap_ref = g_slab_bitmap_mem_ops.slab_bitmap_ref_alloc(size);
	if (bitmap_ref == SLAB_BITMAP_REF_INVALID) {
		hm_panic("slab bitmap_ref_alloc failed, size=%u\n", size);
	}

	return bitmap_ref;
}

static void free_slab_bitmap_ref(uint32_t bitmap_ref)
{
	if (g_slab_bitmap_mem_ops.slab_bitmap_ref_free == NULL) {
		hm_panic("slab bitmap_ref_free not register\n");
	}

	g_slab_bitmap_mem_ops.slab_bitmap_ref_free(bitmap_ref);
}

static uint64_t *bitmap_ref_to_ptr(uint32_t bitmap_ref)
{
	if (g_slab_bitmap_mem_ops.slab_bitmap_ref_to_ptr == NULL) {
		hm_panic("slab bitmap_ref_to_ptr not register\n");
	}

	uintptr_t bitmap = g_slab_bitmap_mem_ops.slab_bitmap_ref_to_ptr(bitmap_ref);
	if (bitmap == INVALID_VADDR) {
		hm_panic("bitmap ref to ptr failed\n");
	}
	return (uint64_t *)bitmap;
}

void slab_bitmap_alloc(struct slab_desc *s_desc, uint32_t max_slot_count)
{
	if (max_slot_count <= SLAB_MAX_INLINE_SLOTS_CNT) {
		s_desc->inline_bitmap = SLAB_INLINE_BITMAP_FLAG;
		s_desc->free_bitmap = 0;
	} else {
		s_desc->inline_bitmap = SLAB_NON_INLINE_BITMAP_FLAG;
		s_desc->bitmap_ref = alloc_slab_bitmap_ref(BITS_TO_LONGLONGS(max_slot_count) * sizeof(unsigned long long));
	}
}

void slab_bitmap_init(struct slab_desc *s_desc, uint32_t max_slot_count)
{
	/*
	 * Nothing to do, as the bitmap has already ensured that the memory
	 * is initilized to zero during the application procedure.
	 */
	UNUSED(s_desc, max_slot_count);
}

void slab_bitmap_free(struct slab_desc *s_desc)
{
	if (s_desc->inline_bitmap == SLAB_NON_INLINE_BITMAP_FLAG) {
		free_slab_bitmap_ref(s_desc->bitmap_ref);
		s_desc->bitmap_ref = SLAB_BITMAP_REF_INVALID;
	}
}

int slab_bitmap_set_bit(struct slab_desc *s_desc, uint32_t max_slot_count, uint32_t idx)
{
	uint64_t *bitmap;

	if (s_desc->inline_bitmap == SLAB_INLINE_BITMAP_FLAG) {
		bitmap = &(s_desc->free_bitmap);
	} else {
		bitmap = bitmap_ref_to_ptr(s_desc->bitmap_ref);
	}

	return raw_bitmap_set_bit((unsigned long long *)bitmap, max_slot_count, idx);
}

int slab_bitmap_clear_bit(struct slab_desc *s_desc, uint32_t max_slot_count, uint32_t idx)
{
	uint64_t *bitmap;

	if (s_desc->inline_bitmap == SLAB_INLINE_BITMAP_FLAG) {
		bitmap = &(s_desc->free_bitmap);
	} else {
		bitmap = bitmap_ref_to_ptr(s_desc->bitmap_ref);
	}

	return raw_bitmap_clear_bit((unsigned long long*)bitmap, max_slot_count, idx);
}

int slab_bitmap_test_bit(struct slab_desc *s_desc, uint32_t max_slot_count, uint32_t idx)
{
	uint64_t *bitmap;

	if (s_desc->inline_bitmap == SLAB_INLINE_BITMAP_FLAG) {
		bitmap = &(s_desc->free_bitmap);
	} else {
		bitmap = bitmap_ref_to_ptr(s_desc->bitmap_ref);
	}

	return raw_bitmap_test_bit((unsigned long long *)bitmap, max_slot_count, idx);
}

uint32_t slab_bitmap_find_first_zero(struct slab_desc *s_desc, uint32_t max_slot_count)
{
	uint64_t *bitmap;

	if (s_desc->inline_bitmap == SLAB_INLINE_BITMAP_FLAG) {
		bitmap = &(s_desc->free_bitmap);
	} else {
		bitmap = bitmap_ref_to_ptr(s_desc->bitmap_ref);
	}

	return raw_bitmap_find_first_zero((unsigned long long *)bitmap, max_slot_count);
}

uint32_t slab_bitmap_find_next_zero(struct slab_desc *s_desc, uint32_t max_slot_count, uint32_t pos)
{
	uint64_t *bitmap;

	if (s_desc->inline_bitmap == SLAB_INLINE_BITMAP_FLAG) {
		bitmap = &(s_desc->free_bitmap);
	} else {
		bitmap = bitmap_ref_to_ptr(s_desc->bitmap_ref);
	}

	return raw_bitmap_find_next_zero((unsigned long long *)bitmap, max_slot_count, pos);
}

uint32_t slab_bitmap_find_first_one(struct slab_desc *s_desc, uint32_t max_slot_count)
{
	uint64_t *bitmap;

	if (s_desc->inline_bitmap == SLAB_INLINE_BITMAP_FLAG) {
		bitmap = &(s_desc->free_bitmap);
	} else {
		bitmap = bitmap_ref_to_ptr(s_desc->bitmap_ref);
	}

	return raw_bitmap_find_first_one((unsigned long long *)bitmap, max_slot_count);
}

uint32_t slab_bitmap_find_next_one(struct slab_desc *s_desc, uint32_t max_slot_count, uint32_t pos)
{
	uint64_t *bitmap;

	if (s_desc->inline_bitmap == SLAB_INLINE_BITMAP_FLAG) {
		bitmap = &(s_desc->free_bitmap);
	} else {
		bitmap = bitmap_ref_to_ptr(s_desc->bitmap_ref);
	}
	return raw_bitmap_find_next_one((unsigned long long *)bitmap, max_slot_count, pos);
}

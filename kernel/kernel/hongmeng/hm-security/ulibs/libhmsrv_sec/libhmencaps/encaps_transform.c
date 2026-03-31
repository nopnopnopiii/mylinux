/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Encaps parser implementation
 * Author: Huawei OS Kernel Lab
 * Create: Sun Jun 22 01:19:14 2025
 */
#include <hongmeng/errno.h>
#include <libhmlog/hmlog.h>
#include <libhmencaps/encaps_transform.h>
#include <libhmencaps/encaps_str2int_hash.h>

#define SORT_ARRAY_LEN 2

#ifdef CONFIG_ENCAPS_SUPPORT_ARRAY_VALUE
static void *alloc_sec_encaps_value_mem(size_t sz, cred_idx_t *idx)
{
	int ret = sec_encaps_pool_alloc(sz, idx);
	if (ret != E_HM_OK) {
		hm_error("alloc_sec_cred_encaps_array_value_mem sec_encaps_pool_alloc failed, sz = %zu\n", sz);
		return NULL;
	}
	void *ptr = sec_encaps_pool_idx_to_ptr(*idx);
	if (ptr == NULL) {
		sec_encaps_pool_free(*idx);
		hm_error("alloc_sec_cred_encaps_array_value_mem sec_encaps_pool_idx_to_ptr failed\n");
		return NULL;
	}
	NOFAIL(memset_s(ptr, sz, 0, sz));
	return ptr;
}
#endif

static void *alloc_sec_encaps_array_mem(size_t sz, cred_idx_t *idx)
{
	int ret = sec_encaps_coobj_alloc(sz, idx);
	if (ret != E_HM_OK) {
		hm_error("alloc_sec_encaps_array_mem sec_encaps_coobj_alloc failed, sz = %zu\n", sz);
		return NULL;
	}
	void *ptr = sec_encaps_coobj_idx_to_ptr(*idx);
	if (ptr == NULL) {
		sec_encaps_coobj_free(*idx);
		hm_error("alloc_sec_encaps_array_mem sec_coobj_idx_to_ptr failed\n");
		return NULL;
	}
	NOFAIL(memset_s(ptr, sz, 0, sz));
	return ptr;
}

ENCAPS_STATIC int insert_ulv_array(int *arr, int end_pos, int max_count, int value[SORT_ARRAY_LEN])
{
	if (end_pos + 1 > max_count) {
		return end_pos;  // array is full
	}

	int left = 0;
	int right = end_pos - 1;
	int insert_pos = end_pos; // insert to array end

	while (left <= right) {
		int mid = left + (right - left) / 2;
		if (arr[mid * SORT_ARRAY_LEN] == value[0]) {
			arr[mid * SORT_ARRAY_LEN + 1] = value[1];  // update value
			return end_pos;
		} else if (arr[mid * SORT_ARRAY_LEN] < value[0]) {
			left = mid + 1;
		} else {
			insert_pos = mid;
			right = mid - 1;
		}
	}

	size_t length = sizeof(int) * SORT_ARRAY_LEN * (end_pos - insert_pos);
	if (length != 0) {
		NOFAIL(memmove_s(&arr[(insert_pos + 1) * SORT_ARRAY_LEN], length, &arr[insert_pos * SORT_ARRAY_LEN], length));
	}

	arr[insert_pos * SORT_ARRAY_LEN] = value[0];
	arr[insert_pos * SORT_ARRAY_LEN + 1] = value[1];
	return end_pos + 1;
}

ENCAPS_STATIC int sort_ulv_encaps(int *arr, int max_count, struct user_lv_encaps const *encaps)
{
	int end_pos = 0;
	for (uint32_t i = 0; i < encaps->ulv_encaps_count; ++i) {
		struct user_lv_encap *user_encap = encaps->ulv_encaps + i;
		const struct encaps_str2int *key_int = find_encaps_str2int(user_encap->key, strlen(user_encap->key));
		if (key_int == NULL) {
			hm_info("encaps key %s is NOT supported\n", user_encap->key);
			continue;
		}
		int insert_data[] = {key_int->hash_vl, i};
		end_pos = insert_ulv_array(arr, end_pos, max_count, insert_data);
	}
	return end_pos;
}

int check_encaps_input(struct user_lv_encaps *const encaps)
{
	if (encaps->ulv_encaps == NULL || encaps->ulv_encaps_count > MAX_ENCAPS_COUNT) {
		return E_HM_INVAL;
	}

	for (uint32_t i = 0; i < encaps->ulv_encaps_count; ++i) {
		struct user_lv_encap *src = encaps->ulv_encaps + i;
		if (strnlen(src->key, sizeof(src->key)) == sizeof(src->key)) {
			hm_error("check_set_encaps_input user_lv_encap.key length >= %zu\n", sizeof(src->key));
			return E_HM_INVAL;
		}
	}

	return E_HM_OK;
}

int encaps_transform(struct user_lv_encaps *const encaps, struct cred_encaps *transform_out)
{
	transform_out->base_encaps = NULL;
	transform_out->base_encaps_idx = 0;
	struct sec_encaps *dst = NULL;
	struct user_lv_encap *src = NULL;
	void *dst_value = NULL;
	cred_idx_t temp_idx = 0;

	if (encaps->ulv_encaps_count > MAX_ENCAPS_COUNT) {
		return E_HM_INVAL;
	}

	int encaps_arr[MAX_ENCAPS_COUNT][SORT_ARRAY_LEN] = { 0 };
	int arr_size = sort_ulv_encaps(&encaps_arr[0][0], encaps->ulv_encaps_count, encaps);
	transform_out->count = arr_size;
	if (arr_size == 0) {
		return E_HM_OK;
	}

	transform_out->base_encaps = sec_cred_encaps_alloc(&temp_idx);
	if (transform_out->base_encaps == NULL) {
		hm_error("encaps_transform malloc encaps cred failed\n");
		return E_HM_NOMEM;
	}
	transform_out->base_encaps_idx = temp_idx;
	transform_out->base_encaps->proc_type = transform_out->proc_type;
	transform_out->base_encaps->encaps_array =
		alloc_sec_encaps_array_mem((sizeof(struct sec_encaps) * arr_size), &transform_out->base_encaps->idx);
	if (transform_out->base_encaps->encaps_array == NULL) {
		hm_error("encaps_transform sec_encaps_pool_idx_to_ptr failed\n");
		sec_cred_encaps_put(transform_out);
		return E_HM_NOMEM;
	}
	transform_out->base_encaps->count = arr_size;

	for (int i = 0; i < arr_size; ++i) {
		src = encaps->ulv_encaps + encaps_arr[i][1];
		dst = transform_out->base_encaps->encaps_array + i;
		dst->type = src->type;
		dst->key = encaps_arr[i][0];
#ifdef CONFIG_ENCAPS_SUPPORT_ARRAY_VALUE
		if (ENCAPS_VALUE_IS_ARRAY_TYPE_VALUE(src->type) && src->value_len > 0) {
			dst_value = alloc_sec_encaps_value_mem(src->value_len, &dst->value_idx);
			if (dst_value == NULL) {
				hm_error("encaps_transform malloc array value failed, value_len = %d\n", src->value_len);
				sec_cred_encaps_put(transform_out);
				return E_HM_NOMEM;
			}
			NOFAIL(memcpy_s(dst_value, src->value_len, (const void *)src->value_ptr, src->value_len));
			dst->value_len = src->value_len;
		} else {
			dst->value = src->value;
			dst->value_len = sizeof(src->value);
		}
#else
		dst->value = src->value;
		dst->value_len = sizeof(src->value);
#endif
	}
	return E_HM_OK;
}

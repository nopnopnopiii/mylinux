/*
* Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
* Description: Encaps sec module
* Author: Huawei OS Kernel Lab
* Create: Wed Apr 24 01:19:14 2024
*/

#include <libhmencaps/encaps.h>
#include <hongmeng/errno.h>
#include <libhmsync/raw_mutex_guard.h>
#include <libhmsrv_sys/hm_security.h>
#include <libhmsync/raw_scopedptr.h>
#include <libsec/server_env.h>
#include <libhmencaps/encaps_str2int_hash.h>
#include <libsec/cred.h>

#ifdef CONFIG_ENCAPS_SUPPORT_ARRAY_VALUE
static vatomic32_t sec_encaps_mem_pool_inited = VATOMIC_INIT(0U);
#endif

int sec_encaps_mem_pool_init(bool is_creator)
{
	int rc = E_HM_OK;
#ifdef CONFIG_ENCAPS_SUPPORT_ARRAY_VALUE
	if (vatomic32_cmpxchg(&sec_encaps_mem_pool_inited, 0U, 1U) == 1U) {
		return E_HM_OK;
	}

	rc = sec_encaps_pool_init((is_creator == true) ? CRED_OWNER : CRED_USER);
	if (rc != E_HM_OK) {
		hm_error("encaps mem pool init failed, error =%s\n", hmstrerror(rc));
	}
#endif
	return rc;
}

void sec_encaps_mem_pool_fini(void)
{
}

static int find_encaps_in_array(const struct sec_encaps *encaps_array, uint32_t count,
		const char *key, uint32_t *type, uint64_t *value, uint32_t *value_len)
{
	int left;
	int right;
	int mid;
	uint32_t int_key = 0;

	const struct encaps_str2int *key_int = find_encaps_str2int(key, strlen(key));
	if (key_int == NULL) {
		return E_HM_NOOBJ;
	}
	int_key = key_int->hash_vl;

	if (encaps_array == NULL) {
		return E_HM_NOOBJ;
	}
	left = 0;
	right = (int)count - 1;
	/*
	* Loop termination condition:
	* Following loop terminate when left is larger than rignt, Since left keep increasing
	* or the right keep decreasing in loop body, it has a bound.
	* Loop condition is constant and reasonable: right is encaps_cred->encaps_array.offset,
	* which is limited, so the loop condition is reasonable.
	*/
	while (left <= right) {
		mid = (right - left) / 2 + left; /* 2 for binary search */
		if (int_key > encaps_array[mid].key) {
			left = mid + 1;
		} else if (int_key < encaps_array[mid].key) {
			right = mid - 1;
		} else {
			if (type != NULL) {
				*type = encaps_array[mid].type;
			}
			if (value != NULL) {
				*value = encaps_array[mid].value;
			}
			if (value_len != NULL) {
				*value_len = encaps_array[mid].value_len;
			}
			return E_HM_OK;
		}
	}
	return E_HM_NOOBJ;
}

static bool sec_cred_check_encaps(struct sec_cred_encaps *encaps_cred, const char *key, uint32_t type, uint64_t value)
{
	struct sec_encaps *encaps_array = NULL;
	uint32_t saved_type = 0;
	uint64_t saved_value = 0L;
	bool ret = false;

	if (encaps_cred->proc_type == ENCAPS_KERNEL_PROC) {
		ret = true;
		goto out;
	} else if (encaps_cred->count == 0U) {
		ret = false;
		goto out;
	}
	encaps_array = sec_encaps_coobj_idx_to_ptr(encaps_cred->idx);
	if (encaps_array == NULL ||
		find_encaps_in_array(encaps_array, encaps_cred->count, key, &saved_type, &saved_value, NULL) != E_HM_OK) {
		ret = false;
		goto out;
	}

	if (saved_type == type && saved_value == value) {
		ret = true;
	}
out:
	return ret;
}

static bool sec_cred_has_encaps(struct sec_cred_encaps *encaps_cred, const char *key)
{
	struct sec_encaps *encaps_array = NULL;
	bool ret = false;

	if (encaps_cred->proc_type == ENCAPS_KERNEL_PROC) {
		ret = true;
		goto out;
	} else if (encaps_cred->count == 0U) {
		ret = false;
		goto out;
	}
	encaps_array = sec_encaps_coobj_idx_to_ptr(encaps_cred->idx);
	if (encaps_array == NULL ||
		find_encaps_in_array(encaps_array, encaps_cred->count, key, NULL, NULL, NULL) != E_HM_OK) {
		ret = false;
	} else {
		ret = true;
	}
out:
	return ret;
}

static int sec_cred_get_encaps(struct sec_cred_encaps *encaps_cred, const char *key, uint32_t *type,
				uint64_t *value, uint32_t *value_len)
{
	struct sec_encaps *encaps_array;
	*type = 0;
	*value = 0L;
	int ret = E_HM_OK;

	if (encaps_cred->proc_type == ENCAPS_UNKNOWN_PROC || encaps_cred->proc_type == ENCAPS_NO_SET_PROC ||
		encaps_cred->proc_type == ENCAPS_KERNEL_PROC || encaps_cred->count == 0U) {
		ret = E_HM_NOOBJ;
		goto out;
	}
	encaps_array = sec_encaps_coobj_idx_to_ptr(encaps_cred->idx);
	if (encaps_array == NULL ||
		find_encaps_in_array(encaps_array, encaps_cred->count, key, type, value, value_len) != E_HM_OK) {
		ret = E_HM_NOOBJ;
	}
out:
	return ret;
}

bool sec_check_encaps(const struct sec_chk_cred *cred, const char *key, uint32_t type, uint64_t value)
{
	bool ret = false;
	struct sec_cred_encaps *encaps_cred = NULL;
	struct base_cred *b_cred = NULL;

	if (cred == NULL || key == NULL || cred->base_cred == NULL) {
		return ret;
	}
	b_cred = (struct base_cred *)(cred->base_cred);
	if (b_cred->encaps_idx != 0) {
		encaps_cred = sec_encaps_coobj_idx_to_ptr(b_cred->encaps_idx);
		if (encaps_cred != NULL) {
#ifdef ENABLE_PAC_HARD_CODE
			if (cred->local_mem_flag == LOCAL_CRED_FLAG) {
				// local
				hm_pacga_bcred_check(b_cred, SEC_PAC_BASE_ENCAPS, PAC_CHECK_NO_RETRY);
			} else {
				// shared_mem
				hm_pacdb_bcred_check(b_cred, SEC_PAC_BASE_ENCAPS, cred->cred_idx, PAC_CHECK_NO_RETRY);
			}
#endif
			ret = sec_cred_check_encaps(encaps_cred, key, type, value);
		}
	}

	return ret;
}
bool sec_has_encaps(const struct sec_chk_cred *cred, const char *key)
{
	bool ret = false;
	struct sec_cred_encaps *encaps_cred = NULL;
	struct base_cred *b_cred = NULL;

	if (cred == NULL || key == NULL || cred->base_cred == NULL) {
		return ret;
	}
	b_cred = (struct base_cred *)(cred->base_cred);
	if (b_cred->encaps_idx != 0) {
		encaps_cred = sec_encaps_coobj_idx_to_ptr(b_cred->encaps_idx);
		if (encaps_cred != NULL) {
#ifdef ENABLE_PAC_HARD_CODE
			if (cred->local_mem_flag == LOCAL_CRED_FLAG) {
				// local
				hm_pacga_bcred_check(b_cred, SEC_PAC_BASE_ENCAPS, PAC_CHECK_NO_RETRY);
			} else {
				// shared_mem
				hm_pacdb_bcred_check(b_cred, SEC_PAC_BASE_ENCAPS, cred->cred_idx, PAC_CHECK_NO_RETRY);
			}
#endif
			ret = sec_cred_has_encaps(encaps_cred, key);
		}
	}

	return ret;
}
int sec_get_encaps(const struct sec_chk_cred *cred, const char *key, uint32_t *type,
			uint64_t *value, uint32_t *value_len)
{
	int ret = E_HM_NOOBJ;
	struct sec_cred_encaps *encaps_cred = NULL;
	struct base_cred *b_cred = NULL;

	if (cred == NULL || key == NULL || cred->base_cred == NULL) {
		return ret;
	}
	b_cred = (struct base_cred *)(cred->base_cred);
	if (b_cred->encaps_idx != 0) {
		encaps_cred = sec_encaps_coobj_idx_to_ptr(b_cred->encaps_idx);
		if (encaps_cred != NULL) {
#ifdef ENABLE_PAC_HARD_CODE
			if (cred->local_mem_flag == LOCAL_CRED_FLAG) {
				// local
				hm_pacga_bcred_check(b_cred, SEC_PAC_BASE_ENCAPS, PAC_CHECK_NO_RETRY);
			} else {
				// shared_mem
				hm_pacdb_bcred_check(b_cred, SEC_PAC_BASE_ENCAPS, cred->cred_idx, PAC_CHECK_NO_RETRY);
			}
#endif
			ret = sec_cred_get_encaps(encaps_cred, key, type, value, value_len);
		}
	}

	return ret;
}

int sec_get_encaps_array_value(const struct sec_chk_cred *cred, const char *key, uint32_t *type,
			uint32_t *value_len, void *dst_ptr, uint32_t dst_len)
{
	int ret = E_HM_NOOBJ;
#ifdef CONFIG_ENCAPS_SUPPORT_ARRAY_VALUE
	cred_idx_t value_idx = 0;
	void *value = NULL;
	uint32_t _value_len = 0;
	uint32_t _type = 0;

	if (dst_ptr == NULL || dst_len == 0 || dst_len > USER_LV_ENCAP_MAX_VALUE_LENGTH) {
		return E_HM_INVAL;
	}
	ret = sec_get_encaps(cred, key, &_type, (uint64_t *)&value_idx, &_value_len);
	if (ret == E_HM_OK) {
		if (value_len != NULL) {
			*value_len = _value_len;
		}
		if (type != NULL) {
			*type = _type;
		}
		if (value_idx != 0 && ENCAPS_VALUE_IS_ARRAY_TYPE_VALUE((int)_type)) {
			value = sec_encaps_pool_idx_to_ptr(value_idx);
		}
	}
	if (value != NULL) {
		ret = memcpy_s(dst_ptr, dst_len, value, _value_len);
		if (ret != EOK) {
			hm_error("sec_get_encaps_array_value get value memcpy_s failed, ret = %d\n", ret);
			ret = E_HM_INVAL;
		} else {
			ret = E_HM_OK;
		}
	} else {
		hm_error("sec_get_encaps_array_value get value failed, ret = %d, type = %d\n", ret, _type);
	}
#endif
	return ret;
}

bool cred_check_encaps_from_process(struct cred_encaps *encaps_cred, const char *key, uint32_t type, uint64_t value)
{
	struct sec_encaps *encaps_array = NULL;
	uint32_t saved_type = 0;
	uint64_t saved_value = 0;
	if (encaps_cred == NULL) {
		return false;
	}
	if (encaps_cred->count == 0U || encaps_cred->base_encaps == NULL) {
		return false;
	}
	encaps_array = encaps_cred->base_encaps->encaps_array;
	if (encaps_array == NULL ||
		find_encaps_in_array(encaps_array, encaps_cred->count, key, &saved_type, &saved_value, NULL) != E_HM_OK) {
		return false;
	}
	if (saved_type == type && saved_value == value) {
		return true;
	}
	return false;
}

bool cred_has_encaps_from_process(struct cred_encaps *encaps_cred, const char *key)
{
	struct sec_encaps *encaps_array = NULL;
	if (encaps_cred == NULL) {
		return false;
	}
	if (encaps_cred->count == 0U || encaps_cred->base_encaps == NULL) {
		return false;
	}
	encaps_array = encaps_cred->base_encaps->encaps_array;
	if (encaps_array == NULL ||
		find_encaps_in_array(encaps_array, encaps_cred->count, key, NULL, NULL, NULL) != E_HM_OK) {
		return false;
	}
	return true;
}

int cred_get_encaps_from_process(struct cred_encaps *encaps_cred, const char *key,
					uint32_t *type, uint64_t *value, uint32_t *value_len)
{
	struct sec_encaps *encaps_array = NULL;
	*type = 0;
	*value = 0;
	if (encaps_cred == NULL) {
		return E_HM_NOOBJ;
	}
	if (encaps_cred->proc_type == ENCAPS_UNKNOWN_PROC ||
		encaps_cred->proc_type == ENCAPS_NO_SET_PROC ||
		encaps_cred->count == 0U ||
		encaps_cred->base_encaps == NULL) {
		return E_HM_NOOBJ;
	}
	encaps_array = encaps_cred->base_encaps->encaps_array;
	if (encaps_array == NULL ||
		find_encaps_in_array(encaps_array, encaps_cred->count, key, type, value, value_len) != E_HM_OK) {
		return E_HM_NOOBJ;
	}
	return E_HM_OK;
}

static int encaps_init(const struct sec_server_env *env)
{
	(void)env;
	return E_HM_OK;
}

static void encaps_fini(void)
{
	return;
}

struct sec_mod sec_mod_encaps = {
	.name = "encaps",
	.ref_cnt = SEC_MOD_REFCNT_NR_INITIALIZER,
	.lock = RAW_MUTEX_INITIALIZER,
	.ops = {
		.init = encaps_init,
		.fini = encaps_fini,
	},
};

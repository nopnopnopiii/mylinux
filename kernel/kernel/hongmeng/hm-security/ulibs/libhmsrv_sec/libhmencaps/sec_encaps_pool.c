/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description: Implementation of shared memory list
 * Author: Huawei OS Kernel Lab
 * Create: Thur Jun 10 22:50:00 2025
 */

/* libs */
#include <fcntl.h>
#include <string.h>

/* hongmeng ulibs */
#include <libmem/utils.h>
#include <hongmeng/errno.h>
#include <hongmeng/types.h>
#include <libhmlog/hmlog.h>
#include <libhwsecurec/securec.h>
#include <libhmsrv_sys/hm_mem.h>
#include <libhmsrv_sys/hm_coobj.h>
#include <libhmsrv_sys/hm_procmgr.h>
#include <libsec/cred.h>

/*
* Using a new coobj memory pool for encaps causes significant memory noise,
* and the root resean needs to be identified. Currently, based on the scenarios,
* we have the following requirements:
* (1) encaps does not need to support array-type values and remains stored in the cred pool
* (current status for watch and more low memory devices)
* `CONFIG_ENCAPS_SUPPORT_ARRAY_VALUE=n`, `CONFIG_ENCAPS_USE_COOBJ_CRED=y`
* (2) encaps needs to support array-type values and requires a new shared memory pool.
* However, due to memory constraints, the base parts of encaps are still stored in the cred pool
* (current status for phones and PCs)
* `CONFIG_ENCAPS_SUPPORT_ARRAY_VALUE=y`, `CONFIG_ENCAPS_USE_COOBJ_CRED=y`
* (3) encaps needs to support array-type values and completely avoids using the cred pool
*  (expected state)
* `CONFIG_ENCAPS_SUPPORT_ARRAY_VALUE=y`, `CONFIG_ENCAPS_USE_COOBJ_CRED=n`
* (4) encaps does not need to support array-type values, but a new shared memory pool is required
*  to store all encaps (Does not exist!!! error!!!)
* `CONFIG_ENCAPS_SUPPORT_ARRAY_VALUE=n`, `CONFIG_ENCAPS_USE_COOBJ_CRED=n`
*/
#ifndef CONFIG_ENCAPS_SUPPORT_ARRAY_VALUE
#ifndef CONFIG_ENCAPS_USE_COOBJ_CRED
#error "ENCAPS MEM POOL SETTING IS ERROR, PLEASE SEE sec_encaps_pool.c in hm-security"
#endif
#endif

#ifdef CONFIG_ENCAPS_SUPPORT_ARRAY_VALUE
static cred_ator g_sec_encaps_pool_ator;
vatomic32_t sec_encaps_pool_inited = VATOMIC_INIT(0U);

int sec_encaps_pool_init(enum cred_role role)
{
	int ret = E_HM_OK;
	if (vatomic32_cmpxchg(&sec_encaps_pool_inited, 0U, 1U) == 1U) {
		return E_HM_OK;
	}
	ret = coobj_init("encaps", &g_sec_encaps_pool_ator, (role == CRED_OWNER) ? COOBJ_ROLE_HOLDER : COOBJ_ROLE_RENTER,
			 false, S_IRUSR);
	return ret;
}

int sec_encaps_pool_alloc(size_t sz, cred_idx_t *idx)
{
	size_t r_idx;
	r_idx = coobj_malloc(g_sec_encaps_pool_ator, sz);
	if (r_idx != (size_t)____COOBJ_INVALID_POS) {
		*idx = r_idx;
		return E_HM_OK;
	} else {
		hm_error("encaps pool alloc mem failed \n");
		return E_HM_NOMEM;
	}
}

void *sec_encaps_pool_idx_to_ptr(cred_idx_t idx)
{
	return coobj_idx_to_ptr(g_sec_encaps_pool_ator, idx);
}

void sec_encaps_pool_free(cred_idx_t idx)
{
	coobj_free(g_sec_encaps_pool_ator, idx);
}

#ifdef CONFIG_ENCAPS_USE_COOBJ_CRED
int sec_encaps_coobj_alloc(size_t sz, cred_idx_t *idx)
{
	return sec_cred_alloc(sz, idx);
}

void *sec_encaps_coobj_idx_to_ptr(cred_idx_t idx)
{
	return sec_cred_idx_to_ptr(idx);
}

void sec_encaps_coobj_free(cred_idx_t idx)
{
	sec_cred_free(idx);
}
#else
int sec_encaps_coobj_alloc(size_t sz, cred_idx_t *idx)
{
	return sec_encaps_pool_alloc(sz, idx);
}

void *sec_encaps_coobj_idx_to_ptr(cred_idx_t idx)
{
	return sec_encaps_pool_idx_to_ptr(idx);
}

void sec_encaps_coobj_free(cred_idx_t idx)
{
	sec_encaps_pool_free(idx);
}
#endif

static void sec_encaps_array_free(cred_idx_t idx, uint32_t count)
{
	if (count > MAX_ENCAPS_COUNT) {
		hm_error("encaps array count not satisified count:%u\n", count);
		return;
	}
	struct sec_encaps *dst_ptr = NULL;

	dst_ptr = sec_encaps_coobj_idx_to_ptr(idx);
	if (dst_ptr == NULL) {
		hm_error("encaps array ptr get failed\n");
	} else {
		for (uint32_t i = 0; i < count; i++) {
			if (ENCAPS_VALUE_IS_ARRAY_TYPE_VALUE(dst_ptr[i].type) && dst_ptr[i].value_idx != 0) {
				sec_encaps_pool_free(dst_ptr[i].value_idx);
			}
		}
	}
	return;
}
#else
int sec_encaps_pool_init(enum cred_role role)
{
	return E_HM_OK;
}

int sec_encaps_pool_alloc(size_t sz, cred_idx_t *idx)
{
	return sec_cred_alloc(sz, idx);
}

void *sec_encaps_pool_idx_to_ptr(cred_idx_t idx)
{
	return sec_cred_idx_to_ptr(idx);
}

void sec_encaps_pool_free(cred_idx_t idx)
{
	sec_cred_free(idx);
}

int sec_encaps_coobj_alloc(size_t sz, cred_idx_t *idx)
{
	return sec_cred_alloc(sz, idx);
}

void *sec_encaps_coobj_idx_to_ptr(cred_idx_t idx)
{
	return sec_cred_idx_to_ptr(idx);
}

void sec_encaps_coobj_free(cred_idx_t idx)
{
	sec_cred_free(idx);
}

static void sec_encaps_array_free(cred_idx_t idx, uint32_t count)
{
	UNUSED(idx, count);
	return;
}
#endif

void sec_cred_encaps_ref_release(struct raw_refcnt *ref)
{
	struct sec_cred_encaps *ptr = container_of(ref, struct sec_cred_encaps, cred_refcnt);
	if (ptr->count != 0) {
		sec_encaps_array_free(ptr->idx, ptr->count);
		sec_encaps_coobj_free(ptr->idx);
	}
	sec_encaps_coobj_free(ptr->cred_idx);
}

struct sec_cred_encaps *sec_cred_encaps_alloc(cred_idx_t *idx_t)
{
	struct sec_cred_encaps *ptr = NULL;
	cred_idx_t idx;
	int rc;

	rc = sec_encaps_coobj_alloc(sizeof(struct sec_cred_encaps), &idx);
	if (rc != E_HM_OK) {
		return NULL;
	}
	ptr = sec_encaps_coobj_idx_to_ptr(idx);
	if (ptr == NULL) {
		sec_encaps_coobj_free(idx);
		return NULL;
	}
	NOFAIL(memset_s(ptr, sizeof(struct sec_cred_encaps), 0, sizeof(struct sec_cred_encaps)));
	ptr->cred_idx = idx;
	*idx_t = idx;
	raw_refcnt_init(&ptr->cred_refcnt, 1, sec_cred_encaps_ref_release);
	return ptr;
}

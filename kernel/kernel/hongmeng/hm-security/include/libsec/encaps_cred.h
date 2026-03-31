/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: Encaps cred check head file
 * Author: Huawei OS Kernel Lab
 * Create: Wed Apr 24 21:34:03 2024
 */

#ifndef ULIBS_LIBENCAPS_ENCAPS_CRED_H
#define ULIBS_LIBENCAPS_ENCAPS_CRED_H

#ifndef ULIBS_LIBSEC_CRED_H
#error you should include cred.h instead
#endif

/* credential.cred_encaps */
static inline void sec_cred_encaps_get(struct cred_encaps *cred)
{
	if (cred != NULL) {
		if (cred->base_encaps != NULL) {
			(void)raw_refcnt_get(&cred->base_encaps->cred_refcnt);
		}
	}
}

static inline void sec_cred_encaps_put(struct cred_encaps *cred)
{
	if (cred != NULL) {
		if (cred->base_encaps != NULL) {
			(void)raw_refcnt_put(&cred->base_encaps->cred_refcnt);
		}
		cred->base_encaps = NULL;
		/* Why we not use ____COOBJ_INVALID_POS?
		 * Usually, encaps->base_encaps_idx is 0 when it is inited
		 * and we make sure that the idx alloced would not be 0.
		 */
		cred->base_encaps_idx = 0;
		cred->count = 0;
	}
}

/* base_cred->cred_encaps */
static inline void sec_bcred_encaps_get(struct base_cred *cred)
{
	if (cred != NULL) {
		if (cred->cred_encaps != NULL) {
			(void)raw_refcnt_get(&cred->cred_encaps->cred_refcnt);
		}
	}
}

static inline void sec_bcred_encaps_put(struct base_cred *cred)
{
	if (cred != NULL) {
		if (cred->cred_encaps != NULL) {
			(void)raw_refcnt_put(&cred->cred_encaps->cred_refcnt);
		}
		cred->cred_encaps = NULL;
		/* Why we not use ____COOBJ_INVALID_POS?
		 * Usually, base_cred->encaps_idx is 0 when it is inited
		 * and we make sure that the idx alloced would not be 0.
		 */
		cred->encaps_idx = 0;
	}
}

static inline void copy_encaps_cred_for_base_cred(struct base_cred *dst_cred, struct base_cred *src_cred)
{
	sec_bcred_encaps_put(dst_cred);
	sec_bcred_encaps_get(src_cred);
	dst_cred->cred_encaps = src_cred->cred_encaps;
	dst_cred->encaps_idx = src_cred->encaps_idx;
}

/* encaps pool alloc and free is used for encaps array_type value */
int sec_encaps_pool_init(enum cred_role role);
int sec_encaps_pool_alloc(size_t sz, cred_idx_t *idx);
void sec_encaps_pool_free(cred_idx_t idx);
void *sec_encaps_pool_idx_to_ptr(cred_idx_t idx);
/* encaps coobj alloc and free is used for encaps array mem */
int sec_encaps_coobj_alloc(size_t sz, cred_idx_t *idx);
void sec_encaps_coobj_free(cred_idx_t idx);
void sec_cred_encaps_ref_release(struct raw_refcnt *ref);
struct sec_cred_encaps *sec_cred_encaps_alloc(cred_idx_t *idx_t);

/* encaps check */
bool sec_check_encaps(const struct sec_chk_cred *cred, const char *key, uint32_t type, uint64_t value);
bool sec_has_encaps(const struct sec_chk_cred *cred, const char *key);
int sec_get_encaps(const struct sec_chk_cred *cred, const char *key, uint32_t *type,
						uint64_t *value, uint32_t *value_len);
int sec_get_encaps_array_value(const struct sec_chk_cred *cred, const char *key, uint32_t *type,
			uint32_t *value_len, void *dst_ptr, uint32_t dst_len);

bool cred_check_encaps_from_process(struct cred_encaps *encaps_cred, const char *key, uint32_t type, uint64_t value);
bool cred_has_encaps_from_process(struct cred_encaps *encaps_cred, const char *key);
int cred_get_encaps_from_process(struct cred_encaps *encaps_cred, const char *key, uint32_t *type,
								uint64_t *value, uint32_t *value_len);

#endif

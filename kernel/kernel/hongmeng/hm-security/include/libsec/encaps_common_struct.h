/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Encaps base inline functions
 * Author: Huawei OS Kernel Lab
 * Create: Thu Jun 10 10:58:09 2025
 */
#ifndef ENCAPS_COMMON_STRUCT_H
#define ENCAPS_COMMON_STRUCT_H

#define MAX_ENCAPS_COUNT 64U
#define ENCAPS_INIT_VERSION 1U
#define ENCAPS_SETTED_VERSION (UINT32_MAX - 1)
/* consistent with MAX_KEY_LEN in encaps_parse.h */
#define ENCAPS_MAX_KEY_LEN 63
#define USER_LV_ENCAP_MAX_VALUE_LENGTH 512

int sec_encaps_mem_pool_init(bool is_creator);
void sec_encaps_mem_pool_fini(void);
void *sec_encaps_coobj_idx_to_ptr(cred_idx_t idx);

struct encaps_for_prctl {
	uint32_t option;
	char *key;
	uint32_t key_len;
	uint32_t value_type;
	uint32_t value;
};

enum encaps_type {
	ENCAPS_BOOL_VALUE = 1,
	ENCAPS_INT_VALUE,
	ENCAPS_ARRAY_TYPE_START= 10,
	ENCAPS_BOOL_ARRAY,
	ENCAPS_INT_ARRAY,
	ENCAPS_CHAR_ARRAY,
	ENCAPS_ARRAY_TYPE_END
};

enum encaps_proc_type {
	ENCAPS_UNKNOWN_PROC,
	ENCAPS_NO_SET_PROC,
	ENCAPS_KERNEL_PROC,
	ENCAPS_SYS_PROC,
	ENCAPS_HAP_PROC,
	ENCAPS_BIN_PROC,
	ENCAPS_SA_PROC,
};

struct sec_encaps {
	enum encaps_type type;
	uint32_t key;
	union {
		uint64_t value;
		cred_idx_t value_idx;
	};
	uint32_t value_len; /* if type < ENCAPS_ARRAY_TYPE, it means sizof(value) */
};

struct sec_cred_encaps {
	/* don't change field order because of hm_pacga_encaps_mem */
	cred_idx_t idx; /* will be protected */
	enum encaps_proc_type proc_type; /* will be protected */
	uint32_t count;
	cred_idx_t cred_idx;
	/* we use idx to calculate encaps_array so that this ptr is not need to be protected */
	struct sec_encaps *encaps_array;
	struct raw_refcnt cred_refcnt;
};

struct cred_encaps {
	uint32_t version;
	__sec_data(libsec, cntx) enum encaps_proc_type proc_type;
	__sec_data(libsec, cntx) cred_idx_t base_encaps_idx;
	__sec_data(libsec, ptr) struct sec_cred_encaps *base_encaps;
	__sec_data(libsec, cntx) uint32_t count;
};

struct user_lv_encap {
	char key[ENCAPS_MAX_KEY_LEN + 1];
	enum encaps_type type;
	union {
		uint64_t value;
		void *value_ptr;
	};
	uint32_t value_len;
};

struct user_lv_encaps {
	struct user_lv_encap *ulv_encaps;
	uint32_t ulv_encaps_count;
};

static inline bool ENCAPS_VALUE_IS_ARRAY_TYPE_VALUE(int type)
{
	if (type > ENCAPS_ARRAY_TYPE_START && type < ENCAPS_ARRAY_TYPE_END) {
		return true;
	}
	return false;
}

#endif

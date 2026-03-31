/*
* Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
* Description: HDPE evaluator and filters
* Author: 2012 CSPL
* Create: Mon Mar 31 11:01:33 2025
*/

#ifndef LIBHMHDPE_HDPE_EVALUATOR_H
#define LIBHMHDPE_HDPE_EVALUATOR_H

#include <string.h>
#include <libsec/cred.h>
#include <libhmhdpe/hdpe_def.h>

typedef enum {
	HDPE_RESULT_MATCH,
	HDPE_RESULT_MISMATCH
} filter_result_t;

typedef enum {
	HDPE_CONTEXT_VFS,
	HDPE_CONTEXT_SYSMGR,
	HDPE_CONTEXT_NETWORK,
	HDPE_CONTEXT_DEVHOST,
} hdpe_context_type_t;

typedef struct encaps_bitarray {
	uint64_t bit0;
	uint64_t bit1;
} encaps_bitarray_t;

typedef struct hdpe_policy_context {
	hdpe_context_type_t type;
	/* common context fields (shared by all kernel modules) */
	struct {
		uint64_t encaps_bitarray[ENCAPS_BITARRAY_SIZE_UL];
		uint16_t proc_psl;
		uint16_t id_type;
	} shared;

	/* object context fields */
	union {
		struct {
			char *path;
			uint64_t path_bitarray[ENCAPS_BITARRAY_SIZE_UL];
			uint32_t ioctl_value;
		} hdpe_fs_ctx;

		struct {
			uint32_t socket;
			uint32_t socket_value;
		} hdpe_net_ctx;

		struct {
			uint32_t signal;
			uint16_t obj_psl;
			uint64_t proc_encaps_bitarray[ENCAPS_BITARRAY_SIZE_UL];
			uint16_t id_type;
			uint32_t uid;
		} hdpe_sysmgr_ctx;

		struct {
			char *name;
			uint32_t ioctl_value;
		} hdpe_devhost_ctx;
	} context;
} hdpe_context_t;

struct hdpe_process_info {
	uint32_t th_id_type;
	uint16_t obj_psl;
	uint32_t uid;
	encaps_bitarray_t encaps_bitarray;
};

int get_encaps_bitarray(const struct sec_chk_cred *cred, encaps_bitarray_t *encaps_bitarray);
int get_encaps_bitarray_from_b_cred(struct base_cred *b_cred, encaps_bitarray_t *encaps_bitarray);
typedef int (*filter_eval_func_t)(uint16_t params, const hdpe_context_t *ctx, const hdpe_pool_t *env);
int hdpe_evaluate(uint32_t op, hdpe_context_t *ctx);
int hdpe_cap_check(const struct sec_chk_cred *cred, hmsel_sid_t sid, int cap, unsigned int opts, bool initns);

#endif

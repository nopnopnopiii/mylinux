/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Declaration of ATM access token id interfaces
 * Author: Huawei OS Kernel Lab
 * Create: Tue Apr 15 15:39:03 2025
 */
#ifndef ATM_TOKENID_H
#define ATM_TOKENID_H
#include <stdint.h>
#include <stdbool.h>

/* access token id 32 bits map; Be the same as userspace AccessTokenIDInner */
struct access_token_id_inner {
	uint32_t token_unique_id : 20;
	/* reserved, default 000 */
	uint32_t res : 3;
	uint32_t type_ext : 1;
	uint32_t clone_flag : 1;
	uint32_t render_flag : 1;
	uint32_t dlp_flag : 1;
	uint32_t type : 2;
	uint32_t version : 3;
};
typedef struct access_token_id_inner access_token_id_inner_t;

int32_t atm_get_hap_ptokenid_by_bin_tokenid(uint32_t bin_tokenid, uint32_t *hap_ptoken_id);
int32_t atm_get_ptokenid_by_bin_tokenid(uint32_t bin_tokenid, uint32_t *ptoken_id);
int32_t atm_get_pid_by_bin_tokenid(uint32_t bin_tokenid, pid_t *pid);

/* return true if tokenid is external bin tokenid */
bool atm_access_tokenid_external_bin_judge(uint32_t tokenid);
uint32_t atm_access_token_id_alloc(void);
int32_t atm_access_token_id_hold(uint32_t tokenid);
int32_t atm_access_token_id_put(uint32_t tokenid);
#endif /* ATM_TOKENID_H */

/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: fault inject for control flow integrity mode.
 * Author: Huawei OS Kernel Lab
 * Create: Thu Feb 06 14:35:03 2025
 */

/* Just want to use one function in libsepol, so we choose
 * 'avtab_datum_t *avtab_search(avtab_t * h, avtab_key_t * k);' as a case
 * because we can make it immediately return at beginning with h=NULL.
 */
#include <libhmseharmony/services.h>
#include <sepol/policydb/avtab.h>
#include <libhmlog/hmlog.h>

typedef avtab_datum_t *(*avtab_search_normal)(avtab_t *h, avtab_key_t *key);
typedef avtab_datum_t *(*avtab_search_attack)(void *h, void *key);

struct cfi_clang_sepol {
	avtab_search_attack attack_funcs[1];
	avtab_search_normal normal_funcs[1];
};

int test_cfi_sepol(void)
{
	struct cfi_clang_sepol test_sepol = {
		.attack_funcs = {NULL},
		.normal_funcs = {avtab_search},
	};

	avtab_t *h = NULL;
	avtab_key_t avtab_key = {0};
	hm_info("[Sepol Clang CFI]:Normal call test, will return normally, avtab_search=0x%" PRIxPTR "\n",
			(unsigned long)test_sepol.normal_funcs[0]);
	(void)test_sepol.normal_funcs[0](h, &avtab_key); // run normal_func, will return NULL as h is NULL.

	hm_info("[Sepol Clang CFI]:Attack call test, will panic in cfi_check, avtab_search=0x%" PRIxPTR "\n",
			(unsigned long)test_sepol.attack_funcs[1]);
	(void)test_sepol.attack_funcs[1](h, &avtab_key); // will panic when clang cfi is enabled.
	return E_HM_OK;
}

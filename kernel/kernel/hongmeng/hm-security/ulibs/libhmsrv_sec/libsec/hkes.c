/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Initialize hkes module
 * Author: Huawei OS Kernel Lab
 * Create: Mon May 12 22:17:41 2025
 */

#include <libsec/hkes.h>
#include <libsec/server_env.h>

static int hkes_init(const struct sec_server_env *env)
{
	UNUSED(env);
	return E_HM_OK;
}

static void hkes_fini(void)
{
}

struct sec_mod sec_mod_hkes = {
	.name = "hkes",
	.ref_cnt = SEC_MOD_REFCNT_NR_INITIALIZER,
	.lock = RAW_MUTEX_INITIALIZER,
	.ops = {
		.init = hkes_init,
		.fini = hkes_fini,
	}
};

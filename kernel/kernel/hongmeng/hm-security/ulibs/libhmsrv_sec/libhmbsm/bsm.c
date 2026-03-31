/*
* Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
* Description: bsm sec module
* Author: Huawei OS Kernel Lab
* Create: Wed Apr 25 01:19:14 2025
*/
#include <libhmbsm/bsm.h>
#include <hongmeng/errno.h>
#include <libhmsync/raw_mutex_guard.h>
#include <libhmsrv_sys/hm_security.h>
#include <libhmsync/raw_scopedptr.h>
#include <libsec/server_env.h>

#ifdef CONFIG_BSM
static int bsm_init(const struct sec_server_env *env)
{
    (void)env;
    #ifdef CONFIG_BSM
        hm_info("bsm: bsm init");
    #endif
    return E_HM_OK;
}

static void bsm_fini(void)
{
    hm_info("bsm: bsm fini");
    return;
}

struct sec_mod sec_mod_bsm = {
    .name = "bsm",
    .ref_cnt = SEC_MOD_REFCNT_NR_INITIALIZER,
    .lock = RAW_MUTEX_INITIALIZER,
    .ops = {
        .init = bsm_init,
        .fini = bsm_fini,
    },
};
#endif
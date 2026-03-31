/*
* Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
* Description: HDPE module initailization
* Author: 2012 CSPL
* Create: Wed May 14 16:45:00 2025
*/

#include <libhmhdpe/hdpe.h>
#include <hongmeng/errno.h>
#include <libhmsync/raw_mutex_guard.h>
#include <libhmsrv_sys/hm_security.h>
#include <libhmsync/raw_scopedptr.h>
#include <libsec/server_env.h>
#include <libsec/posix_cap.h>
#include <libsec/service_management.h>
#include <libsec/service_communication.h>
#include <libhmactv/actv.h>
#include <libhmhdpe/hdpe_service.h>
#include <libhmhdpe/hdpe_evaluator.h>

static int _hdpe_load_policy(const void *data, const size_t size)
{
	int ret = E_HM_OK;
	if (data == NULL || size == 0) {
		hm_error("[HDPE] input policy buffer exception\n");
		return E_HM_INVAL;
	}
	ret = hdpe_load_policy_prmem(data, size);  // from hdpe_service.c
	if (ret != E_HM_OK) {
		hm_debug("[HDPE] failed to load policy, err=%s\n", hmstrerror(ret));
	}
	return ret;
}

static int hdpe_lib_load_policy_remote(const void *data, size_t size)
{
	int ret = E_HM_OK;
	ret = _hdpe_load_policy(data, size);
	return ret;
}

static int hmhdpe_load_policy(const struct actvpool_recv *data, unsigned int service)
{
	UNUSED(service);
	int ret = E_HM_OK;
	struct hm_secs_data policy = {0};
	struct hm_secs_data_desc *desc = NULL;

	desc = hm_secs_recv_simple_data(data, struct hm_secs_data_desc, (ret) = E_HM_INVAL);
	if (ret == E_HM_OK) {
		ret = hm_secs_data_recvfrom(&policy, desc, sysif_actv_src_cnode_idx());
	}
	if (ret == E_HM_OK) {
		hm_debug("policy info: size: %zu\n", hm_secs_data_size(&policy));
		if (hm_secs_data_size(&policy) != 0u) {
			ret = hdpe_lib_load_policy_remote(hm_secs_data_addr(&policy), hm_secs_data_size(&policy));
		} else {
			ret = hdpe_lib_unload_policy();
		}
		hm_secs_data_destroy(&policy);
	}
	return ret;
}

static int hm_secs_mgmt_hdpe(unsigned int command, const struct actvpool_recv *data, unsigned int service)
{
	int ret = E_HM_OK;
	switch (command) {
		case HM_SECS_HDPE_LOAD_POLICY:
			ret = hmhdpe_load_policy(data, service);
			if (ret != E_HM_OK) {
				hm_error("failed to load hdpe policy for service, err=%s\n", hmstrerror(ret));
			}
			break;
		default:
			ret = E_HM_OPNOTSUPP;
			break;
	}
	return ret;
}

static int hdpe_init(const struct sec_server_env *env)
{
	(void)env;
#ifdef CONFIG_HKIP_HDPE_PROT
	hdpe_prmem_init();
#endif
	sec_set_hdpe_cap_check_func(hdpe_cap_check);
	return hm_secs_mgmt_register(HM_SEC_MODULE_HDPE, hm_secs_mgmt_hdpe);
}

static void hdpe_fini(void)
{
	return;
}

struct sec_mod sec_mod_hdpe = {
	.name = "hdpe",
	.ref_cnt = SEC_MOD_REFCNT_NR_INITIALIZER,
	.lock = RAW_MUTEX_INITIALIZER,
	.ops = {
		.init = hdpe_init,
		.fini = hdpe_fini,
	},
};

int hdpe_load_policy(const void *data, size_t size)
{
	int ret = E_HM_OK;
	ret = _hdpe_load_policy(data, size);
	return ret;
}

int hdpe_lib_unload_policy(void)
{
	(void)hdpe_load_policy_fallback(FBK_GRAPH + FBK_POOL + FBK_CAPLST);
	return E_HM_OK;
}

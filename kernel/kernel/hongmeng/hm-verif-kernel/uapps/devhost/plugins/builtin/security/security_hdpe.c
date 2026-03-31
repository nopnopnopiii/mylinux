/*
* Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
* Description: HDPE devhost moudule definition
* Author: 2012 CSPL
* Create: Wed May 14 16:45:00 2025
*/


#include <libsec/chk.h>
#include <libsec/cred.h>
#include <libsec/log.h>
#include <libsec/component.h>
#include <libsec/module.h>
#include <libsec/file_cred.h>
#include <libsec/cred_common.h>
#include <libsec/encaps_cred.h>

#include <devhost/file.h>
#include <devhost/device.h>

#include <libhmhdpe/hdpe.h>
#include <libhmhdpe/hdpe_cache.h>
#include <libhmhdpe/hdpe_def.h>
#include <libhmhdpe/hdpe_service.h>
#include <libhmhdpe/hdpe_match.h>
#include <libhmhdpe/hdpe_evaluator.h>
#include <generated/hmsd/hook/devhost/devhost.h>
#include <libsysif/sysmgr/api.h>
#include <intapi/security/hdpe.h>

static inline void build_hdpe_devhost_ctx(hdpe_context_t *ctx, encaps_bitarray_t encaps_bitarray,
								   char* name, uint32_t ioctl_value)
{
	ctx->type = HDPE_CONTEXT_DEVHOST;
	ctx->shared.encaps_bitarray[0] = encaps_bitarray.bit0;
	ctx->shared.encaps_bitarray[1] = encaps_bitarray.bit1;
	ctx->context.hdpe_devhost_ctx.name = name;
	ctx->context.hdpe_devhost_ctx.ioctl_value = ioctl_value;
}

static int hdpe_check_devhost_ioctl(const struct sec_chk_cred * cred, struct filp_node *file,
									unsigned int cmd, unsigned long args)
{
	UNUSED(args);
	int ret = E_HM_ACCES;
#ifdef CONFIG_SECURITY_HDPE
	int hdpe_mode = actvcall_hmcall_sec_get_hdpe_mode();
	if (hdpe_mode == HDPE_MODE_OFF) {
		hm_info("hdpe_mode is 0, hdpe_check_devhost_ioctl return E_HM_ACCES\n");
		return E_HM_ACCES;
	}
#endif

	encaps_bitarray_t encaps_bitarray = {0};
	ret = get_encaps_bitarray(cred, &encaps_bitarray);
	if (ret != E_HM_OK) {
		return E_HM_ACCES;
	}

	if (encaps_bitarray.bit0 == 0 && encaps_bitarray.bit1 == 0) {
		return E_HM_ACCES;
	}

	hdpe_context_t ctx = {0};
	build_hdpe_devhost_ctx(&ctx, encaps_bitarray, (char *)file->devinfo->devname, cmd);
	ret = hdpe_evaluate(OP_FILE_IOCTL, &ctx);
	return ret;
}

SEC_DEFINE_COMPONENT(devhost, hdpe,
	sec_define_chk_method(devhost_ioctl, hdpe_check_devhost_ioctl)
);

#define ENABLE_SEC_MOD_HDPE
#include <generated/hmsd/module/devhost/devhost.h>

/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Wrappers for methods of hkids
 * Author: Huawei OS Kernel Lab
 * Create: Tue Apr 15 17:01:53 2025
 */

#include <libhmsrv_sys/hm_hkids.h>
#include <libsysif/sysmgr/api.h>

static int hm_hkids_report_info(struct hm_actv_buf *buf, bool fwd)
{
	int err;

	err = actvxactcall_hmcall_sec_hkids_report_info(fwd, true, *buf);
	if (err < 0) {
		hm_debug("Failed to report hkids event info, err= %s\n",
			 hmstrerror(err));
		return err;
	}

	return E_HM_OK;
}

void hm_hkids_report_drv_info(const char *drv_name, int event, char *desc, unsigned char *hash, size_t hash_len)
{
	int err;
	struct secmgr_hkids_context ctx = {0};
	struct hm_actv_buf buf;
	size_t i;

	hm_actv_buf_init(&buf, &ctx, sizeof(ctx));

	err = strcpy_s(ctx.drv_ctx.name , sizeof(ctx.drv_ctx.name), drv_name);
	if (err != 0) {
		return;
	}
	if (desc != NULL) {
		err = strcpy_s(ctx.drv_ctx.desc, sizeof(ctx.drv_ctx.desc), desc);
		if (err != 0) {
			return;
		}
	}
	if (hash != NULL) {
		for (i = 0; i < hash_len && (i << 1) < sizeof(ctx.drv_ctx.hash) && err >= 0; i++) {
			err = sprintf_s(ctx.drv_ctx.hash + (i << 1), sizeof(ctx.drv_ctx.hash) - (i << 1),
					"%02x", hash[i]);
		}
		if (err <  0) {
			hm_error("[hkids] failed to get hash\n");
			return;
		}
	}
	ctx.drv_ctx.type = event;
	ctx.event_type = HKIDS_DRV_SIGN_EVENT;
	err = hm_hkids_report_info(&buf, true);
	if (err < 0) {
		hm_error("[hkids] Failed to report drv sign info for %s: %s\n",
			 drv_name, hmstrerror(err));
		return;
	}
}

int hm_hkids_report_device_teardown_info(int event, const char *desc)
{
	int err;
	struct secmgr_hkids_context ctx = {0};
	struct hm_actv_buf buf;

	if (desc == NULL) {
		return E_HM_INVAL;
	}
	hm_actv_buf_init(&buf, &ctx, sizeof(ctx));

	err = strcpy_s(ctx.teardown_ctx.desc, sizeof(ctx.teardown_ctx.desc), desc);
	if (err != 0) {
		hm_error("[hkids] failed to get description\n");
		return E_HM_INVAL;
	}
	ctx.teardown_ctx.type = event;
	ctx.event_type = HKIDS_DEVICE_TEARDOWN_EVENT;
	err = hm_hkids_report_info(&buf, false);
	if (err < 0) {
		hm_error("[hkids] Failed to report device teardown info: %s\n", hmstrerror(err));
		return err;
	}
	return E_HM_OK;
}

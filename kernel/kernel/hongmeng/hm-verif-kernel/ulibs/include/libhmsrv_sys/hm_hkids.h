/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Wrappers for methods of hkids
 * Author: Huawei OS Kernel Lab
 * Create: Tue Apr 15 17:12:05 2025
 */

#ifndef ULIBS_INCLUDE_LIBHMSRV_SYS_HM_HKIDS_H
#define ULIBS_INCLUDE_LIBHMSRV_SYS_HM_HKIDS_H

#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>
#include <libsysif/devmgr/types.h>
#include <libhmcrypt/hmcert.h>

#define HKIDS_DRV_SIGN_EVENT		0x1
#define HKIDS_DEVICE_TEARDOWN_EVENT 	0x2

#define HKIDS_DRV_EVENT_GET_SIGN_FAILED 0x1
#define HKIDS_DRV_EVENT_SIGN_INVALID    0x2

#define HKIDS_BATTERY_TEARDOWN_EVENT	0x1
#define HKIDS_REAR_PANEL_TEARDOWN_EVENT	0x2

#define SHA256_DIGEST_LENGTH 32
#define HKIDS_DRV_EVENT_HASH_LENGTH (SHA256_DIGEST_LENGTH * 2 + 1)
#define TEARDOWN_DESC_LENGTH 128
struct hkids_drv_context {
	int type;
	char name[DRIVER_NAME_LEN];
	char desc[DESCRIPTION_LEN + 1];
	char hash[HKIDS_DRV_EVENT_HASH_LENGTH];
};

struct hkids_teardown_context {
	int type;
	char desc[TEARDOWN_DESC_LENGTH + 1];
};

struct secmgr_hkids_context {
	int event_type;
	union {
		struct hkids_drv_context drv_ctx;
		struct hkids_teardown_context teardown_ctx;
	};
};
void hm_hkids_report_drv_info(const char *drv_name, int event, char *desc, unsigned char *hash, size_t hash_len);
int hm_hkids_report_device_teardown_info(int event, const char *desc);
#endif

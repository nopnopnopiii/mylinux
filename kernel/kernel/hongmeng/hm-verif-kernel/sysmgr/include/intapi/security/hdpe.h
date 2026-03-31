/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: hdpe ctrl header
 * Author: Huawei
 * Create: Wen June 4 14:31:10 2025
*/

#ifndef SYSMGR_INTAPI_HDPE_H
#define SYSMGR_INTAPI_HDPE_H
#include <stdint.h>
/* MODE FOR ENABLE OR DISABLE */
#define HDPE_MODE_OFF		0
#define HDPE_MODE_ON		1
#define HDPE_MODE_CACHE		2

int hdpe_mode_of(void);

void hdpe_mode_enable(void);

void hdpe_mode_enable_cache(void);

void hdpe_mode_disable(void);

#endif

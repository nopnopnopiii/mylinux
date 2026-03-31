/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: BSM ctrl header
 * Author: CSPL
 * Create: Wen Sep 17 09:43:10 2025
*/

#ifndef SYSMGR_INTAPI_BSM_H
#define SYSMGR_INTAPI_BSM_H

/* MODE FOR ENABLE OR DISABLE */
#define BSM_MODE_OFF	0
#define BSM_MODE_ON		1

#define __TO_STR(x) #x
#define TO_STR(x) __TO_STR(x)
#define STR_BSM_MODE_OFF TO_STR(BSM_MODE_OFF)
#define STR_BSM_MODE_ON TO_STR(BSM_MODE_ON)

int bsm_mode_of(void);
void bsm_mode_enable(void);
void bsm_mode_disable(void);
#endif

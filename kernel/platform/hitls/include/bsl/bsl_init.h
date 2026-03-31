/**
 * @defgroup    bsl_init bsl_init.h
 * @ingroup     bsl
 * @copyright   Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * @brief       This API is called by the user to perform global initialization and de-initialization.
 */

#ifndef BSL_INIT_H
#define BSL_INIT_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @ingroup bsl_init
 * @brief Initialize the BSL module.
 *
 * @par Description:
 * The user must call this interface to initialize.
 *
 * @retval #BSL_SUCCESS, error code module is successfully initialized.
 * @retval #BSL_MALLOC_FAIL, memory space is insufficient and thread lock space cannot be applied for.
 * @retval #BSL_SAL_ERR_UNKNOWN, thread lock initialization failed.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * This function must be called before using the BSL_ERR module.
 */
int32_t BSL_GLOBAL_Init(void);

/**
 * @ingroup bsl_init
 * @brief Deinitialize the BSL module.
 *
 * @par Description:
 * The user calls this interface when the process exits.
 *
 * @retval #BSL_SUCCESS, success.
 * @retval Otherwise, failure.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * This function must be called when the thread exits. Otherwise, memory leakage occurs.
 */
int32_t BSL_GLOBAL_DeInit(void);

#ifdef __cplusplus
}
#endif

#endif
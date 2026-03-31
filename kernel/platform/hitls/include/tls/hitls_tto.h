/**
 * @defgroup  hitls_tto hitls_tto.h
 * @ingroup   tls
 * @copyright Copyright (c) Huawei Technologies Co., Ltd. 2022-2022. All rights reserved.
 * @brief     TLS traffic offload
 */
#ifndef HITLS_TTO_H
#define HITLS_TTO_H

#include <stdint.h>
#include "bsl_uio.h"
#include "hitls_type.h"
#include "hitls_crypt_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @ingroup hitls_tto
 *
 * @brief Commands for controlling the TLS backup and restoration.
 */
typedef enum {
    TTO_SET_FD = 1,
    TTO_GET_FD = 2,
    TTO_SET_READ_CB = 3,
    TTO_SET_WRITE_CB = 4,
    TTO_SET_READ_APP_DATA = 5,
    TTO_SET_WRITE_APP_DATA = 6,
    TTO_RANDOM_IV_NEEDED_FOR_WRITE = 7,
    TTO_GEN_RANDOM_IV_FOR_WRITE = 8,
    TTO_SET_RANDOM_IV_FOR_WRITE = 9,
    TTO_GET_WRITE_RECORD_LEN = 10,
    TTO_GET_PENDING_APP_DATA = 11,
    TTO_GET_CONNECTION_STATE = 12
} HITLS_TTO_CtrlCmd;

/**
 * @ingroup hitls_tto
 *
 * @brief Backup data using file descriptor and TLS.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] The context for the backup operation.
 * @param cipher [IN] The cipher parameters (if any). If set, the data will be encrypted.
 * @param data [IN/OUT] The buffer to store the backup data.
 * @param length [IN] The length of the data buffer.
 * @param usedLen [OUT] Pointer to store the actual length used in the data buffer.
 *
 * @retval HITLS_SUCCESS On success.
 * @retval HITLS_NULL_INPUT If any input pointer is null.
 * @retval HITLS_MEMCPY_FAIL If memcpy fails.
 * @retval HITLS_INVALID_PARAMETER If the cipher type is invalid.
 * @retval HITLS_CRYPTO_FAILED If the encryption fails.
 */
int32_t HITLS_TTO_Backup(HITLS_Ctx *ctx, const HITLS_CipherParameters *cipher,
    uint8_t *data, uint32_t length, uint32_t *usedLen);

/**
 * @ingroup hitls_tto
 *
 * @brief Restore data from a given buffer.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * This function restores data from a given buffer using either decryption
 * or direct copying based on the provided cipher parameters.
 *
 * @param data [IN] The buffer containing the data to restore.
 * @param length [IN] The length of the data buffer.
 * @param cipher [IN] The cipher parameters (if any). If set, the data will be decrypted.
 *
 * @return A pointer to the restored context on success.
 * @return NULL If any input pointer is null or if an error occurs during restoration.
 */
HITLS_Ctx *HITLS_TTO_Restore(const uint8_t *data, uint32_t length, const HITLS_CipherParameters *cipher);

/**
 * @ingroup hitls_tto
 *
 * @brief Control operations on the context.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * This function performs various control operations on the context based on the command provided.
 *
 * @param ctx [IN] The context to perform control operations on.
 * @param cmd [IN] The command to execute.
 * @param arg [IN/OUT] The argument passed to the command.
 * @param argLen [IN] The length of the argument.
 *
 * @retval HITLS_SUCCESS On success.
 * @retval HITLS_NULL_INPUT If any input pointer is null.
 * @retval HITLS_TTO_ERR_CMD_UNKNOWN If the command is unknown.
 * @retval HITLS_TTO_ERR_GEN_W_IV If the generated write IV is invalid.
 */
int32_t HITLS_TTO_Ctrl(HITLS_Ctx *ctx, HITLS_TTO_CtrlCmd cmd, void *arg, uint32_t argLen);

#ifdef __cplusplus
}
#endif

#endif
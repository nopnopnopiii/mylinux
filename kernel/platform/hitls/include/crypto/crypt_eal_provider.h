/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * @file crypt_eal_provider.h
 */

/**
 * @defgroup crypt_eal_provider
 * @ingroup crypt
 * @brief introduced when then provider is used
 */

#ifndef CRYPT_EAL_PROVIDER_H
#define CRYPT_EAL_PROVIDER_H

#include <stdint.h>
#include "crypt_types.h"
#include "bsl_sal.h"
#include "bsl_params.h"

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

/* The hitls framework generates context for each provider */
typedef struct EAL_ProviderMgrCtx CRYPT_EAL_ProvMgrCtx;

typedef struct {
    int32_t id;
    void *func;
} CRYPT_EAL_Func;

/**
 * @ingroup crypt_eal_provider
 * @brief create Library context
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : No time-consuming.
 *
 * @return Library context
*/
CRYPT_EAL_LibCtx *CRYPT_EAL_LibCtxNew(void);

/**
 * @ingroup crypt_eal_provider
 * @brief free Library context
 * @attention
 * Thread safe     : No thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : No time-consuming.
 *
 * @param libCtx [IN] Library context
 *
 */
void CRYPT_EAL_LibCtxFree(CRYPT_EAL_LibCtx *libCtx);

/**
 * @ingroup crypt_eal_provider
 * @brief Provider load interface
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : No time-consuming.
 *
 * @param libCtx [IN] Library context
 * @param cmd [IN] Command specifying the conversion format for the provider library name.
 *                 This parameter is used to determine how the provider library name should be
 *                 converted or formatted. Possible values are:
 *                 - BSL_SAL_LIB_FMT_SO: Convert to .so format
 *                 - BSL_SAL_LIB_FMT_LIBSO: Convert to lib*.so format
 *                 - BSL_SAL_LIB_FMT_LIBDLL: Convert to lib*.dll format
 *                 - BSL_SAL_LIB_FMT_DLL: Convert to .dll format
 *                 The specific conversion is handled by the BSL_SAL_LibNameFormat function.
 * @param providerName [IN] provider name
 * @param param [IN] parameter is transparently passed to the initialization function of the underlying provider
 * @param mgrCtx [OUT] Provider context
 *
 * @retval #CRYPT_SUCCESS, if success.
 *         Other error codes see the crypt_errno.h
 */
int32_t CRYPT_EAL_ProviderLoad(CRYPT_EAL_LibCtx *libCtx, BSL_SAL_LibFmtCmd cmd,
    const char *providerName, BSL_Param *param, CRYPT_EAL_ProvMgrCtx **mgrCtx);

/**
 * @ingroup crypt_eal_provider
 * @brief Control provider interface
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : No time-consuming.
 *
 * @param ctx [IN] Provider context
 * @param cmd [IN] Control command
 * @param val [IN/OUT] Value associated with the command
 * @param valLen [IN] Length of the value
 *
 * @retval #CRYPT_SUCCESS, if success.
 *         Other error codes see the crypt_errno.h
 */
int32_t CRYPT_EAL_ProviderCtrl(CRYPT_EAL_ProvMgrCtx *ctx, int32_t cmd, void *val, uint32_t valLen);

/**
 * @ingroup crypt_eal_provider
 * @brief Provider unload interface
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : No time-consuming.
 *
 * @param libCtx [IN] Library context
 * @param cmd [IN] Command specifying the conversion format for the provider library name.
 *                 This parameter is used to determine how the provider library name should be
 *                 converted or formatted. Possible values are:
 *                 - BSL_SAL_LIB_FMT_SO: Convert to .so format
 *                 - BSL_SAL_LIB_FMT_LIBSO: Convert to lib*.so format
 *                 - BSL_SAL_LIB_FMT_LIBDLL: Convert to lib*.dll format
 *                 - BSL_SAL_LIB_FMT_DLL: Convert to .dll format
 *                 The specific conversion is handled by the BSL_SAL_LibNameFormat function.
 * @param providerName [IN] provider name
 *
 * @retval #CRYPT_SUCCESS, if success.
 *         Other error codes see the crypt_errno.h
 */
int32_t CRYPT_EAL_ProviderUnload(CRYPT_EAL_LibCtx *libCtx, BSL_SAL_LibFmtCmd cmd, const char *providerName);

/**
 * @ingroup crypt_eal_provider
 * @brief Set the path to load the provider and support duplicate settings.
 *  Repeating settings will release the previous path.
 * @attention
 * Thread safe     : No thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : No time-consuming.
 *
 * @param libCtx [IN] Library context
 * @param serchPath [IN] the path to load the provider
 *
 * @retval #CRYPT_SUCCESS, if success.
 *         Other error codes see the crypt_errno.h
 */
int32_t CRYPT_EAL_ProviderSetLoadPath(CRYPT_EAL_LibCtx *libCtx, const char *searchPath);

/**
 * @ingroup crypt_eal_provider
 * @brief Obtains functions from the specified provider based on the operId (CRYPT_EAL_OPERAID_XXX).
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : No time-consuming.
 *
 * @param libCtx [IN] Library context
 * @param operaId [IN] OperId, such as CRYPT_EAL_OPERAID_SIGN
 * @param algId [IN] Algorithm ID
 * @param attribute [IN] The attribute of the provider
 * @param funcs [OUT] functions
 * @param provCtx [OUT] Provider context
 *
 * @retval #CRYPT_SUCCESS, if success.
 *         Other error codes see the crypt_errno.h
 */
int32_t CRYPT_EAL_ProviderGetFuncs(CRYPT_EAL_LibCtx *libCtx, int32_t operaId, int32_t algId,
    const char *attribute, const CRYPT_EAL_Func **funcs, void **provCtx);

#ifdef __cplusplus
}
#endif // __cplusplus

#endif // CRYPT_EAL_PROVIDER_H

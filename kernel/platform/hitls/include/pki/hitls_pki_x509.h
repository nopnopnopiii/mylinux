/**
 * @copyright Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * @file      hitls_pki_x509.h
 * @brief     Defines the interface of the pki module.
 * @create:   2024-07-08
 */

#ifndef HITLS_PKI_X509_H
#define HITLS_PKI_X509_H

#include "hitls_pki_cert.h"
#include "hitls_pki_crl.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _HITLS_X509_StoreCtx HITLS_X509_StoreCtx;

/**
 * @ingroup hitls_pki_x509
 * @brief Allocate a StoreCtx.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @return HITLS_X509_StoreCtx *
 */
HITLS_X509_StoreCtx *HITLS_X509_StoreCtxNew(void);

/**
 * @ingroup hitls_pki_x509
 * @brief Release the StoreCtx.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param storeCtx    [IN] StoreCtx.
 * @retval void
 */
void HITLS_X509_StoreCtxFree(HITLS_X509_StoreCtx *storeCtx);

/**
 * @ingroup hitls_pki_x509
 * @brief Generic function to process StoreCtx.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param storeCtx [IN] StoreCtx.
 * @param cmd [IN] HITLS_X509_Cmd                       data type           data length
 *        HITLS_X509_STORECTX_SET_PARAM_DEPTH           int32_t             sizeof(int32_t)
 *        HITLS_X509_STORECTX_SET_PARAM_FLAGS           uint64_t            sizeof(uint64_t)
 *        HITLS_X509_STORECTX_SET_TIME                  int64_t             sizeof(int64_t)
 *        HITLS_X509_STORECTX_SET_SECBITS               uint32_t            sizeof(uint32_t)
 *        HITLS_X509_STORECTX_CLR_PARAM_FLAGS           uint64_t            sizeof(uint64_t)
 *        HITLS_X509_STORECTX_DEEP_COPY_SET_CA          HITLS_X509_Cert     -
 *        HITLS_X509_STORECTX_SHALLOW_COPY_SET_CA       HITLS_X509_Cert     -
 *        HITLS_X509_STORECTX_SET_CRL                   HITLS_X509_Crl      -
 *        HITLS_X509_STORECTX_REF_UP                    int                 sizeof(int)
 * @param val [IN/OUT] input and output value.
 * @param valLen [IN] value length.
 * @retval #HITLS_PKI_SUCCESS, success.
 *         Error codes can be found in hitls_pki_errno.h
 */
int32_t HITLS_X509_StoreCtxCtrl(HITLS_X509_StoreCtx *storeCtx, int32_t cmd, void *val, uint32_t valLen);

/**
 * @ingroup hitls_pki_x509
 * @brief Certificate chain verify function.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param storeCtx [IN] StoreCtx.
 * @param chain [IN] certificate chain.
 * @retval #HITLS_PKI_SUCCESS, success.
 *         Error codes can be found in hitls_pki_errno.h
 */
int32_t HITLS_X509_CertVerify(HITLS_X509_StoreCtx *storeCtx, HITLS_X509_List *chain);

/**
 * @ingroup hitls_pki_x509
 * @brief Certificate chain build function.
 * @attention
 * Thread safe     : Not hread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param storeCtx [IN] StoreCtx.
 * @param isWithRoot [IN] whether the root cert is included.
 * @param cert [IN] certificate.
 * @param chain [OUT] certificate chain.
 * @retval #HITLS_PKI_SUCCESS, success.
 *         Error codes can be found in hitls_pki_errno.h
 */
int32_t HITLS_X509_CertChainBuild(HITLS_X509_StoreCtx *storeCtx, bool isWithRoot, HITLS_X509_Cert *cert,
    HITLS_X509_List **chain);

#ifdef __cplusplus
}
#endif

#endif // HITLS_PKI_X509_H

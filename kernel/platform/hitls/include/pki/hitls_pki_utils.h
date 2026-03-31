/**
 * @copyright Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * @file      hitls_pki_utils.h
 * @brief     Defines the interface of the pki module.
 * @create:   2024-07-08
 */

#ifndef HITLS_PKI_UTILS_H
#define HITLS_PKI_UTILS_H

#include "bsl_uio.h"
#include "hitls_pki_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _HITLS_X509_Ext HITLS_X509_Ext;

typedef struct _HITLS_X509_Attrs HITLS_X509_Attrs;

/**
 * @ingroup hitls_pki_utils
 * @brief Generic function to print data.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param cmd     [IN] HITLS_PKI_PrintCmd
 * @param val     [IN] The data to be printed.
 * @param valLen  [In] The length of the data to be printed.
 * @param uio     [In] Pointer to the BSL_UIO structure.
 * @retval #HITLS_PKI_SUCCESS, success.
 *         error codes see the hitls_pki_errno.h
 */
int32_t HITLS_PKI_PrintCtrl(int32_t cmd, void *val, uint32_t valLen, BSL_UIO *uio);

/**
 * @ingroup hitls_pki_utils
 * @brief Generic function to set/get an extension.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ext    [IN] extensions
 * @param cmd    [IN] HITLS_X509_EXT_SET_XXX
 *        cmd                               data type
 *        HITLS_X509_EXT_GET|SET_KUSAGE         HITLS_X509_ExtKeyUsage
 *        HITLS_X509_EXT_GET|SET_BCONS          HITLS_X509_ExtBCons
 *        HITLS_X509_EXT_GET|SET_AKI            HITLS_X509_ExtAki
 *        HITLS_X509_EXT_GET|SET_SKI            HITLS_X509_ExtSki
 *        HITLS_X509_EXT_GET|SET_SAN            HITLS_X509_ExtSan
 *        HITLS_X509_EXT_GET|SET_EXKUSAGE       HITLS_X509_ExtExKeyUsage
 *        HITLS_X509_EXT_CHECK_SKI              bool
 * @param val    [IN/OUT] input and output value
 * @param valLen [In] value length
 * @retval #HITLS_PKI_SUCCESS, success.
 *         Error codes can be found in hitls_pki_errno.h
 */
int32_t HITLS_X509_ExtCtrl(HITLS_X509_Ext *ext, int32_t cmd, void *val, uint32_t valLen);

/**
 * @ingroup hitls_pki_utils
 * @brief Allocate a extension.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param type [IN] Type of the extension to allocate.
 * @return HITLS_X509_Ext *
 */
HITLS_X509_Ext *HITLS_X509_ExtNew(int32_t type);

/**
 * @ingroup hitls_pki_utils
 * @brief Unallocate a extension.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ext [IN] The extension.
 */
void HITLS_X509_ExtFree(HITLS_X509_Ext *ext);

/**
 * @ingroup hitls_pki_utils
 * @brief clear the HITLS_X509_ExtAki structure.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * @par Description: This interface needs to be called to clean up memory when obtaining AKI extensions from
 *  certificates, CRLs, or CSRs using the macro HITLS_X509_EXT_GET_AKI.
 *
 * @param aki [IN] The HITLS_X509_ExtAki aki
 */
void HITLS_X509_ClearAuthorityKeyId(HITLS_X509_ExtAki *aki);

/**
 * @ingroup hitls_pki_utils
 * @brief Free a general name.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param data [IN] The general name.
 */
void HITLS_X509_FreeGeneralName(HITLS_X509_GeneralName *data);

/**
 * @ingroup hitls_pki_utils
 * @brief New a list of distinguish name, the item is HITLS_X509_NameNode.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * You need to HITLS_X509_DnListFree to free list, after the end of use
 *
 * @return #BslList *, success.
 *         error return NULL.
 */
BslList *HITLS_X509_DnListNew(void);

/**
 * @ingroup hitls_pki_utils
 * @brief New a list of distinguish name, the list .
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param list [IN] The name list
 * @retval  void
 */
void HITLS_X509_DnListFree(BslList *dnList);

/**
 * @ingroup hitls_pki_utils
 * @brief Add a distinguish name array to list.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param list [IN] The name list
 * @param dnNames   [IN] dnName array
 * @param size   [IN] The count of dnName array
 * @retval #HITLS_PKI_SUCCESS, success.
 *         Error codes can be found in hitls_pki_errno.h
 */
int32_t HITLS_X509_AddDnName(BslList *list, HITLS_X509_DN *dnNames, uint32_t size);

/**
 * @ingroup hitls_pki_utils
 * @brief Generic function to process attribute function
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param attributes [IN] The attribute list
 * @param cmd [IN] HITLS_X509_AttrCmd
 * @param val [IN]                                        data type
 *        HITLS_X509_ATTR_XX_REQUESTED_EXTENSIONS         HITLS_X509_Ext
 * @param valLen [IN] The length of value.
 * @retval #HITLS_PKI_SUCCESS, success.
 *         Error codes can be found in hitls_pki_errno.h
 */
int32_t HITLS_X509_AttrCtrl(HITLS_X509_Attrs *attributes, HITLS_X509_AttrCmd cmd, void *val, uint32_t valLen);

#ifdef __cplusplus
}
#endif

#endif // HITLS_PKI_UTILS_H

/**
 * @copyright Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * @file      hitls_pki_crl.h
 * @brief     Defines the interface of the pki module.
 * @create:   2024-07-08
 */

#ifndef HITLS_PKI_CRL_H
#define HITLS_PKI_CRL_H

#include "hitls_pki_types.h"
#include "crypt_eal_pkey.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _HITLS_X509_Crl HITLS_X509_Crl;

typedef struct _HITLS_X509_CrlEntry HITLS_X509_CrlEntry;

/**
 * @ingroup hitls_pki_crl
 * @brief Allocate a crl.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @return HITLS_X509_Crl *
 */
HITLS_X509_Crl *HITLS_X509_CrlNew(void);

/**
 * @ingroup hitls_pki_crl
 * @brief Release the CRL.
 * @par Description: Release the memory of the CRL.
 *
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * @param crl           [IN] CRL after parse.
 * @return Error code
 */
void HITLS_X509_CrlFree(HITLS_X509_Crl *crl);

/**
 * @ingroup hitls_pki_crl
 * @brief Crl setting interface.
 * @par Description: Set CRL information.
 *         parameter           data type         Length(len):number of data bytes
 * HITLS_X509_REF_UP       int           The length is sizeof(int), which is used to increase the
 *                                       number of CRL references.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * @param crl            [IN] CRL data
 * @param cmd            [IN] Set type.
 * @param val           [OUT] Set data.
 * @param valLen         [IN] The length of val.
 * @return Error code
 */
int32_t HITLS_X509_CrlCtrl(HITLS_X509_Crl *crl, int32_t cmd, void *val, uint32_t valLen);

/**
 * @ingroup hitls_pki_crl
 * @brief Parse the CRL in the buffer.
 * @par Description: Parse the CRL in the buffer.
 *  If the encoding is successful, the memory for the crl is requested from within the function,
 *  and the user needs to free it after using it. When the parameter is BSL_FORMAT_PEM and
 *  BSL_FORMAT_UNKNOWN, the buff of encode needs to end with '\0'
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * @param format         [IN] Encoding format: BSL_FORMAT_PEM/BSL_FORMAT_ASN1/
 *                            BSL_FORMAT_UNKNOWN.
 * @param encode         [IN] CRL data.
 * @param crl           [OUT] CRL after parse.
 * @return Error code
 */
int32_t HITLS_X509_CrlParseBuff(int32_t format, const BSL_Buffer *encode, HITLS_X509_Crl **crl);

/**
 * @ingroup hitls_pki_crl
 * @brief Parse the CRL in the file.
 * @par Description: Parse the CRL in the file.
 *  If the encoding is successful, the memory for the crl is requested from within the function,
 *  and the user needs to free it after using it.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * @param format         [IN] Encoding format: BSL_FORMAT_PEM/BSL_FORMAT_ASN1/
 *                            BSL_FORMAT_UNKNOWN.
 * @param path           [IN] CRL file path.
 * @param crl           [OUT] CRL after parse.
 * @return Error code
 */
int32_t HITLS_X509_CrlParseFile(int32_t format, const char *path, HITLS_X509_Crl **crl);

/**
 * @ingroup hitls_pki_crl
 * @brief Parse the CRLs in the file.
 * @par Description: Parse multiple CRLs in the file.
 *  If the encoding is successful, the memory for the crllist is requested from within the function,
 *  and the user needs to free it after using it.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * @param format         [IN] Encoding format: BSL_FORMAT_PEM/BSL_FORMAT_ASN1/
 *                            BSL_FORMAT_UNKNOWN.
 * @param path           [IN] CRL file path.
 * @param crllist       [OUT] CRL list after parse.
 * @return Error code
 */
int32_t HITLS_X509_CrlParseBundleFile(int32_t format, const char *path, HITLS_X509_List **crlList);

/**
 * @ingroup hitls_pki_crl
 * @brief Generate a CRL and encode it.
 * @par Description: This function encodes the CRL into the specified format.
 *  If the encoding is successful, the memory for the encode data is requested from within the function,
 *  and the user needs to free it after using it.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * This function is used after parsing the crl or after signing.
 *
 * @param format        [IN] Encoding format: BSL_FORMAT_PEM or BSL_FORMAT_ASN1.
 * @param crl           [IN] CRL raw data.
 * @param buff          [OUT] Encode data.
 * @return Error code
 */
int32_t HITLS_X509_CrlGenBuff(int32_t format, HITLS_X509_Crl *crl, BSL_Buffer *buff);

/**
 * @ingroup hitls_pki_crl
 * @brief Generate a CRL and encode it to specific file.
 * @par Description: This function encodes the CRL into the specified format.
 *  If the encoding is successful, the memory for the encode data is requested from within the function,
 *  and the user needs to free it after using it.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * This function is used after parsing the crl or after signing.
 * @param format         [IN] Encoding format: BSL_FORMAT_PEM or BSL_FORMAT_ASN1.
 * @param crl            [IN] CRL raw data.
 * @param path          [OUT] Encoding data file path.
 * @return Error code
 */
int32_t HITLS_X509_CrlGenFile(int32_t format, HITLS_X509_Crl *crl, const char *path);

/**
 * @ingroup hitls_pki_crl
 * @brief Verify the integrity of the CRL.
 * @par Description: This function verifies the integrity of the CRL
 *
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * For generated CRLs, must be called after signing.
 * @param pubkey         [IN] pubkey.
 * @param crl            [IN] CRL info.
 * @return Error code
 */
int32_t HITLS_X509_CrlVerify(void *pubkey, const HITLS_X509_Crl *crl);

/**
 * @ingroup hitls_pki_crl
 * @brief Signing a CRL.
 * @par Description: This function is used to sign the CRL.
 *
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * 1. This function can only be used when generating a new crl.
 * 2. Before signing, you need to call the HITLS_X509_CrlCtrl interface to set the CRL information.
 * 3. The interface can be called multiple times, and the signature is regenerated on each call.
 * @param mdId           [IN] hash algorithm.
 * @param prvKey         [IN] private key.
 * @param algParam       [IN] signature parameter, for example, rsa-pss parameter.
 * @param crl            [IN/OUT] CRL info.
 * @return Error code
 */
int32_t HITLS_X509_CrlSign(int32_t mdId, const CRYPT_EAL_PkeyCtx *prvKey, const HITLS_X509_SignAlgParam *algParam,
    HITLS_X509_Crl *crl);

/**
 * @ingroup hitls_pki_crl
 * @brief Allocate a revoked certificate.
 *
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * @return HITLS_X509_CrlEntry *
 */
HITLS_X509_CrlEntry *HITLS_X509_CrlEntryNew(void);

/**
 * @ingroup hitls_pki_crl
 * @brief Release the CRL certificateRevoke struct .
 * @par Description: Release the memory of the CRL certificateRevoke struct.
 *
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * @param entry            [IN] entry info.
 * @return Error code
 */
void HITLS_X509_CrlEntryFree(HITLS_X509_CrlEntry *entry);

/**
 * @ingroup hitls_pki_crl
 * @brief Generate a CRL and encode it to specific file.
 * @par Description: This function encodes the CRL into the specified format.
 *  If the encoding is successful, the memory for the encode data is requested from within the function,
 *  and the user needs to free it after using it.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * @param revoked [IN] Pointer to revoked certificate entry.
 * @param cmd [IN] Command type for CRL operation.
 * @param val [IN] Additional parameter for command.
 * @param valLen [IN] Length of the additional parameter.
 * @return Error code
 */
int32_t HITLS_X509_CrlEntryCtrl(HITLS_X509_CrlEntry *revoked, int32_t cmd, void *val, uint32_t valLen);

#ifdef __cplusplus
}
#endif

#endif // HITLS_PKI_CRL_H

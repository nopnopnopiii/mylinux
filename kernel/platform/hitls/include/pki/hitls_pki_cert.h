/**
 * @copyright Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * @file      hitls_pki_cert.h
 * @brief     Defines the interface of the pki module.
 * @create:   2024-07-08
 */

#ifndef HITLS_PKI_CERT_H
#define HITLS_PKI_CERT_H

#include "hitls_pki_types.h"
#include "crypt_eal_pkey.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _HITLS_X509_Cert HITLS_X509_Cert;

/**
 * @ingroup hitls_pki_cert
 * @brief Allocate a certificate.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @return HITLS_X509_Cert *
 */
HITLS_X509_Cert *HITLS_X509_CertNew(void);

/**
 * @ingroup hitls_pki_cert
 * @brief Unallocate a certificate.
 * @attention
 * Thread safe     : Not Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param cert [IN] The certificate.
 */
void HITLS_X509_CertFree(HITLS_X509_Cert *cert);

/**
 * @ingroup hitls_pki_cert
 * @brief Duplicate a certificate.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param src  [IN] Source certificate.
 * @return HITLS_X509_Cert *, success.
 *         NULL, fail.
 */
HITLS_X509_Cert *HITLS_X509_CertDup(HITLS_X509_Cert *src);

/**
 * @ingroup hitls_pki_cert
 * @brief Sign a certificate.
 *
 * @attention
 * Thread safe     : Not Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * 1. This function can only be used when generating a new certificate.
 * 2. You need to first call interfaces HITLS_X509_CertCtrl to set cert information.
 *
 * @param mdId     [IN] The message digest algorithm ID.
 * @param prvKey   [IN] The private key context used for signing.
 * @param algParam [IN] The signature algorithm parameters.
 * @param cert     [IN] The certificate to be signed.
 * @retval #HITLS_PKI_SUCCESS, success.
 *         Error codes can be found in hitls_pki_errno.h
 */
int32_t HITLS_X509_CertSign(int32_t mdId, const CRYPT_EAL_PkeyCtx *prvKey, const HITLS_X509_SignAlgParam *algParam,
    HITLS_X509_Cert *cert);

/**
 * @ingroup hitls_pki_cert
 * @brief Compute the digest of the certificate.
 *
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * This function must be called after generating or parsing a certificate.
 *
 * @param cert  [IN] The certificate.
 * @param mdId [IN] Digest algorithm.
 * @param data [IN/OUT] The digest result.
 * @param dataLen [IN/OUT] The length of the digest.
 * @retval #HITLS_PKI_SUCCESS, success.
 *         Error codes can be found in hitls_pki_errno.h
 */
int32_t HITLS_X509_CertDigest(HITLS_X509_Cert *cert, CRYPT_MD_AlgId mdId, uint8_t *data, uint32_t *dataLen);

/**
 * @ingroup hitls_pki_cert
 * @brief Generic function to process certificate.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param cert   [IN] The certificate.
 * @param cmd    [IN] HITLS_X509_Cmd
 * @param val    [IN/OUT] input and output value
 * @param valLen [In] value length
 * @retval #HITLS_PKI_SUCCESS, success.
 *         Error codes can be found in hitls_pki_errno.h
 */
int32_t HITLS_X509_CertCtrl(HITLS_X509_Cert *cert, int32_t cmd, void *val, uint32_t valLen);

/**
 * @ingroup hitls_pki_cert
 * @brief Parse the CERT in the buffer.
 * @par Description: Parse the CERT in the buffer.
 *  If the encoding is successful, the memory for the crl is requested from within the function,
 *  and the user needs to free it after using it. When the parameter is BSL_FORMAT_PEM and
 *  BSL_FORMAT_UNKNOWN, the buff of encode needs to end with '\0'
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * @param format [IN] Encoding format: BSL_FORMAT_PEM/BSL_FORMAT_ASN1/BSL_FORMAT_UNKNOWN.
 * @param encode [IN] CERT data.
 * @param cert   [OUT] CERT after parse.
 * @return #HITLS_PKI_SUCCESS, success.
 *         Error codes can be found in hitls_pki_errno.h
 */
int32_t HITLS_X509_CertParseBuff(int32_t format, const BSL_Buffer *encode, HITLS_X509_Cert **cert);

/**
 * @ingroup hitls_pki_cert
 * @brief Parse the CERT in the file.
 * @par Description: Parse the CERT in the file.
 *  If the encoding is successful, the memory for the crl is requested from within the function,
 *  and the user needs to free it after using it.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * @param format [IN] Encoding format: BSL_FORMAT_PEM/BSL_FORMAT_ASN1/BSL_FORMAT_UNKNOWN.
 * @param path   [IN] CERT file path.
 * @param cert   [OUT] CERT after parse.
 * @return #HITLS_PKI_SUCCESS, success.
 *         Error codes can be found in hitls_pki_errno.h
 */
int32_t HITLS_X509_CertParseFile(int32_t format, const char *path, HITLS_X509_Cert **cert);

/**
 * @ingroup hitls_pki_cert
 * @brief Parse the CERTs in the file.
 * @par Description: Parse multiple CERTs in the file.
 *  If the encoding is successful, the memory for the certlist is requested from within the function,
 *  and the user needs to free it after using it.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * @param format  [IN] Encoding format: BSL_FORMAT_PEM/BSL_FORMAT_ASN1/BSL_FORMAT_UNKNOWN.
 * @param path    [IN] CRL file path.
 * @param crllist [OUT] CRL list after parse.
 * @return #HITLS_PKI_SUCCESS, success.
 *         Error codes can be found in hitls_pki_errno.h
 */
int32_t HITLS_X509_CertParseBundleFile(int32_t format, const char *path, HITLS_X509_List **certlist);

/**
 * @ingroup hitls_pki_cert
 * @brief Generates an encoded certificate.
 *
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * This function is used after parsing the certificate or after signing.
 *
 * @param format [IN] Encoding format: BSL_FORMAT_ASN1 or BSL_FORMAT_PEM
 * @param cert   [IN] cert
 * @param buff   [OUT] encode result
 * @retval #HITLS_PKI_SUCCESS, success.
 *         Error codes can be found in hitls_pki_errno.h
 */
int32_t HITLS_X509_CertGenBuff(int32_t format, HITLS_X509_Cert *cert, BSL_Buffer *buff);

/**
 * @ingroup hitls_pki_cert
 * @brief Generate a certificate file.
 *
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * This function is used after parsing the certificate or after signing.
 *
 * @param format [IN] Encoding format: BSL_FORMAT_ASN1 or BSL_FORMAT_PEM
 * @param cert   [IN] cert
 * @param path   [IN] file path
 * @retval #HITLS_PKI_SUCCESS, success.
 *         Error codes can be found in hitls_pki_errno.h
 */
int32_t HITLS_X509_CertGenFile(int32_t format, HITLS_X509_Cert *cert, const char *path);

#ifdef __cplusplus
}
#endif

#endif // HITLS_PKI_CERT_H

/**
 * @defgroup    crypt_eal_kdf    crypt_eal_kdf.h
 * @ingroup     crypto
 * @copyright   Copyright (c) Huawei Technologies Co., Ltd. 2022-2022. All rights reserved.
 * @brief       Key derivation (KDF) algorithm header file
 */

#ifndef CRYPT_EAL_KDF_H
#define CRYPT_EAL_KDF_H

#include <stdbool.h>
#include <stdint.h>
#include "crypt_algid.h"
#include "crypt_types.h"
#include "bsl_params.h"

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

typedef struct EalKdfCtx CRYPT_EAL_KdfCTX;

/**
  * @ingroup crypt_eal_kdf
  * @brief Scrypt compliance assessment
  * @attention
  * Thread safe     : No thread-safe function.
  * Blocking risk   : No blocking.
  * Time consuming  : Not time-consuming.
  *
  * @return  true, if successful.
  *          false, if failed.
  */
typedef bool (*CRYPT_EAL_ScryptC2)(void);

/**
 * @ingroup crypt_eal_kdf
 * @brief   Scrypt compliance assessment callback registration interface, which is used to check whether the module
 * status is available. After the CMVP feature is enabled, the CMVP provides the default implementation.
 * This callback is called by the CRYPT_EAL_Scrypt interface before an operation is performed, if the callback fails,
 * the CRYPT_EAL_Scrypt fails.
 * @attention
 * Thread safe     : No thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param   func     [IN] Scrypt compliance assessment callback
 *
 * @return  None
 */
void CRYPT_EAL_RegScryptC2(CRYPT_EAL_ScryptC2 func);

/**
  * @ingroup crypt_eal_kdf
  * @brief Pbkdf2 compliance assessment
  * @attention
  * Thread safe     : Thread-safe function.
  * Blocking risk   : No blocking.
  * Time consuming  : Not time-consuming.
  *
  * @param id [IN] Identifier for the cryptographic algorithm.
  * @param saltLen [IN] Length of the salt in bytes.
  * @param it [IN] Iteration count for PBKDF2.
  * @param len [IN] Desired length of the derived key in bytes.
  * @return  true, if successful.
  *          false, if failed.
  */
typedef bool (*CRYPT_EAL_Pbkdf2C2)(CRYPT_MAC_AlgId id, uint32_t saltLen, uint32_t it, uint32_t len);

/**
 * @ingroup crypt_eal_kdf
 * @brief   Pbkdf2 Callback registration interface, which is used to determine whether the module status is available.
 * After the CMVP feature is enabled, the CMVP provides the default implementation.
 * This callback is called by the CRYPT_EAL_Pbkdf2 interface before an operation is performed.
 * If the callback fails, the CRYPT_EAL_Pbkdf2 fails.
 * @attention
 * Thread safe     : No thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param   func     [IN] Pbkdf2 compliance assessment callback
 *
 * @return  None
 */
void CRYPT_EAL_RegPbkdf2C2(CRYPT_EAL_Pbkdf2C2 func);

/**
 * @ingroup crypt_eal_kdf
 * @brief Hkdf compliance assessment
 * @attention
 * Thread safe     : No thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param id [IN] Identifier for the cryptographic algorithm.
 * @param keyLen [IN] Length of the key in bytes.
 * @return  true, if successful.
 *          false, if failed.
 */
typedef bool (*CRYPT_EAL_HkdfC2)(CRYPT_MAC_AlgId id, uint32_t keyLen);

/**
 * @ingroup crypt_eal_kdf
 * @brief HKDF compliance assessment callback registration interface, which is used to check whether the module
 * status is available. After the CMVP feature is enabled, the CMVP provides the default implementation.
 * This callback is called by the CRYPT_EAL_Hkdf interface before an operation is performed, if the callback
 * fails, the CRYPT_EAL_Hkdf fails.
 * @attention
 * Thread safe     : No thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param func [IN] Hkdf compliance check callback
 *
 * @return None
 */
void CRYPT_EAL_RegHkdfC2(CRYPT_EAL_HkdfC2 func);

/**
  * @ingroup crypt_eal_kdf
  * @brief KDF-TLS1.2 compliance assessment
  * @attention
  * Thread safe     : No thread-safe function.
  * Blocking risk   : No blocking.
  * Time consuming  : Not time-consuming.
  *
  * @param id [IN] MAC algorithm ID
  *                 Any algorithm can be used in non-approved mode
  *                 Only CRYPT_MAC_HMAC_SHA256/CRYPT_MAC_HMAC_SHA384/CRYPT_MAC_HMAC_SHA512 is allowed in ISO19790 mode
  * @param keyLen [IN] Desired length of the derived key in bytes.
  * @return true, if successful.
  *         false, if failed.
  */
typedef bool (*CRYPT_EAL_KdfTls12C2)(CRYPT_MAC_AlgId id, uint32_t keyLen);

/**
 * @ingroup crypt_eal_kdf
 * @brief   KDF-TLS1.2 Compliance Assessment callback registration interface, which is used to check
 * whether algorithm parameters are compliant and whether the module status is available. After the CMVP feature
 * is enabled, the CMVP provides the default implementation.
 * The CRYPT_EAL_KdfTls12 calls this callback before performing an operation, if the callback fails,
 * the CRYPT_EAL_KdfTls12 interface fails.
 * @attention
 * Thread safe     : No thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param   func     [IN] KDF-TLS1.2 compliance assessment callback
 *
 * @return None
 */
void CRYPT_EAL_RegKdfTls12C2(CRYPT_EAL_KdfTls12C2 func);

/**
 * @ingroup crypt_eal_kdf
 * @brief   scrypt Password-based key derivation function
 * @attention
 * The time consumption increases with the key derivation strength.
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Time-consuming.
 *
 * @param   key [IN] Password, a string input by the user.
 * @param   keyLen [IN] Password length, including 0
 * @param   salt [IN] Salt value, a string input by the user.
 * @param   saltLen [IN] Salt value length, including 0
 * @param   n [IN] CPU and memory consumption parameters.
 *                 The value must be a power of 2, greater than 1 and less than 2 ^ (128 * r / 8)
 * @param   r [IN] Block size parameter, any positive integer not 0 where r * p < 2 ^ 30
 * @param   p [IN] Parallelization parameter, any positive integer not 0; p <= (2 ^ 32 - 1) * 32 / (128 * r)
 * @param   out [OUT] Derived key, which cannot be null.
 * @param   len [IN] Length of the derived key. Range: (0, 0xFFFFFFFF]
 *
 * @return CRYPT_SUCCESS, if success.
 *         Other error codes see the crypt_errno.h
 */
int32_t CRYPT_EAL_Scrypt(const uint8_t *key, uint32_t keyLen, const uint8_t *salt, uint32_t saltLen, uint32_t n,
    uint32_t r, uint32_t p, uint8_t *out, uint32_t len);

/**
 * @ingroup crypt_eal_kdf
 * @brief   PBKDF password-based key derivation function
 * @attention
 * The time required increases with the number of iterations.
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Time-consuming.
 *
 * @param   id [IN] HMAC algorithm ID (Only the HMAC algorithm ID is supported, including
 *                CRYPT_MAC_HMAC_MD5, CRYPT_MAC_HMAC_SHA1, and CRYPT_MAC_HMAC_SHA224,
 *                CRYPT_MAC_HMAC_SHA256, CRYPT_MAC_HMAC_SHA384, CRYPT_MAC_HMAC_SHA512,
 *                CRYPT_MAC_HMAC_SM3)
 * @param   key [IN] Password, a string input by the user.
 * @param   keyLen [IN] The password length is any length, including 0.
 * @param   salt [IN] Salt value, a string input by the user.
 * @param   saltLen [IN] Salt value length, including 0.
 * @param   it [IN] Iteration times. The value can be a positive integer that is not 0. The value
 *                  can be 1000 in special performance scenarios. The default value is 10000,
 *                  10000000 is recommended in scenarios where performance is insensitive or
 *                  security requirements are high.
 * @param   out [OUT] Derive the key.
 * @param   len [IN] Length of the derived key. The value range is [1, 0xFFFFFFFF].
 *
 * @return CRYPT_SUCCESS, if success.
 *         Other error codes see the crypt_errno.h
 */
int32_t CRYPT_EAL_Pbkdf2(CRYPT_MAC_AlgId id, const uint8_t *key, uint32_t keyLen, const uint8_t *salt,
    uint32_t saltLen, uint32_t it, uint8_t *out, uint32_t len);

/**
 * @ingroup crypt_eal_kdf
 * @brief   PKCS5 PBKDF This MPI encapsulates the CRYPT_EAL_Pbkdf2 API. By default, the CRYPT_MAC_HMAC_SHA256
 * algorithm is used for calculation.
 * @attention
 * The time required increases with the number of iterations.
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Time-consuming.
 *
 * @param   key [IN] Password, a string input by the user.
 * @param   keyLen [IN] Password length, which is a positive integer not 0.
 * @param   salt [IN] Salt value, a string input by the user.
 * @param   saltLen [IN] Salt length, any positive integer that is not 0.
 * @param   it [IN] Iteration times, the value can be a positive integer that is not 0. The value
 * can be 1000 in special performance scenarios. The default value is 10000, 10000000 is recommended
 * in scenarios where performance is insensitive or security requirements are high.
 * @param   out [OUT] Derive the key.
 * @param   len [IN] Length of the derived key, the value range is [1, 0xFFFFFFFF].
*
 * @return CRYPT_SUCCESS, if success.
 *         Other error codes see the crypt_errno.h
 */
#define CRYPT_EAL_PKCS5_PBKDF2(key, keyLen, salt, saltLen, it, out, len)  \
        CRYPT_EAL_Pbkdf2(CRYPT_MAC_HMAC_SHA256, key, keyLen, salt, saltLen, it, out, len)

/**
 * @ingroup crypt_eal_kdf
 * @brief   HKDF
 * @attention
 * The time consumption increases with the security strength of the selected algorithm.
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Time-consuming.
 *
 * @param   id [IN] MAC algorithm ID (Only the HMAC algorithm ID is supported, including
 * CRYPT_MAC_HMAC_SHA1、CRYPT_MAC_HMAC_SHA224、CRYPT_MAC_HMAC_SHA256、CRYPT_MAC_HMAC_SHA384、CRYPT_MAC_HMAC_SHA512)
 * @param   key [IN] Password, a string input by the user.
 * @param   keyLen [IN] Key length, any length
 * @param   salt [IN] Salt value, a string input by the user.
 * @param   saltLen [IN] Salt length, any length
 * @param   info [IN] Additional information about the user, which is optional.
 * @param   infoLen [IN] Length of the additional information. The value can be 0. [0,0xFFFFFFFF]
 * @param   out [OUT] Derive the key.
 * @param   len [IN] Derived key length, any integer other than 0. The maximum value is as follows:
 *                      The maximum value of CRYPT_MAC_HMAC_SHA1 is 5100.
 *                      The maximum value of CRYPT_MAC_HMAC_SHA224 is 7140.
 *                      The maximum value of CRYPT_MAC_HMAC_SHA256 is 8160.
 *                      The maximum value of CRYPT_MAC_HMAC_SHA384 is 12240.
 *                      The maximum value of CRYPT_MAC_HMAC_SHA512 is 16320.
 *
 * @return CRYPT_SUCCESS, if success.
 *         Other error codes see the crypt_errno.h
 */
int32_t CRYPT_EAL_Hkdf(CRYPT_MAC_AlgId id, const uint8_t *key, uint32_t keyLen, const uint8_t *salt, uint32_t saltLen,
    const uint8_t *info, uint32_t infoLen, uint8_t *out, uint32_t len);

/**
 * @ingroup crypt_eal_kdf
 * @brief   HKDF
 * @attention
 * The time consumption increases with the security strength of the selected algorithm.
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Time-consuming.
 *
 * @param   id [IN] MAC algorithm ID (Only the HMAC algorithm ID is supported, including CRYPT_MAC_HMAC_SHA1、
 * CRYPT_MAC_HMAC_SHA224、CRYPT_MAC_HMAC_SHA256、CRYPT_MAC_HMAC_SHA384、CRYPT_MAC_HMAC_SHA512)
 * @param   key [IN] Password, a string input by the user.
 * @param   keyLen [IN] Key length, any length
 * @param   salt [IN] Salt value, a string input by the user.
 * @param   saltLen [IN] Salt length, any length
 * @param   out [OUT] Pseudorandom key
 * @param   len [OUT] Pseudorandom key length
 *
 * @return CRYPT_SUCCESS, if success.
 *         Other error codes see the crypt_errno.h
 */
int32_t CRYPT_EAL_HkdfExtract(CRYPT_MAC_AlgId id, const uint8_t *key, uint32_t keyLen,
    const uint8_t *salt, uint32_t saltLen, uint8_t *out, uint32_t *len);

/**
 * @ingroup crypt_eal_kdf
 * @brief   HKDF
 * @attention
 * The time consumption increases with the security strength of the selected algorithm.
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Time-consuming.
 *
 * @param   id [IN] MAC algorithm ID (Only the HMAC algorithm ID is supported, including CRYPT_MAC_HMAC_SHA1、
 * CRYPT_MAC_HMAC_SHA224、CRYPT_MAC_HMAC_SHA256、CRYPT_MAC_HMAC_SHA384、CRYPT_MAC_HMAC_SHA512)
 * @param   key [IN] Pseudorandom key, at least hashLen (generally the output of the Extract function)
 * @param   keyLen [IN] Pseudorandom key length
 * @param   info [IN] Additional information about the user, which is optional.
 * @param   infoLen [IN] Length of the additional information. The value can be 0. [0,0xFFFFFFFF]
 * @param   out [OUT] Derive the key.
 * @param   len [IN] Derived key length, any integer other than 0. The maximum value is as follows:
 *                      The maximum value of CRYPT_MAC_HMAC_SHA1 is 5100.
 *                      The maximum value of CRYPT_MAC_HMAC_SHA224 is 7140.
 *                      The maximum value of CRYPT_MAC_HMAC_SHA256 is 8160.
 *                      The maximum value of CRYPT_MAC_HMAC_SHA384 is 12240.
 *                      The maximum value of CRYPT_MAC_HMAC_SHA512 is 16320,
 *
 * @return CRYPT_SUCCESS, if success.
 *         Error codes see the crypt_errno.h
 */
int32_t CRYPT_EAL_HkdfExpand(CRYPT_MAC_AlgId id, const uint8_t *key, uint32_t keyLen,
    const uint8_t *info, uint32_t infoLen, uint8_t *out, uint32_t len);

/**
 * @ingroup crypt_eal_kdf
 * @brief   KDF-TLS1.2
 * @attention
 * The time consumption increases with the security strength of the selected algorithm.
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Time-consuming.
 *
 * @param   id [IN] MAC algorithm ID (Only some HMAC algorithm IDs are supported.)
 *                  These include CRYPT_MAC_HMAC_SHA256, CRYPT_MAC_HMAC_SHA384, and CRYPT_MAC_HMAC_SHA512)
 * @param   key [IN] Key, string input by the user.
 * @param   keyLen [IN] Key length, any length.
 * @param   label [IN] Label, string input by the user, combined with the seed as the PRF input data.
 * @param   labelLen [IN] Label length, any length.
 * @param   seed [IN] Seed, string input by the user, used as the input data of the PRF.
 * @param   seedLen [IN] Seed length, any length.
 * @param   out [OUT] Derive the key.
 * @param   len [IN] Derived key length. the value range is [1, 0xFFFFFFFF].
 *
 * @return CRYPT_SUCCESS, if success.
 *         Error codes see the crypt_errno.h
 */
int32_t CRYPT_EAL_KdfTls12(CRYPT_MAC_AlgId id, const uint8_t *key, uint32_t keyLen, const uint8_t *label,
    uint32_t labelLen, const uint8_t *seed, uint32_t seedLen,  uint8_t *out, uint32_t len);

/**
 * @ingroup crypt_eal_kdf
 * @brief   Check whether the given HKDF algorithm ID is valid.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param   id [IN] HKDF algorithm ID.
 *
 * @return  true, if valid.
 *          false, if invalid.
 */
bool CRYPT_EAL_HkdfIsValidAlgId(CRYPT_MAC_AlgId id);

/**
 * @ingroup crypt_eal_kdf
 * @brief   Check whether the given PBKDF2 algorithm ID is valid.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param   id [IN] PBKDF2 algorithm ID.
 *
 * @return  true, if valid.
 *          false, if invalid.
 */
bool CRYPT_EAL_Pbkdf2IsValidAlgId(CRYPT_MAC_AlgId id);

/**
 * @ingroup crypt_eal_kdf
 * @brief   Check whether the given KDFTLS12 algorithm ID is a valid KDFTLS12 algorithm ID.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param   id [IN] KDFTLS12 algorithm ID
 *
 * @return  true, if valid.
 *          false, if invalid.
 */
bool CRYPT_EAL_Kdftls12IsValidAlgId(CRYPT_MAC_AlgId id);

/**
 * @ingroup crypt_eal_kdf
 * @brief Generate kdf handles in the providers
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param libCtx [IN] Library context
 * @param attrName [IN] Specify expected attribute values
 * @param algId [IN] kdf algorithm ID.
 * @return Success: cipher ctx.
 *         Fails: NULL.
 */
CRYPT_EAL_KdfCTX *CRYPT_EAL_ProviderKdfNewCtx(CRYPT_EAL_LibCtx *libCtx, int32_t algId, const char *attrName);

/**
 * @ingroup crypt_eal_kdf
 * @brief Generate kdf handles
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param algId [IN] kdf algorithm ID.
 * @return Success: cipher ctx.
 *         Fails: NULL.
 */
CRYPT_EAL_KdfCTX *CRYPT_EAL_KdfNewCtx(CRYPT_KDF_AlgId algId);

/**
 * @ingroup crypt_eal_kdf
 * @brief Set the parameters of Algorithm kdf
 * @attention
 * Thread safe     : No thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] kdf context
 * @param param [IN] parameters
 *
 * @retval  #CRYPT_SUCCESS.
 *          For other error codes, see crypt_errno.h.
 */
int32_t CRYPT_EAL_KdfSetParam(CRYPT_EAL_KdfCTX *ctx, const BSL_Param *param);

 /**
 * @ingroup crypt_eal_kdf
 * @brief Derived key
 * @attention
 * Thread safe     : No thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] kdf context
 * @param key [OUT] Derived key
 * @param keyLen [IN] Specify the key derivation length
 *
 * @retval  #CRYPT_SUCCESS.
 *          For other error codes, see crypt_errno.h.
 */
int32_t CRYPT_EAL_KdfDerive(CRYPT_EAL_KdfCTX *ctx, uint8_t *key, uint32_t keyLen);

/**
 * @ingroup crypt_eal_kdf
 * @brief Deinitialize the context of kdf
 * @attention
 * Thread safe     : No thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] kdf context
 *
 * @retval  #CRYPT_SUCCESS.
 *          For other error codes, see crypt_errno.h.
 */
int32_t CRYPT_EAL_KdfDeInitCtx(CRYPT_EAL_KdfCTX *ctx);

 /**
 * @ingroup crypt_eal_kdf
 * @brief get or set kdf param
 * @attention
 * Thread safe     : No thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] kdf context
 * @param cmd [IN] Option information
 * @param val [IN/OUT] Data to be set/obtained
 * @param valLen [IN] Length of the data marked as "val"
 *
 * @retval  #CRYPT_SUCCESS.
 *          For other error codes, see crypt_errno.h.
 */
int32_t CRYPT_EAL_KdfCtrl(CRYPT_EAL_KdfCTX *ctx, int32_t cmd, void *val, uint32_t valLen);

 /**
 * @ingroup crypt_eal_kdf
 * @brief Free the context of kdf
 * @attention
 * Thread safe     : No thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] kdf context
 *
 */
void CRYPT_EAL_KdfFreeCtx(CRYPT_EAL_KdfCTX *ctx);

#ifdef __cplusplus
}
#endif // __cplusplus

#endif
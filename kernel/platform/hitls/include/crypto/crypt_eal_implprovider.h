 /*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * @file crypt_eal_implprovider.h
 */

/**
 * @defgroup crypt_eal_provider
 * @ingroup crypt
 * @brief using during provider development
 */

#ifndef CRYPT_EAL_IMPLPROVIDER_H
#define CRYPT_EAL_IMPLPROVIDER_H

#include <stdint.h>
#include "crypt_types.h"
#include "crypt_eal_provider.h"

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

#define CRYPT_EAL_FUNC_END     {0, NULL}
#define CRYPT_EAL_ALGINFO_END  {0, NULL, NULL}

/**
 * @ingroup crypt_eal_implprovider
 * @brief Structure representing algorithm information for cryptographic operations.
 */
typedef struct {
    int32_t algId; // implemented algorithm id, such as aes128cbc, rsa sign
    const CRYPT_EAL_Func *implFunc; // implemented algorithm callback
    const char *attr; // implemented algorithm attribute
} CRYPT_EAL_AlgInfo;

typedef void (CRYPT_EAL_CvtVoid)(void);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Capability function definitions for cryptographic operations.
 */
/* capFuncs */
#define CRYPT_EAL_CAP_GETENTROPY   1 // Callback definition CRYPT_RAL_GetEntropy, in crypt_types.h
#define CRYPT_EAL_CAP_CLEANENTROPY 2 // Callback definition CRYPT_RAL_CleanEntropy
#define CRYPT_EAL_CAP_GETNONCE     3 // Callback definition CRYPT_RAL_GetNonce
#define CRYPT_EAL_CAP_CLEANNONCE   4 // Callback definition CRYPT_RAL_CleanNonce

/* get information from mgrCtx, such as entropy source context */
#define CRYPT_EAL_CAP_MGRCTXCTRL   5
/* load dynamic library functions */
#define BSL_SAL_CAP_LOAD_LIB       6
#define BSL_SAL_CAP_GET_FUNC_ADDR  7
#define BSL_SAL_CAP_UNLOAD_LIB     8

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function pointer type for controlling the provider manager context.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param mgrCtx [IN] Pointer to the manager context.
 * @param cmd [IN] Command to be executed.
 * @param val [IN] Pointer to the value to be used with the command.
 * @param valLen [IN] Length of the value.
 * @return #CRYPT_SUCCESS, success.
 * @return Otherwise, failure.
 */
typedef int32_t (*CRYPT_EAL_ProvMgrCtrlCb)(void *mgrCtx, int32_t cmd, void *val, uint32_t valLen);

typedef enum {
    CRYPT_EAL_MGR_GETSEEDCTX,
    CRYPT_EAL_MGR_GETLIBCTX,
} CRYPT_EAL_PROVMGRCTRL;

/**
 * @ingroup crypt_eal_implprovider
 * @brief Output function definitions for cryptographic operations.
 */
/* outFuncs */
#define CRYPT_EAL_PROVCB_FREE  1
#define CRYPT_EAL_PROVCB_QUERY 2
#define CRYPT_EAL_PROVCB_CTRL  3

/**
 * @ingroup crypt_eal_implprovider
 * @brief Callback function for freeing cryptographic provider context.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param provCtx [IN] Pointer to the provider context to be freed.
 * @return void
 */
typedef void (*CRYPT_EAL_ProvFreeCb)(void *provCtx);

/**
 * @ingroup crypt_eal_implprovider
 * @brief These macros define the operation IDs for various cryptographic operations.
 */
#define CRYPT_EAL_OPERAID_SYMMCIPHER  1
#define CRYPT_EAL_OPERAID_KEYMGMT     2
#define CRYPT_EAL_OPERAID_SIGN        3
#define CRYPT_EAL_OPERAID_ASYMCIPHER  4
#define CRYPT_EAL_OPERAID_KEYEXCH     5
#define CRYPT_EAL_OPERAID_KEM         6
#define CRYPT_EAL_OPERAID_HASH        7
#define CRYPT_EAL_OPERAID_MAC         8
#define CRYPT_EAL_OPERAID_KDF         9
#define CRYPT_EAL_OPERAID_RAND        10

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function pointer type for querying provider information.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param provCtx [IN] Pointer to the provider context.
 * @param operaId [IN] Operation ID for the query.
 * @param algInfos [OUT] Pointer to a pointer to an array of CRYPT_EAL_AlgInfo structures.
 * @return #CRYPT_SUCCESS, success.
 * @return Otherwise, failure.
 */
typedef int32_t (*CRYPT_EAL_ProvQueryCb)(void *provCtx, int32_t operaId, CRYPT_EAL_AlgInfo **algInfos);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function pointer type for controlling the provider.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param provCtx [IN] Pointer to the provider context.
 * @param cmd [IN] Command to be executed.
 * @param val [IN] Pointer to the value to be used with the command.
 * @param valLen [IN] Length of the value.
 * @return #CRYPT_SUCCESS, success.
 * @return Otherwise, failure.
 */
/* Used for obtaining provider information through the eal layer interface */
typedef int32_t (*CRYPT_EAL_ProvCtrlCb)(void *provCtx, int32_t cmd, void *val, uint32_t valLen);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Provider initialization function prototype.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param mgrCtx [IN] framework generates context for each provider, for provider, it is opaque
 * @param param [IN] parameters passed transparently when loading the provider interface
 * @param capFuncs [IN] The ability passed from the framework to provider, such as entropy source
 * @param outFuncs [OUT] The callback returned by provider, such as entropy source
 * @param provCtx [OUT] provider context
 *
 * @retval #CRYPT_SUCCESS, if success.
 *         Other error codes see the crypt_errno.h
*/
typedef int32_t (*CRYPT_EAL_ImplProviderInit)(CRYPT_EAL_ProvMgrCtx *mgrCtx, BSL_Param *param,
    CRYPT_EAL_Func *capFuncs, CRYPT_EAL_Func **outFuncs, void **provCtx);

/**
 * @ingroup crypt_eal_implprovider
 * @brief CRYPT_EAL_OPERAID_SYMMCIPHER
 */
#define CRYPT_EAL_IMPLCIPHER_NEWCTX      1
#define CRYPT_EAL_IMPLCIPHER_INITCTX     2
#define CRYPT_EAL_IMPLCIPHER_UPDATE      3
#define CRYPT_EAL_IMPLCIPHER_FINAL       4
#define CRYPT_EAL_IMPLCIPHER_DEINITCTX   5
#define CRYPT_EAL_IMPLCIPHER_CTRL        6
#define CRYPT_EAL_IMPLCIPHER_FREECTX     7

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function prototype for creating a new cipher context.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param provCtx [IN] Provider context, obtained during provider initialization.
 * @param algId [IN] Algorithm identifier for the cipher.
 * @return A new cipher context, or NULL on failure.
 */
typedef void *(*CRYPT_EAL_ImplCipherNewCtx)(void *provCtx, int32_t algId);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function prototype for initializing a cipher context.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Cipher context to initialize.
 * @param key [IN] Key data for the cipher.
 * @param keyLen [IN] Length of the key data in bytes.
 * @param iv [IN] Initialization vector for the cipher.
 * @param ivLen [IN] Length of the initialization vector in bytes.
 * @param param [IN] Additional parameters for the cipher initialization.
 * @param enc [IN] Boolean indicating whether to encrypt (true) or decrypt (false).
 * @retval #CRYPT_SUCCESS if successful, or an error code from crypt_errno.h.
 */
typedef int32_t (*CRYPT_EAL_ImplCipherInitCtx)(void *ctx, const uint8_t *key, uint32_t keyLen,
    const uint8_t *iv, uint32_t ivLen, BSL_Param *param, bool enc);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Provider cipher update function prototype.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Time-consuming.
 *
 * @param ctx [IN] Context for the cipher operation, opaque to the caller
 * @param in [IN] Pointer to the input data to be processed
 * @param inLen [IN] Length of the input data in bytes
 * @param out [OUT] Pointer to the buffer where the updated output data will be stored
 * @param outLen [OUT] Pointer to the length of the output buffer in bytes
 *
 * @retval #CRYPT_SUCCESS, if success.
 *         Other error codes see the crypt_errno.h
*/
typedef int32_t (*CRYPT_EAL_ImplCipherUpdate)(void *ctx, const uint8_t *in, uint32_t inLen,
    uint8_t *out, uint32_t *outLen);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Provider cipher final function prototype.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Time-consuming.
 *
 * @param ctx [IN] Context for the cipher operation, opaque to the caller
 * @param out [OUT] Pointer to the buffer where the final output data will be stored
 * @param outLen [OUT] Pointer to the length of the output buffer in bytes
 *
 * @retval #CRYPT_SUCCESS, if success.
 *         Other error codes see the crypt_errno.h
*/
typedef int32_t (*CRYPT_EAL_ImplCipherFinal)(void *ctx, uint8_t *out, uint32_t *outLen);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Provider cipher deinitialization context function prototype.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the cipher operation, opaque to the caller
 *
 * @retval #CRYPT_SUCCESS, if success.
 *         Other error codes see the crypt_errno.h
*/
typedef int32_t (*CRYPT_EAL_ImplCipherDeinitCtx)(void *ctx);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Provider cipher control function prototype.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the cipher operation, opaque to the caller
 * @param cmd [IN] Command identifier for the control operation
 * @param val [IN/OUT] Pointer to the value or buffer depending on the command
 * @param valLen [IN] Length of the value or buffer in bytes
 *
 * @retval #CRYPT_SUCCESS, if success.
 *         Other error codes see the crypt_errno.h
*/
typedef int32_t (*CRYPT_EAL_ImplCipherCtrl)(void *ctx, int32_t cmd, void *val, uint32_t valLen);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function prototype for freeing a cipher context.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Cipher context to free.
 */
typedef void (*CRYPT_EAL_ImplCipherFreeCtx)(void *ctx);


/**
 * @ingroup crypt_eal_implprovider
 * @brief CRYPT_EAL_OPERAID_KEYMGMT
 */
#define CRYPT_EAL_IMPLPKEYMGMT_NEWCTX     1
#define CRYPT_EAL_IMPLPKEYMGMT_SETPARAM   2
#define CRYPT_EAL_IMPLPKEYMGMT_GETPARAM   3
#define CRYPT_EAL_IMPLPKEYMGMT_GENKEY     4
#define CRYPT_EAL_IMPLPKEYMGMT_SETPRV     5
#define CRYPT_EAL_IMPLPKEYMGMT_SETPUB     6
#define CRYPT_EAL_IMPLPKEYMGMT_GETPRV     7
#define CRYPT_EAL_IMPLPKEYMGMT_GETPUB     8
#define CRYPT_EAL_IMPLPKEYMGMT_DUPCTX     9
#define CRYPT_EAL_IMPLPKEYMGMT_CHECK     10
#define CRYPT_EAL_IMPLPKEYMGMT_COMPARE   11
#define CRYPT_EAL_IMPLPKEYMGMT_CTRL      12
#define CRYPT_EAL_IMPLPKEYMGMT_FREECTX   13
#define CRYPT_EAL_IMPLPKEYMGMT_COPYPARAM 14

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function prototype for creating a new public key management context.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param provCtx [IN] Provider context, obtained during provider initialization.
 * @param algId [IN] Algorithm identifier for the public key management.
 * @return A new public key management context, or NULL on failure.
 */
typedef void *(*CRYPT_EAL_ImplPkeyMgmtNewCtx)(void *provCtx, int32_t algId);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function prototype for setting parameters in a public key management context.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Public key management context.
 * @param param [IN] Parameters to set.
 * @retval #CRYPT_SUCCESS if successful, or an error code from crypt_errno.h.
 */
typedef int32_t (*CRYPT_EAL_ImplPkeyMgmtSetParam)(void *ctx, const BSL_Param *param);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function prototype for getting parameters from a public key management context.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Public key management context.
 * @param param [OUT] Parameters to retrieve.
 * @retval #CRYPT_SUCCESS if successful, or an error code from crypt_errno.h.
 */
typedef int32_t (*CRYPT_EAL_ImplPkeyMgmtGetParam)(void *ctx, BSL_Param *param);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function prototype for generating a new key in a public key management context.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Public key management context.
 * @retval #CRYPT_SUCCESS if successful, or an error code from crypt_errno.h.
 */
typedef int32_t (*CRYPT_EAL_ImplPkeyMgmtGenKey)(void *ctx);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function prototype for setting the private key in a public key management context.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Public key management context.
 * @param param [IN] Parameters for the private key.
 * @retval #CRYPT_SUCCESS if successful, or an error code from crypt_errno.h.
 */
typedef int32_t (*CRYPT_EAL_ImplPkeyMgmtSetPrv)(void *ctx, const BSL_Param *param);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function prototype for setting the public key in a public key management context.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Public key management context.
 * @param param [IN] Parameters for the public key.
 * @retval #CRYPT_SUCCESS if successful, or an error code from crypt_errno.h.
 */
typedef int32_t (*CRYPT_EAL_ImplPkeyMgmtSetPub)(void *ctx, const BSL_Param *param);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function prototype for getting the private key from a public key management context.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Public key management context.
 * @param param [OUT] Parameters for the private key.
 * @retval #CRYPT_SUCCESS if successful, or an error code from crypt_errno.h.
 */
typedef int32_t (*CRYPT_EAL_ImplPkeyMgmtGetPrv)(const void *ctx, BSL_Param *param);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function prototype for getting the public key from a public key management context.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Public key management context.
 * @param param [OUT] Parameters for the public key.
 * @retval #CRYPT_SUCCESS if successful, or an error code from crypt_errno.h.
 */
typedef int32_t (*CRYPT_EAL_ImplPkeyMgmtGetPub)(const void *ctx, BSL_Param *param);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function prototype for duplicating a public key management context.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Public key management context to duplicate.
 * @return A new public key management context, or NULL on failure.
 */
typedef void *(*CRYPT_EAL_ImplPkeyMgmtDupCtx)(const void *ctx);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function prototype for checking the consistency between a private key and a public key.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param prv [IN] Private key context.
 * @param pub [IN] Public key context.
 * @retval #CRYPT_SUCCESS if the keys are consistent, or an error code from crypt_errno.h.
 */
typedef int32_t (*CRYPT_EAL_ImplPkeyMgmtCheck)(const void *prv, const void *pub);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function prototype for comparing two public key management contexts.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx1 [IN] First public key management context.
 * @param ctx2 [IN] Second public key management context.
 * @retval #CRYPT_SUCCESS if the contexts are equal, or an error code from crypt_errno.h.
 */
typedef int32_t (*CRYPT_EAL_ImplPkeyMgmtCompare)(const void *ctx1, const void *ctx2);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function prototype for controlling the public key management context.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Public key management context.
 * @param cmd [IN] Command to control the context.
 * @param val [IN] Value associated with the command.
 * @param valLen [IN] Length of the value in bytes.
 * @retval #CRYPT_SUCCESS if successful, or an error code from crypt_errno.h.
 */
typedef int32_t (*CRYPT_EAL_ImplPkeyMgmtCtrl)(void *ctx, int32_t cmd, void *val, uint32_t valLen);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function prototype for freeing a public key management context.
 * @attention
 * Thread safe     : No thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Public key management context to free.
 */
typedef void (*CRYPT_EAL_ImplPkeyMgmtFreeCtx)(void *ctx);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function pointer type for copying parameters between two key management structures.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param[in] src The source key management structure containing the parameters to be copied.
 * @param[out] dest The destination key management structure where the parameters will be copied.
 * @retval #CRYPT_SUCCESS if successful, or an error code from crypt_errno.h.
 */
typedef int32_t (*CRYPT_EAL_ImplPkeyMgmtCopyParam)(const void *src, void *dest);

/**
 * @ingroup crypt_eal_implprovider
 * @brief CRYPT_EAL_OPERAID_SIGN
 */
#define CRYPT_EAL_IMPLPKEYSIGN_SIGN       1
#define CRYPT_EAL_IMPLPKEYSIGN_SIGNDATA   2
#define CRYPT_EAL_IMPLPKEYSIGN_VERIFY     3
#define CRYPT_EAL_IMPLPKEYSIGN_VERIFYDATA 4
#define CRYPT_EAL_IMPLPKEYSIGN_RECOVER    5
#define CRYPT_EAL_IMPLPKEYSIGN_BLIND      6
#define CRYPT_EAL_IMPLPKEYSIGN_UNBLIND    7

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function prototype for signing data using a public key.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Public key management context.
 * @param mdAlgId [IN] Message digest algorithm identifier.
 * @param data [IN] Data to be signed.
 * @param dataLen [IN] Length of the data in bytes.
 * @param sign [OUT] Buffer to store the signature.
 * @param signLen [IN/OUT] On input, the size of the signature buffer in bytes.
 * @retval #CRYPT_SUCCESS if successful, or an error code from crypt_errno.h.
 */
typedef int32_t (*CRYPT_EAL_ImplPkeySign)(void *ctx, int32_t mdAlgId, const uint8_t *data, uint32_t dataLen,
    uint8_t *sign, uint32_t *signLen);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function prototype for signing data directly using a public key.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Public key management context.
 * @param data [IN] Data to be signed.
 * @param dataLen [IN] Length of the data in bytes.
 * @param sign [OUT] Buffer to store the signature.
 * @param signLen [IN/OUT] On input, the size of the signature buffer in bytes.
 * @retval #CRYPT_SUCCESS if successful, or an error code from crypt_errno.h.
 */
typedef int32_t (*CRYPT_EAL_ImplPkeySignData)(void *ctx, const uint8_t *data, uint32_t dataLen,
    uint8_t *sign, uint32_t *signLen);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function prototype for verifying a signature using a public key.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Time-consuming.
 *
 * @param ctx [IN] Public key management context.
 * @param mdAlgId [IN] Message digest algorithm identifier.
 * @param data [IN] Data to be verified.
 * @param dataLen [IN] Length of the data in bytes.
 * @param sign [IN] Signature to verify.
 * @param signLen [IN] Length of the signature in bytes.
 * @retval #CRYPT_SUCCESS if the signature is valid, or an error code from crypt_errno.h.
 */
typedef int32_t (*CRYPT_EAL_ImplPkeyVerify)(const void *ctx, int32_t mdAlgId, const uint8_t *data, uint32_t dataLen,
    uint8_t *sign, uint32_t signLen);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function prototype for verifying a signature directly using a public key.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Time-consuming.
 *
 * @param ctx [IN] Public key management context.
 * @param data [IN] Data to be verified.
 * @param dataLen [IN] Length of the data in bytes.
 * @param sign [IN] Signature to verify.
 * @param signLen [IN] Length of the signature in bytes.
 * @retval #CRYPT_SUCCESS if the signature is valid, or an error code from crypt_errno.h.
 */
typedef int32_t (*CRYPT_EAL_ImplPkeyVerifyData)(const void *ctx, const uint8_t *data, uint32_t dataLen,
    uint8_t *sign, uint32_t signLen);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Provider public key recovery function prototype.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the public key operation, opaque to the caller
 * @param sign [IN] Pointer to the signature data
 * @param signLen [IN] Length of the signature data in bytes
 * @param data [OUT] Pointer to store the recovered plaintext data
 * @param dataLen [OUT] Pointer to store the length of the recovered plaintext data in bytes
 *
 * @retval #CRYPT_SUCCESS, if success.
 *         Other error codes see the crypt_errno.h
 */
typedef int32_t (*CRYPT_EAL_ImplPkeyRecover)(const void *ctx, uint8_t *sign, uint32_t signLen,
    uint8_t *data, uint32_t *dataLen);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Provider public key blinding function prototype.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the public key operation, opaque to the caller
 * @param mdAlgId [IN] Identifier for the message digest algorithm used
 * @param input [IN] Pointer to the input data to be blinded
 * @param inputLen [IN] Length of the input data in bytes
 * @param out [OUT] Pointer to store the blinded output data
 * @param outLen [OUT] Pointer to store the length of the blinded output data in bytes
 *
 * @retval #CRYPT_SUCCESS, if success.
 *         Other error codes see the crypt_errno.h
 */
typedef int32_t (*CRYPT_EAL_ImplPkeyBlind)(void *ctx, int32_t mdAlgId, const uint8_t *input, uint32_t inputLen,
    uint8_t *out, uint32_t *outLen);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Provider public key unblinding function prototype.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the public key operation, opaque to the caller
 * @param input [IN] Pointer to the blinded input data
 * @param inputLen [IN] Length of the blinded input data in bytes
 * @param out [OUT] Pointer to store the unblinded output data
 * @param outLen [OUT] Pointer to store the length of the unblinded output data in bytes
 *
 * @retval #CRYPT_SUCCESS, if success.
 *         Other error codes see the crypt_errno.h
 */
typedef int32_t (*CRYPT_EAL_ImplPkeyUnBlind)(const void *ctx, const uint8_t *input, uint32_t inputLen,
    uint8_t *out, uint32_t *outLen);

/**
 * @ingroup crypt_eal_implprovider
 * @brief CRYPT_EAL_OPERAID_ASYMCIPHER
 */
#define CRYPT_EAL_IMPLPKEYCIPHER_ENCRYPT  1
#define CRYPT_EAL_IMPLPKEYCIPHER_DECRYPT  2

/**
 * @ingroup crypt_eal_implprovider
 * @brief Provider public key encryption function prototype.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the public key operation, opaque to the caller
 * @param data [IN] Pointer to the input data to be encrypted
 * @param dataLen [IN] Length of the input data in bytes
 * @param out [OUT] Pointer to the buffer where the encrypted data will be stored
 * @param outLen [OUT] Pointer to the length of the output buffer in bytes
 *
 * @retval #CRYPT_SUCCESS, if success.
 *         Other error codes see the crypt_errno.h
*/
typedef int32_t (*CRYPT_EAL_ImplPkeyEncrypt)(void *ctx, const uint8_t *data, uint32_t dataLen,
    uint8_t *out, uint32_t *outLen);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Provider public key decryption function prototype.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the public key operation, opaque to the caller
 * @param data [IN] Pointer to the input data to be decrypted
 * @param dataLen [IN] Length of the input data in bytes
 * @param out [OUT] Pointer to the buffer where the decrypted data will be stored
 * @param outLen [OUT] Pointer to the length of the output buffer in bytes
 *
 * @retval #CRYPT_SUCCESS, if success.
 *         Other error codes see the crypt_errno.h
*/
typedef int32_t (*CRYPT_EAL_ImplPkeyDecrypt)(void *ctx, const uint8_t *data, uint32_t dataLen,
    uint8_t *out, uint32_t *outLen);

/**
 * @ingroup crypt_eal_implprovider
 * @brief CRYPT_EAL_OPERAID_KEYEXCH
 */
#define CRYPT_EAL_IMPLPKEYEXCH_EXCH  1

/**
 * @ingroup crypt_eal_implprovider
 * @brief Provider public key exchange function prototype.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the public key operation, opaque to the caller
 * @param pubCtx [IN] Context for the public key used in the exchange, opaque to the caller
 * @param out [OUT] Pointer to the buffer where the exchanged data will be stored
 * @param outLen [OUT] Pointer to the length of the output buffer in bytes
 *
 * @retval #CRYPT_SUCCESS, if success.
 *         Other error codes see the crypt_errno.h
*/
typedef int32_t (*CRYPT_EAL_ImplPkeyExch)(const void *ctx, const void *pubCtx, uint8_t *out, uint32_t *outLen);

/**
 * @ingroup crypt_eal_implprovider
 * @brief CRYPT_EAL_OPERAID_KEM
 */
#define CRYPT_EAL_IMPLPKEYKEM_ENCAPSULATE_INIT  1
#define CRYPT_EAL_IMPLPKEYKEM_DECAPSULATE_INIT  2
#define CRYPT_EAL_IMPLPKEYKEM_ENCAPSULATE       3
#define CRYPT_EAL_IMPLPKEYKEM_DECAPSULATE       4

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function prototype for initializing key encapsulation (KEM) for encryption.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Public key management context.
 * @param params [IN] Parameters for the key encapsulation initialization.
 * @retval #CRYPT_SUCCESS if successful, or an error code from crypt_errno.h.
 */
typedef int32_t (*CRYPT_EAL_ImplPkeyEncapsInit)(const void *ctx, const BSL_Param *params);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function prototype for initializing key decapsulation (KEM) for decryption.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Public key management context.
 * @param params [IN] Parameters for the key decapsulation initialization.
 * @retval #CRYPT_SUCCESS if successful, or an error code from crypt_errno.h.
 */
typedef int32_t (*CRYPT_EAL_ImplPkeyDecapsInit)(const void *ctx, const BSL_Param *params);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function prototype for encapsulating in a key encapsulation mechanism (KEM).
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Time-consuming.
 *
 * @param ctx [IN] The context of the key encapsulation mechanism.
 * @param cipher [OUT] The buffer where the generated ciphertext will be stored.
 * @param cipherLen [OUT] A pointer to an integer that will store the length of the generated ciphertext.
 * @param out [OUT] A buffer where the public key will be stored.
 * @param outLen [OUT] A pointer to an integer that will store the length of the public key.
 * @retval #CRYPT_SUCCESS if successful, or an error code from crypt_errno.h.
 */
/* The secret length can be obtained through Ctrl or set to a larger value */
typedef int32_t (*CRYPT_EAL_ImplPkeyKemEncapsulate)(const void *ctx, uint8_t *cipher, uint32_t *cipherLen,
    uint8_t *out, uint32_t *outLen);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function prototype for decapsulating in a key encapsulation mechanism (KEM).
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Time-consuming.
 *
 * @param ctx [IN] The context of the key encapsulation mechanism.
 * @param data [IN] The received data from the sender.
 * @param dataLen [IN] The length of the received data.
 * @param out [OUT] A buffer where the extracted shared secret will be stored.
 * @param outLen [OUT] A pointer to an integer that will store the length of the extracted shared secret.
 * @retval #CRYPT_SUCCESS if successful, or an error code from crypt_errno.h.
 */
typedef int32_t (*CRYPT_EAL_ImplPkeyKemDecapsulate)(const void *ctx, uint8_t *data, uint32_t dataLen,
    uint8_t *out, uint32_t *outLen);

/**
 * @ingroup crypt_eal_implprovider
 * @brief CRYPT_EAL_OPERAID_HASH
 */
#define CRYPT_EAL_IMPLMD_NEWCTX      1
#define CRYPT_EAL_IMPLMD_INITCTX     2
#define CRYPT_EAL_IMPLMD_UPDATE      3
#define CRYPT_EAL_IMPLMD_FINAL       4
#define CRYPT_EAL_IMPLMD_DEINITCTX   5
#define CRYPT_EAL_IMPLMD_DUPCTX      6
#define CRYPT_EAL_IMPLMD_CTRL        7
#define CRYPT_EAL_IMPLMD_FREECTX     8
#define CRYPT_EAL_IMPLMD_SQUEEZE     9

/**
 * @ingroup crypt_eal_implprovider
 * @brief Create a new context for a message digest algorithm.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param provCtx [IN] Provider context, opaque to the caller.
 * @param algId [IN] Identifier for the message digest algorithm.
 *
 * @return A pointer to the newly created context on success, or NULL on failure.
 */
typedef void *(*CRYPT_EAL_ImplMdNewCtx)(void *provCtx, int32_t algId);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Initialize an existing message digest context.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the message digest operation, opaque to the caller.
 * @param param [IN] Parameters for initializing the context.
 *
 * @return #CRYPT_SUCCESS on success, or an appropriate error code otherwise.
 */
typedef int32_t (*CRYPT_EAL_ImplMdInitCtx)(void *ctx, const BSL_Param *param);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Update the message digest context with additional input data.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Time-consuming.
 *
 * @param ctx [IN] Context for the message digest operation, opaque to the caller.
 * @param input [IN] Pointer to the input data to update the context.
 * @param len [IN] Length of the input data in bytes.
 *
 * @return #CRYPT_SUCCESS on success, or an appropriate error code otherwise.
 */
typedef int32_t (*CRYPT_EAL_ImplMdUpdate)(void *ctx, const uint8_t *input, uint32_t len);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Compute the final hash value from the message digest context.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Time-consuming.
 *
 * @param ctx [IN] Context for the message digest operation, opaque to the caller.
 * @param out [OUT] Pointer to store the computed hash value.
 * @param outLen [OUT] Pointer to store the length of the computed hash value in bytes.
 *
 * @return #CRYPT_SUCCESS on success, or an appropriate error code otherwise.
 */
typedef int32_t (*CRYPT_EAL_ImplMdFinal)(void *ctx, uint8_t *out, uint32_t *outLen);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Deinitialize and clean up an existing message digest context.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the message digest operation, opaque to the caller.
 *
 * @return #CRYPT_SUCCESS on success, or an appropriate error code otherwise.
 */
typedef int32_t (*CRYPT_EAL_ImplMdDeInitCtx)(void *ctx);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Duplicate an existing message digest context.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the message digest operation, opaque to the caller.
 *
 * @return A pointer to the duplicated context on success, or NULL on failure.
 */
typedef void *(*CRYPT_EAL_ImplMdDupCtx)(const void *ctx);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Control the message digest context with a specific command and value.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the message digest operation, opaque to the caller.
 * @param cmd [IN] Command identifier for controlling the context.
 * @param val [IN] Value for the command.
 * @param valLen [IN] Length of the value in bytes.
 *
 * @return #CRYPT_SUCCESS on success, or an appropriate error code otherwise.
 */
typedef int32_t (*CRYPT_EAL_ImplMdCtrl)(void *ctx, int32_t cmd, void *val, uint32_t valLen);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Free the resources associated with a message digest context.
 * @attention
 * Thread safe     : No thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the message digest operation, opaque to the caller.
 */
typedef void (*CRYPT_EAL_ImplMdFreeCtx)(void *ctx);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Function prototype for squeezing output from a message digest context.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] The context of the message digest.
 * @param out [OUT] The buffer where the squeezed output will be stored.
 * @param len [IN] The length of the output buffer.
 * @retval #CRYPT_SUCCESS if successful, or an error code from crypt_errno.h.
 */
typedef int32_t (*CRYPT_EAL_ImplMdSqueeze)(void *ctx, uint8_t *out, uint32_t len);

/**
 * @ingroup crypt_eal_implprovider
 * @brief CRYPT_EAL_OPERAID_MAC
 */
#define CRYPT_EAL_IMPLMAC_NEWCTX      1
#define CRYPT_EAL_IMPLMAC_INIT        2
#define CRYPT_EAL_IMPLMAC_UPDATE      3
#define CRYPT_EAL_IMPLMAC_FINAL       4
#define CRYPT_EAL_IMPLMAC_DEINITCTX   5
#define CRYPT_EAL_IMPLMAC_REINITCTX   6
#define CRYPT_EAL_IMPLMAC_CTRL        7
#define CRYPT_EAL_IMPLMAC_FREECTX     8

/**
 * @ingroup crypt_eal_implprovider
 * @brief Create a new context for a message authentication code algorithm.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param provCtx [IN] Provider context, opaque to the caller.
 * @param algId [IN] Identifier for the message authentication code algorithm.
 *
 * @return A pointer to the newly created context on success, or NULL on failure.
 */
typedef void *(*CRYPT_EAL_ImplMacNewCtx)(void *provCtx, int32_t algId);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Initialize an existing MAC context with a key and parameters.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the MAC operation, opaque to the caller.
 * @param key [IN] Pointer to the key used for initialization.
 * @param len [IN] Length of the key in bytes.
 * @param param [IN] Parameters for initializing the context.
 *
 * @return #CRYPT_SUCCESS on success, or an appropriate error code otherwise.
 */
typedef int32_t (*CRYPT_EAL_ImplMacInit)(void *ctx, const uint8_t *key, uint32_t len, BSL_Param *param);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Update the MAC context with additional input data.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Time-consuming.
 *
 * @param ctx [IN] Context for the MAC operation, opaque to the caller.
 * @param input [IN] Pointer to the input data to update the context.
 * @param len [IN] Length of the input data in bytes.
 *
 * @return #CRYPT_SUCCESS on success, or an appropriate error code otherwise.
 */
typedef int32_t (*CRYPT_EAL_ImplMacUpdate)(void *ctx, const uint8_t *input, uint32_t len);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Compute the final authentication tag from the MAC context.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Time-consuming.
 *
 * @param ctx [IN] Context for the MAC operation, opaque to the caller.
 * @param out [OUT] Pointer to store the computed authentication tag.
 * @param outLen [OUT] Pointer to store the length of the computed authentication tag in bytes.
 *
 * @return #CRYPT_SUCCESS on success, or an appropriate error code otherwise.
 */
typedef int32_t (*CRYPT_EAL_ImplMacFinal)(void *ctx, uint8_t *out, uint32_t *outLen);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Deinitialize and clean up an existing MAC context.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the MAC operation, opaque to the caller.
 *
 * @return #CRYPT_SUCCESS on success, or an appropriate error code otherwise.
 */
typedef int32_t (*CRYPT_EAL_ImplMacDeInitCtx)(void *ctx);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Reinitialize an existing MAC context with a new key and parameters.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the MAC operation, opaque to the caller.
 *
 * @return #CRYPT_SUCCESS on success, or an appropriate error code otherwise.
 */
typedef int32_t (*CRYPT_EAL_ImplMacReInitCtx)(void *ctx);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Control the MAC context with a specific command and value.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the MAC operation, opaque to the caller.
 * @param cmd [IN] Command identifier for controlling the context.
 * @param val [IN] Value for the command.
 * @param valLen [IN] Length of the value in bytes.
 *
 * @return #CRYPT_SUCCESS on success, or an appropriate error code otherwise.
 */
typedef int32_t (*CRYPT_EAL_ImplMacCtrl)(void *ctx, int32_t cmd, void *val, uint32_t valLen);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Free the resources associated with a MAC context.
 * @attention
 * Thread safe     : No thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the MAC operation, opaque to the caller.
 */
typedef void (*CRYPT_EAL_ImplMacFreeCtx)(void *ctx);

/**
 * @ingroup crypt_eal_implprovider
 * @brief CRYPT_EAL_OPERAID_KDF
 */
#define CRYPT_EAL_IMPLKDF_NEWCTX      1
#define CRYPT_EAL_IMPLKDF_SETPARAM    2
#define CRYPT_EAL_IMPLKDF_DERIVE      3
#define CRYPT_EAL_IMPLKDF_DEINITCTX   4
#define CRYPT_EAL_IMPLKDF_CTRL        5
#define CRYPT_EAL_IMPLKDF_FREECTX     6

/**
 * @ingroup crypt_eal_implprovider
 * @brief Create a new context for a key derivation function algorithm.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param provCtx [IN] Provider context, opaque to the caller.
 * @param algId [IN] Identifier for the key derivation function algorithm.
 *
 * @return A pointer to the newly created context on success, or NULL on failure.
 */
typedef void *(*CRYPT_EAL_ImplKdfNewCtx)(void *provCtx, int32_t algId);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Set parameters for the key derivation function context.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the key derivation function operation, opaque to the caller.
 * @param param [IN] Parameters for configuring the context.
 *
 * @return #CRYPT_SUCCESS on success, or an appropriate error code otherwise.
 */
typedef int32_t (*CRYPT_EAL_ImplKdfSetParam)(void *ctx, BSL_Param *param);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Derive a key from the key derivation function context.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the key derivation function operation, opaque to the caller.
 * @param key [OUT] Pointer to store the derived key.
 * @param keyLen [IN] Length of the key in bytes.
 *
 * @return #CRYPT_SUCCESS on success, or an appropriate error code otherwise.
 */
typedef int32_t (*CRYPT_EAL_ImplKdfDerive)(void *ctx, uint8_t *key, uint32_t keyLen);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Deinitialize and clean up an existing key derivation function context.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the key derivation function operation, opaque to the caller.
 *
 * @return #CRYPT_SUCCESS on success, or an appropriate error code otherwise.
 */
typedef int32_t (*CRYPT_EAL_ImplKdfDeInitCtx)(void *ctx);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Control the key derivation function context with a specific command and value.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the key derivation function operation, opaque to the caller.
 * @param cmd [IN] Command identifier for controlling the context.
 * @param val [IN] Value for the command.
 * @param valLen [IN] Length of the value in bytes.
 *
 * @return #CRYPT_SUCCESS on success, or an appropriate error code otherwise.
 */
typedef int32_t (*CRYPT_EAL_ImplKdfCtrl)(void *ctx, int32_t cmd, void *val, uint32_t valLen);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Free the resources associated with a key derivation function context.
 * @attention
 * Thread safe     : No thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the key derivation function operation, opaque to the caller.
 */
typedef void (*CRYPT_EAL_ImplKdfFreeCtx)(void *ctx);

/**
 * @ingroup crypt_eal_implprovider
 * @brief CRYPT_EAL_OPERAID_RAND
 */
#define CRYPT_EAL_IMPLRAND_DRBGNEWCTX   1
#define CRYPT_EAL_IMPLRAND_DRBGINST     2
#define CRYPT_EAL_IMPLRAND_DRBGUNINST   3
#define CRYPT_EAL_IMPLRAND_DRBGGEN      4
#define CRYPT_EAL_IMPLRAND_DRBGRESEED   5
#define CRYPT_EAL_IMPLRAND_DRBGCTRL     6
#define CRYPT_EAL_IMPLRAND_DRBGFREECTX  7
 
/**
 * @ingroup crypt_eal_implprovider
 * @brief Create a new context for a deterministic random bit generator.
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param provCtx [IN] Provider context, opaque to the caller.
 * @param algId [IN] Identifier for the deterministic random bit generator algorithm.
 * @param param [IN] Parameters for configuring the context.
 *
 * @return A pointer to the newly created context on success, or NULL on failure.
 */
typedef void *(*CRYPT_EAL_ImplRandDrbgNewCtx)(void *provCtx, int32_t algId, BSL_Param *param);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Initialize the deterministic random bit generator context with a person identifier.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the deterministic random bit generator operation, opaque to the caller.
 * @param pers [IN] Pointer to the person identifier.
 * @param persLen [IN] Length of the person identifier in bytes.
 * @param param [IN] Parameters for configuring the context.
 *
 * @return #CRYPT_SUCCESS on success, or an appropriate error code otherwise.
 */
typedef int32_t (*CRYPT_EAL_ImplRandDrbgInst)(void *ctx, const uint8_t *pers, uint32_t persLen, BSL_Param *param);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Uninitialize the deterministic random bit generator context.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the deterministic random bit generator operation, opaque to the caller.
 *
 * @return #CRYPT_SUCCESS on success, or an appropriate error code otherwise.
 */
typedef int32_t (*CRYPT_EAL_ImplRandDrbgUnInst)(void *ctx);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Generate random numbers using the deterministic random bit generator context.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the deterministic random bit generator operation, opaque to the caller.
 * @param out [OUT] Pointer to store the generated random numbers.
 * @param outLen [IN] Length of the output buffer in bytes.
 * @param adin [IN] Pointer to additional input data.
 * @param adinLen [IN] Length of the additional input data in bytes.
 * @param param [IN] Parameters for configuring the context.
 *
 * @return #CRYPT_SUCCESS on success, or an appropriate error code otherwise.
 */
typedef int32_t (*CRYPT_EAL_ImplRandDrbgGen)(void *ctx, uint8_t *out, uint32_t outLen, const uint8_t *adin,
    uint32_t adinLen, BSL_Param *param);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Reseed the deterministic random bit generator context with additional input data.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the deterministic random bit generator operation, opaque to the caller.
 * @param addin [IN] Pointer to additional input data.
 * @param addinLen [IN] Length of the additional input data in bytes.
 * @param param [IN] Parameters for configuring the context.
 *
 * @return #CRYPT_SUCCESS on success, or an appropriate error code otherwise.
 */
typedef int32_t (*CRYPT_EAL_ImplRandDrbgReSeed)(void *ctx, const uint8_t *addin, uint32_t addinLen, BSL_Param *param);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Control the deterministic random bit generator context with a specific command and value.
 * @attention
 * Thread safe     : Not thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the deterministic random bit generator operation, opaque to the caller.
 * @param cmd [IN] Command identifier for controlling the context.
 * @param val [IN] Value for the command.
 * @param valLen [IN] Length of the value in bytes.
 *
 * @return #CRYPT_SUCCESS on success, or an appropriate error code otherwise.
 */
typedef int32_t (*CRYPT_EAL_ImplRandDrbgCtrl)(void *ctx, int32_t cmd, void *val, uint32_t valLen);

/**
 * @ingroup crypt_eal_implprovider
 * @brief Free the resources associated with a deterministic random bit generator context.
 * @attention
 * Thread safe     : No thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 *
 * @param ctx [IN] Context for the deterministic random bit generator operation, opaque to the caller.
 */
typedef void (*CRYPT_EAL_ImplRandDrbgFreeCtx)(void *ctx);

#ifdef __cplusplus
}
#endif // __cplusplus

#endif // CRYPT_EAL_IMPLPROVIDER_H

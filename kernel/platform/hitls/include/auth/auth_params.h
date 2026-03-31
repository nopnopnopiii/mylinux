/**
 * @copyright   Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * @defgroup    auth_params.h
 * @ingroup     auth
 */

#ifndef AUTH_PARAMS_H
#define AUTH_PARAMS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @ingroup auth_params
 * @brief Base value for Private Pass Token parameters
 */
#define AUTH_PARAM_PRIVPASS_TOKEN                     20000
#define AUTH_PARAM_PRIVPASS_TOKENCHALLENGE_REQUEST                       (AUTH_PARAM_PRIVPASS_TOKEN + 1)
#define AUTH_PARAM_PRIVPASS_TOKENCHALLENGE_TYPE                          (AUTH_PARAM_PRIVPASS_TOKEN + 2)
#define AUTH_PARAM_PRIVPASS_TOKENCHALLENGE_ISSUERNAME                    (AUTH_PARAM_PRIVPASS_TOKEN + 3)
#define AUTH_PARAM_PRIVPASS_TOKENCHALLENGE_REDEMPTION                    (AUTH_PARAM_PRIVPASS_TOKEN + 4)
#define AUTH_PARAM_PRIVPASS_TOKENCHALLENGE_ORIGININFO                    (AUTH_PARAM_PRIVPASS_TOKEN + 5)
#define AUTH_PARAM_PRIVPASS_TOKENREQUEST_TYPE                            (AUTH_PARAM_PRIVPASS_TOKEN + 6)
#define AUTH_PARAM_PRIVPASS_TOKENREQUEST_TRUNCATEDTOKENKEYID             (AUTH_PARAM_PRIVPASS_TOKEN + 7)
#define AUTH_PARAM_PRIVPASS_TOKENREQUEST_BLINDEDMSG                      (AUTH_PARAM_PRIVPASS_TOKEN + 9)
#define AUTH_PARAM_PRIVPASS_TOKENRESPONSE_INFO                           (AUTH_PARAM_PRIVPASS_TOKEN + 10)
#define AUTH_PARAM_PRIVPASS_TOKEN_TYPE                                   (AUTH_PARAM_PRIVPASS_TOKEN + 11)
#define AUTH_PARAM_PRIVPASS_TOKEN_NONCE                                  (AUTH_PARAM_PRIVPASS_TOKEN + 12)
#define AUTH_PARAM_PRIVPASS_TOKEN_CHALLENGEDIGEST                        (AUTH_PARAM_PRIVPASS_TOKEN + 13)
#define AUTH_PARAM_PRIVPASS_TOKEN_TOKENKEYID                             (AUTH_PARAM_PRIVPASS_TOKEN + 14)
#define AUTH_PARAM_PRIVPASS_TOKEN_AUTHENTICATOR                          (AUTH_PARAM_PRIVPASS_TOKEN + 15)
#define AUTH_PARAM_PRIVPASS_CTX_TOKENKEYID                               (AUTH_PARAM_PRIVPASS_TOKEN + 16)
#define AUTH_PARAM_PRIVPASS_CTX_TRUNCATEDTOKENKEYID                      (AUTH_PARAM_PRIVPASS_TOKEN + 17)
#define AUTH_PARAM_PRIVPASS_CTX_NONCE                                    (AUTH_PARAM_PRIVPASS_TOKEN + 18)

#ifdef __cplusplus
}
#endif

#endif

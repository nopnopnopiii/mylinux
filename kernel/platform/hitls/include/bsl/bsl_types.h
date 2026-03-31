/**
 * @copyright   Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * @defgroup    bsl_type    bsl_types.h
 * @ingroup     bsl
 * @brief       Definition of the bsl data type.
 */

#ifndef BSL_TYPES_H
#define BSL_TYPES_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @ingroup bsl_types
 * @brief Enumeration of supported parsing formats.
 */
typedef enum {
    BSL_FORMAT_UNKNOWN,
    BSL_FORMAT_PEM,
    BSL_FORMAT_ASN1,
    BSL_FORMAT_PFX_COM,
    BSL_FORMAT_PKCS12,
} BSL_ParseFormat;

/**
 * @ingroup bsl_types
 * @brief Structure representing a buffer of data.
 */
typedef struct {
    uint8_t *data;
    uint32_t dataLen;
} BSL_Buffer;

#ifdef __cplusplus
}
#endif

#endif // BSL_TYPES_H

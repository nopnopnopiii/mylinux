/**
 * @copyright Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * @file      bsl_params.h
 * @brief     Definition of parameter interfaces.
 */

/**
 * @defgroup bsl_param
 * @ingroup bsl
 * @brief bsl param
 */

#ifndef BSL_PARAMS_H
#define BSL_PARAMS_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define BSL_PARAM_END {0, 0, NULL, 0, 0}

/**
 * @ingroup bsl_params
 * @brief Enumeration of parameter value types.
 */
typedef enum {
    BSL_PARAM_TYPE_UINT32_PTR,
    BSL_PARAM_TYPE_OCTETS_PTR,
    BSL_PARAM_TYPE_FUNC_PTR,
    BSL_PARAM_TYPE_CTX_PTR,
    BSL_PARAM_TYPE_UINT8,
    BSL_PARAM_TYPE_UINT16,
    BSL_PARAM_TYPE_UINT32,
    BSL_PARAM_TYPE_BOOL,
    BSL_PARAM_TYPE_INT32,
    BSL_PARAM_TYPE_OCTETS,
} BSL_PARAM_VALUE_TYPE;

/**
 * @ingroup bsl_params
 * @brief Structure representing BSL parameter.
 */
typedef struct BslParam {
    int32_t key;
    uint32_t valueType;
    void *value;
    uint32_t valueLen;
    uint32_t useLen;
} BSL_Param;

/**
 * @ingroup bsl_params
 * @brief Initialize a BSL parameter structure
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * @details Initializes a single BSL_Param structure by setting its key, type, value, and length
 *
 * @param param [IN] Pointer to the BSL_Param structure to be initialized
 * @param key [IN] Parameter key value, refer to crypt_params_key.h
 * @param type [IN] Parameter value type, refer to BSL_PARAM_VALUE_TYPE enum
 * @param val [IN] Pointer to the parameter value
 * @param valueLen [IN] Length of the parameter value
 *
 * @return int32_t Returns the operation result
 *         - BSL_SUCCESS indicates successful initialization
 *         - Other values indicate initialization failure
 */
int32_t BSL_PARAM_InitValue(BSL_Param *param, int32_t key, uint32_t type, void *val, uint32_t valueLen);

/**
 * @ingroup bsl_params
 * @brief Set BSL parameter value
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * @details Updates the value in an existing BSL_Param structure
 *
 * @param param [IN] Pointer to the BSL_Param structure
 * @param key [IN] Parameter key value, refer to crypt_params_key.h
 * @param type [IN] Parameter value type, refer to BSL_PARAM_VALUE_TYPE enum
 * @param val [IN] Pointer to the new parameter value
 * @param len [IN] Length of the new parameter value
 *
 * @return int32_t Returns the operation result
 *         - BSL_SUCCESS indicates successful setting
 *         - Other values indicate setting failure
 */
int32_t BSL_PARAM_SetValue(BSL_Param *param, int32_t key, uint32_t type, void *val, uint32_t len);

/**
 * @ingroup bsl_params
 * @brief Get pointer to BSL parameter value
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * @details Retrieves a pointer to the parameter value for the specified key without copying data
 *
 * @param param [IN] Pointer to the BSL_Param structure
 * @param key [IN] Parameter key value, refer to crypt_params_key.h
 * @param type [IN] Parameter value type, refer to BSL_PARAM_VALUE_TYPE enum
 * @param val [OUT] Pointer to store the parameter value pointer
 * @param valueLen [OUT] Pointer to store the parameter value length
 *
 * @return int32_t Returns the operation result
 *         - BSL_SUCCESS indicates successful retrieval
 *         - Other values indicate retrieval failure
 */
int32_t BSL_PARAM_GetPtrValue(const BSL_Param *param, int32_t key, uint32_t type, void **val, uint32_t *valueLen);

/**
 * @ingroup bsl_params
 * @brief Get BSL parameter value
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * @details Retrieves the parameter value for the specified key by copying data to the provided buffer
 *
 * @param param [IN] Pointer to the BSL_Param structure
 * @param key [IN] Parameter key value, refer to crypt_params_key.h
 * @param type [IN] Parameter value type, refer to BSL_PARAM_VALUE_TYPE enum
 * @param val [OUT] Buffer pointer to store the parameter value
 * @param valueLen [OUT] Pointer to store the parameter value length
 *
 * @return int32_t Returns the operation result
 *         - BSL_SUCCESS indicates successful retrieval
 *         - Other values indicate retrieval failure
 */
int32_t BSL_PARAM_GetValue(const BSL_Param *param, int32_t key, uint32_t type, void *val, uint32_t *valueLen);

/**
 * @ingroup bsl_params
 * @brief Find BSL parameter by key
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * @details Searches for a parameter with the specified key in the parameter array
 *
 * @param param [IN] Pointer to the BSL_Param structure array
 * @param key [IN] Parameter key value to search for
 *
 * @return const BSL_Param* Returns pointer to the found parameter
 *         - Non-NULL indicates the parameter was found
 *         - NULL indicates the parameter was not found
 */
const BSL_Param *BSL_PARAM_FindConstParam(const BSL_Param *param, int32_t key);

/**
 * @ingroup bsl_params
 * @brief Find BSL parameter by key
 * @attention
 * Thread safe     : Thread-safe function.
 * Blocking risk   : No blocking.
 * Time consuming  : Not time-consuming.
 * @details Searches for a parameter with the specified key in the parameter array
 *
 * @param param [IN] Pointer to the BSL_Param structure array
 * @param key [IN] Parameter key value to search for
 *
 * @return BSL_Param* Returns pointer to the found parameter
 *         - Non-NULL indicates the parameter was found
 *         - NULL indicates the parameter was not found
 */
BSL_Param *BSL_PARAM_FindParam(BSL_Param *param, int32_t key);

#ifdef __cplusplus
}
#endif

#endif

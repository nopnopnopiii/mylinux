/*
* Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
* Description: HDPE match functions
* Author: Waterloo Data and Privacy Protection Technology Lab
* Create: Mon Mar 31 11:01:33 2025
*/

#ifndef LIBHMHDPE_HDPE_MATCH_H
#define LIBHMHDPE_HDPE_MATCH_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#include <libhmhdpe/hdpe_def.h>

/* lookup in serialized tree */
int hdpe_path_match(const char *path, const hdpe_pool_t *pool, uint64_t *output);

#endif

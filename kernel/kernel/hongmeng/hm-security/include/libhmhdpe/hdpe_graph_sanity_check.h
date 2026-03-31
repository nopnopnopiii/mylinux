/*
* Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
* Description: HDPE graph sanity check functions
* Author: Waterloo Data and Privacy Protection Technology Lab
* Create: Mon Mar 31 11:01:33 2025
*/

#ifndef LIBHMHDPE_HDPE_GRAPH_SANITY_CHECK_H
#define LIBHMHDPE_HDPE_GRAPH_SANITY_CHECK_H

#include <libhmhdpe/hdpe_def.h>

int check_graph_structure(const hdpe_graph_t *graph);
int check_hdpe_graph_sanity(const hdpe_graph_t *graph, const hdpe_pool_t *pool);

#endif

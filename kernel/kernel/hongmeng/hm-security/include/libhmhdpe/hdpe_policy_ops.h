/*
* Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
* Description: HDPE policy common operation and check functions
* Author: Waterloo Data and Privacy Protection Technology Lab
* Create: Mon Mar 31 11:01:33 2025
*/

#ifndef LIBHMHDPE_HDPE_POLICY_OPS_H
#define LIBHMHDPE_HDPE_POLICY_OPS_H

#include <libhmhdpe/hdpe_def.h>

int check_hdpe_policy_sanity(const hdpe_policy_t *policy);

static inline hdpe_node_t *get_hdpe_op_node(const hdpe_graph_t *graph, const uint8_t op)
{
	return graph->nodes + graph->op[op];
}

static inline hdpe_node_t *get_hdpe_match_node(const hdpe_graph_t *graph, const hdpe_node_t *node)
{
	return graph->nodes + node->match_offset;
}

static inline hdpe_node_t *get_hdpe_mismatch_node(const hdpe_graph_t *graph, const hdpe_node_t *node)
{
	return graph->nodes + node->mismatch_offset;
}

#endif

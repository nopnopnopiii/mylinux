/*
* Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
* Description: HDPE graph sanity check functions
* Author: Waterloo Data and Privacy Protection Technology Lab
* Create: Mon Mar 31 11:01:33 2025
*/
#include <stdbool.h>
#include <stdlib.h>
#include <libhmhdpe/hdpe_graph_sanity_check.h>
#include <libhmhdpe/hdpe_stack.h>

#define GRAPH_BRANCH_NUM    2
#define GRAPH_BITS_PER_NODE 2

const hdpe_state_data_t graph_state_data = {
	GRAPH_BITS_PER_NODE,
	HDPE_BITS_PER_BYTE / GRAPH_BITS_PER_NODE,
	(1u << GRAPH_BITS_PER_NODE) - 1u
};

static inline int check_radix_filter_sanity(const uint16_t filter_param)
{
	if (filter_param >= PATH_BITARRAY_SIZE) {
		hm_error("[HDPE] policy sanity check failed: PATH RADIX INDEX OUT OF BOUND\n");
		return E_HM_INVAL;
	}
	return E_HM_OK;
}

static inline int check_encaps_filter_sanity(const uint16_t filter_param)
{
	if (filter_param >= ENCAPS_BITARRAY_SIZE) {
		hm_error("[HDPE] policy sanity check failed: ENCAPS INDEX OUT OF BOUND\n");
		return E_HM_INVAL;
	}
	return E_HM_OK;
}

static inline int check_string_filter_sanity(const uint16_t filter_param, const string_pool *str_pool)
{
	if (filter_param >= str_pool->offsets_len) {
		hm_error("[HDPE] policy sanity check failed: STRING INDEX OUT OF BOUND\n");
		return E_HM_INVAL;
	}
	return E_HM_OK;
}

static inline int check_multiarg_sanity(const uint16_t filter_param, const multiarg_pool *marg_pool)
{
	if (filter_param >= marg_pool->multi_arg_len) {
		hm_error("[HDPE] policy sanity check failed: MARGS INDEX OUT OF BOUND\n");
		return E_HM_INVAL;
	}
	return E_HM_OK;
}

static int check_hdpe_node_filter_param(const uint8_t filter_type, const uint16_t filter_param, const hdpe_pool_t *pool)
{
	int ret = E_HM_OK;
	switch (filter_type) {
		case FILTER_PATH_LITERAL:
		case FILTER_PATH_PREFIX:
		case FILTER_SUBPATH:
		case FILTER_XATTR:
		case FILTER_XATTR_PREFIX:
		case FILTER_DEV_NAME:
			ret = check_string_filter_sanity(filter_param, &(pool->literal_layer));
			break;
		case FILTER_PATH_RADIX:
			ret = check_radix_filter_sanity(filter_param);
			break;
		case FILTER_REQUIRE_ENCAPS:
		case FILTER_PROC_ENCAPS:
			ret = check_encaps_filter_sanity(filter_param);
			break;
		case FILTER_SOCKET_SPECS:
		case FILTER_IOCTL_SPECS:
		case FILTER_DEV_SPECS:
			ret = check_multiarg_sanity(filter_param, &(pool->multi_arg_layer));
			break;
		default:
			break;
	}
	return ret;
}

static int check_hdpe_node_sanity(const hdpe_node_t *node, const hdpe_pool_t *pool)
{
	int ret = E_HM_OK;
	if (node->node_type > NODE_TYPE_NONTERMINAL) {
		hm_error("[HDPE] policy sanity check failed: UNRECOGNIZED NODE TYPE\n");
		return E_HM_INVAL;
	}

	if (node->node_type == NODE_TYPE_NONTERMINAL &&
		(node->filter_type == FILTER_INVALID || node->filter_type >= FILTER_COUNT)) {
		hm_error("[HDPE] policy sanity check failed: UNRECOGNIZED FILTER TYPE\n");
		return E_HM_INVAL;
	}

	ret = check_hdpe_node_filter_param(node->filter_type, node->filter_param, pool);
	return ret;
}

static bool dfs_process_neighbour(const hdpe_graph_t *g, uint8_t *state_buf,
								  uint16_t *stack_buf, uint16_t *stack_top,
								  bool *pushed, const uint16_t neighbour)
{
	const uint16_t node_count = g->nodes_len;
	if (neighbour >= node_count) {
		hm_error("[HDPE] policy sanity check failed: NODE INDEX OUT OF BOUND\n");
		return false;
	}

	/* NONTERMINAL nodes are the only ones with outgoing directed edges. */
	if (g->nodes[neighbour].node_type != NODE_TYPE_NONTERMINAL) {
		return true;
	}

	state_t state = get_state(&graph_state_data, state_buf, neighbour);
	if (state == STATE_UNVISITED) {
		set_state(&graph_state_data, state_buf, neighbour, STATE_VISITING);
		stack_push(stack_buf, stack_top, neighbour);
		(*pushed) = true;
	} else if (state == STATE_VISITING) {
		hm_error("[HDPE] policy sanity check failed: GRAPH CYCLE DETECTED\n");
		return false;
	}
	return true;
}

/**
 * If there is some operation beginning at an unvisited node, then start
 * traversing at that node and verify we do not visit any node twice.
 */
static bool dfs_check(const hdpe_graph_t *g, uint8_t *state_buf, uint16_t *stack_buf,
					  const uint16_t start)
{
	/**
	 * Note: stack_top is always equal to the amount of nodes on the stack.
	 * We only push each node onto the stack at most once, and have
	 * g->nodes_len (uint16_t) maxmimum possible nodes.
	 * Thus, this will not overflow.
	 */
	uint16_t stack_top = 0;

	set_state(&graph_state_data, state_buf, start, STATE_VISITING);
	stack_push(stack_buf, &stack_top, start);
	while (stack_top) {
		uint16_t top_node = get_stack_top(stack_buf, &stack_top);

		/* Each non-terminal node has exactly TWO children, indexed by the match and mismatch offsets. */
		uint16_t neighbors[GRAPH_BRANCH_NUM] = {
			g->nodes[top_node].match_offset,
			g->nodes[top_node].mismatch_offset
		};

		bool pushed = false;
		for (int i = 0; i < GRAPH_BRANCH_NUM && !pushed; ++i) {
			bool rv = dfs_process_neighbour(g, state_buf, stack_buf, &stack_top,
											&pushed, neighbors[i]);
			if (!rv) {
				return false;
			}
		}

		/* If we have not pushed, we are done visiting the node. */
		if (!pushed) {
			set_state(&graph_state_data, state_buf, top_node, STATE_VISITED);
			stack_pop(&stack_top);
		}
	}
	return true;
}

static int _check_ops(const uint16_t *op, uint16_t node_count)
{
	for (int i = 0; i < OP_COUNT; ++i) {
		if (op[i] >= node_count) {
			hm_error("[HDPE] policy sanity check failed: INVALID OP INDEX");
			return E_HM_INVAL;
		}
	}
	return E_HM_OK;
}

static int _validate_nodes(const hdpe_graph_t *graph, const hdpe_pool_t *pool)
{
	int ret = E_HM_OK;
	for (uint16_t i = 0; i < graph->nodes_len; ++i) {
		ret = check_hdpe_node_sanity(&graph->nodes[i], pool);
		if (ret != E_HM_OK) {
			return ret;
		}
	}
	return ret;
}

int check_graph_structure(const hdpe_graph_t *graph)
{
	int ret = E_HM_OK;
	uint16_t node_count = graph->nodes_len;

	/* First, we allocate buffers. Note: we 'ceil' the result in state_buffer_size. */
	size_t state_buffer_size = (node_count * GRAPH_BITS_PER_NODE + HDPE_BITS_PER_BYTE - 1) / HDPE_BITS_PER_BYTE;
	if (state_buffer_size > MAX_POLICY_SIZE) {
		hm_error("[HDPE] state_buffer_size is too large\n");
		return E_HM_INVAL;
	}

	uint8_t *state_buf = calloc(state_buffer_size, 1);
	if (state_buf == NULL) {
		hm_error("[HDPE] Failed to allocate memory for state_buf.\n");
		return E_HM_NOMEM;
	}

	uint16_t *stack_buf = malloc(sizeof(uint16_t) * node_count);
	if (stack_buf == NULL) {
		hm_error("[HDPE] Failed to allocate memory for stack_buf.\n");
		free(state_buf);
		return E_HM_NOMEM;
	}

	/* Then, we traverse the graph. */
	for (uint16_t i = 0; i < node_count; ++i) {
		state_t state = get_state(&graph_state_data, state_buf, i);
		if (state == STATE_UNVISITED) {
			bool valid = dfs_check(graph, state_buf, stack_buf, i);
			if (!valid) {
				free(state_buf);
				free(stack_buf);
				return E_HM_INVAL;
			}
		}
	}
	free(state_buf);
	free(stack_buf);
	return ret;
}

int check_hdpe_graph_sanity(const hdpe_graph_t *graph, const hdpe_pool_t *pool)
{
	int ret = E_HM_OK;
	if (graph == NULL || pool == NULL) {
		hm_error("[HDPE] policy sanity check failed: EMPTY GRAPH OR POOL\n");
		return E_HM_INVAL;
	}

	uint16_t node_count = graph->nodes_len;
	if (node_count == 0) {
		hm_error("[HDPE] policy sanity check failed: GRAPH CONTAINS NO NODES");
		return E_HM_INVAL;
	}

	ret = _validate_nodes(graph, pool);
	if (ret != E_HM_OK) {
		return ret;
	}

	ret = _check_ops(graph->op, node_count);
	if (ret != E_HM_OK) {
		return ret;
	}

	ret = check_graph_structure(graph);
	return ret;
}

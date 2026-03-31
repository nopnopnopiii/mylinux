/*
* Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
* Description: HDPE graph sanity check functions
* Author: Waterloo Data and Privacy Protection Technology Lab
* Create: Mon Mar 31 11:01:33 2025
*/
#include <stdbool.h>
#include <stdlib.h>
#include <libhmhdpe/hdpe_radix_sanity_check.h>
#include <libhmhdpe/hdpe_stack.h>

#define RADIX_BITS_PER_NODE		1
const hdpe_state_data_t radix_state_data = {
	RADIX_BITS_PER_NODE,
	HDPE_BITS_PER_BYTE / RADIX_BITS_PER_NODE,
	(1u << RADIX_BITS_PER_NODE) - 1u
};

static void mark_visited(uint8_t *state_buf, uint16_t *stack_buf, uint16_t *stack_top,
						 const uint16_t index)
{
	set_state(&radix_state_data, state_buf, index, STATE_VISITED);
	stack_push(stack_buf, stack_top, index);
}

static bool is_tree(s_radix_node *base_node, uint8_t *state_buf,
					 uint16_t *stack_buf, const uint16_t node_count,
					 const uint16_t child_count, const uint64_t key_size)
{
	const uint16_t root = 0;
	const uint16_t *array_data = (uint16_t*)(base_node + node_count);
	uint16_t stack_top = 0;
	uint16_t children_counted = 0;

	mark_visited(state_buf, stack_buf, &stack_top, root);
	while (stack_top > 0) {
		uint16_t top_node = get_stack_top(stack_buf, &stack_top);
		stack_pop(&stack_top);

		const s_radix_node *current = base_node + top_node;

		uint64_t key_end = current->key_offset + current->key_len;
		if (key_end > 0 && key_end - 1 >= key_size) {
			hm_error("[HDPE] policy sanity check failed: RADIX KEY OUT OF BOUND\n");
			return false;
		}

		for (uint16_t i = 0; i < current->num_children; ++i) {
			const uint16_t array_index = current->array_offset + i;
			if (array_index >= child_count) {
				hm_error("[HDPE] policy sanity check failed: RADIX CHILDREN ARRAY OUT OF BOUND\n");
				return false;
			}

			const uint16_t node_index = *(array_data + array_index);
			if (node_index >= node_count) {
				hm_error("[HDPE] policy sanity check failed: RADIX NODE ARRAY OUT OF BOUND\n");
				return false;
			}

			state_t state = get_state(&radix_state_data, state_buf, node_index);
			if (state == STATE_UNVISITED) {
				mark_visited(state_buf, stack_buf, &stack_top, node_index);
				children_counted++;
			} else {
				hm_error("[HDPE] policy sanity check failed: INVALID RADIX STRUCTURE\n");
				return false;
			}
		}
	}

	if (children_counted != child_count) {
		hm_error("[HDPE] policy sanity check failed: UNREACHABLE RADIX NODE EXISTS\n");
		return false;
	}
	return true;
}

static int check_hdpe_radix_tree_layer(s_radix_node *base_node, const uint16_t node_count,
									   const uint16_t child_count, const uint64_t key_size)
{
	size_t buffer_size = (node_count * RADIX_BITS_PER_NODE + HDPE_BITS_PER_BYTE - 1) / HDPE_BITS_PER_BYTE;
	if (buffer_size > MAX_POLICY_SIZE) {
		hm_error("[HDPE] buffer_size is too large\n");
		return E_HM_NOMEM;
	}

	uint8_t *state_buf = calloc(buffer_size, 1);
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

	bool rv = is_tree(base_node, state_buf, stack_buf, node_count, child_count, key_size);
	free(state_buf);
	free(stack_buf);
	return rv ? E_HM_OK : E_HM_INVAL;
}

int check_hdpe_pool_radix_tree_sanity(const radix_tree_pool *radix_pool)
{
	int ret = E_HM_OK;
	if (radix_pool == NULL) {
		hm_error("[HDPE] policy sanity check failed: RADIX_POOL IS NULL\n");
		return E_HM_INVAL;
	}

	s_radix_node *base = radix_pool->radix_nodes;
	char *keys = radix_pool->keys;
	uint16_t *children = radix_pool->child_array;
	uint16_t node_count = radix_pool->radix_node_number;
	uint16_t child_count = radix_pool->radix_child_number;
	uint32_t key_size = radix_pool->radix_keys_number;

	if (node_count == 0 && child_count == 0 && key_size == 0) {
		return E_HM_OK;
	}

	if (node_count == 0) {
		hm_error("[HDPE] policy sanity check failed: RADIX IS EMPTY\n");
		return E_HM_INVAL;
	}

	if (base == NULL || keys == NULL || children == NULL) {
		hm_error("[HDPE] policy sanity check failed: RADIX_POOL IS NULL\n");
		return E_HM_INVAL;
	}

	if (node_count - 1 != child_count) {
		hm_error("[HDPE] policy sanity check failed: INVALID RADIX STRUCTURE\n");
		return E_HM_INVAL;
	}

	ret = check_hdpe_radix_tree_layer(base, node_count, child_count, key_size);
	return ret;
}

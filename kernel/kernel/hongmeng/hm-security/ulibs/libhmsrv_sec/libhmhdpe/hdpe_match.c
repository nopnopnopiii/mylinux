/*
* Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
* Description: HDPE related bitmap operations
* Author: Waterloo Data and Privacy Protection Technology Lab
* Create: Mon Mar 31 11:01:33 2025
*/

#include <libhmhdpe/hdpe_match.h>
#include <libhmhdpe/hdpe_def.h>

/**
 * get the pointer to the start of the key
 * Note: The key may not necessarily be null terminated and hence always use key_len
*/
static inline char *key_pointer(s_radix_node *node, const char *key_data)
{
	return (char*)(key_data + node->key_offset);
}

/* gets the pointer to the index of the child_array which stores the required child value */
static inline uint16_t *array_pointer(const uint16_t *array_data, s_radix_node *current, uint16_t index)
{
	return (uint16_t*)(array_data + current->array_offset + index);
}

static inline s_radix_node *child_pointer(s_radix_node *base, const uint16_t *array_data,
										s_radix_node *current, uint16_t index)
{
	return base + *(array_pointer(array_data, current, index));
}

static bool current_exists_child(s_radix_node *current, s_radix_node *base_node,
								 uint16_t path_pos, const uint16_t *array_data,
								 const char *key_data, const char *path,
								 s_radix_node **child)
{
	for (uint16_t i = 0; i < current->num_children; i++) {
		*child = child_pointer(base_node, array_data, current, i);
		if ((*child)->key_len >= 1) {
			char *key = key_pointer(*child, key_data);
			if (key[0] == path[path_pos]) {
				return true;
			}
		}
	}
	return false;
}

static inline void update_bitarray(s_radix_node *last, uint64_t *output)
{
	if (last != NULL) {
		bitmap_or(output, last->rids, PATH_BITARRAY_SIZE);
	}
}

static int serialized_lookup(s_radix_node *base_node, const uint16_t *array_data,
							 const char *key_data, const char *path, uint64_t *output)
{
	int ret = E_HM_OK;

	ret = memset_s(output, PATH_BITARRAY_SIZE_UL * sizeof(uint64_t),
				   0, PATH_BITARRAY_SIZE_UL * sizeof(uint64_t));
	if (ret != EOK) {
		return E_HM_INVAL;
	}

	s_radix_node *current = (s_radix_node*)base_node;

	uint16_t path_len = strlen(path) + 1;
	uint16_t path_pos = 0;

	s_radix_node *last_found_node = NULL;

	while (path_pos < path_len) {
		s_radix_node *child = NULL;
		if (!current_exists_child(current, base_node, path_pos, array_data,
								  key_data, path, &child)) {
			break;
		}
		hm_debug("[HDPE_MATCH] find child: %s (%d)\n", key_pointer(child, key_data), child->key_len);
		if (child->key_len <= path_len - path_pos && child->key_len > 0 &&
			memcmp(key_pointer(child, key_data), path + path_pos, child->key_len) == 0) {
			path_pos += child->key_len;
			current = child;
			last_found_node = child;
		} else {
			break;
		}
	}
	update_bitarray(last_found_node, output);

	return ret;
}

int hdpe_path_match(const char *path, const hdpe_pool_t *pool, uint64_t *output)
{
	if (pool == NULL) {
		hm_error("[HDPE] empty or uninitialized hdpe pool.\n");
		return E_HM_INVAL;
	}

	s_radix_node *base = pool->radix_tree_layer.radix_nodes;
	char *keys = pool->radix_tree_layer.keys;
	uint16_t *children = pool->radix_tree_layer.child_array;
	if (base == NULL || keys == NULL || children == NULL) {
		hm_debug("[HDPE] no radix matching.\n");
		return E_HM_OK;
	}

	int ret = serialized_lookup(base, children, keys, path, output);
	if (ret < 0) {
		hm_error("[HDPE] lookup failed due to invalid context/pool.\n");
		return E_HM_INVAL;
	}

	return E_HM_OK;
}

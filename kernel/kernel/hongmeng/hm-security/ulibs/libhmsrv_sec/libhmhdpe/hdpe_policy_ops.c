/*
* Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
* Description: HDPE policy common operation and check functions
* Author: Waterloo Data and Privacy Protection Technology Lab
* Create: Mon Mar 31 11:01:33 2025
*/

#include <libhmhdpe/hdpe_policy_ops.h>
#include <libhmhdpe/hdpe_graph_sanity_check.h>
#include <libhmhdpe/hdpe_radix_sanity_check.h>

static int check_hdpe_pool_string_pool_sanity(const string_pool *str_pool)
{
	for (uint16_t i = 0; i < str_pool->offsets_len; ++i) {
		uint16_t offset = str_pool->offsets[i];
		if (offset >= str_pool->ch_len) {
			hm_error("[HDPE] policy sanity check failed: STRING POOL OUT OF BOUND\n");
			return E_HM_INVAL;
		}
	}
	return E_HM_OK;
}

static int check_hdpe_pool_sanity(const hdpe_pool_t *pool)
{
	int ret = E_HM_OK;
	ret = check_hdpe_pool_string_pool_sanity(&(pool->literal_layer));
	if (ret != E_HM_OK) {
		return ret;
	}
	ret = check_hdpe_pool_radix_tree_sanity(&(pool->radix_tree_layer));
	return ret;
}


int check_hdpe_policy_sanity(const hdpe_policy_t *policy)
{
	int ret = E_HM_OK;
	ret = check_hdpe_pool_sanity(policy->pool);
	if (ret != E_HM_OK) {
		return ret;
	}

	ret = check_hdpe_graph_sanity(policy->graph, policy->pool);
	return ret;
}

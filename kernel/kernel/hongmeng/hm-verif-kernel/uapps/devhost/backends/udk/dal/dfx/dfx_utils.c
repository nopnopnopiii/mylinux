/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: udk dfx utils
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr 21 16:55:50 2025
 */

#include "dfx_internal.h"
#include <libhmsync/raw_rwlock_guard.h>

static int dfx_rbt_bucket_foreach(struct rbt_bucket *bucket,
				  dfx_htable_foreach_func f, void *args)
{
	int ret;
	struct rbt_hnode *last = NULL;

	RAW_RWLOCK_RD_GUARD(_, &bucket->rwlock);
	for (last = rbt_first(&bucket->tree); last; last = rbt_next(last)) {
		ret = f(last, args);
		if (ret < 0) {
			return ret;
		}
	}

	return 0;
}

int udk_dfx_htable_foreach(struct easy_htable *htable, dfx_htable_foreach_func f, void *args)
{
	int ret;
	unsigned int idx;

	if (htable == NULL || f == NULL) {
		return -EINVAL;
	}

	for (idx = 0U; idx < htable->ht.size; idx++) {
		ret = dfx_rbt_bucket_foreach(&htable->ht.table[idx], f, args);
		if (ret < 0) {
			return ret;
		}
	}

	return 0;
}
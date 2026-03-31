/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: slab_desc dlist
 * Author: Huawei OS Kernel Lab
 * Create: Thu May 28 10:10:10 2025
 */

#include <libmem/slab_desc_dlist.h>
#include <libhmlog/hmlog.h>

static bool g_mem_ops_registered = false;
struct mem_ops g_mem_ops = {
	.check_slab_desc_dnode_validate = NULL,
	.slab_desc_index_from_dnode = NULL,
	.slab_desc_index_to_dnode = NULL,
};

void slab_register_mem_ops(struct mem_ops *ops)
{
	if (ops == NULL || ops->check_slab_desc_dnode_validate == NULL ||
		ops->slab_desc_index_to_dnode == NULL || ops->slab_desc_index_from_dnode == NULL) {
		hm_panic("mem ops is null\n");
	}
	g_mem_ops.check_slab_desc_dnode_validate = ops->check_slab_desc_dnode_validate;
	g_mem_ops.slab_desc_index_to_dnode = ops->slab_desc_index_to_dnode;
	g_mem_ops.slab_desc_index_from_dnode = ops->slab_desc_index_from_dnode;

	g_mem_ops_registered = true;
}

void check_mem_ops_status(void)
{
	if (!g_mem_ops_registered) {
		hm_panic("mem ops is not registered\n");
	}
}

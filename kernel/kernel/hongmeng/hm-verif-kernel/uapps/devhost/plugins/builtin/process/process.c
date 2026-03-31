/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Implementation of Process-related Functions
 * Author: Huawei OS Kernel Lab
 * Create: Tue Apr 08 15:26:13 2025
 */

#include "devhost/process.h"

#include <libalgo/rbtree.h>
#include <libhmucap/ucap.h>
#include <libhmsync/raw_rwlock.h>
#include <libhmsync/raw_rwlock_guard.h>
#include <libfdtable/fdtable.h>

#include "types.h"
#include <devhost/log.h>

struct dh_poll_fdtable_rref_tree {
	struct raw_rwlock lock;
	struct rbt_tree tree;
};
struct dh_poll_fdtable_rref_node {
	struct rbt_node node;
	unsigned int cnode_idx;
	unsigned long long fdtable_rref;
};
static struct dh_poll_fdtable_rref_tree dh_fdtable_rref_tree = {
	.lock = RAW_RWLOCK_INITIALIZER(dh_fdtable_rref_tree.lock),
	.tree = RBT_ROOT,
};

DEFINE_rbt_search(dh_fdt_rref, struct dh_poll_fdtable_rref_node, node, cnode_idx);

static struct raw_mutex g_dh_fdtable_rref_tree_mutex = RAW_MUTEX_INITIALIZER;

static void dh_fdt_rref_rbt_insert(struct rbt_node *parent_node,
				   struct dh_poll_fdtable_rref_node *new_pnode)
{
	bool is_rchild = false;
	struct dh_poll_fdtable_rref_node *parent = NULL;

	if (parent_node != NULL) {
		parent = rbt_entry(parent_node, struct dh_poll_fdtable_rref_node, node);
		if (parent->cnode_idx < new_pnode->cnode_idx) {
			is_rchild = true;
		}
	}

	RAW_RWLOCK_WR_GUARD_START(_, &dh_fdtable_rref_tree.lock);
	rbt_insert(&dh_fdtable_rref_tree.tree, &new_pnode->node, parent_node, is_rchild);
	RAW_RWLOCK_WR_GUARD_END(_, &dh_fdtable_rref_tree.lock);
}

int devhost_acquire_fdtable_rref(unsigned int cnode_idx, unsigned long long *fdtable_rref)
{
	int ret;
	struct dh_poll_fdtable_rref_node *pnode = NULL;
	struct dh_poll_fdtable_rref_node *new_pnode = NULL;
	struct rbt_node *parent_node = NULL;
	rref_t fdt_rref_ret;

	if (unlikely(fdtable_rref == NULL)) {
		return E_HM_INVAL;
	}

	RAW_RWLOCK_RD_GUARD_START(_, &dh_fdtable_rref_tree.lock);
	pnode = dh_fdt_rref_rbt_search(&dh_fdtable_rref_tree.tree, cnode_idx, NULL);
	if (pnode != NULL) {
		*fdtable_rref = pnode->fdtable_rref;
		return E_HM_OK;
	}
	RAW_RWLOCK_RD_GUARD_END(_, &dh_fdtable_rref_tree.lock);

	new_pnode =  malloc(sizeof(*pnode));
	if (unlikely(new_pnode == NULL)) {
		dh_error("malloc dh_poll_fdtable_rref_node failed\n");
		return E_HM_NOMEM;
	}

	/* new acquire fdtable rref */
	ret = hm_fdtable_require_grant(cnode_idx, &fdt_rref_ret);
	if (ret != E_HM_OK) {
		free(new_pnode);
		dh_error("devhost acquire_fdtable_rref failed: %s\n", hmstrerror(ret));
		return ret;
	}
	new_pnode->cnode_idx = cnode_idx;
	new_pnode->fdtable_rref = fdt_rref_ret;
	*fdtable_rref = new_pnode->fdtable_rref;

	RAW_MUTEX_GUARD_START(_, &g_dh_fdtable_rref_tree_mutex);
	/* recheck */
	pnode = dh_fdt_rref_rbt_search(&dh_fdtable_rref_tree.tree, cnode_idx, &parent_node);
	if (pnode != NULL) {
		*fdtable_rref = pnode->fdtable_rref;
		goto recheck_find_out;
	}

	dh_fdt_rref_rbt_insert(parent_node, new_pnode);
	RAW_MUTEX_GUARD_END(_, &g_dh_fdtable_rref_tree_mutex);

	return E_HM_OK;

recheck_find_out:
	(void)hm_ucap_reject(0, new_pnode->fdtable_rref);
	free(new_pnode);
	return E_HM_OK;
}

void devhost_reject_fdtable_rref(unsigned int cnode_idx)
{
	int ret;
	struct dh_poll_fdtable_rref_node *pnode = NULL;

	/* Assume most cases are misses */
	RAW_RWLOCK_RD_GUARD_START(_, &dh_fdtable_rref_tree.lock);
	pnode = dh_fdt_rref_rbt_search(&dh_fdtable_rref_tree.tree, cnode_idx, NULL);
	if (pnode == NULL) {
		return;
	}
	RAW_RWLOCK_RD_GUARD_END(_, &dh_fdtable_rref_tree.lock);

	RAW_MUTEX_GUARD_START(_, &g_dh_fdtable_rref_tree_mutex);
	pnode = dh_fdt_rref_rbt_search(&dh_fdtable_rref_tree.tree, cnode_idx, NULL);
	if (pnode == NULL) {
		return;
	}

	RAW_RWLOCK_WR_GUARD_START(_, &dh_fdtable_rref_tree.lock);
	rbt_remove(&dh_fdtable_rref_tree.tree, &pnode->node);
	RAW_RWLOCK_WR_GUARD_END(_, &dh_fdtable_rref_tree.lock);
	RAW_MUTEX_GUARD_END(_, &g_dh_fdtable_rref_tree_mutex);

	ret = hm_ucap_reject(0, pnode->fdtable_rref);
	if (ret < E_HM_OK) {
		dh_error("hm_ucap_reject failed: %s\n", hmstrerror(ret));
	}

	free(pnode);
}

/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: timer rbtree
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr  8 20:13:51 2024
 */
#ifndef HMK_TIMER_TIMER_TIMERCTNR_RBTREE_H
#define HMK_TIMER_TIMER_TIMERCTNR_RBTREE_H

#include "timerctnr_def.h"
#include "timer.h"

#include <lib/rbtree.h>

struct hmk_timerctnr_rbtree_s {
	struct hmk_timerctnr_base_s base;

	struct rbt_tree tree;
};

#define hmk_timerctnr_rbtree_first_clspre(ctnr_rbtree, timer_class, prefix) \
	({ \
		struct rbt_node *first_node = rbt_first(&(ctnr_rbtree)->tree); \
		timer_class *ret_first_clspre = first_node == NULL ? NULL : prefix##_rbt_node_entry(first_node); \
		ret_first_clspre; \
	})

#define hmk_timerctnr_rbtree_next_clspre(timer_class, prefix, object) \
	({ \
		struct rbt_node *curr_node = prefix##_rbt_node_of(object); \
		struct rbt_node *next_node = rbt_next(curr_node); \
		timer_class *ret_next_clspre = next_node == NULL ? NULL : prefix##_rbt_node_entry(next_node); \
		ret_next_clspre; \
	})

#define hmk_timerctnr_rbtree_attach_clspre(ctnr_rbtree, timer_class, prefix, object) \
	do { \
		struct rbt_node *parent_node = NULL; \
		struct rbt_node *curr_node = (ctnr_rbtree)->tree.root; \
		bool is_rchild = false; \
		while (curr_node != NULL) { \
			timer_class *curr_timer = prefix##_rbt_node_entry(curr_node); \
			parent_node = curr_node; \
			if (prefix##_hard_expire_unit_lt((object), curr_timer)) { \
				is_rchild = false; \
				curr_node = curr_node->rbt_left; \
			} else { \
				is_rchild = true; \
				curr_node = curr_node->rbt_right; \
			} \
		} \
		rbt_insert(&(ctnr_rbtree)->tree, prefix##_rbt_node_of(object), parent_node, is_rchild); \
	} while (0)

#define hmk_timerctnr_rbtree_detach_clspre(ctnr_rbtree, timer_class, prefix, object) \
	do { \
		rbt_remove(&(ctnr_rbtree)->tree, prefix##_rbt_node_of(object)); \
	} while (0)

static inline
void hmk_timerctnr_rbtree_do_init_nolock(struct hmk_timerctnr_rbtree_s *ctnr_rbtree, enum hmk_timeunit_clockid_e clkid)
{
	ctnr_rbtree->base.clkid = clkid;
	ctnr_rbtree->tree.root = NULL;
}

static inline
struct hmk_timer_s *hmk_timerctnr_rbtree_do_first_nolock(struct hmk_timerctnr_rbtree_s *ctnr_rbtree)
{
	struct hmk_timer_s *ret = hmk_timerctnr_rbtree_first_clspre(ctnr_rbtree, struct hmk_timer_s, hmk_timer);
	return ret;
}

static inline
struct hmk_timer_s *hmk_timerctnr_rbtree_do_next_nolock(
		struct hmk_timerctnr_rbtree_s *ctnr_rbtree, struct hmk_timer_s *timer)
{
	UNUSED(ctnr_rbtree);
	struct hmk_timer_s *ret = hmk_timerctnr_rbtree_next_clspre(struct hmk_timer_s, hmk_timer, timer);
	return ret;
}

static inline
void hmk_timerctnr_rbtree_do_attach_nolock(struct hmk_timerctnr_rbtree_s *ctnr_rbtree, struct hmk_timer_s *timer)
{
	hmk_timerctnr_rbtree_attach_clspre(ctnr_rbtree, struct hmk_timer_s, hmk_timer, timer);
}

static inline
void hmk_timerctnr_rbtree_do_detach_nolock(struct hmk_timerctnr_rbtree_s *ctnr_rbtree, struct hmk_timer_s *timer)
{
	hmk_timerctnr_rbtree_detach_clspre(ctnr_rbtree, struct hmk_timer_s, hmk_timer, timer);
}

static inline
hmk_bool_t hmk_timerctnr_rbtree_is_empty_nolock(struct hmk_timerctnr_rbtree_s *ctnr_rbtree)
{
	return ctnr_rbtree->tree.root == NULL;
}

hmk_timerctnr_define(rbtree)

#endif

/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: slab_desc dlist
 * Author: Huawei OS Kernel Lab
 * Create: Thu May 28 10:10:10 2025
 */

#ifndef _ULIBS_LIBMEM_SLAB_DESC_DLIST_H_
#define _ULIBS_LIBMEM_SLAB_DESC_DLIST_H_
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <lib/dlist.h>
#include <libhmlog/hmlog.h>

#ifdef CONFIG_SLAB_DESC_DLIST
#define SLAB_DESC_INDEX_NULL (-1)
typedef struct {
	uint32_t prev_index; /* the slab_desc index of the prev slab_page in desc_range. */
	uint32_t next_index; /* the slab_desc index of the next slab_page in desc_range. */
} slab_desc_dnode_t;
#else
typedef struct dlist_node slab_desc_dnode_t;
#endif

struct mem_ops {
	void (*check_slab_desc_dnode_validate)(slab_desc_dnode_t *node);
	slab_desc_dnode_t *(*slab_desc_index_to_dnode)(uint32_t index);
	uint32_t (*slab_desc_index_from_dnode)(slab_desc_dnode_t *node);
};

#ifdef CONFIG_SLAB_DESC_DLIST
extern struct mem_ops g_mem_ops;
void slab_register_mem_ops(struct mem_ops *ops);
void check_mem_ops_status(void);

/* when the index is SLAB_DESC_INDEX_NULL, it means slab_desc_dnode_t head */
static inline bool slab_desc_is_head(uint32_t index)
{
	return (index == SLAB_DESC_INDEX_NULL);
}

static inline void slab_desc_dlist_head_init(slab_desc_dnode_t *head)
{
	head->prev_index = SLAB_DESC_INDEX_NULL;
	head->next_index = SLAB_DESC_INDEX_NULL;
}

static inline void slab_desc_dlist_node_init(slab_desc_dnode_t *node)
{
	check_mem_ops_status();
	g_mem_ops.check_slab_desc_dnode_validate(node);
	uint32_t index = g_mem_ops.slab_desc_index_from_dnode(node);
	node->prev_index = index;
	node->next_index = index;
}

/* Delete a node from slab_desc dlist
 * PRE: node points to a node in a well formed slab_desc dlist
 * POST: node has been taken out of the dlist, the remaining dlist is still well formed
 */
static inline void slab_desc_dlist_delete(slab_desc_dnode_t *head, slab_desc_dnode_t *node)
{
	check_mem_ops_status();
	slab_desc_dnode_t *tmp;
	g_mem_ops.check_slab_desc_dnode_validate(node);

	/* node's prev is head */
	if (slab_desc_is_head(node->prev_index)) {
		head->next_index = node->next_index;
	} else {
		tmp = g_mem_ops.slab_desc_index_to_dnode(node->prev_index);
		g_mem_ops.check_slab_desc_dnode_validate(tmp);
		tmp->next_index = node->next_index;
	}

	/* node's next is head */
	if (slab_desc_is_head(node->next_index)) {
		head->prev_index = node->prev_index;
	} else {
		tmp = g_mem_ops.slab_desc_index_to_dnode(node->next_index);
		g_mem_ops.check_slab_desc_dnode_validate(tmp);
		tmp->prev_index = node->prev_index;
	}
	slab_desc_dlist_node_init(node);
}

/* Insert after a given position of the slab_desc dlist
 * PRE: pos points to a node in a well formed slab_desc dlist, and pos can not be the head node or normal node.
 *	node points to a node to be inserted, and node can in the dlist.
 * POST: node has been inserted into the dlist after pos, the new dlist is well formed
 */
static inline
void __slab_desc_dlist_insert(slab_desc_dnode_t *head, slab_desc_dnode_t *pos, slab_desc_dnode_t *node)
{
	check_mem_ops_status();
	uint32_t slab_desc_index;
	slab_desc_dnode_t *tmp;
	g_mem_ops.check_slab_desc_dnode_validate(node);
	slab_desc_index = g_mem_ops.slab_desc_index_from_dnode(node);

	if (slab_desc_is_head(pos->next_index)) {
		head->prev_index = slab_desc_index;
	} else {
		tmp = g_mem_ops.slab_desc_index_to_dnode(pos->next_index);
		g_mem_ops.check_slab_desc_dnode_validate(tmp);
		tmp->prev_index = slab_desc_index;
	}

	if (pos == head) {
		/* If pos is head, the prev_index of node is set 0. */
		node->prev_index = SLAB_DESC_INDEX_NULL;
	} else {
		node->prev_index = g_mem_ops.slab_desc_index_from_dnode(pos);
	}

	node->next_index = pos->next_index;
	pos->next_index = slab_desc_index;
}

/* Insert a new node at head of a slab_desc dlist
 * PRE: head points to the head node of a well formed slab_desc dlist.
 *	node points to a node to be inserted, and node can in the dlist.
 * POST: the new node has been inserted to the head of the slab_desc dlist, the new dlist is well formed
 */
static inline void slab_desc_dlist_insert_head(slab_desc_dnode_t *head, slab_desc_dnode_t *node)
{
	__slab_desc_dlist_insert(head, head, node);
}

/* Check if the slab_desc dlist is empty
 * PRE: head points to the head node of a well formed slab_desc dlist
 * POST: return true if the dlist is empty, return false if it is not
 */
static inline bool slab_desc_dlist_empty(slab_desc_dnode_t *head)
{
	return slab_desc_is_head(head->next_index) ? true : false;
}

/* get the address of the containing struct */
#define slab_desc_dlist_entry(ptr, type, member) \
	container_of(ptr, type, member)

/* dlist_first_entry, ptr is dlist pointer */
#define slab_desc_dlist_first_entry(ptr, type, member) ({ \
	check_mem_ops_status(); \
	type *__desc; \
	if (slab_desc_is_head((ptr)->next_index)) { \
		__desc = NULL; \
	} else { \
		__desc = slab_desc_dlist_entry(g_mem_ops.slab_desc_index_to_dnode((ptr)->next_index), type, member); \
	} \
	__desc; \
})

/* dlist_first_entry, ptr is dlist pointer */
#define slab_desc_dlist_last_entry(ptr, type, member) ({ \
	check_mem_ops_status(); \
	type *__desc; \
	if (slab_desc_is_head((ptr)->prev_index)) { \
		__desc = NULL; \
	} else { \
		__desc = slab_desc_dlist_entry(g_mem_ops.slab_desc_index_to_dnode((ptr)->prev_index), type, member); \
	} \
	__desc; \
})

/* get the address of the next containing struct on the dlist, pos is containing struct pointer */
#define slab_desc_dlist_next_entry(pos, type, member) ({ \
	type *_desc; \
	if ((pos) == NULL) { \
		_desc = NULL; \
	} else { \
		_desc = slab_desc_dlist_first_entry(&(pos)->member, type, member); \
	} \
	_desc; \
})

#define slab_desc_dlist_for_each_entry(pos, head, type, member) 	\
	for ((pos) = slab_desc_dlist_first_entry(head, type, member);	\
	     ((pos) != NULL); \
	     (pos) = slab_desc_dlist_next_entry(pos, type, member))

#define slab_desc_dlist_for_each_entry_safe(pos, n, head, type, member) 	\
	for ((pos) = slab_desc_dlist_first_entry(head, type, member),	\
	     (n) = slab_desc_dlist_next_entry(pos, type, member);	\
	     ((pos) != NULL); \
	     (pos) = (n), (n) = slab_desc_dlist_next_entry(n, type, member))

#define slab_desc_dlist_del_entry(head, node, type, member) \
	slab_desc_dlist_delete(head, &(node)->member)


/* ptr is dnode pointer, get next or previous dnode pointer */
#define slab_desc_dnode_next(ptr) \
	slab_desc_dlist_first_entry(ptr, struct slab_desc, node)
#define slab_desc_dnode_prev(ptr) \
	slab_desc_dlist_last_entry(ptr, struct slab_desc, node)

#else
#define slab_desc_dlist_head_init	dlist_init
#define slab_desc_dlist_node_init	dlist_init
#define slab_desc_dlist_insert_head	dlist_insert_head
#define slab_desc_dlist_empty	dlist_empty
#define slab_desc_dlist_del_entry(head, node, type, member)	dlist_del_entry(node, type, member)
#define slab_desc_dlist_first_entry	dlist_first_entry
#define slab_desc_dlist_for_each_entry	dlist_for_each_entry
#define slab_desc_dlist_for_each_entry_safe	dlist_for_each_entry_safe
#define slab_desc_dnode_next(ptr)	((ptr)->next)
#define slab_desc_dnode_prev(ptr)	((ptr)->prev)

static inline void slab_register_mem_ops(struct mem_ops *ops)
{
	UNUSED(ops);
}
#endif

#endif /* _ULIBS_LIBMEM_SLAB_DESC_DLIST_H_ */

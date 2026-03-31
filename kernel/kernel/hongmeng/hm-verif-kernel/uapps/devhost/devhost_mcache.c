/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Devhost mcache Support
 * Author: Huawei OS Kernel Lab
 * Create: Tue May 13 20:39:12 2025
 */
#include <limits.h>
#include <libhmsync/raw_rwlock.h>
#include <devhost/log.h>
#include <devhost/mcache.h>

#include "devhost.h"

static struct dlist_node g_dh_mcache_list = DLIST_HEAD_INIT(g_dh_mcache_list);
STATIC_DEFINE_RAW_RWLOCK(g_dh_mcache_rwlock);

struct dh_mcache *dh_mcache_creat(const char *name, size_t obj_size)
{
	struct dh_mcache *mcache = NULL;

	if (name == NULL) {
		dh_error("mcache input name is invalid\n");
		return NULL;
	}

	mcache = (struct dh_mcache *)calloc(1, sizeof(struct dh_mcache));
	if (mcache == NULL) {
		dh_error("failed to create mcache-%s\n", name);
		return NULL;
	}

	mcache->name = strdup(name);
	if (mcache->name == NULL) {
		free(mcache);
		return NULL;
	}
	if (obj_size == 0) {
		raw_atomic_ullong_set_relaxed(&mcache->obj_num, ULLONG_MAX);
	}
	raw_atomic_ullong_set_relaxed(&mcache->obj_size, obj_size);

	(void)raw_rwlock_wrlock(&g_dh_mcache_rwlock);
	dlist_insert_head(&g_dh_mcache_list, &mcache->dnode);
	(void)raw_rwlock_unlock(&g_dh_mcache_rwlock);
	return mcache;
}

void *dh_mcache_alloc(struct dh_mcache *mcache, size_t len)
{
	void *ptr = malloc(len);
	if (ptr != NULL && mcache != NULL) {
		raw_atomic_ullong_inc_relaxed(&mcache->obj_num);
	}
	return ptr;
}

void dh_mcache_free(struct dh_mcache *mcache, void *ptr)
{
	free(ptr);
	if (mcache != NULL) {
		raw_atomic_ullong_dec_relaxed(&mcache->obj_num);
	}
}

void *dh_mcache_alloc_ext(struct dh_mcache *mcache, size_t len)
{
	void *ptr = malloc(len);
	if (ptr != NULL && mcache != NULL) {
		raw_atomic_ullong_add_relaxed(&mcache->obj_size, len);
	}
	return ptr;
}

void dh_mcache_free_ext(struct dh_mcache *mcache, void *ptr, size_t len)
{
	free(ptr);
	if (mcache != NULL) {
		raw_atomic_ullong_sub_relaxed(&mcache->obj_size, len);
	}
}

void *dh_mcache_calloc(struct dh_mcache *mcache, size_t nitems, size_t len)
{
	void *ptr = calloc(nitems, len);
	if (ptr != NULL && mcache != NULL) {
		raw_atomic_ullong_add_relaxed(&mcache->obj_num, nitems);
	}
	return ptr;
}

void dh_mcache_cfree(struct dh_mcache *mcache, void *ptr, size_t nitems)
{
	free(ptr);
	if (mcache != NULL) {
		raw_atomic_ullong_sub_relaxed(&mcache->obj_num, nitems);
	}
}

int dh_mcache_dump_info(char *buf, unsigned long buf_size,
			unsigned long *r_size_out)
{
	int ret;
	struct dh_mcache *mcache = NULL;
	struct dh_mcache *mcache_next = NULL;
	unsigned long long obj_num, obj_size, total_mem_size;

	ret = sprintf_s(buf + *r_size_out, buf_size - *r_size_out,
		"# name               <obj_num>  <obj_size>  <total_mem_size>\n");
	if (ret < 0) {
		dh_error("devhost mcache dump head info failed\n");
		return ret;
	}
	*r_size_out += ret;

	(void)raw_rwlock_rdlock(&g_dh_mcache_rwlock);
	dlist_for_each_entry_safe(mcache, mcache_next, &g_dh_mcache_list, struct dh_mcache, dnode) {
		obj_num = raw_atomic_ullong_read_relaxed(&mcache->obj_num);
		obj_size = raw_atomic_ullong_read_relaxed(&mcache->obj_size);
		if (obj_num == ULLONG_MAX) {
			total_mem_size = obj_size;
			obj_num = 0;
			obj_size = 0;
		} else {
			total_mem_size = obj_num * obj_size;
		}

		ret = sprintf_s(buf + *r_size_out, buf_size - *r_size_out,
			"%-24s %-10llu %-10llu %-10llu\n",
			mcache->name, obj_num, obj_size, total_mem_size);
		if (ret < 0) {
			(void)raw_rwlock_unlock(&g_dh_mcache_rwlock);
			dh_error("devhost mcache dump mcache-%s info failed\n", mcache->name);
			return ret;
		}
		*r_size_out += ret;
	}
	(void)raw_rwlock_unlock(&g_dh_mcache_rwlock);
	return ret;
}

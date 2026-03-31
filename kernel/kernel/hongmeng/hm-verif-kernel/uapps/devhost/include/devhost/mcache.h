/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Support mcache for devhost
 * Author: Huawei OS Kernel Lab
 * Create: Tue May 13 20:39:12 2025
 */

#ifndef __DEVHOST_MCACHE_H__
#define __DEVHOST_MCACHE_H__

#include <malloc.h>

#ifndef CONFIG_DEVHOST_MCACHE
#define DEFINE_DH_MCACHE_MALLOC(name, obj_size)					\
static void *mcache_##name##_malloc(size_t len)					\
{										\
	return malloc(len);							\
}										\
static void mcache_##name##_free(void *ptr)					\
{										\
	free(ptr);								\
}										\

#define DEFINE_DH_MCACHE_MALLOC_EXT(name)					\
static void *mcache_##name##_malloc(size_t len)					\
{										\
	return malloc(len);							\
}										\
static void mcache_##name##_free(void *ptr, size_t len)				\
{										\
	UNUSED(len);								\
	free(ptr);								\
}										\

#define DEFINE_DH_MCACHE_CALLOC(name, obj_size)					\
static void *mcache_##name##_calloc(size_t nitems, size_t len)			\
{										\
	return calloc(nitems, len);						\
}										\
static void mcache_##name##_free(void *ptr, size_t nitems)			\
{										\
	UNUSED(nitems);								\
	free(ptr);								\
}										\

#else
#include <lib/dlist.h>
#include <hongmeng/panic.h>
#include <libhmsync/atomic.h>
#include <libhmsync/raw_mutex.h>

struct dh_mcache {
	char *name;
	struct dlist_node dnode;
	raw_atomic_ullong_t obj_size;
	raw_atomic_ullong_t obj_num;
};

struct dh_mcache *dh_mcache_creat(const char *name, size_t obj_size);

void *dh_mcache_alloc(struct dh_mcache *mcache, size_t len);
void dh_mcache_free(struct dh_mcache *mcache, void *ptr);

void *dh_mcache_alloc_ext(struct dh_mcache *mcache, size_t len);
void dh_mcache_free_ext(struct dh_mcache *mcache, void *ptr, size_t len);

void *dh_mcache_calloc(struct dh_mcache *mcache, size_t nitems, size_t len);
void dh_mcache_cfree(struct dh_mcache *mcache, void *ptr, size_t nitems);

int dh_mcache_dump_info(char *buf, unsigned long buf_size, unsigned long *r_size_out);

#define MAX_RETRY_TIMES 10U

typedef void *(*mcache_alloc_ops)(size_t len);
typedef void *(*mcache_calloc_ops)(size_t nitems, size_t len);

#define DEFINE_DH_MALLOC_BASE_INFO(name)					\
static void *name##_alloc_no_mcache(size_t len);				\
static struct dh_mcache *g_##name##_mcache = NULL;				\
static mcache_alloc_ops g_##name##_alloc = name##_alloc_no_mcache;		\
static void *name##_alloc_mcache(size_t len);					\

#define DEFINE_DH_CALLOC_BASE_INFO(name)					\
static void *name##_alloc_no_mcache(size_t nitems, size_t len);			\
static struct dh_mcache *g_##name##_mcache = NULL;				\
static mcache_calloc_ops g_##name##_alloc = name##_alloc_no_mcache;		\
static void *name##_alloc_mcache(size_t nitems, size_t len);			\

#define DEFINE_DH_MCACHE_INIT(name, obj_size)					\
static struct raw_mutex g_##name##_mcache_lock = RAW_MUTEX_INITIALIZER;		\
static void name##_mcache_init(void)						\
{										\
	size_t retry = 0;							\
	raw_mutex_lock(&g_##name##_mcache_lock);				\
	while ((g_##name##_mcache == NULL) && (retry < MAX_RETRY_TIMES)) {	\
		g_##name##_mcache = dh_mcache_creat(#name, obj_size);		\
		if (g_##name##_mcache != NULL) {				\
			g_##name##_alloc = name##_alloc_mcache;			\
			break;							\
		}								\
		retry++;							\
	}									\
	raw_mutex_unlock(&g_##name##_mcache_lock);				\
}										\

#define DEFINE_DH_MCACHE_MALLOC(name, obj_size)					\
DEFINE_DH_MALLOC_BASE_INFO(name)						\
DEFINE_DH_MCACHE_INIT(name, obj_size)						\
static void *name##_alloc_no_mcache(size_t len)					\
{										\
	name##_mcache_init();							\
	return dh_mcache_alloc(g_##name##_mcache, len);				\
}										\
static void *name##_alloc_mcache(size_t len)					\
{										\
	return dh_mcache_alloc(g_##name##_mcache, len);				\
}										\
static void *mcache_##name##_malloc(size_t len)					\
{										\
	return g_##name##_alloc(len);						\
}										\
static void mcache_##name##_free(void *ptr)					\
{										\
	dh_mcache_free(g_##name##_mcache, ptr);					\
}										\

#define DEFINE_DH_MCACHE_MALLOC_EXT(name)					\
DEFINE_DH_MALLOC_BASE_INFO(name)						\
DEFINE_DH_MCACHE_INIT(name, 0)							\
static void *name##_alloc_no_mcache(size_t len)					\
{										\
	name##_mcache_init();							\
	return dh_mcache_alloc_ext(g_##name##_mcache, len);			\
}										\
static void *name##_alloc_mcache(size_t len)					\
{										\
	return dh_mcache_alloc_ext(g_##name##_mcache, len);			\
}										\
static void *mcache_##name##_malloc(size_t len)					\
{										\
	return g_##name##_alloc(len);						\
}										\
static void mcache_##name##_free(void *ptr, size_t len)				\
{										\
	dh_mcache_free_ext(g_##name##_mcache, ptr, len);			\
}										\

#define DEFINE_DH_MCACHE_CALLOC(name, obj_size)					\
DEFINE_DH_CALLOC_BASE_INFO(name)						\
DEFINE_DH_MCACHE_INIT(name, obj_size)						\
static void *name##_alloc_no_mcache(size_t nitems, size_t len)			\
{										\
	name##_mcache_init();							\
	return dh_mcache_calloc(g_##name##_mcache, nitems, len);		\
}										\
static void *name##_alloc_mcache(size_t nitems, size_t len)			\
{										\
	return dh_mcache_calloc(g_##name##_mcache, nitems, len);		\
}										\
static void *mcache_##name##_calloc(size_t nitems, size_t len)			\
{										\
	return g_##name##_alloc(nitems, len);					\
}										\
static void mcache_##name##_free(void *ptr, size_t nitems)			\
{										\
	dh_mcache_cfree(g_##name##_mcache, ptr, nitems);			\
}										\

#endif
#endif /* __DEVHOST_MCACHE_H__ */

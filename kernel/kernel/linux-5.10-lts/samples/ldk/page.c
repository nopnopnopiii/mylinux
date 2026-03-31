// SPDX-License-Identifier: GPL-2.0
#include <linux/gfp.h>
#include <linux/page_ref.h>
#include <linux/mm.h>
#include <linux/page-flags.h>
#include <linux/slab.h>

void *dh_backend_alloc_page(unsigned int order)
{
	return (void *)__get_free_pages(GFP_ATOMIC | __GFP_NOWARN | __GFP_ZERO, order);
}

struct kmem_cache *dh_backend_kmem_cache_create(const char *name, unsigned int size)
{
	return kmem_cache_create(name, size, 0, 0, NULL);
}

void dh_backend_kmem_cache_destroy(struct kmem_cache *k)
{
	kmem_cache_destroy(k);
}

void *dh_backend_kmem_cache_alloc(struct kmem_cache *k, bool atomic, bool need_zero)
{
	gfp_t flags = GFP_KERNEL;

	if (atomic) {
		flags = GFP_ATOMIC;
	}
	if (need_zero) {
		flags |= __GFP_ZERO;
	}

	return kmem_cache_alloc(k, flags);
}

void dh_backend_kmem_cache_free(struct kmem_cache *k, void *obj)
{
	kmem_cache_free(k, obj);
}

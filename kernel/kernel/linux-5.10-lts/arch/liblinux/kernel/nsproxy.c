// SPDX-License-Identifier: GPL-2.0-only
#include <linux/slab.h>
#include <linux/nsproxy.h>
#include <linux/highmem.h>

static struct kmem_cache *nsproxy_cachep;

int __init nsproxy_cache_init(void)
{
	nsproxy_cachep = KMEM_CACHE(nsproxy, SLAB_PANIC|SLAB_ACCOUNT);
	return 0;
}

struct nsproxy *alloc_nsproxy(void)
{
	struct nsproxy *nsproxy;

	nsproxy = kmem_cache_alloc(nsproxy_cachep, GFP_KERNEL);
	if (nsproxy)
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 6, 0)
		refcount_set(&nsproxy->count, 1);
#else
		atomic_set(&nsproxy->count, 1);
#endif
	return nsproxy;
}

void free_nsproxy(struct nsproxy *ns)
{
	if (!is_kmap_addr(ns)) {
		pr_warn("free nsproxy not int slab\n");
		return;
	}
	kmem_cache_free(nsproxy_cachep, ns);
}

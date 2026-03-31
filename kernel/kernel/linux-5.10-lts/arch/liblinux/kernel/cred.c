// SPDX-License-Identifier: GPL-2.0-only
#include <linux/cred.h>
#include <linux/slab.h>
#ifdef CONFIG_KEYS
#include <linux/keyctl.h>
#endif

#include <securec.h>
#include <trace/hooks/liblinux.h>

static struct kmem_cache *process_node_jar;

struct rb_process_node {
	struct cred cred;
	union {
		struct rb_node rb_node;
		struct list_head list;
	};
	unsigned int cnode_idx;
};
static struct rb_root cnode_rbroot = RB_ROOT;
static LIST_HEAD(cnode_list);
static DEFINE_SPINLOCK(cnode_lock);

#define EMERGENCY_POOL_SIZE CONFIG_LIBLINUX_EMERGENCY_POOL_SIZE
static struct rb_process_node pnode_emergency_pool[EMERGENCY_POOL_SIZE];

static inline void __init_process_node(struct rb_process_node *cnode_node, unsigned int cnode_idx)
{
	cnode_node->cnode_idx = cnode_idx;
	(void)memcpy_s(&cnode_node->cred, sizeof(struct cred), &init_cred, sizeof(struct cred));
	cnode_node->cred.non_rcu = 0;
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 6, 0)
	atomic_long_set(&cnode_node->cred.usage, 1);
#else
	atomic_set(&cnode_node->cred.usage, 1);
#endif
}

/*
 * This function must called in cnode_lock.
 * Search in rbtree first to ensure cnode_idx is not allocated.
 * Insert the cnode_idx to rbtree immediately after emergency_alloc.
 */
static inline struct rb_process_node *emergency_alloc_process_node(unsigned int cnode_idx)
{
	unsigned int i, pos;
	struct rb_process_node *cnode_node = NULL;

	for (i = 0; i < EMERGENCY_POOL_SIZE; i++) {
		pos = (cnode_idx + i) % EMERGENCY_POOL_SIZE;

		cnode_node = &pnode_emergency_pool[pos];
		if (cnode_node->cnode_idx == 0) {
			__init_process_node(cnode_node, cnode_idx);
			return cnode_node;
		}
	}

	return NULL;
}

/* This function may concurrent with emergency_alloc */
static inline void emergency_free_process_node(struct rb_process_node *cnode_node)
{
	cnode_node->cnode_idx = 0;
}

static inline struct rb_process_node *rb_simple_cnode_find(unsigned int cnode_idx)
{
	struct rb_node *p = cnode_rbroot.rb_node;
	struct rb_process_node *entry = NULL;

	while (p) {
		entry = rb_entry(p, struct rb_process_node, rb_node);

		if (cnode_idx < entry->cnode_idx)
			p = p->rb_left;
		else if (cnode_idx > entry->cnode_idx)
			p = p->rb_right;
		else
			return entry;
	}

	return NULL;
}

static inline struct rb_process_node *rb_simple_cnode_get(unsigned int cnode_idx)
{
	struct rb_node **p = &cnode_rbroot.rb_node;
	struct rb_node *parent = NULL;
	struct rb_process_node *entry = NULL;

	while (*p) {
		parent = *p;
		entry = rb_entry(parent, struct rb_process_node, rb_node);

		if (cnode_idx < entry->cnode_idx)
			p = &(*p)->rb_left;
		else if (cnode_idx > entry->cnode_idx)
			p = &(*p)->rb_right;
		else
			return entry;
	}

	entry = emergency_alloc_process_node(cnode_idx);
	if (entry != NULL) {
		rb_link_node(&entry->rb_node, parent, p);
		rb_insert_color(&entry->rb_node, &cnode_rbroot);
	}

	return entry;
}

static inline void rb_simple_cnode_insert(unsigned int cnode_idx,
					  struct rb_process_node *cnode_node)
{
	struct rb_node **p = &cnode_rbroot.rb_node;
	struct rb_node *parent = NULL;
	struct rb_process_node *entry = NULL;

	while (*p) {
		parent = *p;
		entry = rb_entry(parent, struct rb_process_node, rb_node);

		if (cnode_idx < entry->cnode_idx)
			p = &(*p)->rb_left;
		else if (cnode_idx > entry->cnode_idx)
			p = &(*p)->rb_right;
		else {
			rb_replace_node(&entry->rb_node, &cnode_node->rb_node, &cnode_rbroot);
			list_add_tail(&entry->list, &cnode_list);
			return;
		}
	}

	rb_link_node(&cnode_node->rb_node, parent, p);
	rb_insert_color(&cnode_node->rb_node, &cnode_rbroot);
}

void __init_current_process_info(struct task_struct *p, unsigned int cnode_idx)
{
	struct rb_process_node *ret = NULL;

	spin_lock(&cnode_lock);
	ret = rb_simple_cnode_get(cnode_idx);
	spin_unlock(&cnode_lock);
	BUG_ON(ret == NULL);

	rcu_assign_pointer(p->cred, &ret->cred);
}

int liblinux_alloc_cnode_cred(unsigned int cnode_idx)
{
	struct rb_process_node *cnode_node = NULL;
	struct rb_process_node *ret = NULL;

	cnode_node = kmem_cache_zalloc(process_node_jar, GFP_KERNEL);
	if (cnode_node == NULL) {
		return -ENOMEM;
	}

	__init_process_node(cnode_node, cnode_idx);
	spin_lock(&cnode_lock);
	rb_simple_cnode_insert(cnode_idx, cnode_node);
	spin_unlock(&cnode_lock);
	return 0;
}

int liblinux_remove_cnode_cred(unsigned int cnode_idx)
{
	struct rb_process_node *pos, *n;
	struct rb_process_node *cnode_node = NULL;

	spin_lock(&cnode_lock);
	list_for_each_entry_safe(pos, n, &cnode_list, list) {
		if (pos->cnode_idx == cnode_idx) {
			list_del(&pos->list);
			cnode_node = pos;
			break;
		}
	}
	if (cnode_node == NULL) {
		cnode_node = rb_simple_cnode_find(cnode_idx);
		if (cnode_node == NULL) {
			spin_unlock(&cnode_lock);
			pr_err("find cnode idx: %u failed\n", cnode_idx);
			return -EINVAL;
		}
		rb_erase(&cnode_node->rb_node, &cnode_rbroot);
		RB_CLEAR_NODE(&cnode_node->rb_node);
	}
	spin_unlock(&cnode_lock);

	put_cred(&cnode_node->cred);
	return 0;
}

#ifdef CONFIG_KEYS
static int __init cred_session_keyring_init(void)
{
	struct key *liblinux_session_keyring = NULL;

	liblinux_session_keyring = (struct key *)keyring_alloc(
					"uid.liblinux", GLOBAL_ROOT_UID, GLOBAL_ROOT_GID,
					&init_cred, (KEY_POS_ALL & ~KEY_POS_SETATTR) | KEY_USR_ALL,
					KEY_ALLOC_UID_KEYRING | KEY_ALLOC_IN_QUOTA, NULL, NULL);
	if (IS_ERR(liblinux_session_keyring)) {
		pr_err("alloc keyring failed: %ld\n", PTR_ERR(liblinux_session_keyring));
		return PTR_ERR(liblinux_session_keyring);
	}
	init_cred.session_keyring = liblinux_session_keyring;
	init_cred.jit_keyring = KEY_REQKEY_DEFL_SESSION_KEYRING;

	(void)get_cred(&init_cred);

	return 0;
}
core_initcall(cred_session_keyring_init);
#endif

static void hook_put_cred_rcu(void *__data, struct cred *cred)
{
	struct rb_process_node *cnode_node = container_of(cred, struct rb_process_node, cred);

	if (cnode_node >= pnode_emergency_pool &&
	    cnode_node < (pnode_emergency_pool + ARRAY_SIZE(pnode_emergency_pool))) {
		spin_lock(&cnode_lock);
		emergency_free_process_node(cnode_node);
		spin_unlock(&cnode_lock);
		return;
	}

	kmem_cache_free(process_node_jar, cnode_node);
}
INIT_VENDOR_HOOK(ldk_rvh_put_cred_rcu, hook_put_cred_rcu);

static void hook_cred_init(void *__data, int unuse)
{
	/* allocate a slab in which we can store credentials */
	process_node_jar = kmem_cache_create("process_node_jar", sizeof(struct rb_process_node), 0,
			SLAB_HWCACHE_ALIGN|SLAB_PANIC|SLAB_ACCOUNT, NULL);
}
INIT_VENDOR_HOOK(ldk_rvh_cred_init, hook_cred_init);

static void hook_cred_alloc(void *__data, struct cred **cred, gfp_t flags)
{
	struct rb_process_node *cnode_node= kmem_cache_zalloc(process_node_jar, flags);
	if (cnode_node == NULL) {
		pr_err("alloc cnode cache failed\n");
		*cred = NULL;
		return;
	}

	*cred = &(cnode_node->cred);
}
INIT_VENDOR_HOOK(ldk_rvh_cred_alloc, hook_cred_alloc);

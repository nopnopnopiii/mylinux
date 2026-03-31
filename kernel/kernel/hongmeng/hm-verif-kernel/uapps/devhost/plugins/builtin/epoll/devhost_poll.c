/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description: Device ppoll support
 * Author: Huawei OS Kernel Lab
 * Create: Tue Mar 21 16:03:29 2023
 */
#include "devhost_poll.h"
#include <devhost/poll.h>

#include <libhwsecurec/securec.h>
#include <libhmsrv_sys/hm_select_common.h>
#include <libhmsrv_sys/hm_ctrlmem_syscalls_layer.h>
#include <libsysif/devmgr/types.h>
#include <libsysif/sysmgr/api.h>

#include "types.h"
#include <devhost/log.h>
#include <devhost/file.h>
#include <devhost/plugin.h>
#include <devhost/process.h>
#include <devhost/mcache.h>
#include "devhost_backend.h"

DEFINE_DH_MCACHE_MALLOC(poll_node, sizeof(struct devhost_poll_node))
static struct kmem_cache *g_backend_kmem_cache = NULL;
static bool g_backend_init = false;

static struct devhost_poll_node *__alloc_node(void)
{
	struct devhost_poll_node *ret = NULL;
	if (likely(g_backend_kmem_cache != NULL)) {
		ret = (struct devhost_poll_node *)devhost_backend_kmem_cache_alloc(g_backend_kmem_cache, false, false);
	} else {
		ret = (struct devhost_poll_node *)mcache_poll_node_malloc(sizeof(struct devhost_poll_node));
	}
	return ret;
}

static void __free_node(struct devhost_poll_node *node)
{
	if (likely(g_backend_kmem_cache != NULL)) {
		devhost_backend_kmem_cache_free(g_backend_kmem_cache, node);
	} else {
		mcache_poll_node_free(node);
	}
}

#define POLL_RECHECK   0x800
static int __devhost_recheck_revents(struct devhost_poll_target_info *t, unsigned int *revents)
{
	int ret;
	struct device_info *devinfo = NULL;
	struct filp_node *fnode = NULL;
	unsigned int __revents = 0;

	fnode = t->fnode;
	if (fnode == NULL || fnode->devinfo == NULL) {
		dh_debug("invalid fnode params\n");
		return -hmerrno2posix(E_HM_INVAL);
	}

	devinfo = fnode->devinfo;
	if (device_flag_test(devinfo->p->flags, DEVICE_SAFEPOLL)) {
		/* the driver poll function of this device must be safe in the atomic context */
		ret = devinfo->p->ex_fops->poll(fnode->filp, NULL, &__revents);
		if (ret < 0) {
			dh_debug("recheck dev %s poll failed, ret=%d\n", devinfo->devname, ret);
			return ret;
		}
		/* if the value of *revents is 0, it indicates that the recheck finds
		 * that no waiting event occurs.
		 */
		*revents = __revents & t->poll_args.events;
	} else {
		*revents = POLL_RECHECK;
	}

	return 0;
}

static int __devhost_poll_wakeup(void *target, unsigned int revents)
{
	int ret;
	unsigned int __revents = revents;
	struct devhost_poll_target_info *t = NULL;

	if (target == NULL) {
		dh_warn("invalid params\n");
		return -hmerrno2posix(E_HM_INVAL);
	}

	t = (struct devhost_poll_target_info *)target;

	/* maybe need to recheck the device events */
	if ((__revents = (__revents & t->poll_args.events)) == 0) {
		ret = __devhost_recheck_revents(t, &__revents);
		if (ret < 0 || __revents == 0) {
			return ret;
		}
	}

	ret = syscap_FDTableWakeupPoll(t->poll_args.fdtable_rref,
				       t->poll_args.tcb_key,
				       t->poll_args.fd,
				       t->poll_args.idx,
				       (short)__revents);
	if (ret == E_HM_CNODE_LOOKUP_R || ret == E_HM_NOENT) {
		/* ok, that means micro kernel is not interested to this fd any more.
		 * and this node will be removed soon in devhost_release_pwq.
		 */
		ret = E_HM_OK;
	}

	return -hmerrno2posix(ret);
}

static int __init_poll_node(struct devhost_poll_node **node,
			    struct devhost_poll_info *pinfo,
			    struct devhost_poll_target_info *tinfo)
{
	int ret;
	struct devhost_poll_node *pnode  = NULL;
	struct devhost_poll_target_info *target = NULL;
	unsigned long long fdtable_rref = 0ULL;

	/*
	 * devhost poll use backend kmem_cache for memory allocation,
	 * poll_node should not be allocated before backend init done
	 */
	if (unlikely(!g_backend_init)) {
		dh_error("devhost poll: backend init not done yet\n");
		return E_HM_NOMEM;
	}

	ret = devhost_acquire_fdtable_rref(tinfo->cnode_idx, &fdtable_rref);
	if (ret != E_HM_OK) {
		return ret;
	}

	pnode = __alloc_node();
	if (pnode == NULL) {
		dh_error("malloc poll node failed\n");
		return E_HM_NOMEM;
	}

	target = &pnode->target;
	dlist_init(&pnode->node);
	devhost_init_pwq_info(&pnode->pwq_info, NULL, NULL);
	ret = memcpy_s(target, sizeof(*target), tinfo, sizeof(*tinfo));
	BUG_ON(ret != 0, "ret=%d\n", ret);
	target->poll_args.fdtable_rref = fdtable_rref;

	pinfo->pwq_info = &pnode->pwq_info;
	pinfo->target = target;
	pinfo->wakeup = __devhost_poll_wakeup;
	*node = pnode;
	return E_HM_OK;
}

/* The caller ensures that the input parameters are valid.  */
static void __free_poll_node(struct devhost_poll_node *node)
{
	devhost_release_pwq(&node->pwq_info);
	__free_node(node);
}

/* The caller ensures that the input parameters are valid.  */
int devhost_poll_add(struct filp_node *fnode,
		     struct devhost_poll_target_info *tinfo,
		     int need_add,
		     unsigned int *revents)
{
	int ret = E_HM_OK;
	struct devhost_poll_node *pnode = NULL;
	struct device_info *devinfo = fnode->devinfo;
	struct devhost_poll_info pinfo = {0};
	struct dlist_node *head = NULL;

	if ((devinfo == NULL) || (devinfo->p == NULL)) {
		dh_error("devinfo is invalid\n");
		return E_HM_INVAL;
	}

	*revents = 0;

	if (need_add == 0) {
		ret = devinfo->p->ex_fops->poll(fnode->filp, NULL, revents);
		*revents = *revents & tinfo->poll_args.events;
		return posix2hmerrno(-ret);
	}

	ret = __init_poll_node(&pnode, &pinfo, tinfo);
	if (ret != E_HM_OK) {
		return ret;
	}

	ret = devinfo->p->ex_fops->poll(fnode->filp, &pinfo, revents);
	if ((*revents != 0) && ((*revents = *revents & tinfo->poll_args.events) != 0)) {
		__free_poll_node(pnode);
		return E_HM_OK;
	} else if (ret < 0) {
		__free_poll_node(pnode);
		return posix2hmerrno(-ret);
	}

	head = wait_head_of_filp(fnode);
	filp_poll_list_lock(fnode);
	dlist_insert_tail(head, &pnode->node);
	filp_poll_list_unlock(fnode);

	return ret;
}

/* key: tcb_cref */
void devhost_poll_remove(struct filp_node *fnode,
			 unsigned long long tcb_key)
{
	struct devhost_poll_node *pos = NULL;
	struct devhost_poll_node *next = NULL;
	struct dlist_node *head = wait_head_of_filp(fnode);
	DLIST_HEAD(temp_list);

	filp_poll_list_lock(fnode);
	dlist_for_each_entry_safe(pos, next, head, struct devhost_poll_node, node) {
		struct devhost_poll_target_info *target = &pos->target;
		if (target->poll_args.tcb_key == tcb_key) {
			dlist_delete(&pos->node);
			dlist_insert_tail(&temp_list, &pos->node);
		}
	}
	filp_poll_list_unlock(fnode);

	dlist_for_each_entry_safe(pos, next, &temp_list,
				  struct devhost_poll_node, node) {
		dlist_delete(&pos->node);
		__free_poll_node(pos);
	}
}

/* filp to be destroyed */
PUBLIC_SYMBOL
void devhost_poll_close(struct filp_node *fnode)
{
	struct devhost_poll_node *pos = NULL;
	struct devhost_poll_node *next = NULL;
	struct dlist_node *head = wait_head_of_filp(fnode);

	filp_poll_list_lock(fnode);
	dlist_for_each_entry_safe(pos, next, head, struct devhost_poll_node, node) {
		dlist_delete(&pos->node);
		__free_poll_node(pos);
	}
	filp_poll_list_unlock(fnode);
}

PUBLIC_SYMBOL
void devhost_sync_revents_to_hmkobj_trad(struct filp_node *fnode, unsigned int revents)
{
	if (fnode != NULL && fnode->hmkobj != NULL) {
		(void)sysctrlmem_kobjctnr_sync_polllist_revents(fnode->hmkobj, revents);
	}
}

PUBLIC_SYMBOL
void devhost_append_revents_to_hmkobj_trad(struct filp_node *fnode, unsigned int revents)
{
	if (fnode != NULL && fnode->hmkobj != NULL) {
		(void)sysctrlmem_kobjctnr_append_polllist_revents(fnode->hmkobj, revents);
	}
}

PUBLIC_SYMBOL
void devhost_sync_revents_to_hmkobj(struct hmkobj_ctx *kobj_ctx, unsigned int revents)
{
	if (kobj_ctx != NULL && kobj_ctx->kobj != NULL) {
		(void)sysctrlmem_kobjctnr_sync_polllist_revents(kobj_ctx->kobj, revents);
	}
}

PUBLIC_SYMBOL
void *devhost_sync_open(struct hmkobj_ctx *kobj_ctx)
{
	devhost_get_kobj(kobj_ctx);
	return kobj_ctx;
}

PUBLIC_SYMBOL
void devhost_sync_close(struct hmkobj_ctx *kobj_ctx)
{
	devhost_put_kobj(kobj_ctx);
}

#ifdef __HOST_UT__
void devhost_poll_init_memcache(void)
{
	/* UT test does not use backend */
	g_backend_init = true;
}
#else
void devhost_poll_init_memcache(void)
{
	g_backend_kmem_cache = devhost_backend_kmem_cache_create("devhost_poll_node",
					sizeof(struct devhost_poll_node));
	if (g_backend_kmem_cache == NULL) {
		dh_info("backend does not support memcache, devhost poll will use malloc/free\n");
	}
	g_backend_init = true;
}
#endif

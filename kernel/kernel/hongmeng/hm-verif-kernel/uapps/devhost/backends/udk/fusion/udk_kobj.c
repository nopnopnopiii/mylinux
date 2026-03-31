/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Support HongMeng ctrlmem kobj
 * Author: Huawei OS Kernel Lab
 * Create: Mon Feb 10 16:48:35 2025
 */

#include <vfs.h>
#include <vfs_devfs.h>
#include <hmkernel/errno.h>
#include <hmkernel/capability.h>
#include <hmkernel/pgstr/pgstr.h>
#include <hongmeng/types.h>
#include <libhmsync/raw_rwlock.h>
#include <libhmsrv_sys/hm_mem.h>
#include <libhmsrv_sys/hm_kshm.h>
#include <libhmsrv_sys/hm_thread.h>
#include <libhmsrv_sys/hm_ctrlmem_kobjctnr.h>
#include <libhmsrv_sys/hm_ctrlmem_syscalls_layer.h>
#include <lib/dlist.h>
#include <fs_server.h>

#include <udk/kobj.h>
#include <udk/log.h>

#define PAGE_POOL_SIZE 10

struct ctrlmem_page {
	int shm_id;
	struct dlist_node node;
	struct __ctrlmem_kobjctnr_page_s *page;
	struct udk_ctrlmem_page_grant_info grant_info;
};

static struct ctrlmem_page *g_page_pool[PAGE_POOL_SIZE] = { NULL };
static struct raw_mutex g_page_pool_lock = RAW_MUTEX_INITIALIZER;

static struct dlist_node g_page_list = DLIST_HEAD_INIT(g_page_list);
static struct raw_mutex g_page_lock = RAW_MUTEX_INITIALIZER;

static int __udk_kobj_free_page_notify_to_fsmgr(struct ctrlmem_page *ctrlmem_page)
{
	int ret = E_HM_OK;
	uint64_t shm_key = ctrlmem_page->grant_info.fsmgr_shm_key;

	ret = vfs_devfs_remove_kshm(shm_key);
	if (ret != E_HM_OK) {
		udk_error("devfs remove kshm failed, err=%s", hmstrerror(ret));
	}

	return ret;
}

static int __udk_ctrlmem_free_page(struct ctrlmem_page *ctrlmem_page)
{
	int ret;
	unsigned int shm_id = ctrlmem_page->shm_id;
	struct __ctrlmem_kobjctnr_page_s *page = ctrlmem_page->page;

	ret = __udk_kobj_free_page_notify_to_fsmgr(ctrlmem_page);
	if (ret != E_HM_OK) {
		udk_error("notify fsmgr free page failed, err=%s\n", hmstrerror(ret));
	}

	if (ret == E_HM_OK) {
		ret = hm_mem_munmap(page, sizeof(struct __ctrlmem_kobjctnr_page_s));
	}

	if (ret == E_HM_OK) {
		ret = hm_kshm_close(shm_id);
	}

	if (ret == E_HM_OK) {
		ret = hm_kshm_unlink(shm_id);
	}

	if (ret == E_HM_OK) {
		free(ctrlmem_page);
	}

	return ret;
}

static bool page_is_freeable(const struct __ctrlmem_kobjctnr_page_s *page)
{
	__u64 *p = (ptr_cast(&page->freelists[0], __u64));
	return (*p == __CTRLMEM_KOBJCTNR_FREELISTS_ALLCLEAR_U64) ? true : false;
}

static void udk_ctrlmem_free_page(struct __ctrlmem_kobjctnr_page_s *page)
{
	int ret;
	bool need_free = true;
	struct ctrlmem_page *c_page = NULL;
	struct ctrlmem_page *cur= NULL;
	struct ctrlmem_page *tmp = NULL;

	raw_mutex_lock(&g_page_lock);
	dlist_for_each_entry_safe(cur, tmp, &g_page_list, struct ctrlmem_page, node) {
		if (cur->page == page && page_is_freeable(page)) {
			dlist_delete(&cur->node);
			c_page = cur;
			break;
		}
	}
	raw_mutex_unlock(&g_page_lock);

	if (c_page == NULL) {
		return;
	}

	/* add to page pool */
	raw_mutex_lock(&g_page_pool_lock);
	for (unsigned int i = 0; i < PAGE_POOL_SIZE; i++) {
		if (g_page_pool[i] == NULL) {
			g_page_pool[i] = c_page;
			need_free = false;
			break;
		}
	}
	raw_mutex_unlock(&g_page_pool_lock);

	/* really need free */
	if (need_free) {
		ret = __udk_ctrlmem_free_page(c_page);
		if (ret != E_HM_OK) {
			hm_error("dh ctrlmem free page failed: %s\n", hmstrerror(ret));
			raw_mutex_lock(&g_page_lock);
			dlist_insert_tail(&g_page_list, &c_page->node);
			raw_mutex_unlock(&g_page_lock);
		}
	}
}

static int __udk_kobj_grant_to_fsmgr(struct ctrlmem_page *ctrlmem_page)
{
	int ret;
	uint64_t shm_key;
	xref_t xref;
	int shm_id;

	xref.rref = acquire_cache_fsmgr_rref();
	if (unlikely(xref.rref == FS_INVALID_CNODE_RREF)) {
		udk_error("acquire fsmgr rref failed\n");
		return E_HM_POSIX_FAULT;
	}

	shm_id = ctrlmem_page->shm_id;
	ret = hm_kshm_grant(shm_id, SHM_GRANT_RDONLY, xref, &shm_key);
	if (unlikely(ret < 0)) {
		udk_error("(kshm grant(shm_id=%d) to fsmgr failed, err=%s\n", shm_id, hmstrerror(ret));
		return ret;
	}

	ctrlmem_page->grant_info.fsmgr_shm_key = shm_key;
	return E_HM_OK;
}

static struct ctrlmem_page *__udk_ctrlmem_alloc_page(void)
{
	int shm_id;
	int ret;
	void *vaddr = NULL;
	struct ctrlmem_page *ctrlmem_page = NULL;
	struct __ctrlmem_kobjctnr_page_s *page = NULL;

	shm_id = hm_kshm_open(__PGSTR_TYPE_KOBJ_CONTAINER, 0U,
			sizeof(struct __ctrlmem_kobjctnr_page_s), SHM_O_CREAT | SHM_O_RDONLY, NULL);
	if (shm_id < 0) {
		return NULL;
	}

	vaddr = hm_mem_mmap(NULL, sizeof(struct __ctrlmem_kobjctnr_page_s), MPROT_READ,
			   MFLAG_MAP_SHARED | MFLAG_MAP_ANON, shm_id, 0);
	if (vaddr == MAP_FAILED) {
		goto err_mmap;
	}
	page = vaddr;

	ctrlmem_page = (struct ctrlmem_page *)malloc(sizeof(struct ctrlmem_page));
	if (ctrlmem_page == NULL) {
		goto err_malloc;
	}

	ctrlmem_page->page = page;
	ctrlmem_page->shm_id = shm_id;

	/* grant the new ctrlmem page to fsmgr */
	ret = __udk_kobj_grant_to_fsmgr(ctrlmem_page);
	if (ret != E_HM_OK) {
		goto err_grant;
	}

	return ctrlmem_page;

err_grant:
	free(ctrlmem_page);
err_malloc:
	(void)hm_mem_munmap(page, sizeof(struct __ctrlmem_kobjctnr_page_s));
err_mmap:
	(void)hm_kshm_close(shm_id);
	(void)hm_kshm_unlink(shm_id);
	return NULL;
}

static struct ctrlmem_page *udk_ctrlmem_alloc_page(void)
{
	int i;
	struct ctrlmem_page *ctrlmem_page = NULL;

	raw_mutex_lock(&g_page_pool_lock);
	for (i = 0; i < PAGE_POOL_SIZE; i++) {
		if (g_page_pool[i] != NULL) {
			ctrlmem_page = g_page_pool[i];
			g_page_pool[i] = NULL;
			break;
		}
	}
	raw_mutex_unlock(&g_page_pool_lock);

	if (ctrlmem_page == NULL) {
		/* alloc a new page */
		ctrlmem_page = __udk_ctrlmem_alloc_page();
		if (ctrlmem_page == NULL) {
			udk_error("ctrlmem_page == NULL\n");
			return NULL;
		}
	}

	raw_mutex_lock(&g_page_lock);
	dlist_insert_head(&g_page_list, &ctrlmem_page->node);
	raw_mutex_unlock(&g_page_lock);

	return ctrlmem_page;
}

static int ctrlmem_kobj_syscall_spawn_polllist(struct __ctrlmem_kobjctnr_page_s *page,
			unsigned int sz, unsigned long file, __u32 listener_cnt)
{
	struct __ctrlmem_kobjctnr_page_freelist_s *fl = NULL;

	fl = __ctrlmem_kobjpool_freelist_of_sz(page, sz);
	BUG_ON(fl == NULL);

	return sysctrlmem_kobjctnr_spawn_polllist(fl, sz, file, listener_cnt, 0UL);
}

static struct __ctrlmem_kobj_polllist_s *do_spawn_polllist(unsigned long file,
		__u32 listener_cnt, struct udk_ctrlmem_page_grant_info *grant_info)
{
	int index = -1;
	int moved = 0;
	struct dlist_node full_pages;
	struct ctrlmem_page *pos, *tmp;
	struct __ctrlmem_kobj_polllist_s *addr = NULL;
	struct __ctrlmem_kobjctnr_page_s *p_page = NULL;

	dlist_init(&full_pages);
	raw_mutex_lock(&g_page_lock);
	dlist_for_each_entry_safe(pos, tmp, &g_page_list, struct ctrlmem_page, node) {
		p_page = pos->page;
		index = ctrlmem_kobj_syscall_spawn_polllist(p_page,
				__CTRLMEM_KOBJCTNR_KOBJSZ_POLLLIST,
				file, listener_cnt);
		if (index >= 0 && index < __CTRLMEM_KOBJCTNR_PIECES_NR) {
			addr = (struct __ctrlmem_kobj_polllist_s *)&p_page->pieces[index];
			if (grant_info != NULL) {
				grant_info->fsmgr_shm_key = pos->grant_info.fsmgr_shm_key;
			}
			break;
		} else if (moved < PAGE_POOL_SIZE) {
			dlist_delete(&pos->node);
			dlist_insert(&full_pages, &pos->node);
			moved++;
		}
	}

	/* remove these fulled pages to the list tail */
	dlist_for_each_entry_safe(pos, tmp, &full_pages, struct ctrlmem_page, node) {
		dlist_delete(&pos->node);
		dlist_insert_tail(&g_page_list, &pos->node);
	}

	raw_mutex_unlock(&g_page_lock);
	return addr;
}

struct __ctrlmem_kobj_polllist_s *udk_ctrlmem_spawn_polllist(unsigned long file,
				 __u32 listener_cnt, unsigned long *offset,
				 struct udk_ctrlmem_page_grant_info *grant_info)
{
	struct ctrlmem_page *ctrlmem_page = NULL;
	struct __ctrlmem_kobj_polllist_s *addr = NULL;

	addr = do_spawn_polllist(file, listener_cnt, grant_info);
	while (addr == NULL) {
		ctrlmem_page = udk_ctrlmem_alloc_page();
		if (ctrlmem_page == NULL) {
			udk_error("ctrlmem_page is NULL\n");
			break;
		}
		addr = do_spawn_polllist(file, listener_cnt, grant_info);
	}

	if (addr != NULL && offset != NULL) {
		*offset = __ctrlmem_kobjctnr_page_ptr_to_offset(addr);
	}

	return addr;
}

#define MAX_DELETE_TIMES 100
int udk_ctrlmem_kobj_destroy(void *kobj)
{
	int result, try = 0;
	unsigned int npiece_kobj = __ctrlmem_kobjctnr_page_ptr_to_npiece(kobj);
	struct __ctrlmem_kobjctnr_page_s *page = __ctrlmem_kobjctnr_page_ptr_to_page(kobj);

	if (__ctrlmem_kobjctnr_npiece_is_valid(npiece_kobj)) {
		result = sysctrlmem_kobj_destroy(page, npiece_kobj);
		while (result == E_HM_AGAIN) {
			try++;
			if (try == MAX_DELETE_TIMES) {
				udk_error("failed to delete ctrlmem polllist\n");
					result = E_HM_INVAL;
					break;
			}
			(void)hm_thread_yield();
			result = sysctrlmem_kobj_destroy(page, npiece_kobj);
		}
	} else {
		result = E_HM_INVAL;
	}
	if (result == 0) {
		udk_error("no page\n");
	}

	if (result > 0 && page_is_freeable(page)) {
		udk_ctrlmem_free_page(page);
	}

	return (result < 0) ? E_HM_INVAL : E_HM_OK;
}


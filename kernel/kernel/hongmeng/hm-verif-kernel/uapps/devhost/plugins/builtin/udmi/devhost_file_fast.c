/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description: Fast file table management
 * Author: Huawei OS Kernel Lab
 * Create: Tue Jun 27 20:00:00 2023
 */

#include "types.h"
#include "devhost.h"
#include "devhost_api.h"
#include "devhost_kobj.h"
#include <devhost/file.h>
#include <devhost/process.h>
#ifdef CONFIG_SEHARMONY
#include <libsysif/devhost/server.h>
#include <devhost/security_seharmony.h>
#endif

static void devhost_release_filp_node_fast(struct raw_compounded_auto_refcnt *ref)
{
	int ret = E_HM_OK;
	struct filp_node *node = NULL;

	node = refcnt_to_filp_node(ref);
	BUG_ON(node == NULL || node->devinfo == NULL);

	devhost_poll_close(node);
	devhost_epoll_close2(node);

	if ((node->devinfo->p->fops != NULL) && (node->devinfo->p->fops->close != NULL)) {
		ret = node->devinfo->p->fops->close(node->filp);
		if (ret < 0) {
			hm_warn("fops->close failed, ret=%d\n", ret);
		}
	}

	/* cleanup ctrlmem kobj resources */
	if (node->kobj_ctx != NULL) {
		devhost_put_kobj(node->kobj_ctx);
		node->kobj_ctx = NULL;
	}

	devinfo_put(node->devinfo);
	free(node);
}

PUBLIC_SYMBOL
struct filp_node *devhost_alloc_filp_node_fast(struct device_info *devinfo)
{
	struct filp_node *node = NULL;

	if (devinfo == NULL) {
		return NULL;
	}

	node = (struct filp_node *)calloc(1, sizeof(*node));
	if (node == NULL) {
		return NULL;
	}

	node->devinfo = devinfo_get(devinfo);
	raw_compounded_auto_refcnt_init(&node->refcnt, 1U, devhost_release_filp_node_fast);
	filp_poll_list_init(node);
#ifdef CONFIG_SEHARMONY
	(void)devhost_seharmony_check(fops_open, ptr_to_u64(node));
#endif

	return node;
}

/* Attempt to get a file from the file descriptor table
 * @return: E_HM_OK on success; E_HM_BADF caller is recommended to query the VFS again; others on failure
 * @note: Only files with the fastpath tag can be successfully obtained.
 */
PUBLIC_SYMBOL
int devhost_try_fdtable_fget(int fd, struct filp_node **node)
{
	int ret;
	uint32_t app_cnode_idx = sysif_actv_fwd_cnode_idx();
	unsigned long long fdtable_rref = 0ULL;
	struct sysarg_fdtable_file_get fnode = {0};

	if (node == NULL || fd < 0) {
		return E_HM_INVAL;
	}

	ret = devhost_acquire_fdtable_rref(app_cnode_idx, &fdtable_rref);
	if (ret != E_HM_OK) {
		return ret;
	}

	/* For devhost, only files with the fastpath tag can be successfully obtained */
	ret = syscap_FDTableCommonFileGet(fdtable_rref, (unsigned)fd, (int)FD_MIXED_FS_DH, &fnode);
	BUG_ON(ret == E_HM_OVERFLOW);
	if (ret != E_HM_OK) {
		hm_debug("devhost call syscap_FDTableCommonFileGet(fd=%d) failed,"
			 " ret=%s\n", fd, hmstrerror(ret));
		return ret;
	}

	BUG_ON(fnode.common.file == NULL);
	*node = ptr_from_void(fnode.common.file, struct filp_node);

	return E_HM_OK;
}

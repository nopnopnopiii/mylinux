/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Implementation for /proc/devhost/xx/devhost_mcache
 * Author: Huawei OS Kernel Lab
 * Create: Tue May 13 22:26:25 2025
 */
#include <devhost/log.h>
#include <devhost/mcache.h>
#include <devhost/memory.h>
#include <hongmeng/errno.h>
#include <libdevhost/procfs.h>

#include "internal.h"

#define DH_MCACHE_BUF_SIZE 4096
static int __mcacheinfo_read(const struct kernfs_entry *entry,
			     const struct libdh_kernfs_rw_args *r_args,
			     unsigned long *r_size_out)
{
	int ret;
	char *dh_mcache_buf = NULL;
	UNUSED(entry);

	if (r_args == NULL) {
		return E_HM_INVAL;
	}

	dh_mcache_buf = (char *)malloc(DH_MCACHE_BUF_SIZE);
	if (dh_mcache_buf == NULL) {
		return E_HM_NOMEM;
	}

	ret = dh_mcache_dump_info(dh_mcache_buf, DH_MCACHE_BUF_SIZE, r_size_out);
	if (ret < 0) {
		goto out;
	}

	if (*r_size_out > r_args->size) {
		ret = E_HM_FBIG;
		goto out;
	}
	ret = devhost_pal_copy_to_user(ulong_to_ptr(r_args->ubuf, void), (void *)dh_mcache_buf, *r_size_out);

out:
	free(dh_mcache_buf);
	return ret;
}

static struct libdh_kernfs_ops mcache_procfs_fops __read_mostly = {
	.read = __mcacheinfo_read,
	.write = NULL,
	.poll = NULL,
};

int lnxbase_mcache_info_init(void)
{
	int ret = 0;
	struct libdh_procfs_args args = {
		.ops = NULL,
		.ctx = NULL,
		.mode = 0400,
	};

	ret = libdh_procfs_create_file("mcache_info", &mcache_procfs_fops, &args, NULL);
	if (ret < 0) {
		dh_error("init mcacheinfo failed, ret=%s\n", hmstrerror(ret));
	}

	return ret;
}

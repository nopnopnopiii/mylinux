/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: This is the header of udk procfs interface
 * Author: Huawei OS Kernel Lab
 * Create: Tue Sep 3 10:42:08 2024
 */
#ifndef __DEVHOST_UDK_PROCFS_H__
#define __DEVHOST_UDK_PROCFS_H__

#include <stddef.h>

#include <libalgo/idr.h>
#include <libdevhost/uobject.h>
#include <udk/mutex.h>
#include <udk/rwlock.h>

#define UDK_PROCFS_PATH_MAX 256
#define PROCFS_CTX_BUF_SZ 512
#define UDK_PROCFS_REF_BASE	1
#define UDK_PROCFS_TAG_MIN	1
#define UDK_PROCFS_TAG_MAX	((int)(0x00FFFFFFU))

struct udk_procfs_fops {
	/* ctx: private data, the same as what is given in udk_procfs_create_file. */
	int (*read)(void *ctx, void *dst, size_t pos, size_t size, size_t *rsize);
	int (*write)(void *ctx, void *src, size_t pos, size_t size, size_t *wsize);
};

int udk_procfs_remove(const char *path);
int udk_procfs_file_create(const char *file_path, unsigned int mode, struct udk_procfs_fops *fops, void *ctx);

int udk_procfs_dir_create(const char *path, unsigned int mode);

int udk_procfs_create_symlink(const char *path, unsigned int mode, char* linkdata);
#endif /* __DEVHOST_UDK_PROCFS_H__ */

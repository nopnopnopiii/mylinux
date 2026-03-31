/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: This is the implementation of udk procfs interface
 * Author: Huawei OS Kernel Lab
 * Create: Tue Sep 3 10:43:21 2024
 */
#include <udk/procfs.h>

#include <libalgo/idr.h>
#include <libdevhost/procfs.h>
#include <libdevhost/map.h>
#include <libhwsecurec/securec.h>
#include <udk/iolib.h>
#include <udk/log.h>
#include <udk/mm.h>
#include <udk/module.h>
#include <internal/init.h>

#define PROCFS_MODULES "modules"

struct udk_procfs_obj {
	void *ops;
	void *file_ctx;
	bool is_deleted;
	unsigned int tagid;
	char *file_path;

	struct uobject obj;
	struct udk_rwlock *status_rwlock;
};

struct udk_procfs_idr {
	struct idr procfs_idr;
	struct udk_mutex mutex;
};

/* map(name, tagid), idr(tagid, udk_procfs_obj) */
static struct udk_procfs_idr g_procfs_idr;
static struct udk_mutex g_procfs_map_mutex;
static struct libdh_map_context udk_procfs_map;

static void udk_procfs_init(void)
{
	udk_mutex_init(&g_procfs_map_mutex);
	idr_init(&g_procfs_idr.procfs_idr);
	udk_mutex_init(&g_procfs_idr.mutex);
	raw_mutex_init(&udk_procfs_map.mutex);
	udk_procfs_map.rbt.root = NULL;
}

static int udk_procfs_get(struct udk_procfs_obj *pobj)
{
	if (pobj == NULL) {
		return -EINVAL;
	}
	return uobject_get(&pobj->obj);
}

static void udk_procfs_put(struct udk_procfs_obj *pobj)
{
	if (pobj == NULL) {
		return;
	}
	(void)uobject_put(&pobj->obj);
}

static struct udk_procfs_obj *udk_try_get_procfs(void *ctx)
{
	struct udk_procfs_obj *pobj = NULL;
	struct udk_procfs_obj *key_pobj = NULL;

	key_pobj = ptr_to_type(ctx, struct udk_procfs_obj *);
	if (key_pobj == NULL) {
		return NULL;
	}

	udk_mutex_lock(&g_procfs_idr.mutex);
	pobj = (struct udk_procfs_obj *)idr_find(&g_procfs_idr.procfs_idr, key_pobj->tagid);
	if (pobj != key_pobj || strcmp(key_pobj->file_path, pobj->file_path) != 0 || udk_procfs_get(pobj) < 0) {
		udk_mutex_unlock(&g_procfs_idr.mutex);
		return NULL;
	}
	udk_mutex_unlock(&g_procfs_idr.mutex);
	return pobj;
}

static void udk_procfs_uobject_release(struct uobject *obj)
{
	struct udk_procfs_obj *pobj = container_of(obj, struct udk_procfs_obj, obj);

	if (pobj->status_rwlock != NULL) {
		free(pobj->status_rwlock);
		pobj->status_rwlock = NULL;
	}
	pobj->file_ctx = NULL;
	pobj->ops = NULL;
	free(pobj);
}

static struct udk_procfs_obj* alloc_udk_procfs(void *ctx, const char *file_path, void* ops)
{
	int ret = 0;
	struct udk_procfs_obj *pobj = NULL;
	size_t sz = 0;

	sz = strlen(file_path) + 1;
	if (sz >= UDK_PROCFS_PATH_MAX) {
		return NULL;
	}
	sz += sizeof(struct udk_procfs_obj);

	pobj = (struct udk_procfs_obj *)malloc(sz);
	if (pobj == NULL) {
		udk_warn("procfs obj malloc failed\n");
		return NULL;
	}
	mem_zero_s(*pobj);

	pobj->file_path = (char *)pobj + sizeof(struct udk_procfs_obj);
	ret = strncpy_s(pobj->file_path, sz - sizeof(struct udk_procfs_obj), file_path, strlen(file_path));
	if (ret != 0) {
		free(pobj);
		return NULL;
	}

	pobj->is_deleted = false;
	pobj->file_ctx = ctx;
	pobj->tagid = 0;
	pobj->ops = ops;

	pobj->status_rwlock = udk_rwlock_alloc();
	if (pobj->status_rwlock == NULL) {
		free(pobj);
		return NULL;
	}

	uobject_init(&pobj->obj, UDK_PROCFS_REF_BASE, udk_procfs_uobject_release);
	return pobj;
}

int udk_procfs_dir_create(const char *path, unsigned int mode)
{
	int ret;

	if (path == NULL) {
		return -EINVAL;
	}

	if (strlen(path) >= UDK_PROCFS_PATH_MAX) {
		return -ENAMETOOLONG;
	}

	ret = libdh_procfs_mkdir("%s", S_IFDIR | (mode_t)mode, path);
	if (ret < E_HM_OK) {
		udk_warn("udk procfs create dir %s failed, %s\n", path, hmstrerror(ret));
		return -hmerrno2posix(ret);
	}

	return 0;
}

int udk_procfs_create_symlink(const char *path, unsigned int mode, char* linkdata)
{
	int ret;

	if (path == NULL || linkdata == NULL) {
		return -EINVAL;
	}

	if (strlen(path) >= UDK_PROCFS_PATH_MAX) {
		return -ENAMETOOLONG;
	}

	ret = libdh_procfs_symlink("%s", S_IFLNK | (mode_t)mode, linkdata, path);
	if (ret < E_HM_OK) {
		udk_warn("create symlink %s to %s failed, %s\n", path, linkdata, hmstrerror(ret));
		return -hmerrno2posix(ret);
	}

	return 0;
}

static int udk_procfs_read(const struct kernfs_entry *entry,
			  const struct libdh_kernfs_rw_args *r_args,
			  unsigned long *r_size_out)
{
	int ret;
	unsigned long size = 0UL;
	struct udk_procfs_obj *pobj = NULL;
	struct udk_procfs_fops *fops = NULL;
	const struct libdh_procfs_args *udk_procfs_args = NULL;

	if (r_args == NULL) {
		return E_HM_INVAL;
	}

	udk_procfs_args = libdh_procfs_acquire_args(entry);
	if (udk_procfs_args == NULL) {
		return E_HM_INVAL;
	}

	pobj = udk_try_get_procfs(udk_procfs_args->ctx);
	if (pobj == NULL) {
		return E_HM_POSIX_NOENT;
	}

	(void)udk_rwlock_rdlock(pobj->status_rwlock);

	if (pobj->is_deleted == true) {
		(void)udk_rwlock_unlock(pobj->status_rwlock);
		udk_procfs_put(pobj);
		return E_HM_POSIX_NOENT;
	}
	(void)udk_rwlock_unlock(pobj->status_rwlock);

	fops = (struct udk_procfs_fops *)pobj->ops;
	if ((fops == NULL) || (fops->read == NULL)) {
		udk_procfs_put(pobj);
		return E_HM_IO;
	}

	ret = fops->read(pobj->file_ctx, (void *)(uintptr_t)r_args->ubuf,
			 (size_t)r_args->pos, (size_t)r_args->size,
			 ptr_to_type(&size, size_t *));
	if (ret < 0) {
		udk_procfs_put(pobj);
		return posix2hmerrno(-ret);
	}

	udk_procfs_put(pobj);

	if (r_size_out != NULL) {
		*r_size_out = size;
	}

	return E_HM_OK;
}

static int udk_procfs_write(const struct kernfs_entry *entry,
			   const struct libdh_kernfs_rw_args *w_args,
			   unsigned long *w_size_out)
{
	int ret;
	unsigned long size = 0UL;
	struct udk_procfs_obj *pobj = NULL;
	struct udk_procfs_fops *fops = NULL;
	const struct libdh_procfs_args *udk_procfs_args = NULL;

	if (w_args == NULL) {
		return E_HM_INVAL;
	}

	udk_procfs_args = libdh_procfs_acquire_args(entry);
	if (udk_procfs_args == NULL) {
		return E_HM_INVAL;
	}

	pobj = udk_try_get_procfs(udk_procfs_args->ctx);
	if (pobj == NULL) {
		return E_HM_POSIX_NOENT;
	}

	(void)udk_rwlock_rdlock(pobj->status_rwlock);

	if (pobj->is_deleted == true) {
		(void)udk_rwlock_unlock(pobj->status_rwlock);
		udk_procfs_put(pobj);
		return E_HM_POSIX_NOENT;
	}
	(void)udk_rwlock_unlock(pobj->status_rwlock);

	fops = (struct udk_procfs_fops *)pobj->ops;
	if ((fops == NULL) || (fops->write == NULL)) {
		udk_procfs_put(pobj);
		return E_HM_IO;
	}

	ret = fops->write(pobj->file_ctx, (void *)(uintptr_t)w_args->ubuf,
			  (size_t)w_args->pos, (size_t)w_args->size,
			  ptr_to_type(&size, size_t *));
	if (ret < 0) {
		udk_procfs_put(pobj);
		return posix2hmerrno(-ret);
	}

	udk_procfs_put(pobj);

	if (w_size_out != NULL) {
		*w_size_out = size;
	}

	return E_HM_OK;
}

static struct libdh_kernfs_ops procfs_ops = {
	.read = udk_procfs_read,
	.write = udk_procfs_write,
	.poll = NULL,
};

int udk_procfs_remove(const char *path)
{
	int ret = 0;
	int tagid = 0;
	struct udk_procfs_obj *pobj = NULL;

	if (path == NULL) {
		return -EINVAL;
	}

	udk_mutex_lock(&g_procfs_map_mutex);
	ret = libdh_procfs_delete("%s", path);
	if (ret < E_HM_OK) {
		udk_mutex_unlock(&g_procfs_map_mutex);
		udk_warn("delete %s failed, %s\n", path, hmstrerror(ret));
		return -hmerrno2posix(ret);
	}

	ret = libdh_str_map_delete(&udk_procfs_map, path, &tagid);
	if (ret < 0) {
		udk_mutex_unlock(&g_procfs_map_mutex);
		/* dir or symlink node */
		return 0;
	}
	udk_mutex_unlock(&g_procfs_map_mutex);

	udk_mutex_lock(&g_procfs_idr.mutex);
	pobj = (struct udk_procfs_obj *)idr_remove(&g_procfs_idr.procfs_idr, tagid);
	if (pobj == NULL) {
		udk_mutex_unlock(&g_procfs_idr.mutex);
		udk_error("tagid of %s is invalid\n", path);
		return -ENOENT;
	}
	udk_mutex_unlock(&g_procfs_idr.mutex);

	(void)udk_rwlock_wrlock(pobj->status_rwlock);
	pobj->is_deleted = true;
	(void)udk_rwlock_unlock(pobj->status_rwlock);

	while (uobject_counter(&pobj->obj) > UDK_PROCFS_REF_BASE);
	udk_procfs_uobject_release(&pobj->obj);

	return 0;
}

int udk_procfs_file_create(const char *file_path, unsigned int mode, struct udk_procfs_fops *fops, void *ctx)
{
	int ret;
	int err = 0;
	int tagid = 0;
	struct udk_procfs_obj *pobj = NULL;
	struct udk_procfs_obj *d_pobj = NULL;
	struct libdh_procfs_args udk_procfs_args;

	if (file_path == NULL) {
		return -EINVAL;
	}

	if (strlen(file_path) >= UDK_PROCFS_PATH_MAX) {
		return -ENAMETOOLONG;
	}

	pobj = alloc_udk_procfs(ctx, file_path, (void *)fops);
	if (pobj == NULL) {
		udk_warn("procfs_obj malloc failed\n");
		return -ENOMEM;
	}

	udk_procfs_args.ops = NULL;
	udk_procfs_args.ctx = pobj;
	udk_procfs_args.mode = (mode_t)mode;

	udk_mutex_lock(&g_procfs_idr.mutex);
	ret = idr_alloc_cyclic(&g_procfs_idr.procfs_idr, pobj, UDK_PROCFS_TAG_MIN, UDK_PROCFS_TAG_MAX);
	if (ret <= 0) {
		udk_mutex_unlock(&g_procfs_idr.mutex);
		udk_procfs_put(pobj);
		return -ENOSPC;
	}
	udk_mutex_unlock(&g_procfs_idr.mutex);
	tagid = ret;
	pobj->tagid = tagid;

	udk_mutex_lock(&g_procfs_map_mutex);
	ret = libdh_str_map_insert(&udk_procfs_map, file_path, tagid);
	if (ret < 0) {
		udk_mutex_unlock(&g_procfs_map_mutex);

		udk_mutex_lock(&g_procfs_idr.mutex);
		(void)idr_remove(&g_procfs_idr.procfs_idr, (unsigned int)tagid);
		udk_mutex_unlock(&g_procfs_idr.mutex);
		if (ret != E_HM_POSIX_EXIST) {
			hm_error("libdh: str map insert failed, ret=%s\n", hmstrerror(ret));
		}
		udk_procfs_put(pobj);
		return -hmerrno2posix(ret);
	}

	ret = libdh_procfs_create_file("%s", &procfs_ops, &udk_procfs_args, NULL, file_path);
	if (ret < E_HM_OK) {
		udk_warn("create file %s failed, %s\n", file_path, hmstrerror(ret));
		err = libdh_str_map_delete(&udk_procfs_map, file_path, &tagid);
		if (err == E_HM_POSIX_NOENT) {
			udk_mutex_unlock(&g_procfs_map_mutex);
			udk_procfs_put(pobj);
			udk_error("libdh: str map delete failed, err=%s\n", hmstrerror(err));
			return -hmerrno2posix(ret);
		}
		udk_mutex_unlock(&g_procfs_map_mutex);

		udk_mutex_lock(&g_procfs_idr.mutex);
		d_pobj = (struct udk_procfs_obj *)idr_remove(&g_procfs_idr.procfs_idr, tagid);
		if (d_pobj == NULL) {
			udk_mutex_unlock(&g_procfs_idr.mutex);
			udk_procfs_put(pobj);
			udk_error("tagid of %s is invalid\n", file_path);
			return -hmerrno2posix(ret);
		}
		udk_mutex_unlock(&g_procfs_idr.mutex);
		udk_procfs_put(pobj);
		return -hmerrno2posix(ret);
	}
	udk_mutex_unlock(&g_procfs_map_mutex);

	return 0;
}

struct procfs_ctx {
	size_t *r_size_out;

	void *buf;
	size_t size;
	size_t used;

	void *tmp;
	size_t tmp_sz;
};

static int file_info_copy_to_user(struct procfs_ctx *ctx, unsigned long size)
{
	int ret;

	if ((ctx->size - ctx->used) <= size) {
		return E_HM_FBIG;
	}

	ret = udk_copy_to_user(ptr_add(ctx->buf, ctx->used), ctx->tmp, size);
	if (ret == 0) {
		ctx->used += size;
		*(ctx->r_size_out) += size;
	}
	return posix2hmerrno(-ret);
}

static int __attribute__((format(printf, 2, 3)))
__modules_show(void *ctx, const char *namefmt, ...)
{
	int ret = 0;
	va_list args;
	struct procfs_ctx *p = ptr_to_type(ctx, struct procfs_ctx *);

	va_start(args, namefmt);
	ret = vsnprintf_s(p->tmp, p->tmp_sz, p->tmp_sz - 1U, namefmt, args);
	va_end(args);
	if (ret < 0) {
		return E_HM_OVERFLOW;
	}

	ret = file_info_copy_to_user(p, (unsigned long)ret);
	if (ret < 0) {
		return ret;
	}

	return E_HM_OK;
}

static int __procfs_ctx_init(struct procfs_ctx *ctx, void *dst, size_t pos, size_t size)
{
	UNUSED(pos);

	*(ctx->r_size_out) = 0;
	ctx->buf = dst;
	ctx->size = size;
	ctx->used = 0;

	ctx->tmp = (void *)malloc(PROCFS_CTX_BUF_SZ);
	if (ctx->tmp == NULL) {
		return E_HM_NOMEM;
	}
	ctx->tmp_sz = PROCFS_CTX_BUF_SZ;
	return E_HM_OK;
}

static void __procfs_ctx_deinit(struct procfs_ctx *ctx)
{
	free(ctx->tmp);
	ctx->tmp = NULL;
}

static int modules_proc_read(void *ctx, void *dst, size_t pos, size_t size, size_t *rsize)
{
	UNUSED(ctx);

	int ret = 0;
	struct procfs_ctx modules_ctx = { 0 };

	modules_ctx.r_size_out = rsize;
	ret = __procfs_ctx_init(&modules_ctx, dst, pos, size);
	if (ret != E_HM_OK) {
		return ret;
	}

	ret = udk_dump_modules(__modules_show, (void *)&modules_ctx);
	if (ret < E_HM_OK && ret != E_HM_FBIG) {
		udk_warn("proc modules dump data failed, ret=%s\n",
			      hmstrerror(ret));
	}

	if (modules_ctx.used == 0) {
		udk_warn("<no output>\n");
	}
	__procfs_ctx_deinit(&modules_ctx);
	return -hmerrno2posix(ret);
}

static struct udk_procfs_fops modules_procfs_fops = {
	.read = modules_proc_read,
	.write = NULL,
};

static bool udk_procfs_default_done = false;
static int procfs_device_modules_default(void)
{
	int ret = 0;

	if (udk_procfs_default_done) {
		return 0;
	}

	udk_procfs_init();

	/* /proc/devhost/<cnode-idx>/modules */
	ret = udk_procfs_file_create(PROCFS_MODULES, S_IRUSR | S_IRGRP | S_IROTH, &modules_procfs_fops, NULL);
	if (ret < 0) {
		udk_error("procfs modules create failed, ret=%d\n", ret);
		return ret;
	}

	udk_procfs_default_done = true;
	return ret;
}

udk_init_call(procfs_device_modules_default);

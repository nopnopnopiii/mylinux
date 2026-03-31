/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: udk dfx interfaces
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr 21 16:55:50 2025
 */

#include <udk/dfx.h>
#include <internal/init.h>
#include <libhwsecurec/securec.h>
#include <libhmsync/raw_rwlock_guard.h>
#include <libstrict/strict.h>
#include <intapi/udkmgr/mem.h>
#include <udk/errno.h>
#include <udk/iolib.h>
#include <udk/log.h>
#include <udk/mm_fusion.h>
#include <udk/mutex.h>

#include "dfx_internal.h"

/* udk memory dfx */
#define MAX_MODULE_NAME_LEN 32
#define HTABLE_BUCKET_CNT 64
#define HTABLE_CELL_PER_BUCKET_MAX 4096

struct dfx_mem_usage_args {
	udk_dfx_mem_usage_callback fn;
	void *ctx;
};

struct udk_dfx_module {
	char name[MAX_MODULE_NAME_LEN];
	vatomic64_t mem_usage;
	struct rbt_hnode hash_node;
};

struct udk_dfx_mm {
	struct easy_htable module_table;
	struct udk_mutex htable_mutex;

	/* for memory used by unregistered modules */
	vatomic64_t default_mem_usage;
};

struct udk_dfx_mm dfx_mm = {
	.module_table = {
		.ht = RBT_HTABLE_INITIALIZER,
		.node_off = 0,
		.key_off = 0
	},
	.htable_mutex = UDK_MUTEX_INIT,
};

#ifdef UDK_FUSION
static int foreach_mem_usage(struct rbt_hnode *node, void *args)
{
	struct udk_dfx_module *module;
	struct dfx_mem_usage_args *mm_args = args;

	module = (struct udk_dfx_module *)container_of(node, struct udk_dfx_module, hash_node);
	if (mm_args->fn != NULL) {
		mm_args->fn(mm_args->ctx, module->name, vatomic64_read(&module->mem_usage));
	}

	return 0;
}

void udk_dfx_module_obtain_mem_usage(udk_dfx_mem_usage_callback fn, void *ctx)
{
	struct dfx_mem_usage_args mm_args = {fn, ctx};

	fn(ctx, "udk_default", vatomic64_read(&dfx_mm.default_mem_usage));
	udk_mutex_lock(&dfx_mm.htable_mutex);
	udk_dfx_htable_foreach(&dfx_mm.module_table, foreach_mem_usage, &mm_args);
	udk_mutex_unlock(&dfx_mm.htable_mutex);
}

void udk_dfx_collect_malloc(const char *name, size_t size)
{
	struct udk_dfx_module *module = NULL;
 
	if (name == NULL) {
		vatomic64_add(&dfx_mm.default_mem_usage, (vuint64_t)size);
		return;
	}
 
	module = easy_htable_lookup_str(&dfx_mm.module_table, name, NULL);
	if (module != NULL) {
		vatomic64_add(&module->mem_usage, (vuint64_t)size);
	}
}
 
void udk_dfx_collect_free(const char *name, size_t size)
{
	struct udk_dfx_module *module = NULL;
 
	if (name == NULL) {
		vatomic64_sub(&dfx_mm.default_mem_usage, (vuint64_t)size);
		return;
	}
 
	module = easy_htable_lookup_str(&dfx_mm.module_table, name, NULL);
	if (module != NULL) {
		vatomic64_sub(&module->mem_usage, (vuint64_t)size);
	}
}
#else
void udk_dfx_module_obtain_mem_usage(udk_dfx_mem_usage_callback fn, void *ctx)
{
	UNUSED(fn, ctx);
}

void udk_dfx_collect_malloc(const char *name, size_t size)
{
	UNUSED(name, size);
}

void udk_dfx_collect_free(const char *name, size_t size)
{
	UNUSED(name, size);
}
#endif

int udk_dfx_module_register(const char *name)
{
	int ret;
	struct udk_dfx_module *module = NULL;

	if (name == NULL) {
		udk_error("invalid value\n");
		return -EINVAL;
	}

	udk_info("register udk dfx module %s begin\n", name);
	udk_mutex_lock(&dfx_mm.htable_mutex);

	module = easy_htable_lookup_str(&dfx_mm.module_table, name, NULL);
	if (module != NULL) {
		udk_warn("udk dfx module %s already exist\n", name);
		udk_mutex_unlock(&dfx_mm.htable_mutex);
		return 0;
	}

	module = udk_malloc(sizeof(struct udk_dfx_module));
	if (module == NULL) {
		udk_mutex_unlock(&dfx_mm.htable_mutex);
		return -ENOMEM;
	}

	mem_zero_s(*module);
	vatomic64_init(&module->mem_usage, 0);
	ret = strcpy_s(module->name, sizeof(module->name), name);
	if (ret != 0) {
		udk_error("copy module name fail, ret=%d\n", ret);
		udk_free(module);
		udk_mutex_unlock(&dfx_mm.htable_mutex);
		return -EINVAL;
	}

	ret = easy_htable_insert_str(&dfx_mm.module_table, module->name, &module->hash_node);
	if (ret < 0) {
		udk_warn("insert dfx module %s fail, ret=%s\n", module->name, hmstrerror(ret));
		udk_free(module);
		udk_mutex_unlock(&dfx_mm.htable_mutex);
		return ret;
	}

	udk_mutex_unlock(&dfx_mm.htable_mutex);
	udk_info("register udk dfx module %s success\n", module->name);
	return 0;
}

static struct udk_dfx_comp udk_dfx_mm_comp = {
	.name = "udk_dfx_mm"
};

static void *__malloc(size_t size)
{
	return __udk_malloc(size, NULL);
}

static void __free(void *ptr)
{
	return __udk_free(ptr, NULL);
}

int udk_dfx_mm_init(void)
{
	int ret;

	vatomic64_init(&dfx_mm.default_mem_usage, 0);

	ret = easy_htable_init(&dfx_mm.module_table, __malloc,
			       HTABLE_BUCKET_CNT, HTABLE_CELL_PER_BUCKET_MAX,
			       offsetof(struct udk_dfx_module, name),
			       offsetof(struct udk_dfx_module, hash_node));

	if (ret != 0) {
		udk_warn("udk dfx htable init failed,ret=%s\n", hmstrerror(ret));
		return -ENOBUFS;
	}

	ret = udk_dfx_comp_register(&udk_dfx_mm_comp);
	if (ret < 0) {
		easy_htable_destroy(&dfx_mm.module_table, __free);
		return ret;
	}

	return 0;
}
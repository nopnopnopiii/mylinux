/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2019-2020. All rights reserved.
 * Description: This is the implementation of udk module related interfaces
 * Author: Huawei OS Kernel Lab
 * Create: Mon Aug 05 09:30:56 2019
 */
#include <internal/init.h>

#include <stdio.h>
#include <dlfcn.h>
#include <limits.h>

#include <udk/log.h>
#include <udk/timer.h>
#include <udk/iolib.h>
#include <udk/module.h>
#include <udk/workqueue.h>
#include <devhost/backend.h>
#include <hongmeng/errno.h>
#include <hongmeng/panic.h>
#include <libhmsync/raw_mutex.h>
#include <libstrict/strict.h>
#include <libhmsrv_sys/hm_timer.h>
#include <libhwsecurec/securec.h>
#include <libdevhost/uobject.h>

#include <devhost/backend.h>

void *udk_dlsym(void *handle, const char *symbol)
{
#ifdef CONFIG_UDK_FUSION
	UNUSED(handle, symbol);
	return NULL;
#else
	return dlsym(handle, symbol);
#endif
}

void *udk_dlopen(const char *filename, int flag)
{
#ifdef CONFIG_UDK_FUSION
	UNUSED(filename, flag);
	return NULL;
#else
	return dlopen(filename, flag);
#endif
}

void *udk_dlopen_from_mem(void *addr, size_t size, int flag)
{
#ifdef CONFIG_UDK_FUSION
	UNUSED(addr, size, flag);
	return NULL;
#else
	return dlopen_from_mem(addr, size, flag);
#endif
}

char *udk_dlerror(void)
{
#ifdef CONFIG_UDK_FUSION
	return NULL;
#else
	return dlerror();
#endif
}

int udk_dlclose(void *handle)
{
#ifdef CONFIG_UDK_FUSION
	UNUSED(handle);
	return 0;
#else
	return dlclose(handle);
#endif
}

enum udk_module_param_type udk_module_param_str_to_type(const char *type)
{
	const char *type_str[] = {"int", "uint", "long", "ulong", "charp"};
	enum udk_module_param_type type_enum[] = {UDK_PARAM_INT,
						  UDK_PARAM_UINT,
						  UDK_PARAM_LONG,
						  UDK_PARAM_ULONG,
						  UDK_PARAM_CHARP};
	if (type == NULL) {
		return UDK_PARAM_INVALID;
	}
	for (unsigned int i = 0; i < sizeof(type_str) / sizeof(char *); i++) {
		if (strcmp(type, type_str[i]) == 0) {
			return type_enum[i];
		}
	}
	return UDK_PARAM_INVALID;
}

static int udk_module_param_set_value(struct udk_module_param_node *node, const char *value)
{
	char *tmp = NULL;
	long lv;
	unsigned long ulv;
	errno = 0;
	switch (node->type) {
	case UDK_PARAM_INT:
		lv = strtol(value, &tmp, 0);
		if (tmp[0] != '\0' || errno != 0 || lv > INT_MAX || lv < INT_MIN) {
			return E_HM_INVAL;
		}
		*(int *)node->ptr = (int)lv;
		break;
	case UDK_PARAM_UINT:
		ulv = strtoul(value, &tmp, 0);
		if (tmp[0] != '\0' || errno != 0 || ulv > UINT_MAX) {
			return E_HM_INVAL;
		}
		*(unsigned int *)node->ptr = (unsigned int)ulv;
		break;
	case UDK_PARAM_LONG:
		lv = strtol(value, &tmp, 0);
		if (tmp[0] != '\0' || errno != 0) {
			return E_HM_INVAL;
		}
		*(long *)node->ptr = lv;
		break;
	case UDK_PARAM_ULONG:
		ulv = strtoul(value, &tmp, 0);
		if (tmp[0] != '\0' || errno != 0) {
			return E_HM_INVAL;
		}
		*(unsigned long *)node->ptr = ulv;
		break;
	case UDK_PARAM_CHARP:
		tmp = strdup(value);
		if (tmp == NULL) {
			return E_HM_INVAL;
		}
		*(char **)node->ptr = tmp;
		break;
	case UDK_PARAM_INVALID:
		/* fall through */
	default:
		return E_HM_INVAL;
	}
	node->inited = true;
	return 0;
}

static int udk_compatible(struct devhost_loader *loader,
			  const char *libname, const void *data, size_t size)
{
	const char elf_magic_number[] = {0x7F, 'E', 'L', 'F'};
	const char *p = (const char *)data;
	const size_t magic_len = sizeof(elf_magic_number) / sizeof(elf_magic_number[0]);
	UNUSED(loader, libname);
	if (size < magic_len) {
		return 0;
	}
	for (unsigned int i = 0; i < magic_len; i++) {
		if (p[i] != elf_magic_number[i]) {
			return 0;
		}
	}
	return 1;
}

#define UDK_MODULE_STATUS_UNFORMED	(-2)
#define UDK_MODULE_STATUS_DELETE 	(-1)
#define UDK_MODULE_STATUS_INIT 		(0)
#define UDK_MODULE_STATUS_READY 	(1)

/*
 * g_module_lock protects:
 * 1) g_module_list
 * 2) all udk_module_use
 * 3) status of all udk_module
*/
static struct udk_mutex g_module_lock;
static DLIST_HEAD(g_module_list);

struct udk_module {
	char *libname;
	void *handle;
	struct dlist_node param_list;
	struct raw_mutex mutex;
	struct uobject obj;
	size_t size;

	int status;
	/* THIS_MODULE used by what modules */
	struct dlist_node source_list;
	/* THIS_MODULE depends on what modules */
	struct dlist_node target_list;
};

struct udk_module_use {
	struct udk_module *source;
	struct udk_module *target;
	struct dlist_node source_node;
	struct dlist_node target_node;
};

int udk_module_get(struct udk_module *module)
{
	int ret;
	if (module == NULL) {
		return -EINVAL;
	}
	ret = uobject_get(&module->obj);
	if (ret < 0) {
		return -hmerrno2posix(ret);
	}
	return ret;
}

void udk_module_put(struct udk_module *module)
{
	if (module == NULL) {
		return;
	}
	(void)uobject_put(&module->obj);
}

static void udk_module_uobject_release(struct uobject *obj)
{
	struct udk_module *module = container_of(obj, struct udk_module, obj);
	udk_free(module);
}

static bool udk_module_uobject_cmp(const struct uobject *obj, void *arg)
{
	struct udk_module *module = container_of(obj, struct udk_module, obj);
	char *libname = (char *)arg;
	int ret;

	if (libname == NULL) {
		return false;
	}

	raw_mutex_lock(&module->mutex);
	ret = strcmp(module->libname, libname);
	raw_mutex_unlock(&module->mutex);

	return (ret == 0);
}

static struct uobject *udk_module_obj_acquire(const char *libname)
{
	struct uobject *obj = NULL;

	dlist_for_each_entry(obj, &g_module_list, struct uobject, node) {
		BUG_ON(obj->node.next == &obj->node);
		if (udk_module_uobject_cmp(obj, (void *)libname)) {
			return obj;
		}
	}
	return NULL;
}

/* src depends on tgt */
static int udk_add_module_usage(struct udk_module *src, struct udk_module *tgt)
{
	struct udk_module_use *use = NULL;
	size_t sz = sizeof(struct udk_module_use);

	if (src == NULL || tgt == NULL) {
		return E_HM_INVAL;
	}

	do {
		use = (struct udk_module_use *)malloc(sz);
	} while (0);
	if (use == NULL) {
		udk_warn("usage malloc failed size: %zu\n", sz);
		return E_HM_NOMEM;
	}

	mem_zero_s(*use);
	use->source = src;
	use->target = tgt;

	/* tgt is used by src, hence use->source_list should add into tgt->source_list */
	dlist_insert_head(&tgt->source_list, &use->source_node);
	dlist_insert_head(&src->target_list, &use->target_node);

	udk_debug("add usage src_libname: %s, src_status: %d, src_refcnt: %d, "
			  "tgt_libname: %s, tgt_status: %d, tgt_refcnt: %d\n",
			  src->libname, src->status, uobject_counter(&src->obj),
			  tgt->libname, tgt->status, uobject_counter(&tgt->obj));
	return E_HM_OK;
}

static void udk_release_usage(struct udk_module *module)
{
	struct udk_module_use *use, *tmp;

	dlist_for_each_entry_safe(use, tmp, &module->target_list, struct udk_module_use, target_node) {
		struct udk_module *target_module = use->target;
		udk_debug("%s unusing %s\n", module->libname, target_module->libname);

		dlist_delete(&use->source_node);

		/* udk_module_get when udk_ref_module called try_module_get */
		udk_module_put(target_module);
		dlist_delete(&use->target_node);
		free(use);
	}
}

static bool udk_exist_uses(struct udk_module *src, struct udk_module *tgt)
{
	struct udk_module_use *use;

	dlist_for_each_entry(use, &tgt->source_list, struct udk_module_use, source_node) {
		if (use->source == src) {
			udk_debug("%s uses %s!\n", src->libname, tgt->libname);
			return true;
		}
	}
	udk_debug("%s does not use %s!\n", src->libname, tgt->libname);
	return false;
}

static inline int try_module_get(struct udk_module *mod)
{
	int ret;

	if (mod != NULL && mod->status != UDK_MODULE_STATUS_READY) {
		return E_HM_BUSY;
	}

	/* should be put while free usage */
	ret = udk_module_get(mod);
	if (ret < 0) {
		return posix2hmerrno(-ret);
	}

	return E_HM_OK;
}

static int udk_ref_module(struct udk_module *src, struct udk_module *tgt)
{
	int ret = E_HM_OK;

	if (tgt == NULL || udk_exist_uses(src, tgt)) {
		return ret;
	}

	ret = try_module_get(tgt);
	if (ret < E_HM_OK) {
		udk_warn("%s try get %s failed\n", src->libname, tgt->libname);
		return ret;
	}

	ret = udk_add_module_usage(src, tgt);
	if (ret < E_HM_OK) {
		udk_warn("%s add usage with %s failed\n", src->libname, tgt->libname);
		udk_module_put(tgt);
		return ret;
	}

	return ret;
}

static int udk_usage_check_in(struct udk_module *source, const char *target_name)
{
	int ret = E_HM_OK;
	struct uobject *obj = NULL;
	struct udk_module *target_module = NULL;

	ret = strcmp(source->libname, target_name);
	if (ret == 0) {
		udk_error("source and target can not bt the same, source: %s, target: %s\n", source->libname, target_name);
		return E_HM_INVAL;
	}

	obj = udk_module_obj_acquire(target_name);
	if (obj == NULL) {
		ret = E_HM_NOENT;
		udk_warn("Acquire module dependency obj failed:, "
				"libname=%s, dependency=%s, err: %s\n",
				source->libname, target_name, hmstrerror(ret));
		return ret;
	}
	target_module = container_of(obj, struct udk_module, obj);

	ret = udk_ref_module(source, target_module);
	if (ret < E_HM_OK) {
		udk_warn("Add module usage failed:, "
				"libname=%s, dependency=%s, err: %s\n",
				source->libname, target_name, hmstrerror(ret));
		return ret;
	}

	return ret;
}

static int udk_create_usages(char (*module_deps)[UDK_MODULE_STR_MAX_LEN], int module_len, struct udk_module *module)
{
	int ret = E_HM_OK;

	udk_mutex_lock(&g_module_lock);
	for (int i = 0; i < module_len; i++) {
		ret = udk_usage_check_in(module, module_deps[i]);
		if (ret < E_HM_OK) {
			udk_release_usage(module);
			dlist_delete(&module->obj.node);
			break;
		}
	}

	if (ret == E_HM_OK) {
		module->status = UDK_MODULE_STATUS_INIT;
	}
	udk_mutex_unlock(&g_module_lock);
	return ret;
}

struct udk_modules_show_args {
	udk_dump_callback_fn seq_show;
	void *ctx;
};

static int print_usage_info(struct udk_module *module, struct udk_modules_show_args *args)
{
	int ret = 0;
	struct udk_module *src = NULL;
	struct udk_module_use *use = NULL;

	ret = args->seq_show(args->ctx, " %u ", uobject_counter(&module->obj) - UDK_MODULE_REF_BASE);
	if (ret < 0) {
		return ret;
	}

	dlist_for_each_entry(use, &module->source_list, struct udk_module_use, source_node) {
		src = use->source;

		raw_mutex_lock(&src->mutex);
		ret = args->seq_show(args->ctx, "%s,", src->libname);
		if (ret < 0) {
			if (ret != E_HM_FBIG) {
				udk_warn("print used by failed, libname: %s, used by: %s, err: %s\n",
						 module->libname, src->libname, hmstrerror(ret));
			}
			raw_mutex_unlock(&src->mutex);
			return ret;
		}
		raw_mutex_unlock(&src->mutex);
	}

	/* lack of [permanent] */

	if (dlist_empty(&module->source_list)) {
		ret = args->seq_show(args->ctx, "-");
		if (ret < 0) {
			return ret;
		}
	}
	return E_HM_OK;
}

static int udk_modules_show(struct uobject *obj, void *arg)
{
	int ret = 0;
	struct udk_module *module = container_of(obj, struct udk_module, obj);
	struct udk_modules_show_args *args = ptr_to_type(arg, struct udk_modules_show_args *);

	if (module->status == UDK_MODULE_STATUS_UNFORMED) {
		return 0;
	}

	raw_mutex_lock(&module->mutex);
	ret = args->seq_show(args->ctx, "%s %zu", module->libname, module->size);
	if (ret < 0) {
		if (ret != E_HM_FBIG) {
			udk_warn("modules show libname or size fail, libname: %s\n", module->libname);
		}
		raw_mutex_unlock(&module->mutex);
		return ret;
	}

	/* print usedby info */
	ret = print_usage_info(module, args);
	if (ret < E_HM_OK) {
		raw_mutex_unlock(&module->mutex);
		return ret;
	}

	ret = args->seq_show(args->ctx, " %s\n",
						 module->status == UDK_MODULE_STATUS_DELETE ? "Unloading" :
						 module->status == UDK_MODULE_STATUS_INIT	? "Loading"   :
						 "Live");
	if (ret < 0) {
		if (ret != E_HM_FBIG) {
			udk_warn("m_show print status info failed, libname: %s\n", module->libname);
		}
		raw_mutex_unlock(&module->mutex);
		return ret;
	}

	raw_mutex_unlock(&module->mutex);
	return 0;
}

int udk_dump_modules(const udk_dump_callback_fn fn, void *ctx)
{
	int ret = 0;
	struct uobject *obj = NULL;
	struct udk_modules_show_args args;

	if (fn == NULL || ctx == NULL) {
		return E_HM_INVAL;
	}

	args.seq_show = fn;
	args.ctx = ctx;

	udk_mutex_lock(&g_module_lock);
	dlist_for_each_entry(obj, &g_module_list, struct uobject, node) {
		BUG_ON(obj->node.next == &obj->node);
		ret = udk_modules_show(obj, &args);
		if (ret < 0) {
			udk_mutex_unlock(&g_module_lock);
			return ret;
		}
	}
	udk_mutex_unlock(&g_module_lock);
	return ret;
}

#define MODULE_MAXLEN 256
static struct udk_module* alloc_udk_module(const char *libname)
{
	struct udk_module *module = NULL;
	size_t sz;
	int ret;

	sz = sizeof(struct udk_module) + strlen(libname) + 1;
	if (sz >= MODULE_MAXLEN) {
		return NULL;
	}
	module = (struct udk_module *)udk_malloc(sz);
	if (module == NULL) {
		return NULL;
	}
	mem_zero_s(*module);
	module->libname = (char *)module + sizeof(struct udk_module);
	ret = strncpy_s(module->libname, sz - sizeof(struct udk_module), libname, strlen(libname));
	if (ret != 0) {
		udk_free(module);
		return NULL;
	}
	module->handle = NULL;
	dlist_init(&module->param_list);

	/* for dependencies */
	module->status = UDK_MODULE_STATUS_UNFORMED;
	dlist_init(&module->source_list);
	dlist_init(&module->target_list);

	raw_mutex_init(&module->mutex);
	uobject_init(&module->obj, UDK_MODULE_REF_BASE, udk_module_uobject_release);

	return module;
}

static int udk_load_module_deps(struct udk_module *module, const void *data)
{
	void *handle = NULL;
	char (*module_deps)[UDK_MODULE_STR_MAX_LEN] = NULL;
	int *module_len = NULL;
	int err = 0;

	/* Open this module with RTLD_LAZY to resolve dependencies */
	handle = udk_dlopen_from_mem(data, module->libname, RTLD_LAZY | RTLD_LOCAL);
	if (handle == NULL) {
		udk_mutex_lock(&g_module_lock);
		dlist_delete(&module->obj.node);
		udk_mutex_unlock(&g_module_lock);
		udk_warn("Driver module open for dependency failed, libname=%s, err: %s\n",
			 module->libname, udk_dlerror());
		return E_HM_INVAL;
	}

	module_deps = (char (*)[UDK_MODULE_STR_MAX_LEN])udk_dlsym(handle, "udk_module_deps");
	module_len = (int *)udk_dlsym(handle, "udk_module_len");
	/* We allow module to not specify dependecies */
	if (module_deps != NULL && module_len != NULL) {
		for (int i = 0; i < *module_len; i++) {
			int ret = udk_request_module(module_deps[i]);
			if (ret < 0) {
				udk_mutex_lock(&g_module_lock);
				dlist_delete(&module->obj.node);
				udk_mutex_unlock(&g_module_lock);
				err = posix2hmerrno(-ret);
				udk_warn("Driver dependency load failed:, "
					 "libname=%s, dependency=%s, err: %s\n",
					 module->libname, module_deps[i], hmstrerror(err));
				break;
			}
		}
		if (err == 0) {
			err = udk_create_usages(module_deps, *module_len, module);
		}
	}

	(void)udk_dlclose(handle);
	return err;
}

typedef int (*init_type)(void);
typedef void (*init_id_type)(const struct udk_module *);
static int init_module(const struct udk_module *module, const char *libname, void *handle)
{
	init_type func = NULL;
	init_id_type set_id_func = NULL;

	set_id_func = (init_id_type)(uintptr_t)udk_dlsym(handle, "udk_set_this_module");
	/* We allow a module to not have set_id_func */
	if (set_id_func != NULL) {
		set_id_func(module);
	}

	func = (init_type)(uintptr_t)udk_dlsym(handle, "udk_init_module");
	/* We allow a module to not have an init function */
	if (func != NULL) {
		int ret = func();
		if (ret < 0) {
			udk_warn("Driver init failed, libname=%s, err: %s\n", libname, strerror(-ret));
			return posix2hmerrno(-ret);
		}
	}
	return 0;
}

/*
 * The args passed from dmctl is well-formed as name1="value1" name2="value2".
 * So we don't need to handle special charactor here.
 * This function will return the start ptr to the next arg on success,
 * and NULL on error.
 */
/* the length of \0 and \", or the length of \0 and space */
#define ARG_SKIP_LEN 2
static char* udk_parse_one_param(char *args, char **name, char **value)
{
	char *arg = args;
	char *equal_char = NULL;
	char *end_char = NULL;

	if (arg[0] == '\0') {
		return arg;
	}

	equal_char = strchr(arg, '=');
	if (equal_char == NULL) {
		return NULL;
	}
	equal_char[0] = '\0';
	*name = arg;

	if (equal_char[1] != '"') {
		return NULL;
	}
	arg = equal_char + ARG_SKIP_LEN;

	end_char = strchr(arg, '"');
	if (end_char == NULL) {
		return NULL;
	}
	end_char[0] = '\0';
	*value = arg;

	if (end_char[1] == ' ') {
		return end_char + ARG_SKIP_LEN;
	} else if (end_char[1] == '\0') {
		return end_char + 1;
	}
	return NULL;
}

static int udk_set_param(const struct dlist_node *param_list, const char *name, const char *value)
{
	struct udk_module_param_node *node = NULL;
	if (name == NULL) {
		return E_HM_INVAL;
	}
	dlist_for_each_entry(node, param_list, struct udk_module_param_node, list) {
		if (node->name != NULL && strcmp(name, node->name) == 0) {
			int ret = udk_module_param_set_value(node, value);
			if (ret < 0) {
				udk_warn("Driver set param %s failed, invalid value=%s\n", name, value);
				return ret;
			}
			break;
		}
	}
	return 0;
}

typedef struct dlist_node *(*param_type)(void);
static int udk_init_params(struct udk_module *module, void *handle, char *args)
{
	int ret = 0;
	char *arguments = args;
	struct dlist_node *param_list = NULL;
	param_type func = NULL;

	if (arguments == NULL) {
		return 0;
	}
	func = (param_type)(uintptr_t)udk_dlsym(handle, "udk_get_param_list");
	if (func == NULL) {
		return 0;
	}
	param_list = func();
	if (param_list == NULL) {
		return 0;
	}
	if (!dlist_empty(param_list)) {
		/* set module->param_list as new head. */
		dlist_replace(param_list, &module->param_list);
	}

	while (arguments[0] != '\0') {
		char *name = NULL;
		char *value = NULL;

		arguments = udk_parse_one_param(arguments, &name, &value);
		if (arguments == NULL) {
			ret = E_HM_INVAL;
			break;
		}

		ret = udk_set_param(&module->param_list, name, value);
		if (ret < 0) {
			break;
		}
	}
	return ret;
}

static void udk_free_params(const struct udk_module *module)
{
	struct udk_module_param_node *node = NULL;
	dlist_for_each_entry(node, &module->param_list, struct udk_module_param_node, list) {
		if (node->type == UDK_PARAM_CHARP && node->inited) {
			udk_free(*(char **)node->ptr);
		}
	}
	return;
}

static int udk_load_module(struct devhost_loader *loader,
			   const char *libname, const void *data, size_t size, char *args)
{
	struct udk_module *module = NULL;
	struct uobject *pos = NULL;
	void *handle = NULL;
	int ret;
	int err = E_HM_INVAL;
	UNUSED(loader);

	/* Register module and save handle for dlclose() later */
	module = alloc_udk_module(libname);
	if (module == NULL) {
		return E_HM_NOMEM;
	}
	module->size = size;
	/* insertion fails when driver is already loaded */
	udk_mutex_lock(&g_module_lock);
	pos = udk_module_obj_acquire(libname);
	if (pos != NULL) {
		udk_mutex_unlock(&g_module_lock);
		udk_warn("Driver is already loaded, libname=%s\n", libname);
		err = E_HM_POSIX_EXIST;
		goto insert_err;
	}

	dlist_insert_tail(&g_module_list, &module->obj.node);
	udk_mutex_unlock(&g_module_lock);

	/* Load module dependencies */
	ret = udk_load_module_deps(module, data);
	if (ret < 0) {
		goto insert_err;
	}

	/* Open this module with RTLD_NOW to resolve all symbols */
	handle = udk_dlopen_from_mem(data, libname, RTLD_NOW | RTLD_GLOBAL);
	if (handle == NULL) {
		udk_warn("Driver module open failed, libname=%s, err: %s\n", libname, udk_dlerror());
		goto init_err;
	}
	/* Set module parameters */
	if ((ret = udk_init_params(module, handle, args)) < 0) {
		goto init_err;
	}
	/* Run module's init function */
	if ((ret = init_module(module, libname, handle)) < 0) {
		goto init_err;
	}
	raw_mutex_lock(&module->mutex);
	/* allow unload after this line */
	module->handle = handle;
	raw_mutex_unlock(&module->mutex);

	udk_mutex_lock(&g_module_lock);
	module->status = UDK_MODULE_STATUS_READY;
	udk_mutex_unlock(&g_module_lock);

	return E_HM_OK;

init_err:
	if (handle != NULL) {
		(void)udk_dlclose(handle);
	}

	udk_mutex_lock(&g_module_lock);
	/* free usage */
	udk_release_usage(module);
	module->status = UDK_MODULE_STATUS_UNFORMED;
	dlist_delete(&module->obj.node);
	udk_mutex_unlock(&g_module_lock);
insert_err:
	(void)uobject_release(&module->obj);
	return err;
}

typedef int (*exit_type)(void);
static int exit_module(const char *libname, void *handle)
{
	exit_type func = NULL;

	func = (init_type)(uintptr_t)udk_dlsym(handle, "udk_exit_module");
	/* We allow a module to not have an exit function */
	if (func != NULL) {
		int ret = func();
		if (ret < 0) {
			udk_warn("Driver exit failed, libname=%s, err: %s\n", libname, strerror(-ret));
			return posix2hmerrno(-ret);
		}
	}

	return 0;
}

static int udk_unload_module(struct devhost_loader *loader, const char *libname)
{
	struct uobject *obj = NULL;
	struct udk_module *module = NULL;
	void *handle = NULL;
	int ret;
	UNUSED(loader);

	udk_mutex_lock(&g_module_lock);
	obj = udk_module_obj_acquire(libname);
	if (obj == NULL) {
		udk_mutex_unlock(&g_module_lock);
		return E_HM_INVAL;
	}
	module = container_of(obj, struct udk_module, obj);

	if (module->status != UDK_MODULE_STATUS_READY) {
		udk_mutex_unlock(&g_module_lock);
		return E_HM_BUSY;
	}

	if (uobject_counter(&module->obj) != UDK_MODULE_REF_BASE) {
		udk_mutex_unlock(&g_module_lock);
		return E_HM_BUSY;
	}

	module->status = UDK_MODULE_STATUS_DELETE;
	udk_mutex_unlock(&g_module_lock);

	raw_mutex_lock(&module->mutex);
	handle = module->handle;
	raw_mutex_unlock(&module->mutex);

	BUG_ON(handle == NULL);

	ret = exit_module(libname, handle);
	if (ret < 0) {
		udk_mutex_lock(&g_module_lock);
		module->status = UDK_MODULE_STATUS_READY;
		udk_mutex_unlock(&g_module_lock);
		return ret;
	}
	udk_free_params(module);
	(void)udk_dlclose(handle);
	/* allow load same module after this line */
	udk_mutex_lock(&g_module_lock);
	/* delete usage */
	udk_release_usage(module);
	module->status = UDK_MODULE_STATUS_UNFORMED;
	dlist_delete(&module->obj.node);
	udk_mutex_unlock(&g_module_lock);

	(void)uobject_release(&module->obj);
	return 0;
}

static int udk_do_initcall_func(const struct dlist_node *node)
{
	udk_initcall_t *fn = NULL;
	int ret;

	dlist_for_each_entry(fn, node, udk_initcall_t, list) {
		if (fn == NULL || fn->func == NULL) {
			return -ENOENT;
		}
		ret = fn->func();
		if (ret < 0) {
			udk_error("initcall failed: name=%s\n", fn->name);
			return ret;
		}
	}

	return 0;
}

/*
 * udk_initcall_t and udk_initcall_register are called in serial by dlopen.
 * So we don't need a lock here.
 */
static DLIST_HEAD(udk_initcall_list);
void udk_initcall_register(udk_initcall_t *fn)
{
	if (fn == NULL || fn->func == NULL) {
		return;
	}
	dlist_insert_tail(&udk_initcall_list, &fn->list);
}

static int udk_do_initcalls(void)
{
	return udk_do_initcall_func(&udk_initcall_list);
}

static DLIST_HEAD(udk_postinit_list);
void udk_post_initcall_register(udk_initcall_t *fn)
{
	if (fn == NULL || fn->func == NULL) {
		return;
	}
	dlist_insert_tail(&udk_postinit_list, &fn->list);
}

static int udk_postinit(void *arg)
{
	UNUSED(arg);

	return udk_do_initcall_func(&udk_postinit_list);
}

int udk_module_open(struct udk_module *module)
{
	int ret;
	if (module == NULL) {
		return 0;
	}
	udk_mutex_lock(&g_module_lock);
	if (module->status != UDK_MODULE_STATUS_READY) {
		udk_mutex_unlock(&g_module_lock);
		return -EBUSY;
	}
	if ((ret = udk_module_get(module)) < 0) {
		udk_mutex_unlock(&g_module_lock);
		return ret;
	}
	udk_mutex_unlock(&g_module_lock);

	return 0;
}

void udk_module_close(struct udk_module *module)
{
	if (module == NULL) {
		return;
	}
	udk_module_put(module);
}

/* Built-in so loader */
static struct devhost_loader udk_loader = {
	.is_compatible = udk_compatible,
	.load_module = udk_load_module,
	.unload_module = udk_unload_module,
};

static void init_udk_module_loader(void)
{
	udk_mutex_init(&g_module_lock);
	(void)devhost_register_loader(&udk_loader);
}

int dh_backend_init(struct dh_backend_ctor *ctor, const char *backend_cmdline)
{
	int ret;
	UNUSED(ctor, backend_cmdline);

	init_udk_module_loader();

	ret = udk_do_initcalls();
	if (ret < 0) {
		return ret;
	}
	ret = devhost_postinit(udk_postinit, NULL);
	if (ret < 0) {
		return -hmerrno2posix(ret);
	}

	return 0;
}

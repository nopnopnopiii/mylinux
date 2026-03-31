/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2019-2020. All rights reserved.
 * Description: UDK compat interfaces implementation
 * Author: Huawei OS Kernel Lab
 * Create: Wed Jun 26 15:14:11 2019
 */
#include <udk/compat.h>
#include <internal/compat.h>
#include <libhwsecurec/securec.h>
#include <hongmeng/errno.h>
#include <udk/errno.h>
#include <udk/iolib.h>
#include <udk/device.h>
#include <udk/module.h>
#include <udk/driver.h>
#include <udk/log.h>
#include <udk/bus.h>
#include <devhost/device.h>
#include <internal/driver.h>
#include <libsysif/devmgr/types.h>
#include <libdevhost/compatible.h>
#include <libhmactv/actv.h>

static const struct udk_compat_ops *compat_ops = NULL;

void udk_compat_register_ops(const struct udk_compat_ops *ops)
{
	compat_ops = ops;
}

int udk_compat_unflatten_tree(void)
{
	if (compat_ops == NULL || compat_ops->unflatten_tree == NULL) {
		return -ENOSYS;
	}

	return compat_ops->unflatten_tree();
}

int udk_compat_get_device(struct device_info *info, struct device **pdev_out)
{
	if (compat_ops == NULL || compat_ops->get_device == NULL) {
		return -ENOSYS;
	}

	return compat_ops->get_device(info, pdev_out);
}

bool udk_is_compat_client(void)
{
	return hm_actv_local_is_compat();
}

static inline struct udk_module *udk_drv_owner_of(const struct udk_driver_base *base)
{
	if (base->drv_ops->owner == NULL) {
		return NULL;
	}
	return (struct udk_module *)(*base->drv_ops->owner);
}

static int native_create(void *ctx, const char *name,
			 const struct device_create_args *args,
			 struct device_info **devinfo)
{
	struct udk_driver_base *base = (struct udk_driver_base *)ctx;
	int ret;

	if ((base == NULL) || (base->drv == NULL)) {
		return -EINVAL;
	}
	if ((base->drv_ops == NULL) || (base->drv_ops->create == NULL)) {
		return 0;
	}

	ret = udk_module_open(udk_drv_owner_of(base));
	if (ret != 0) {
		return ret;
	}

	ret = base->drv_ops->create(base->drv->ctx, name, args, devinfo);
	udk_module_close(udk_drv_owner_of(base));

	return ret;
}

static int native_bind(void *ctx, struct device_info *devinfo)
{
	struct udk_driver_base *base = (struct udk_driver_base *)ctx;
	struct udk_driver *drv = NULL;
	struct udk_device *dev = to_udk_device(devinfo);
	int ret;

	if ((base == NULL) || (base->drv == NULL) || (dev == NULL)) {
		return -EINVAL;
	}

	drv = base->drv;
	if (((drv->ops == NULL) || (drv->ops->probe == NULL))
	    && ((base->drv_ops == NULL) || (base->drv_ops->bind == NULL))) {
		return 0;
	}
	ret = udk_module_open(udk_drv_owner_of(base));
	if (ret != 0) {
		return ret;
	}
	if ((drv->ops != NULL) && (drv->ops->probe != NULL)) {
		dev->drv = drv;
		ret = drv->ops->probe(to_udk_device(devinfo));
		if (ret != 0) {
			dev->drv = NULL;
		}
	} else {
		ret = base->drv_ops->bind(base->drv->ctx, devinfo);
	}
	udk_module_close(udk_drv_owner_of(base));

	return ret;
}

static const struct hm_driver_ops g_udk_ops = {
	.create = native_create,
	.bind = native_bind,
	.owner = NULL,
};

static void devhost_udkdrv_release(hm_driver_t *drv)
{
	struct udk_driver_base *base = container_of(drv, struct udk_driver_base, hm_drv);

	if (drv->libname != NULL) {
		free(drv->libname);
		drv->libname = NULL;
	}

	if (base->drv != NULL) {
		free(base->drv);
		base->drv = NULL;
	}
	free(base);
}

static void release_driver_base(struct udk_driver_base *base)
{
	base->drv = NULL;
	free(base);
}

static int init_driver_base(struct udk_driver *drv, struct hm_driver_ops *ops)
{
	struct udk_driver_base *base = NULL;

	base = (struct udk_driver_base *)malloc(sizeof(struct udk_driver_base));
	if (base == NULL) {
		return -ENOMEM;
	}
	mem_zero_s(*base);

	dlist_init(&base->bus_node);
	base->drv_ops = ops;
	base->drv = drv;
	drv->base = base;

	return 0;
}

static int init_devhost_driver(hm_driver_t *drv, const char *libname,
			       const char *compat, size_t compat_len, void *ctx)
{
	int ret;

	drv->libname = strndup(libname, DRIVER_NAME_LEN - 1);
	if (drv->libname == NULL) {
		return -ENOMEM;
	}
	ret = devhost_driver_init(drv, &g_udk_ops, ctx);
	if (ret < 0) {
		free(drv->libname);
		return ret;
	}
	ret = devhost_driver_add_compat(drv, compat, compat_len);
	if (ret < 0) {
		/* if devhost_driver_register failed, devhost_drv_put will rollback */
		devhost_drv_put(drv);
		return ret;
	}
	ret = devhost_driver_register(drv);
	if (ret < 0) {
		/* if devhost_driver_register failed, devhost_drv_put will rollback */
		devhost_drv_put(drv);
		return ret;
	}
	/* set release at the end to confirm devhost will not release udk_driver if devhost failed */
	drv->release = devhost_udkdrv_release;

	return 0;
}

int udk_register_driver(const char *libname,
			const char *compat,
			size_t compat_len,
			struct hm_driver_ops *ops,
			void *ctx)
{
	struct udk_driver *udk_driver = NULL;
	int ret;

	if (libname == NULL || ops == NULL) {
		return -EINVAL;
	}
	/* udk_driver will free in udk_unregister_driver */
	udk_driver = (struct udk_driver *)udk_malloc(sizeof(struct udk_driver));
	if (udk_driver == NULL) {
		return -ENOMEM;
	}
	mem_zero_s(*udk_driver);
	ret = init_driver_base(udk_driver, ops);
	if (ret < 0) {
		udk_free(udk_driver);
		return ret;
	}
	ret = init_devhost_driver(&udk_driver->base->hm_drv, libname, compat, compat_len, udk_driver->base);
	if (ret < 0) {
		release_driver_base(udk_driver->base);
		free(udk_driver);
	}
	udk_driver->ctx = ctx;

	return ret;
}

int udk_unregister_driver(const char *libname)
{
	hm_driver_t *drv = NULL;
	struct compatible_string compat_str;
	int ret;

	udk_debug("start unregister driver: %s\n", libname);

	if (libname == NULL) {
		return -EINVAL;
	}
	ret = compatible_string_init_from_libname(&compat_str, libname);
	if (ret < 0) {
		return -hmerrno2posix(ret);
	}
	ret = devhost_acquire_driver(compatible_string_next(&compat_str, NULL), &drv);
	compatible_string_reset(&compat_str);
	if (ret < 0) {
		return ret;
	}
	devhost_driver_destroy(drv);

	return 0;
}

int udk_driver_register(struct udk_driver *drv, const char *compat)
{
	int ret;

	if ((drv == NULL) ||
	    ((drv->bus == NULL) && (drv->ops == NULL))) {
		return -EINVAL;
	}
	if (drv->base != NULL) {
		return -EINVAL;
	}
	ret = init_driver_base(drv, NULL);
	if (ret < 0) {
		free(drv);
		return ret;
	}
	ret = init_devhost_driver(&drv->base->hm_drv, drv->name, compat, 0, drv->base);
	if (ret < 0) {
		release_driver_base(drv->base);
		free(drv);
		return ret;
	}
	(void)udk_bus_add_driver(drv);

	return 0;
}

int udk_driver_unregister(struct udk_driver *drv)
{
	hm_driver_t *hmdrv = NULL;
	struct compatible_string compat_str;
	int ret;

	if ((drv == NULL) || (drv->name == NULL)) {
		return -EINVAL;
	}

	ret = compatible_string_init_from_libname(&compat_str, drv->name);
	if (ret < 0) {
		return -hmerrno2posix(ret);
	}
	ret = devhost_acquire_driver(compatible_string_next(&compat_str, NULL), &hmdrv);
	compatible_string_reset(&compat_str);
	if (ret < 0) {
		return ret;
	}
	udk_bus_remove_driver(drv);
	devhost_driver_destroy(hmdrv);

	return 0;
}

/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2019-2020. All rights reserved.
 * Description: Prototypes of driver in udk
 * Author: Huawei OS Kernel Lab
 * Create: Wed Aug 12 19:00:09 2020
 */
#ifndef	__UDK_DRIVER_H__
#define	__UDK_DRIVER_H__

#include <udk/bus.h>
#include <udk/errno.h>
#include <udk/device.h>
#include <udk/lib/dlist.h>
#include <devhost/device.h>
#include <libdevhost/compatible.h>

struct udk_driver_base;

struct udk_driver_ops {
	int (*probe)(struct udk_device *dev);
	void **owner;
};

struct udk_driver {
	struct udk_driver_base *base;
	const char *name;
	struct udk_driver_ops *ops;
	struct udk_bus *bus;
	void *ctx;
	/*
	 * following members only used in fusion mode
	 * fusion udk needs to record compat string and match it to
	 * find correct driver. It's done by devhost if udk as a backend.
	 */
	struct compatible_string compat;
	struct dlist_node node;
};

int udk_register_driver(const char *libname,
			const char *compat,
			size_t compat_len,
			struct hm_driver_ops *ops,
			void *ctx);
int udk_unregister_driver(const char *libname);
int udk_driver_register(struct udk_driver *drv, const char *compat);
int udk_driver_unregister(struct udk_driver *drv);

static inline int udk_driver_probe_device(struct udk_driver *drv, struct udk_device *dev)
{
	if ((drv->bus == NULL) || (drv->bus->ops.probe == NULL)) {
		return -EINVAL;
	}
	dev->drv = drv;
	return drv->bus->ops.probe(dev);
}

static inline int udk_driver_detach_device(struct udk_driver *drv, struct udk_device *dev)
{
	if ((drv->bus == NULL) || (drv->bus->ops.remove == NULL)) {
		return -EINVAL;
	}
	return drv->bus->ops.remove(dev);
}

static inline int udk_driver_match_device(struct udk_driver *drv, struct udk_device *dev)
{
	return ((drv->bus != NULL) && (drv->bus->ops.match != NULL)) ? drv->bus->ops.match(drv, dev) : 0;
}

#endif /* __UDK_DRIVER_H__ */

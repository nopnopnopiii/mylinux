/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024. All rights reserved.
 * Description: Define interface of bus
 * Author: Huawei OS Kernel Lab
 * Create: Fri Sep 27 17:05:38 CST 2024
 */

#include <udk/bus.h>

#include <udk/log.h>
#include <udk/iolib.h>
#include <udk/types.h>
#include <udk/errno.h>
#include <udk/rwlock.h>
#include <udk/driver.h>
#include <udk/device.h>
#include <udk/lib/idr.h>
#include <udk/lib/dlist.h>
#include <udk/lib/string.h>
#include <internal/device.h>
#include <internal/driver.h>
#include <libstrict/strict.h>

struct udk_bus_entry {
	struct udk_bus *bus;
	struct dlist_node drv_list;
	struct udk_rwlock *drv_lock;
	struct dlist_node dev_list;
	struct udk_rwlock *dev_lock;
};

#define bus_drv_wrlock(entry) (void)udk_rwlock_wrlock(entry->drv_lock)
#define bus_drv_rdlock(entry) (void)udk_rwlock_rdlock(entry->drv_lock)
#define bus_drv_unlock(entry) (void)udk_rwlock_unlock(entry->drv_lock)
#define bus_dev_wrlock(entry) (void)udk_rwlock_wrlock(entry->dev_lock)
#define bus_dev_rdlock(entry) (void)udk_rwlock_rdlock(entry->dev_lock)
#define bus_dev_unlock(entry) (void)udk_rwlock_unlock(entry->dev_lock)

static int driver_attach_device(struct udk_driver *drv, struct udk_device *dev)
{
	int ret;

	ret = udk_driver_match_device(drv, dev);
	if (ret <= 0) {
		if (ret < 0) {
			udk_info("Can not match bus device, return %s\n", strerror(ret));
		}
		return ret;
	}

	/* extend here to support async probe */
	return udk_driver_probe_device(drv, dev);
}

static int driver_detach_device(struct udk_driver *drv, struct udk_device *dev)
{
	int ret;

	if (dev->drv == drv) {
		ret = udk_driver_detach_device(drv, dev);
		if (ret < 0) {
			udk_info("detach device[%s] from driver[%s] failed\n", dev->name, drv->base->hm_drv.libname);
			return ret;
		}
	}

	return 0;
}

static int bus_for_each_dev(struct udk_bus_entry *entry, struct udk_driver *drv,
			    int (*fn)(struct udk_driver *__drv, struct udk_device *__dev))
{
	struct udk_device_base *base = NULL;
	int ret = 0;

	bus_dev_rdlock(entry);
	dlist_for_each_entry(base, &entry->dev_list, struct udk_device_base, bus_node) {
		ret = fn(drv, base->udkdev);
		if (ret != 0) {
			break;
		}
	}
	bus_dev_unlock(entry);

	return ret;
}

static int bus_for_each_drv(struct udk_bus_entry *entry, struct udk_device *dev,
			    int (*fn)(struct udk_driver *__drv, struct udk_device *__dev))
{
	struct udk_driver_base *base = NULL;
	int ret = 0;

	bus_drv_rdlock(entry);
	dlist_for_each_entry(base, &entry->drv_list, struct udk_driver_base, bus_node) {
		ret = fn(base->drv, dev);
		if (ret != 0) {
			break;
		}
	}
	bus_drv_unlock(entry);

	return ret;
}

int udk_bus_add_driver(struct udk_driver *drv)
{
	struct udk_bus_entry *entry = NULL;

	if ((drv == NULL) || (drv->bus == NULL) || (drv->bus->p == NULL)) {
		return -EINVAL;
	}

	entry = drv->bus->p;
	bus_drv_wrlock(entry);
	dlist_insert(&entry->drv_list, &drv->base->bus_node);
	bus_drv_unlock(entry);

	return bus_for_each_dev(entry, drv, driver_attach_device);
}

void udk_bus_remove_driver(struct udk_driver *drv)
{
	struct udk_bus_entry *entry = NULL;
	int ret;

	if ((drv == NULL) || (drv->bus == NULL) || (drv->bus->p == NULL)) {
		return;
	}
	entry = drv->bus->p;
	ret = bus_for_each_dev(entry, drv, driver_detach_device);
	if (ret < 0) {
		udk_info("detach device failed\n");
		return;
	}
	bus_drv_wrlock(entry);
	dlist_delete(&drv->base->bus_node);
	bus_drv_unlock(entry);
}

void udk_bus_probe_device(struct udk_device *dev)
{
	if ((dev == NULL) || (dev->bus == NULL) || (dev->bus->p == NULL) || (dev->base == NULL)) {
		return;
	}

	(void)bus_for_each_drv((struct udk_bus_entry *)dev->bus->p, dev, driver_attach_device);
}

int udk_bus_add_device(struct udk_device *dev)
{
	struct udk_bus_entry *entry = NULL;

	if ((dev == NULL) || (dev->bus == NULL) || (dev->bus->p == NULL) || (dev->base == NULL)) {
		return 0;
	}

	entry = dev->bus->p;
	bus_dev_wrlock(entry);
	dlist_insert(&entry->dev_list, &dev->base->bus_node);
	bus_dev_unlock(entry);

	return 0;
}

void udk_bus_remove_device(struct udk_device *dev)
{
	struct udk_bus_entry *entry = NULL;

	if ((dev == NULL) || (dev->bus == NULL) || (dev->bus->p == NULL)) {
		return;
	}
	if (dev->drv != NULL) {
		(void)udk_driver_detach_device(dev->drv, dev);
		dev->drv = NULL;
	}
	entry = dev->bus->p;
	bus_dev_wrlock(entry);
	dlist_delete(&dev->base->bus_node);
	bus_dev_unlock(entry);
}

int udk_register_bus(struct udk_bus *bus)
{
	int ret = 0;
	struct udk_bus_entry *entry = NULL;

	if (bus == NULL) {
		ret = -EINVAL;
		goto para_fail;
	}

	entry = (struct udk_bus_entry *)udk_malloc(sizeof(struct udk_bus_entry));
	if (entry == NULL) {
		ret = -ENOMEM;
		goto entry_fail;
	}
	entry->drv_lock = udk_rwlock_alloc();
	if (entry->drv_lock == NULL) {
		ret = -ENOMEM;
		goto drv_fail;
	}
	entry->dev_lock = udk_rwlock_alloc();
	if (entry->dev_lock == NULL) {
		ret = -ENOMEM;
		goto dev_fail;
	}
	dlist_init(&entry->drv_list);
	dlist_init(&entry->dev_list);

	entry->bus = bus;
	bus->p = entry;

	return 0;
dev_fail:
	udk_rwlock_destroy(entry->drv_lock);
drv_fail:
	udk_free(entry);
entry_fail:
para_fail:
	return ret;
}

/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024. All rights reserved.
 * Description: Declare interface of bus
 * Author: Huawei OS Kernel Lab
 * Create: Fri Sep 27 11:16:10 CST 2024
 */

#ifndef __INCLUDE_UDK_BUS_H__
#define __INCLUDE_UDK_BUS_H__

struct udk_device;
struct udk_driver;

struct udk_bus_ops {
	int (*match)(struct udk_driver *drv, struct udk_device *dev);
	int (*probe)(struct udk_device *dev);
	int (*remove)(struct udk_device *dev);
};

struct udk_bus {
	const char *name;
	const char *devname;
	struct udk_bus_ops ops;

	/* private data for udk */
	void *p;
};

int udk_register_bus(struct udk_bus *bus);
int udk_bus_add_driver(struct udk_driver *drv);
void udk_bus_remove_driver(struct udk_driver *drv);
int udk_bus_add_device(struct udk_device *dev);
void udk_bus_probe_device(struct udk_device *dev);
void udk_bus_remove_device(struct udk_device *dev);

#endif /* __INCLUDE_UDK_BUS_H__ */

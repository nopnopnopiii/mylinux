/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024. All rights reserved.
 * Description: Declare interface of driver
 * Author: Huawei OS Kernel Lab
 * Create: Thu Oct 31 12:05:30 CST 2024
 */

#ifndef __UDK_INTERNAL_DRIVER_H__
#define __UDK_INTERNAL_DRIVER_H__

#include <udk/driver.h>
#include <devhost/device.h>

struct udk_driver_base {
	hm_driver_t hm_drv;
	struct hm_driver_ops *drv_ops;

	struct dlist_node bus_node;
	struct udk_driver *drv;
};

#endif /* __UDK_INTERNAL_DRIVER_H__ */

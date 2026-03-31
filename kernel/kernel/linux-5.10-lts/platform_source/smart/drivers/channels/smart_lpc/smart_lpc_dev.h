/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2017-2021. All rights reserved.
 * Description: dev drvier to communicate with sensorhub lpc app
 * Create: 2024-11-30
 */
 
#ifndef __LINUX_CONTEXTHUB_LPC_H__
#define __LINUX_CONTEXTHUB_LPC_H__
#include <linux/types.h>
#include <platform_include/smart/linux/base/ap/hts_lite/hts_lite_comm.h>
/* ioctl cmd define */
#define LPC_IO                         0xBB
 
#define LPC_IOCTL_CREATE_SESSION       _IOW(LPC_IO, 0xD1, short)
#define LPC_IOCTL_START_SESSION        _IOW(LPC_IO, 0xD2, short)
#define LPC_IOCTL_SET_NODE_CONFIG      _IOW(LPC_IO, 0xD3, short)
#define LPC_IOCTL_STOP_SESSION         _IOW(LPC_IO, 0xD4, short)
#define LPC_IOCTL_DESTROY_SESSION      _IOW(LPC_IO, 0xD5, short)
#define LPC_IOCTL_UPDATE_NODE_CONFIG   _IOW(LPC_IO, 0xD6, short)

struct lpc_upload_t {
	u32 session_id;
	u32 notify_type;
	u32 notify_len;
	u32 reserved;
};
 
#endif
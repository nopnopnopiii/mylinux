/*
 * Copyright (c) 2025-2025 Huawei Device Co., Ltd.
 * Get account memory infomation
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 */
#ifndef DFX_RESOURCE_DETECTOR_IOCTL_COMMON_H
#define DFX_RESOURCE_DETECTOR_IOCTL_COMMON_H
#include <linux/types.h>
#include <linux/poll.h>
#include "common_core.h"
#include "sysload_detector_interface.h"

#define SUMMARY_LOG_BASE 'S'
#define GET_SUMMARY_LOG _IOWR(SUMMARY_LOG_BASE, 0x01, int32_t)
#define IOCTL_SET_MONITOR_PARAMS _IOW(SUMMARY_LOG_BASE, 0x02, int32_t)
#define IOCTL_START_RUN_MAIN_WORK _IO(SUMMARY_LOG_BASE, 0x03)
#define GET_PROC_DMA_INFO _IOWR(SUMMARY_LOG_BASE, 0x04, int32_t)

int read_summary_log(unsigned long arg);
int read_dma_info(unsigned long arg);
#endif /* DFX_RESOURCE_DETECTOR_IOCTL_COMMON_H */

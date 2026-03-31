/*
 * hts_ipc.c
 *
 * hts ipc
 *
 * Copyright (c) 2024-2024 Huawei Technologies Co., Ltd.
 *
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

#include "hts_ipc.h"
#include <linux/types.h>
#include <linux/notifier.h>
#include <liblinux/pal.h>
#include <platform_include/basicplatform/linux/ipc_rproc.h>
#include "hts_kernel_log.h"
#include "hts_interface.h"
#include "sd_proxy.h"

#define SYS_IPC_CORE_AP 0
#define SYS_IPC_CORE_M3 2
#define IPC_MSG_LEN 2
#define MAILBOX_ID 17

struct ipc_config {
	/* Mailbox number */
	uint32_t mailbox_num;
	/* Source core number */
	uint32_t source;
	/* Target core number */
	uint32_t dest;
	rproc_id_t rproc_id;
};

enum ipc_spec{
	IPC_SEND_M3 = 0,
	IPC_MAX_NUM
};

static struct ipc_config g_ipc_config[IPC_MAX_NUM] = {
    {
        MAILBOX_ID,
        SYS_IPC_CORE_M3,
        SYS_IPC_CORE_AP,
        IPC_ACPU_LPMCU_MBX_1
    }
};
static struct notifier_block g_rx_nb;

static int ipc_int_handler(struct notifier_block *nb, unsigned long len,
	void *mbox_msg)
{
	int ret;
    hts_drv_warn("ipc_int_handler enter\n");
    ret = liblinux_pal_proxy_udk_invoke(PAL_PROXY_COMBINE_CMD(UDK_HTS_MAJOR_CMD, UDK_SD_PROXY_MINOR_CMD_FFRT_HTS_IPC_CALLBACK),
		NULL, 0, NULL, 0);
    if (ret != 0) {
		hts_drv_err("ioctl failed, ret = %d\n", ret);
		return -1;
	}
	return 0;
}

int hts_m3_ipc_mbox_init(void)
{
    int ret;
	hts_drv_warn("hts_m3_ipc_mbox_init\n");
	g_rx_nb.next = NULL;
	g_rx_nb.notifier_call = ipc_int_handler;
    /* register the rx notify callback */
	ret = RPROC_MONITOR_REGISTER(g_ipc_config[IPC_SEND_M3].rproc_id, &g_rx_nb);
	if (ret != 0)
		hts_drv_err("rproc monitor register failed, ret = %d\n", ret);

	return ret;
}

void hts_m3_ipc_mbox_deinit(void)
{
	hts_drv_warn("hts_m3_ipc_mbox_deinit\n");
	RPROC_MONITOR_UNREGISTER(g_ipc_config[IPC_SEND_M3].rproc_id, &g_rx_nb);
}

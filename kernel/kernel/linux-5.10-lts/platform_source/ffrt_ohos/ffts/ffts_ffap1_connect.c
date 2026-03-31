/*
 * ffts_ffap1_connect.c
 *
 * Copyright (c) 2023-2030 Huawei Technologies Co., Ltd.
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
#include "ffts_ffap1_connect.h"
#include <linux/errno.h>
#include <linux/fs.h>
#include <linux/kernel.h>
#include <linux/mutex.h>
#include <liblinux/pal.h>
#include "sd_proxy.h"
#include "ffts_kernel_log.h"
#include "ffts_black_box.h"
#include "ffts_interface.h"

hw_ffap1_connect_cb g_ffap1_connect_cb[FFTS_HW_MAX];
struct mutex g_connect_cb_lock;

void ffts_init_connect_cb_lock(void) {
    mutex_init(&g_connect_cb_lock);
}

void ffts_destroy_connect_cb_lock(void) {
    mutex_destroy(&g_connect_cb_lock);
}

int ffts_ffap1_cb_regist(void* connect_cb, void* disconnect_cb, ffts_hw_t hw_type)
{
	int ret;
	cond_return_error(hw_type >= FFTS_HW_MAX, -1, "hw type %d is invalid\n", hw_type);
	cond_return_error(connect_cb == NULL || disconnect_cb == NULL, -1, "connect_cb or disconnect_cb is null\n");

	mutex_lock(&g_connect_cb_lock);
	ret = liblinux_pal_proxy_udk_invoke(PAL_PROXY_COMBINE_CMD(UDK_FFTS_MAJOR_CMD,
		CMD_FFTS_FFAP1_CB_REGIST), &hw_type, sizeof(ffts_hw_t), NULL, 0);
	cond_goto_error(ret != 0, proxy_udk_invoke_fail, ret, -1, "call ffap1 cb register failed, ret = %d\n", ret);

	g_ffap1_connect_cb[hw_type].connect_cb = connect_cb;
	g_ffap1_connect_cb[hw_type].disconnect_cb = disconnect_cb;
	mutex_unlock(&g_connect_cb_lock);
	return 0;

proxy_udk_invoke_fail:
	mutex_unlock(&g_connect_cb_lock);
    return ret;
}
EXPORT_SYMBOL(ffts_ffap1_cb_regist);
 
int ffts_ffap1_cb_unregist(ffts_hw_t hw_type)
{
	int ret;
	cond_return_error(hw_type >= FFTS_HW_MAX, -1, "hw type %d is invalid", hw_type);

	mutex_lock(&g_connect_cb_lock);
	ret = liblinux_pal_proxy_udk_invoke(PAL_PROXY_COMBINE_CMD(UDK_FFTS_MAJOR_CMD,
		CMD_FFTS_FFAP1_CB_UNREGIST), &hw_type, sizeof(ffts_hw_t), NULL, 0);
	cond_goto_error(ret != 0, proxy_udk_invoke_fail, ret, -1, "call ffap1 cb unregister failed, ret = %d\n", ret);

	g_ffap1_connect_cb[hw_type].connect_cb = NULL;
	g_ffap1_connect_cb[hw_type].disconnect_cb = NULL;
	mutex_unlock(&g_connect_cb_lock);
	return 0;

proxy_udk_invoke_fail:
	mutex_unlock(&g_connect_cb_lock);
    return ret;
}
EXPORT_SYMBOL(ffts_ffap1_cb_unregist);

int ffts_udk_invoke_ffap1_connect_cb(void *rd, size_t rd_size)
{
	unsigned long bytes_remain = 0;
	ffts_hw_t hw_type = 0;
	int ret;

	if (rd == NULL || rd_size != sizeof(ffts_hw_t)) {
		ffts_drv_err("arg is invalid, rd_size = %u, ffts_hw_t size = %u\n", rd_size, sizeof(ffts_hw_t));
		return -1;
	}
	mutex_lock(&g_connect_cb_lock);
    bytes_remain = copy_from_user(&hw_type, (void __user *)(uintptr_t)rd, rd_size);
	cond_goto_error(bytes_remain != 0, copy_from_user_fail, ret, -EFAULT, 
		"fail to copy ffts_udk_invoke_ffap1_connect_cb, bytes_remain = %lu\n", bytes_remain);
	cond_goto_error(g_ffap1_connect_cb[hw_type].connect_cb == NULL, copy_from_user_fail, ret, -EFAULT,
		"connect_cb is NULL\n");

	g_ffap1_connect_cb[hw_type].connect_cb();
	mutex_unlock(&g_connect_cb_lock);
	ffts_drv_warn("invoke ffap1 connect cb end\n");
	return 0;

copy_from_user_fail:
    mutex_unlock(&g_connect_cb_lock);
    return ret;
}
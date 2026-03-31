/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: udk dfx header.
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr 21 16:55:50 2025
 */

#ifndef __UDK_DFX_H__
#define __UDK_DFX_H__

#include <stdint.h>
#include <stddef.h>
#include <libstrict/strict.h>

#include <udk/block/udk_block.h>

struct udk_dfx_command;
int udk_dfx_stats_reaper(const char *comp_name, char *buf, size_t len);
int udk_dfx_send_command(const char *type, int cmd_id);

int udk_dfx_module_register(const char *name);

int udk_dfx_io_init(void);
int udk_dfx_io_register_process(int pid);
void udk_dfx_collect_io(struct udk_bio *bio);

/* caller can obtain mem_usage through callback function */
typedef int (*udk_dfx_mem_usage_callback)(void *ctx, const char *name, uint64_t mem_usage);
void udk_dfx_module_obtain_mem_usage(udk_dfx_mem_usage_callback fn, void *ctx);
/* memory dfx */
void udk_dfx_collect_malloc(const char *name, size_t size);
void udk_dfx_collect_free(const char *name, size_t size);

int udk_dfx_abnormal_io_init(void);
void udk_dfx_collect_io_latency(struct udk_bio *bio);

#endif /* __UDK_DFX_H__ */

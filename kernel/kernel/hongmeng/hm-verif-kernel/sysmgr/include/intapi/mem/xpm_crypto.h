/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: XPM mode header
 * Author: Huawei OS Kernel Lab
 * Create: Wed Jun 4 20:42:00 2025
 */

#ifndef SYSMGR_MEMMGR_XPM_CRYPTO_H
#define SYSMGR_MEMMGR_XPM_CRYPTO_H

#include <hmkernel/types.h>
#include <intapi/ctrlmem/kobjs/fsverity.h>

#ifndef SHA256_BLOCK_SIZE
#define SHA256_BLOCK_SIZE       __CTRLMEM_FSVERITY_SHA256_BLOCK_SIZE
#endif

#define COMPUTING_SHA256_ONCE 2
#define FIRST_INDEX_ZERO 0
#define SECOND_INDEX_ONE 1

#define ROUND_UP(n, d)	(((n) + (d) - 1) / (d))

#define MODE_DOUBLE_COMPUTE 1
#define MODE_SINGLE_COMPUTE 2

struct xpm_crypto_args {
		const __u8 *src[COMPUTING_SHA256_ONCE];
		size_t src_size;
		__u8 *dst[COMPUTING_SHA256_ONCE];
		size_t dst_size;
		const __u8 *salt;
		size_t salt_size;
		int mode;
};

int __hash_sha256_fsverity(struct xpm_crypto_args *args);

#endif

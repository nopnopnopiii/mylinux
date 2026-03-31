/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description: per-file verity
 * Author: Huawei OS Kernel Lab
 * Create: Fri Feb 3 09:36:49 UTC 2023
 */

#ifndef __VFS_VERITY_U_H
#define __VFS_VERITY_U_H

#include <sys/ioctl.h>
#include <hongmeng/types.h>

#define FS_VERITY_HASH_ALG_SHA256	1
#define FS_VERITY_HASH_ALG_SHA512	2

#define CODE_SIGN_VERSION	5

#define FS_VERITY_METADATA_TYPE_MERKLE_TREE	1
#define FS_VERITY_METADATA_TYPE_DESCRIPTOR	2
#define FS_VERITY_METADATA_TYPE_SIGNATURE	3

struct fsverity_enable_arg {
	uint32_t version;
	uint32_t hash_algorithm;
	uint32_t block_size;
	uint32_t salt_size;
	uint64_t salt_ptr;
	uint32_t sig_size;
	uint32_t __reserved1;
	uint64_t sig_ptr;
	uint64_t __reserved2[11];
};

struct code_sign_enable_arg {
	uint32_t version;
	uint32_t hash_algorithm;
	uint32_t block_size;
	uint32_t salt_size;
	uint64_t salt_ptr;
	uint32_t sig_size;
	uint32_t __reserved1;
	uint64_t sig_ptr;
	uint64_t __reserved2[5];
	uint32_t __reserved3;
	uint32_t pgtypeinfo_size; /* size of page type info in number of bits */
	uint64_t pgtypeinfo_offset; /* page type info offset */
	uint64_t tree_offset;
	uint64_t root_hash_ptr;
	uint64_t data_size;
	uint32_t flags;
	uint32_t cs_version;
};

struct fsverity_digest {
	uint16_t digest_algorithm;
	uint16_t digest_size; /* input/output */
	uint8_t digest[];
};

#define FSVERITY_DEBUG_DISABLE_RDONLY_PROTECT 1
#define FSVERITY_DEBUG_ENABLE_RDONLY_PROTECT 2
#define FSVERITY_DEBUG_READ_INFO 3
#define FSVERITY_DEBUG_SET_VNODE_SIZE 4

struct fsverity_debug_arg {
	uint8_t op;
	uint64_t buf_ptr;
	uint64_t pow_ptr;
};

struct fsverity_debug_info {
	uint64_t verified_datasize;
	uint64_t vnode_size;
	uint64_t merkle_tree_size;
	uint64_t code_offset;  // offset in file
	uint64_t code_size;
	uint32_t dloc_size;
};

#define FS_IOC_ENABLE_VERITY	_IOW('f', 133, struct fsverity_enable_arg)
#define FS_IOC_MEASURE_VERITY	_IOWR('f', 134, struct fsverity_digest)
#define FS_IOC_READ_VERITY_METADATA _IOWR('f', 135, struct fsverity_read_metadata_arg)
#define FS_IOC_DEBUG_VERITY _IOW('f', 136, struct fsverity_debug_arg)
#define FS_IOC_ENABLE_CODE_SIGN	_IOW('f', 200, struct code_sign_enable_arg)

struct fsverity_read_metadata_arg {
	__u64 metadata_type;
	__u64 offset;
	__u64 length;
	__u64 buf_ptr;
	__u64 __reserved;
};

#endif

/*
* Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
* Description: HDPE core definitions
* Author: 2012 CSPL
* Create: Wed May 14 16:45:00 2025
*/

#ifndef LIBHMHDPE_HDPE_DEF_H
#define LIBHMHDPE_HDPE_DEF_H

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/types.h>
#include <libhmlog/hmlog.h>
#include <libhmsync/raw_rwlock.h>

#include <libsec/cred.h>
#include <libsec/module.h>
#include <libsec/pac.h>

#include <libhmhdpe/hdpe_pac.h>

#define MAX_POLICY_SIZE         (128 * 1024)
#define MAX_EVALUATION_DEPTH    256
#define MAX_PATH_LENGTH         4096
#define STRING_POOL_SIZE        65535
#define MAX_STRING              1024
#define MAX_GRAPH_SIZE          4096
#define MAX_MULTI_ARG_SIZE      4096
#define UINT64_LEN              64

#define ENCAPS_BITARRAY_SIZE    128
#define PATH_BITARRAY_SIZE      128
#define ENCAPS_BITARRAY_SIZE_UL 2
#define PATH_BITARRAY_SIZE_UL   2
#define HDPE_ENCAPS_OFFSET      10000

#define OP_FILE_IOCTL                   0
#define OP_FILE_LINK                    1
#define OP_FILE_MOVE                    2
#define OP_FILE_SYMLINK                 3
#define OP_FILE_READ_DATA               4
#define OP_FILE_READ_METADATA           5
#define OP_FILE_READ_XATTR              6
#define OP_FILE_WRITE_CREATE            7
#define OP_FILE_WRITE_DATA              8
#define OP_FILE_WRITE_UNLINK            9
#define OP_FILE_WRITE_XATTR             10
#define OP_FILE_SEARCH                  11
#define OP_FILE_EXECUTE                 12
#define OP_FILE_MAP                     13
#define OP_FILE_PIDMEM                  14
#define OP_SOCKET_CREATE                15
#define OP_SOCKET_IOCTL                 16
#define OP_SOCKET_BIND                  17
#define OP_SOCKET_GETOPT                18
#define OP_SOCKET_SETOPT                19
#define OP_SOCKET_CONNECT               20
#define OP_SOCKET_SENDMSG               21
#define OP_SOCKET_RECVMSG               22
#define OP_SOCKET_UNIX_STREAM_CONNECT   23
#define OP_DEVHOST_IOCTL                24
#define OP_SYS_DEBUG                    25
#define OP_SYS_PTRACE                   26
#define OP_SIGNAL                       27
#define OP_SYS_TRACEME                  28
#define OP_COUNT                        (OP_SYS_TRACEME + 1)

#define FILTER_INVALID              0
#define FILTER_PATH_RADIX           1
#define FILTER_PATH_LITERAL         2
#define FILTER_PATH_PREFIX          3
#define FILTER_SUBPATH              4
#define FILTER_XATTR                5
#define FILTER_XATTR_PREFIX         6
#define FILTER_SOCKET               7
#define FILTER_SOCKET_SPECS         8
#define FILTER_SIGNAL               9
#define FILTER_IOCTL_SPECS          10
#define FILTER_DEV_NAME             11
#define FILTER_DEV_SPECS            12
#define FILTER_PROC_ENCAPS          13
#define FILTER_PROC_PSL             14
#define FILTER_REQUIRE_ENCAPS       15
#define FILTER_REQUIRE_PSL          16
#define FILTER_PROC_ID_TYPE         17
#define FILTER_REQUIRE_ID_TYPE      18
#define FILTER_PROC_UID_LT          19
#define FILTER_REQUIRE_UID_LT       20
#define FILTER_PROC_UID_GT          21
#define FILTER_REQUIRE_UID_GT       22
#define FILTER_COUNT                (FILTER_REQUIRE_UID_GT + 1)

#define HDPE_OPERATION_SIZE     OP_COUNT
#define HDPE_FILTER_SIZE        FILTER_COUNT

#define FILTER_MAP_SIZE         FILTER_COUNT
#define OPERATION_MAP_SIZE      OP_COUNT

#define NODE_TYPE_ALLOW         0
#define NODE_TYPE_DENY          1
#define NODE_TYPE_NONTERMINAL   2
#define NODE_TYPE_MISMATCH      3
#define NODE_TYPE_INVALID       4

typedef struct {
	uint32_t key;
	uint32_t value;
} multi_arguments;

typedef struct {
	char *ch;
	uint16_t *offsets;
	uint16_t ch_len;
	uint16_t offsets_len;
} string_pool;

typedef struct {
	multi_arguments *multi_args;
	uint16_t multi_arg_len;
} multiarg_pool;

typedef struct s_radix_node {
	uint16_t key_len;
	uint32_t key_offset;

	uint16_t parent_offset;

	uint16_t num_children;
	uint16_t array_offset;

	uint64_t rids[2];
} __attribute__((packed)) s_radix_node;

typedef struct {
	s_radix_node *radix_nodes;
	uint16_t *child_array;
	char *keys;
	uint64_t radix_tree_size;
	uint16_t radix_node_number;
	uint16_t radix_child_number;
	uint32_t radix_keys_number;
} radix_tree_pool;

typedef struct hdpe_filter_pool {
	string_pool literal_layer;
	multiarg_pool multi_arg_layer;
	radix_tree_pool radix_tree_layer;
} hdpe_pool_t;

typedef struct {
	unsigned int string_pool_offsets;
	unsigned int string_pool_layer_start;
	unsigned int multi_arg_layer_start;
	unsigned int cnode_layer_start;
	unsigned int serialized_combined_radix_node_layer_start;

	/* used for app info */
	uint64_t    magic_number;

	/* store op array for the app */
	unsigned short op[OP_COUNT];

	unsigned short string_pool_offsets_number;
	unsigned short string_pool_layer_size;
	unsigned short multi_arg_total_number;
	unsigned short cnode_total_number;

	/* radix tree */
	unsigned short radix_tree_node_number;
	unsigned short radix_tree_child_number;
	unsigned int radix_tree_key_size;
	uint64_t radix_tree_total_size;
} __attribute__((packed)) binary_metadata;

/* definition of graph node */
typedef struct hdpe_node_s {
	uint8_t node_type;
	uint8_t filter_type;
	uint16_t filter_param;
	uint16_t match_offset;
	uint16_t mismatch_offset;
} hdpe_node_t;

typedef struct hdpe_graph_s {
	hdpe_node_t *nodes;
	uint16_t nodes_len;
	uint16_t op[OP_COUNT];
} hdpe_graph_t;

typedef struct encaps_caps_s {
	uint32_t encaps;
	uint16_t psl;
	uint64_t cap_bitmap;
} encaps_caps_t;

typedef struct hdpe_caplist_s {
	uint32_t len;
	encaps_caps_t *items;
} hdpe_caplist_t;

typedef struct hdpe_policy_s {
	__sec_data(hdpe, ptr) hdpe_graph_t *graph;
	__sec_data(hdpe, ptr) hdpe_pool_t *pool;
	__sec_data(hdpe, ptr) hdpe_caplist_t *caplist;
} hdpe_policy_t;

struct hdpe_state {
	hdpe_policy_t policy;
	struct raw_mutex policy_lock;
	struct raw_mutex load_lock;
	struct raw_mutex load_fallback_lock;
};


#define HDPE_BITS_PER_LONG 64
#define HDPE_BITS_TO_LONGS(bits) (((bits) + HDPE_BITS_PER_LONG - 1) / HDPE_BITS_PER_LONG)

/* calculate the array index of x */
#define ARR_INDEX(x) ((x)>>6)

/* calculate the bit index of x */
#define BIT_INDEX(x) ((x)&63)

/* Set or clear a bit at a specific index in the bit array */
static inline void bitarray_putbit(uint64_t *array, size_t index, int bit)
{
	if (bit & 1) {
		array[ARR_INDEX(index)] |= (1ULL << BIT_INDEX(index));
	} else {
		array[ARR_INDEX(index)] &= ~(1ULL << BIT_INDEX(index));
	}
}

/* Perform bitwise OR with another bitmap (result stored in the first bitmap) */
static inline void bitmap_or(uint64_t *bitmap1, const uint64_t *bitmap2, size_t size)
{
	for (size_t i = 0; i < HDPE_BITS_TO_LONGS(size); i++) {
		bitmap1[i] |= bitmap2[i];
	}
}

/* Check if bitmap bitwise AND reults in zero */
static inline int bitmap_and_is_zero(const uint64_t *bitmap1, const uint64_t *bitmap2, size_t size)
{
	for (size_t i = 0; i < HDPE_BITS_TO_LONGS(size); i++) {
		if ((bitmap1[i] & bitmap2[i]) != 0) {
			return 0;
		}
	}
	return 1;
}

#endif

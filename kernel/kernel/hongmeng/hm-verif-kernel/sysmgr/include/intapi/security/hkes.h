/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Inner interface of hkes
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr 14 11:41:50 2025
 */
#ifndef INTAPI_HKES_H
#define INTAPI_HKES_H

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#include <lib/dlist.h>
#include <libhwsecurec/securec.h>

#include <vfs_dev_hkes.h>

struct hkes_client;
struct hkes_filter;
struct hkes_raw_event;
struct hkes_event;

struct hkes_filter_ruleset_node {
	struct dlist_node node;
	uint64_t id;
	struct hkes_filter_ruleset ruleset;
};

struct hkes_string_p {
	size_t len;
	const char *str;
};

enum hkes_path_type {
	HKES_PATH_TYPE_UNINIT = 0,
	HKES_PATH_TYPE_APP,
	HKES_PATH_TYPE_USER,
	HKES_PATH_TYPE_EXTERNAL,
	HKES_PATH_TYPE_NONE
};

struct hkes_path {
	struct hkes_string_p str;
	enum hkes_path_type type;
};

/*
 * note: event basic part will copy to client directly, should only place some
 * number metadatas (fixed and small length), like uid, gid and so on.
 *
 * other fields place variable and long length metadatas, like path.
 * if this raw_event need send to any client, those metadatas should packed into
 * json. event trigger control other fields' life cycle, and should only ensure
 * would not free before the event is send to the client (before hkes_event_send
 * called).
 */
struct hkes_raw_event_open {
	struct hkes_event_open basic;
	struct hkes_path path;
	struct hkes_string_p comm;
	struct hkes_string_p tcomm;
	struct hkes_string_p pcomm;
	struct hkes_string_p cmdline;
};

struct hkes_raw_event_creat {
	struct hkes_event_creat basic;
	struct hkes_path path;
	struct hkes_string_p comm;
	struct hkes_string_p tcomm;
	struct hkes_string_p pcomm;
	struct hkes_string_p cmdline;
};

struct hkes_raw_event_unlink {
	struct hkes_event_unlink basic;
	struct hkes_path path;
	struct hkes_string_p comm;
	struct hkes_string_p tcomm;
	struct hkes_string_p pcomm;
	struct hkes_string_p cmdline;
};

struct hkes_raw_event_setxattr {
	struct hkes_event_setxattr basic;
	struct hkes_string_p name;
	struct hkes_path path;
	struct hkes_string_p file_oldxattr;
	struct hkes_string_p file_newxattr;
	struct hkes_string_p comm;
	struct hkes_string_p tcomm;
	struct hkes_string_p pcomm;
	struct hkes_string_p cmdline;
};

struct hkes_raw_event_removexattr {
	struct hkes_event_removexattr basic;
	struct hkes_string_p name;
	struct hkes_path path;
	struct hkes_string_p comm;
	struct hkes_string_p tcomm;
	struct hkes_string_p pcomm;
	struct hkes_string_p cmdline;
	struct hkes_string_p file_oldxattr;
};

struct hkes_raw_event_rename {
	struct hkes_event_rename basic;
	struct hkes_path oldpath;
	struct hkes_path newpath;
	struct hkes_string_p comm;
	struct hkes_string_p tcomm;
	struct hkes_string_p pcomm;
	struct hkes_string_p cmdline;
};

struct hkes_raw_event_lib_no_signed {
	struct hkes_event_lib_no_signed basic;
	struct hkes_path path;
};

struct hkes_raw_event_cert_not_found {
	struct hkes_event_cert_not_found basic;
	struct hkes_path path;
	struct hkes_string_p subject;
	struct hkes_string_p issuer;
};

struct hkes_raw_event_ugc {
	struct hkes_event_ugc basic;
	struct hkes_path path;
};

struct hkes_raw_event_binary_load {
	struct hkes_event_binary_load basic;
	struct hkes_path path;
};

struct hkes_raw_event_quarantine {
	struct hkes_event_quarantine basic;
	struct hkes_path path;
};

int hkes_init(void);
int hkes_client_alloc(struct hkes_client **client);
void hkes_client_free(struct hkes_client *client);
int hkes_client_init(struct hkes_client *client, const struct hkes_client_init *init);
bool hkes_client_is_ready(const struct hkes_client *client);
uint32_t hkes_client_receiving_cnt(const struct hkes_client *client);
int hkes_client_wait(const struct hkes_client *client);
/*
 * hkes_client_event_recv: copy event to xact caller
 * return value:
 *   - success: write size
 *   - failed: errno
 */
int hkes_client_event_recv(struct hkes_client *client, struct hkes_client_event *uevent, size_t ulen);
int hkes_client_event_answer(struct hkes_client *client, uint64_t event_id, bool allow);
int hkes_client_config_query(struct hkes_client *client, struct hkes_client_config *config);
int hkes_client_config_set(struct hkes_client *client, const struct hkes_client_config *config);
/*
 * The parameter "ruleset" must be obtained from the heap using `malloc` or `calloc`.
 * If `hkes_client_filter_add` is successful, ownership of "node" is transferred to the callee "hkes".
 * In case of failure, ownership remains with the caller.
 * Return value:
 *  - succ: return ruleset index (>=0)
 *  - fail: return errno (<0)
 */
int hkes_client_filter_add(struct hkes_client *client, struct hkes_filter_ruleset_node *node);
int hkes_client_filter_del(struct hkes_client *client, uint64_t id);
int hkes_client_filter_clear(struct hkes_client *client);

/*
 * The parameter "json" must be obtained from the heap using `malloc` or `calloc`.
 * If `hkes_event_new` is successful, ownership of "ruleset" is transferred to the callee "hkes".
 * In case of failure, ownership remains with the caller.
 */
struct hkes_raw_event *hkes_event_new(enum hkes_event_type type, void *detail);
int hkes_event_send(struct hkes_raw_event *event);
int hkes_event_wait(struct hkes_raw_event *event);
void hkes_event_get(struct hkes_raw_event *event, uint64_t flags);
void hkes_event_put(struct hkes_raw_event *event, uint64_t flags);

bool hkes_event_source_is_enabled(enum hkes_event_type type);

#define hkes_debug(msg, ...)	hm_debug("[hkes][D]: " msg, ##__VA_ARGS__)
#define hkes_info(msg, ...)	hm_info("[hkes][I]: " msg, ##__VA_ARGS__)
#define hkes_error(msg, ...)	hm_error("[hkes][E]: " msg, ##__VA_ARGS__)
#define hkes_panic(msg, ...)	hm_panic("[hkes][P]: " msg, ##__VA_ARGS__)
#endif

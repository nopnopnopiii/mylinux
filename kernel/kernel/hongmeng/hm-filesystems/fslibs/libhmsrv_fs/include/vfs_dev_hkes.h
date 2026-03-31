/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Device header file for hkes
 * Author: Huawei OS Kernel Lab
 * Create: Fri Apr 11 15:25:17 2025
 */

#ifndef VFS_DEV_HKES_H
#define VFS_DEV_HKES_H

#include <time.h>
#include <limits.h>
#include <stdint.h>
#include <stdbool.h>
#include <sys/ioctl.h>
#include <sys/types.h>

#include <vfs_dev_hkes_helper.h>

#define DEV_HKES_MINOR 0x24
#define HM_HKES_IOCTL_BASE	'e'

enum {
	HM_HKES_CMD_INIT = 1,
	HM_HKES_CONFIG_GET,
	HM_HKES_CONFIG_SET,
	HM_HKES_FILTER_ADD,
	HM_HKES_FILTER_DEL,
	HM_HKES_FILTER_CLEAR,
	HM_HKES_CMD_EVENT_TRIGGER,
};

/* client config */
enum hkes_client_config_type {
	HKES_CLIENT_CONFIG_VERSION = 0, /* read-only */
	HKES_CLIENT_CONFIG_FLAGS,
	HKES_CLIENT_CONFIG_SUBSCRIBE,
	HKES_CLIENT_CONFIG_MUTE,
	HKES_CLIENT_CONFIG_EVENTS_COUNT, /* read-only */
	HKES_CLIENT_CONFIG_EVENTS_MAX,
	HKES_CLIENT_CONFIG_TIMEOUT, /* read-only */
	HKES_CLIENT_CONFIG_GATEKEEPER_TIMEOUT, /* only gatekeeper can write */
	HKES_CLIENT_CONFIG_READ_TIMEOUT,
};

/* client api version */
enum {
	HKES_VERSION_0 = 0
};

/*
 * client flags
 * note: NOMATCH_NOTIFY and NOMATCH_AUTH are mutually exclusive
 * and cannot be set simultaneously.
 */
#define HKES_CLIENT_FLAG_NOMATCH_NOTIFY		(1U << 0)
#define HKES_CLIENT_FLAG_NOMATCH_AUTH		(1U << 1)
#define HKES_CLIENT_FLAG_TIMEOUT_DENY		(1U << 2)
#define HKES_CLIENT_FLAG_EVENTS_MAX_DENY	(1U << 3)
#define HKES_CLIENT_FLAG_ABORT_DENY		(1U << 4)
#define HKES_CLIENT_FLAG_MASK			((1U << 5) - 1)

#define HKES_RULE_COUNT_PER_RULESET_MAX	64U
#define HKES_RULE_STR_MAX		1024U
#define HKES_RULESET_PRIORITY_MAX	1U

#define hkes_ruleset_size(count) sizeof(struct hkes_filter_ruleset) + sizeof(struct hkes_filter_rule) * (count)

/* filter */
enum hkes_filter_type {
	HKES_FILTER_TYPE_NOTIFY = 0,
	HKES_FILTER_TYPE_AUTH,
	HKES_FILTER_TYPE_DROP,
	HKES_FILTER_TYPE_MAX
};

enum hkes_filter_operation {
	HKES_OP_EQ = 0,	/* == */
	HKES_OP_NE,	/* != */
	HKES_OP_LT,	/* <  */
	HKES_OP_LE,	/* <= */
	HKES_OP_GT,	/* >  */
	HKES_OP_GE,	/* >= */

	HKES_OP_AND,	/* &, number only */
	HKES_OP_PRE,	/* prefix match, string only */
	HKES_OP_SUF,	/* suffix match, string only */
	HKES_OP_PRESET, /* current only string type has preset rules */
	HKES_OP_INVALID
};

enum hkes_filter_preset {
	HKES_FILTER_PRESET_PATH_APP = 0,	/* /data/app/el[1-5]/[userid]/base/ */
	HKES_FILTER_PRESET_PATH_USER,		/* /data/service/el[0-5]/[userid]/hmdfs/account/files/ */
	HKES_FILTER_PRESET_PATH_EXTERNAL,	/* /mnt/data/external/ (USB) */
	HKES_FILTER_PRESET_MAX
};

enum hkes_filter_operand {
	HKES_OPERAND_NUM_START = 0,

	HKES_OPERAND_EVENT_TYPE,
	HKES_OPERAND_PID,
	HKES_OPERAND_TID,
	HKES_OPERAND_PPID,
	HKES_OPERAND_SID,
	HKES_OPERAND_UID,
	HKES_OPERAND_EUID,
	HKES_OPERAND_SUID,
	HKES_OPERAND_TGID,
	HKES_OPERAND_PGID,
	HKES_OPERAND_OWNERUID,
	HKES_OPERAND_OWNERGID,
	HKES_OPERAND_MODIFY_TIME,
	HKES_OPERAND_START_TIME,
	HKES_OPERAND_OWNER_ID_TYPE,
	HKES_OPERAND_OWNER_ID,
	HKES_OPERAND_FLAGS,
	HKES_OPERAND_MODE,
	HKES_OPERAND_SIZE,
	HKES_OPERAND_POS,
	/* gatekeeper only */
	HKES_OPERAND_TOKENID,
	/* gatekeeper only */
	HKES_OPERAND_TYPE,
	/* gatekeeper only */
	HKES_OPERAND_QUARANTINE,
	/* gatekeeper only */
	HKES_OPERAND_CALL_TYPE,

	HKES_OPERAND_NUM_END,
	HKES_OPERAND_STR_START = 512,

	/* process name */
	HKES_OPERAND_COMM,
	/* thread name */
	HKES_OPERAND_TCOMM,
	/* parent process name */
	HKES_OPERAND_PCOMM,
	HKES_OPERAND_CMDLINE,
	/*
	 * target file path: open, creat, unlink,
	 *		     setxattr, removexattr
	 * original file path: link, rename
	 */
	HKES_OPERAND_PATH,
	/* new file path: rename */
	HKES_OPERAND_PATH2,
	/* name of the extended attribute: setxattr, removexattr */
	HKES_OPERAND_NAME,
	/* old value of the extended attribute: setxattr, removexattr */
	HKES_OPERAND_VALUE,
	/* new value of the extended attribute: setxattr */
	HKES_OPERAND_VALUE2,
	/* gatekeeper only */
	HKES_OPERAND_SUBJECT,
	/* gatekeeper only */
	HKES_OPERAND_ISSUER,

	HKES_OPERAND_STR_END,
};

struct hkes_filter_rule {
	enum hkes_filter_operation operation;
	enum hkes_filter_operand source;
	union {
		struct {
			uint64_t num;
			bool sign;
		};
		struct {
			uint32_t len; /* not incline '\0' */
			const char *str;
		};
		enum hkes_filter_preset preset;
	};
	bool reverse;
};

struct hkes_filter_ruleset {
	uint32_t count; /* count of rules */
	enum hkes_filter_type type;
	uint32_t priority; /* rule priority, now only support 0, 1 */
	uint64_t reserve; /* reserved field, for future ruleset features */
	struct hkes_filter_rule rules[0];
};

static inline bool hkes_rule_is_str(const struct hkes_filter_rule *rule)
{
	return rule->source > HKES_OPERAND_STR_START &&
	       rule->source < HKES_OPERAND_STR_END &&
	       rule->operation != HKES_OP_PRESET;
}

#define __raw_static_assert_name_comb(x, y)	x##y
#define hkes_static_assert(condition, name) 	\
	extern int __raw_static_assert_name_comb(__STATIC_ASSERT_, name)[1 - 2 * ((condition) ? 0 : 1)]
#define __HKES_ASSIGN(var, idx, val) (var)->rules[(idx)] = (val)
#define HKES_MK_RULE_NUM(op, src, _num, _sign, rev)	({	\
	hkes_static_assert(op != HKES_OP_PRE &&			\
			   op != HKES_OP_SUF &&			\
			   op != HKES_OP_PRESET &&		\
			   (uint32_t)op < HKES_OP_INVALID,	\
			   number_rule_operation_invalid);	\
	hkes_static_assert(src > HKES_OPERAND_NUM_START &&	\
			   src < HKES_OPERAND_NUM_END,		\
			   number_rule_source_invalid);		\
	struct hkes_filter_rule rule = { 			\
		.operation = (op),				\
		.source = (src),				\
		.num = (_num),					\
		.sign = (_sign),				\
		.reverse = (rev)				\
	};							\
	rule;							\
})
#define HKES_MK_RULE_STR(op, src, _str, _len, rev)	({	\
	hkes_static_assert(op != HKES_OP_AND &&			\
			   (uint32_t)op < HKES_OP_INVALID,	\
			   string_rule_operation_invalid);	\
	hkes_static_assert(src > HKES_OPERAND_STR_START &&	\
			   src < HKES_OPERAND_STR_END,		\
			   string_rule_source_invalid);		\
	struct hkes_filter_rule rule = { 			\
		.operation = (op),				\
		.source = (src),				\
		.str = (_str),					\
		.len = (_len),					\
		.reverse = (rev)				\
	};							\
	rule;							\
})
#define HKES_MK_RULE_PRESET(src, preset_type, rev)	({	\
	hkes_static_assert(src == HKES_OPERAND_PATH ||		\
			   src == HKES_OPERAND_PATH2,		\
			   preset_rule_source_invalid);		\
	struct hkes_filter_rule rule = { 			\
		.operation = (HKES_OP_PRESET),			\
		.source = (src),				\
		.preset = (preset_type),			\
		.reverse = (rev)				\
	};							\
	rule;							\
})

#define HKES_MK_RULESET(var, _type, prio, ...) 		\
do { 							\
	(var)->count = __HKES_PP_NARG(__VA_ARGS__); 	\
	(var)->type = (_type);				\
	(var)->priority = prio;				\
	__HKES_APPLY(__HKES_ASSIGN, (var), __VA_ARGS__);\
} while(0)

#define HKES_MK_SUBSCRIBE(...) ((uint64_t)(		\
	({						\
		uint64_t _r = 0;			\
		int arr[] = {__VA_ARGS__};		\
		int n = sizeof(arr)/sizeof(arr[0]);	\
		for (int i = 0; i < n; ++i)		\
		_r |= (1ULL << arr[i]);			\
		_r;					\
	})						\
))

/* event types */
enum hkes_event_type {
	HKES_EVENT_TYPE_OPEN = 0,
	HKES_EVENT_TYPE_CREAT,
	HKES_EVENT_TYPE_UNLINK,
	HKES_EVENT_TYPE_SETXATTR,
	HKES_EVENT_TYPE_REMOVEXATTR,
	HKES_EVENT_TYPE_RENAME,

	/* gatekeeper events */
	HKES_EVENT_TYPE_LIB_NO_SIGNED,
	HKES_EVENT_TYPE_CERT_NOT_FOUND,
	HKES_EVENT_TYPE_UGC,
	HKES_EVENT_TYPE_BINARY_LOAD,
	HKES_EVENT_TYPE_QUARANTINE,

	HKES_EVENT_TYPE_MAX
};

#define HKES_EVENT_TYPE_ALL_BITMASK	((1<<HKES_EVENT_TYPE_MAX) - 1)

#define hkes_event_is_gatekeeper(type)	((type) >= HKES_EVENT_TYPE_LIB_NO_SIGNED && \
					 (type) <= HKES_EVENT_TYPE_QUARANTINE)
#define hkes_gatekeeper_is_subscribed(subscribes) (((subscribes) & HKES_MK_SUBSCRIBE(HKES_EVENT_TYPE_LIB_NO_SIGNED,    \
										     HKES_EVENT_TYPE_CERT_NOT_FOUND,   \
										     HKES_EVENT_TYPE_UGC,	       \
										     HKES_EVENT_TYPE_BINARY_LOAD,      \
										     HKES_EVENT_TYPE_QUARANTINE)) != 0)

struct hkes_string {
	size_t len;
	uint8_t str[0];
};

struct hkes_tlv {
	uint32_t tag;
	uint32_t len;
	uint8_t value[0];
};

#define HKES_EVENT_COMMON_FIELD	\
	pid_t pid;		\
	pid_t tid;		\
	pid_t ppid;		\
	pid_t sid;		\
	uid_t uid;		\
	uid_t euid;		\
	uid_t suid;		\
	uid_t tgid;		\
	uid_t pgid;		\
	uint64_t start_time;	\
	uint32_t owner_id_type;	\
	uint64_t owner_id;	\
	uid_t owneruid;		\
	uid_t ownergid;		\
	uint64_t modify_time;	\
	uint64_t size;		\
	uint64_t file_mode

struct hkes_event_open {
	HKES_EVENT_COMMON_FIELD;
};

struct hkes_event_creat {
	HKES_EVENT_COMMON_FIELD;
};

struct hkes_event_unlink {
	HKES_EVENT_COMMON_FIELD;
};

struct hkes_event_setxattr {
	HKES_EVENT_COMMON_FIELD;
};

struct hkes_event_removexattr {
	HKES_EVENT_COMMON_FIELD;
};

struct hkes_event_rename {
	HKES_EVENT_COMMON_FIELD;
};

struct hkes_event_lib_no_signed {
	uint64_t tokenid;
	/* path place @ TLV */
};

struct hkes_event_cert_not_found {
	uint64_t tokenid;
	/* path, subject, issuer place @ TLV */
};

struct hkes_event_ugc {
	uint32_t type;
	uint64_t tokenid;
	/* path place @ TLV */
};

struct hkes_event_binary_load {
	uint64_t pid;
	int64_t quarantine;
	uint64_t tokenid;
	uint64_t call_type;
	uint64_t dev_id;
	uint64_t inode;
	/* path place @ TLV */
};

struct hkes_event_quarantine {
	uint64_t tokenid;
	/* path place @ TLV */
};

struct hkes_client_event_common {
	uint32_t size;
	uint64_t time;
	enum hkes_event_type type;
	uint64_t id;
	bool need_auth;
};

#define HKES_CLIENT_EVENT_FIELD(type) 		\
	struct {				\
		struct hkes_event_##type detail;\
		struct hkes_string tlv;	\
	} type

struct hkes_client_event {
	struct hkes_client_event_common common;
	union {
		HKES_CLIENT_EVENT_FIELD(open);
		HKES_CLIENT_EVENT_FIELD(creat);
		HKES_CLIENT_EVENT_FIELD(unlink);
		HKES_CLIENT_EVENT_FIELD(setxattr);
		HKES_CLIENT_EVENT_FIELD(removexattr);
		HKES_CLIENT_EVENT_FIELD(rename);
		HKES_CLIENT_EVENT_FIELD(lib_no_signed);
		HKES_CLIENT_EVENT_FIELD(cert_not_found);
		HKES_CLIENT_EVENT_FIELD(ugc);
		HKES_CLIENT_EVENT_FIELD(binary_load);
		HKES_CLIENT_EVENT_FIELD(quarantine);
	};
};

struct hkes_answer {
	uint32_t size; /* real struct size */
	uint64_t id;
	bool allow;
};

struct hkes_client_config {
	enum hkes_client_config_type type;
	uint64_t value;
};

struct hkes_client_init {
	uint64_t version;
	uint64_t flags;
	uint64_t subscribes;
};

#define HKES_CMD_INIT \
	(unsigned int)_IOW(HM_HKES_IOCTL_BASE, HM_HKES_CMD_INIT, struct hkes_client_init)
#define HKES_CMD_CONFIG_GET \
	(unsigned int)_IOR(HM_HKES_IOCTL_BASE, HM_HKES_CONFIG_GET, struct hkes_client_config)
#define HKES_CMD_CONFIG_SET \
	(unsigned int)_IOW(HM_HKES_IOCTL_BASE, HM_HKES_CONFIG_SET, struct hkes_client_config)
#define HKES_CMD_FILTER_ADD \
	(unsigned int)_IOW(HM_HKES_IOCTL_BASE, HM_HKES_FILTER_ADD, struct hkes_filter_ruleset)
#define HKES_CMD_FILTER_DEL \
	(unsigned int)_IOW(HM_HKES_IOCTL_BASE, HM_HKES_FILTER_DEL, uint64_t)
#define HKES_CMD_FILTER_CLEAR \
	(unsigned int)_IO(HM_HKES_IOCTL_BASE, HM_HKES_FILTER_CLEAR)

#ifndef sizeof_member
#define sizeof_member(type, member) sizeof(((type *)0)->member)
#endif
#define hkes_event_size(type) (sizeof(struct hkes_client_event_common) + sizeof_member(struct hkes_client_event, type))
#endif

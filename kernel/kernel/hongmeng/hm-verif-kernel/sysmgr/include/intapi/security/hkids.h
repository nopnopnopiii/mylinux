/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: Inner interface of hkids
 * Author: Huawei OS Kernel Lab
 * Create: Thur Jan 04 18:30:00 2024
 */
#ifndef INTAPI_HKIDS_H
#define INTAPI_HKIDS_H

#include <stdbool.h>
#include <intapi/mem/map.h>
#include <lib/dlist.h>
#include <libhmsync/raw_mutex.h>
#include <unistd.h> /* for pid_t */

#define HKIDS_MAX_SNAPSHOT_USER_PROC_CNT	16

typedef struct hkids_proc_info_data {
	struct dlist_node list;
	pid_t pid;
	uint64_t start_time;
	int index;
} hkids_proc_info_data_t;

typedef struct hkids_proc_snapshot_read_state {
	char* buf;
	size_t buf_index;
	size_t buf_last_index;
	size_t buf_max_index;
	size_t read_buf_cnt;
	size_t read_proc_cnt;
} hkids_proc_snapshot_read_state_t;

typedef struct hkids_proc_snapshot_ctx {
	uint64_t select_pid[HKIDS_MAX_SNAPSHOT_USER_PROC_CNT];
	size_t select_pid_cnt;

	int snapshot_type;
	size_t process_cnt;
	struct dlist_node proc_data_list;
	struct dlist_node *cur_proc_data;
	hkids_proc_snapshot_read_state_t read_state;
	bool eof;
	struct raw_mutex lock;
} hkids_proc_snapshot_ctx_t;

int hkids_init(void);
void hkids_exit(void);

int hkids_add_module_sg(unsigned int module_id);
int hkids_delete_module_sg(unsigned int module_id);
int hkids_module_exec_cmd_sg(unsigned int module_id, unsigned int command_id,
			     void *command_args, unsigned int args_size);
#ifdef CONFIG_SECURITY_HKES
enum HKIDS_HKES_MODULE_TYPE {
	HKIDS_HKES_MODULE_OPEN,
	HKIDS_HKES_MODULE_CREAT,
	HKIDS_HKES_MODULE_RENAME,
	HKIDS_HKES_MODULE_UNLINK,
	HKIDS_HKES_MODULE_SETXATTR,
	HKIDS_HKES_MODULE_REMOVEXATTR,
	HKIDS_HKES_MODULE_NUM,
};

int hkids_add_module_hkes(unsigned int module_id);
int hkids_delete_module_hkes(unsigned int module_id);
#endif

int hkids_ringbuffer_poll(void);
int hkids_ringbuffer_mmap(uint32_t cnode_idx, uint32_t offset, uint32_t len, uint32_t prot, uintptr_t *vaddr_p);
int hkids_ringbuffer_check_mmap(uint32_t offset, uint32_t len, uint32_t prot);

int hkids_palloc(int nr_meta_pages, int nr_data_pages, int *ret_nr_pages,
		void ***ret_pages, struct mem_raw_ranges **ret_vmap_info);
void hkids_pfrees(void **pages, int nr_pages);
void hkids_handle_device_teardown_event(int type, const char *info);

int hkids_proc_snpashot_fd_read(hkids_proc_snapshot_ctx_t *ctx);
int hkids_proc_snapshot_fd_close(hkids_proc_snapshot_ctx_t *ctx);
void hkids_proc_snpashot_read_post(hkids_proc_snapshot_ctx_t *ctx);

#ifdef CONFIG_SECURITY_HKIDS
void hkids_do_mount_notify(const char *src, const char *tgt, const char *fstype,
			   unsigned long flag, const char *opts);
#else
static inline void hkids_do_mount_notify(const char *src, const char *tgt, const char *fstype,
					 unsigned long flag, const char *opts)
{
	UNUSED(src, tgt, fstype, flag, opts);
}
#endif

void hkids_fs_fanotify_internal_mark_for_external_fs(unsigned int flags, uint64_t mask, const char *pathname);

#endif

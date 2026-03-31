/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: PAC instructions
 * Author: Huawei OS Kernel Lab
 * Create: Sun May 11 10:57:32 2025
 */

#ifndef KLIBS_HKIDS_SECCONTEXT_H
#define KLIBS_HKIDS_SECCONTEXT_H

#include <stdint.h>
#include <libhmsync/raw_rwlock_guard.h>
#define FILE_SCORE_MAX 7
#define PROCESS_SCORE_MAX 7
#define GLOBAL_DEVICE_SCORE_MAX 7
struct dentry;
struct vnode_s;
enum xattr_types;
typedef enum {
	FILE_TYPE,
	PROCESS_TYPE,
	GLOBAL_DEVICE_TYPE,
	TYPE_END
} seccontext_type_t;

typedef enum {
	SCORE_ZERO,
	SCORE_ONE,
	SCORE_TWO,
	SCORE_THREE,
	SCORE_FOUR,
	SCORE_FIVE,
	SCORE_SIX,
	SCORE_SEVEN,
	SCORE_EIGHT
} event_score_t;

typedef enum {
	STATE_IDLE,
	STATE_CHECKING,     // Status of risk accumulation
	STATE_DENIED,       // risk
	STATE_SAFE,         // already has some event triggerd
	STATE_END
} state_t;

typedef enum {
	EVENT_PTRACE_REQUEST,
	EVENT_XPM_CHECK_SIGNATURE,
	EVENT_XPM_VALIDATE_SIGNATURE,
	EVENT_XPM_DATA_MMAP_CODE,
	EVENT_XPM_INTEGRITY_CHECK,
	EVENT_XPM_SET_JIT_MEM_VIOLATED,
	EVENT_XPM_EXEC_AND_WRITE_VIOLATED,
	EVENT_XPM_OWNERID_INCONSISTENT,
	EVENT_XPM_WRITE_JIT_MEM_VIOLATED,
	EVENT_XPM_EXEC_UNAUTHED_CODE,
	EVENT_FSVERITY_VERIFY_PAGE,
	EVENT_SLAB_DOUBLE_FREE,
	EVENT_SLAB_CONFUSION,
	EVENT_PUAF,
	EVENT_DRIVER_SMMU_PPGSTR,
	EVENT_DRIVER_MAP_PADDR,
	EVENT_DRIVER_SIGN,
	EVENT_PROCESS_REIVILEGE_SCAN,
	EVENT_PROCESS_ANALYZE_PRIVD_PROC_EXEC,
	EVENT_PROCESS_PRIVD_PROC_EXEC_RULE_DISPATCH,
	EVENT_PROCESS_INTRUSION_STATE_SPREAD,
	EVENT_RESET,
	EVENT_END
} event_t;

typedef struct {
	uint32_t current_state;
	uint32_t state_values;
	uint64_t event_bitmap;      // has triggerd event,bitmap for most 64 events
	struct raw_rwlock seccon_lock;  // lock for event_trigger
} seccontext_t;

typedef bool(*state_process_t)(seccontext_t *, event_t, state_t, state_t, seccontext_type_t);

typedef struct {
	state_t from_state;           // current state
	event_t trigger_event;        // trigger event
	state_t low;                  // to lower risk state
	state_t high;                 // to higher risk state
	state_process_t process_func; // state process func
} state_transition_rule_t;

#ifdef CONFIG_SECURITY_HKIDS_PROC_RISKCTL_TEST_SWITCH
typedef enum {
	STATE_PROC_RISKCTL_TEST_SWITCH_CLOSE = 0,
	STATE_PROC_RISKCTL_TEST_SWITCH_OPEN = 1,
	STATE_PROC_RISKCTL_END,
} state_proc_riskctl_t;
#endif

extern struct raw_rwlock g_seccon_lock;
void seccon_init(seccontext_t **seccon);
void seccon_destory(seccontext_t **seccon);
int event_trigger(seccontext_t **seccon, event_t trigger_event, seccontext_type_t type,
                                        struct dentry *dentry, struct vnode_s *vnode);
bool state_values_process_common(seccontext_t *seccon, event_t trigger_event,
                                    state_t low, state_t high, seccontext_type_t type);
bool state_values_process_denied(seccontext_t *seccon, event_t trigger_event,
                                    state_t low, state_t high, seccontext_type_t type);
seccontext_t **read_object_seccon_no_file(void *object, seccontext_type_t type);
void device_globle_seccon_init(void);
void *vfs_get_process_by_pid(pid_t pid);
void vfs_put_process(void *object);
uint32_t vfs_cnode_idx_of_process(void *object);

#ifdef CONFIG_SECURITY_HKIDS_PROC_RISKCTL_TEST_SWITCH
int set_proc_riskctl_test_state_for_root(int state);
state_proc_riskctl_t  get_proc_riskctl_test_state_for_root(void);
#endif

bool hkid_current_process_is_denied(void);
#endif

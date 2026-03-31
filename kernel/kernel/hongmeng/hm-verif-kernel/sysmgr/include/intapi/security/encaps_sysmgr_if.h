/*
* Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
* Description: Sysmgr interface for encaps ioctl
* Author: Huawei OS Kernel Lab
* Create: Wed Apr 24 01:19:14 2024
*/
#ifndef ENCAPS_SYSMGR_VFS
#define ENCAPS_SYSMGR_VFS
#include <stdint.h>
#include <unistd.h>

int sysmgr_set_proc_type(uint32_t type);
int sysmgr_assign_encaps(char *encaps_str);
int sysmgr_assign_encaps_struct(void *ulv_encaps);
int sysmgr_assign_proc_encaps_by_pid(pid_t pid, const char *encaps_str);
int sysmgr_set_psl_by_pid(pid_t pid);
int sysmgr_get_psl_by_pid(pid_t pid);

#endif

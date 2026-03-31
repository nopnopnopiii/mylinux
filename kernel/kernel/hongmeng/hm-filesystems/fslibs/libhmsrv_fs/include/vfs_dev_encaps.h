/*
* Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
* Description: ENCAPS ioctl header
* Author: Huawei OS Kernel Lab
* Create: Wed Apr 24 01:19:14 2024
*/


#ifndef VFS_DEV_ENCAPS_H
#define VFS_DEV_ENCAPS_H
#include <sys/ioctl.h>
#include <sys/types.h>

struct encaps_info {
	char *encaps_str;
	uint32_t str_len;
	pid_t pid;
};

#define DEV_ENCAPS_PROC_TYPE_MINOR 0x20
#define HM_ENCAPS_MAGIC 'E'
#define HM_ENCAPS_GET_PSL_BY_PID 0x15
#define HM_ENCAPS_SET_PSL_BY_PID 0x16
#define HM_ENCAPS_ASSIGN_PROC_ENCAPS_BY_PID 0x17
#define HM_ENCAPS_PROC_TYPE_BASE 0x18
#define HM_ENCAPS_SYNC_BASE 0x19
#define HM_ENCAPS_ASSIGN_BASE 0x1A
#define HM_ENCAPS_CHECK_TEST_BASE 0x1B
#define HM_ENCAPS_GET_TEST_BASE 0x1C
#ifdef CONFIG_FSRV_HDPE
#define HM_HDPE_SET_POLICY_BASE 0x1D
#endif
#define HM_ENCAPS_ASSIGN_STRUCT_BASE 0x1E

#define GET_PSL_CMD _IOW(HM_ENCAPS_MAGIC, HM_ENCAPS_GET_PSL_BY_PID, pid_t)
#define SET_PSL_CMD _IOW(HM_ENCAPS_MAGIC, HM_ENCAPS_SET_PSL_BY_PID, pid_t)
#define ASSIGN_PROC_ENCAPS_CMD _IOW(HM_ENCAPS_MAGIC, HM_ENCAPS_ASSIGN_PROC_ENCAPS_BY_PID, struct encaps_info)
#define SET_PROC_TYPE_CMD _IOW(HM_ENCAPS_MAGIC, HM_ENCAPS_PROC_TYPE_BASE, uint32_t)
#define ASSIGN_ENCAPS_CMD _IOW(HM_ENCAPS_MAGIC, HM_ENCAPS_ASSIGN_BASE, char *)
#define CHECK_ENCAPS_TEST_CMD _IOW(HM_ENCAPS_MAGIC, HM_ENCAPS_CHECK_TEST_BASE, char *)
#define GET_ENCAPS_TEST_CMD _IOW(HM_ENCAPS_MAGIC, HM_ENCAPS_GET_TEST_BASE, char *)
#define ASSIGN_ENCAPS_STRUCT_CMD _IOW(HM_ENCAPS_MAGIC, HM_ENCAPS_ASSIGN_STRUCT_BASE, struct user_lv_encaps)

#ifdef CONFIG_FSRV_HDPE
typedef struct hdpe_ioc_data {
	uint32_t len;
	unsigned char *bin;
} hdpe_ioc_data;

#define SET_HDPE_POLICY_CMD _IOW(HM_ENCAPS_MAGIC, HM_HDPE_SET_POLICY_BASE, hdpe_ioc_data)
#endif

#endif

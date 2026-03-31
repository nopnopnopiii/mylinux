/*
 * hwqos_sysctl.h
 *
 * Qos schedule declaration
 *
 * Copyright (c) 2022-2022 Huawei Technologies Co., Ltd.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 */

#ifndef HWQOS_SYSCTL_H
#define HWQOS_SYSCTL_H

extern unsigned int g_sysctl_qos_sched;
#define QOS_SCHED_SET_ENABLE (g_sysctl_qos_sched & 0x0001)
#define QOS_SCHED_TRANS_ENABLE (g_sysctl_qos_sched & 0x0002)
#define QOS_SCHED_BINDER_TRANS_ENABLE (g_sysctl_qos_sched & 0x0004)
#define QOS_SCHED_MUTEX_TRANS_ENABLE (g_sysctl_qos_sched & 0x0008)
#define QOS_SCHED_RWSEM_TRANS_ENABLE (g_sysctl_qos_sched & 0x0010)
#define UCLAMP_SET_ENABLE (g_sysctl_qos_sched & 0x0020)
#define TASK_SCHED_SET_ENABLE (g_sysctl_qos_sched & 0x0040)
#define ASYNC_BINDER_TRANS_DISABLE (g_sysctl_qos_sched & 0x0080)
#endif

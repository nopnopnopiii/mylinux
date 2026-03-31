/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: TEE Logging Subsystem, read the tee os log from rdr memory
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */
#ifndef DFX_REPORT_H
#define DFX_REPORT_H

#define DFX_ITEM_MAX_LEN        2048
#define DFX_REPORT_SHARED_MEM_SIZE    0x10000 /* 64K */
#define DFX_REPORT_SHARED_MEM_RETRY_SIZE    0x4000 /* 16K, retry when alloc 64K failed */
#define DFX_READER_POS_LOG_FLAG_INDEX  2
#define DFX_READER_LOOPS_LOG_FLAG_INDEX  3
#define DFX_THREAD_STATUS_LOG_FLAG_INDEX  4
#define DFX_REPORT_THREAD_BLOCKED 0
#define DFX_REPORT_THREAD_WORKING 1

#define QUOTE_PAIR_COUNT 2
#define BRACKET_PAIR_COUNT 2
#define COMMA_COUNT 1
#define TEE_TIMESTAMP_EVENT "TIMESTAMP"

#define DFX_KEY_TYPE_INTEGER "INT"
#define DFX_KEY_TYPE_STRING "STRING"

#define DOMAIN_TEE "TEE"

typedef enum {
    FAULT_TEE = 1,
    STATISTIC_TEE  = 2,
    SECURITY_TEE  = 3,
    BEHAVIOR_TEE = 4,
} HISYSEVENT_TYPE;

void wakeup_dfx_report_poller(void);
void init_dfx_report_thread(void);
int register_dfx_report_mem(void);
#endif
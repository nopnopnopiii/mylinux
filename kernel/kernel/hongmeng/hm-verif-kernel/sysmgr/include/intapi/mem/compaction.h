/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description: Memory compaction headers
 * Author: Huawei OS Kernel Lab
 * Create: Tue Oac 16 11:13:20 2023
 */
#ifndef SYSMGR_INTAPI_MEM_COMPACTION_H
#define SYSMGR_INTAPI_MEM_COMPACTION_H

#define DEFAULT_MIN_ORDER 1U
#define DEFAULT_MAX_ORDER 10U
void compact_memory(void);
void async_compact_memory(void);
int fetch_compact_timeout_threshold(void);
int set_compact_timeout_threshold(int value);

int compact_extfrag_threshold_read(void);
int compact_extfrag_threshold_write(int val);

int compact_enable_read(void);
int compact_enable_write(int value);
void set_compact_by_order(uint32_t nid, uint32_t order);
void set_compact_by_order_nr(uint32_t nid, uint64_t order_nr);
void compact_dispatch_request(uint32_t order, uint64_t nr);
#endif /* SYSMGR_INTAPI_MEM_COMPACTION_H */

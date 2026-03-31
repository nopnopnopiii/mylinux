/*
* Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
* Description: HDPE prmem services
* Author: 2012 CSPL
* Create: Wed May 14 16:45:00 2025
*/

#ifndef HDPE_SERVICE_H
#define HDPE_SERVICE_H

#include <stdint.h>
#include <stdbool.h>
#include <sys/types.h>
#include <libhmsrv_sys/hm_security.h>
#include <libhmsync/raw_mutex.h>
#include <libhmhdpe/hdpe_def.h>

#ifdef CONFIG_HKIP_HDPE_PROT
int hdpe_prmem_init(void);
#endif

#define FBK_GRAPH   1
#define FBK_POOL    2
#define FBK_CAPLST  4

#define SIZE_IDX_TOTAL      0
#define SIZE_IDX_STRUCT     1
#define SIZE_IDX_GENERAL    2

#define SIZE_IDX_GRAPH_NODES    (SIZE_IDX_GENERAL + 0)
#define SIZE_IDX_GRAPH          (SIZE_IDX_GENERAL + 1)

#define SIZE_IDX_POOL_LITERAL_CH    (SIZE_IDX_GENERAL + 0)
#define SIZE_IDX_POOL_LITERAL_OF    (SIZE_IDX_GENERAL + 1)
#define SIZE_IDX_POOL_MULTARG       (SIZE_IDX_GENERAL + 2)
#define SIZE_IDX_POOL_RDX_TOTAL     (SIZE_IDX_GENERAL + 3)
#define SIZE_IDX_POOL_RDX_NODE      (SIZE_IDX_GENERAL + 4)
#define SIZE_IDX_POOL_RDX_CHILD     (SIZE_IDX_GENERAL + 5)
#define SIZE_IDX_POOL_RDX_KEY       (SIZE_IDX_GENERAL + 6)
#define SIZE_IDX_POOL               (SIZE_IDX_GENERAL + 7)

#define SIZE_IDX_CAPL_ITEM      (SIZE_IDX_GENERAL + 0)
#define SIZE_IDX_CAPL           (SIZE_IDX_GENERAL + 1)

#define SIZE_IDX_POOL_S SIZE_IDX_POOL_RDX_NODE

int hdpe_load_policy_prmem(const unsigned char *data, const size_t size);
int hdpe_load_policy_fallback(uint16_t opt);

hdpe_policy_t *hdpe_policy_get(void);
hdpe_caplist_t *hdpe_caplist_of_rlx(void);

#endif

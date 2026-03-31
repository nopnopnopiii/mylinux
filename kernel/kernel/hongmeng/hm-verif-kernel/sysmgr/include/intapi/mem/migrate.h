/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Descrption: Migrate type
 * Author: Huawei OS Kernel Lab
 * Create: Sat Oct 11 18:54:03 2025
 */
#ifndef SYSMGR_INTAPI_MEM_MIGRATE_H
#define SYSMGR_INTAPI_MEM_MIGRATE_H

enum migrate_type_e {
	MIGRATE_CMA,
	MIGRATE_COMPACT_SYNC,   /* direct compact from palloc */
	MIGRATE_COMPACT_ASYNC,  /* kcompactd or other compaction sources. */
	MIGRATE_PGFAULT_UNMOVE, /* triggered when a system service page fault occurs on a CMA file page */
	MIGRATE_GET_USER_PAGE,  /* migrate CMA page when dio get_user_page */
	MIGRATE_KHM,            /* kern zone migration */
	MIGRATE_KDP_UNMOVE,     
	MIGRATE_AMA,
	MIGRATE_ANON,
	MIGRATE_TYPE_NR
};

#endif

/*
 * Copyright (c) Hisilicon Technologies Co., Ltd. 2024-2024. All rights reserved.
 */

#include "hvgr_platform_api.h"

uint64_t __attribute__((weak)) hvgr_platform_get_sch_unbind_timeout(void)
{
#if defined(HVGR_FACTORY_MODE) && HVGR_FACTORY_MODE != 0
	return 5000ULL; /* ms */
#else
	return 2500ULL; /* ms */
#endif
}

uint64_t __attribute__((weak)) hvgr_platform_get_sch_cl_unbind_timeout(void)
{
#if defined(HVGR_FACTORY_MODE) && HVGR_FACTORY_MODE != 0
	return 20000ULL; /* ms */
#else
	return 3000ULL; /* ms */
#endif
}

uint64_t __attribute__((weak)) hvgr_platform_get_sch_fence_timeout(void)
{
	return 1000000000ULL; /* ns */
}

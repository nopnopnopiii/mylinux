/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024. All rights reserved.
 * Description: sysmgr intapi for copgstr
 * Author: Huawei OS Kernel Lab
 * Create: Thu Aug 01 14:16:18 2024
 */

#ifndef INTAPI_CTRLMEM_COPGSTR_H
#define INTAPI_CTRLMEM_COPGSTR_H

void copgstr_init(void);

/*
 * We mapped converted struct page_s into sysmgr's page area, then
 * according to this mapping we register it to kernel.
 */
struct page_s;
void copgstr_register_syspgs(const struct page_s *pg_st, const struct page_s *pg_ed);

#endif

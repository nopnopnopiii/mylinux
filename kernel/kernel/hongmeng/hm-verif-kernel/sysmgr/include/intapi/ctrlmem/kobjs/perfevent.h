/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: UAPI of internal structure of kobj vspace
 * Author: Huawei OS Kernel Lab
 * Create: Wed Jan 08 10:28:25 2025
 */

#ifndef INTAPI_CTRLMEM_KOBJS_PERFEVENT_H
#define INTAPI_CTRLMEM_KOBJS_PERFEVENT_H

#include <intapi/ctrlmem/kobjctnr.h>
#include <hmasm/memory.h>
#include <hmkernel/ctrlmem/kobjs/perfevent.h>

int ctrlmem_kobj_perfevent_destroy(struct __ctrlmem_kobj_perfevent_s *kobj);

struct __ctrlmem_kobj_perfevent_s *kobj_perfevent_alloc_spawn(void);
void kobj_perfevent_destroy_free(struct __ctrlmem_kobj_perfevent_s *kobj);

#endif

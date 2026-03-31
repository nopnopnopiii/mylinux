/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: Interfaces of worker manager
 * Author: Huawei OS Kernel Lab
 * Create: Tue Dec 03 09:52:36 2024
 */
#ifndef LIBHMWQ_WORKER_MANAGER_H
#define LIBHMWQ_WORKER_MANAGER_H

#include "worker.h"

bool wm_inited(void);
int wm_init(void);
void wm_wakeup(void);
void wm_wait(void);
void *wm_thread(void *_wm);
int wm_append_scale_request(struct worker_group_s *wg);

#endif

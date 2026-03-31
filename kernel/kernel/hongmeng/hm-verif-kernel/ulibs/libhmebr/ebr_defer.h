/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2020. All rights reserved.
 * Description: Declarations for ebr deferring synchronization
 * Author: Huawei OS Kernel Lab
 * Create: Wed Jul 29 14:05:30 2020
 */
#ifndef ULIBS_LIBHMEBR_EBR_DEFER_H
#define ULIBS_LIBHMEBR_EBR_DEFER_H

#include <libhmebr/ebr.h>

void call_ebr_obj_destroy(struct epoch_set *es);

#endif

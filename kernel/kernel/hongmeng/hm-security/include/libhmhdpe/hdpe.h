/*
* Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
* Description: HDPE moudule definition header
* Author: 2012 CSPL
* Create: Wed May 14 16:45:00 2025
*/

#ifndef LIBHMHDPE_HDPE_H
#define LIBHMHDPE_HDPE_H

#include <libhmhdpe/hdpe_def.h>
#include <libhmhdpe/hdpe_service.h>

#include <libhmlog/hmlog.h>
#include <libsec/log.h>
#include <libsec/module.h>

extern struct sec_mod sec_mod_hdpe;

int hdpe_load_policy(const void *data, size_t size);
int hdpe_lib_unload_policy(void);

#endif

/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2020. All rights reserved.
 * Description: Implementation of fs malloc
 * Author: Huawei OS Kernel Lab
 * Create: Thu Mar 05 12:28:08 2020
 */

#ifndef LIBHMSRV_UTILS_MALLOC_H
#define LIBHMSRV_UTILS_MALLOC_H

#include <stddef.h>

void *fslibs_zmalloc(size_t size);
void *fs_zmalloc(size_t size);
#if defined (CONFIG_VFS_FUSION_GLOBAL_LINK) || defined (CONFIG_FS_LLT)
void *fs_malloc(size_t size);
void fs_free(void *ptr);
char *fs_strdup(const char *s);
char *fs_strndup(const char *s, size_t n);
#else
#define fs_malloc malloc
#define fs_free free
#define fs_strdup strdup
#define fs_strndup strndup
#endif
void *fs_calloc(size_t nitems, size_t size);

#endif

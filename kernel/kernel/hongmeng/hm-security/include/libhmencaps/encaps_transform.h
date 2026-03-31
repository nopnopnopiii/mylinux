/*
* Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
* Description: ENCAPS header file
* Author: Huawei OS Kernel Lab
* Create: Thu Jun 22 19:57:33 2025
*/
#ifndef ENCAPS_TRANSFORM_H
#define ENCAPS_TRANSFORM_H
#include <libsec/cred.h>
#include <libsec/encaps_cred.h>

#ifdef __HOST_UT__
int insert_ulv_array(int *arr, int end_pos, int max_count, int value[2]);
int sort_ulv_encaps(int *arr, int max_count, struct user_lv_encaps const *encaps);
#define ENCAPS_STATIC
#else
#define ENCAPS_STATIC static
#endif

int encaps_transform(struct user_lv_encaps *const encaps, struct cred_encaps *transform_out);
int check_encaps_input(struct user_lv_encaps *const encaps);
#endif

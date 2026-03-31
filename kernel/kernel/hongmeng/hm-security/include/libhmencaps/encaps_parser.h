/*
* Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
* Description: ENCAPS header file
* Author: Huawei OS Kernel Lab
* Create: Thu Apr 25 19:57:33 2024
*/
#ifndef ENCAPS_PARSER_H
#define ENCAPS_PARSER_H
#include <libsec/cred.h>
int encaps_parser(const char *encaps_str, struct user_lv_encaps *const encaps);
#endif

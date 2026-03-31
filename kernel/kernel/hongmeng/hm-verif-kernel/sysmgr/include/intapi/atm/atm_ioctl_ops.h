/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Declaration of ATM ioctl ops interfaces
 * Author: Huawei OS Kernel Lab
 * Create: Tue Apr 29 15:37:09 2025
 */
#ifndef ATM_IOCTL_OPS_H
#define ATM_IOCTL_OPS_H
#include <sys/types.h>

void atm_access_token_init(void);
void atm_access_token_exit(void);

int atm_get_token(unsigned long long *token);
int atm_set_token(uid_t v_uid, unsigned long long *token);
int atm_get_ftoken(gid_t v_gid, unsigned long long *token);
int atm_set_ftoken(gid_t v_gid, unsigned long long *token);

int atm_add_permission(unsigned long long *uperm);
int atm_remove_permission(unsigned long long *utoken);
int atm_set_permission(unsigned long long *uperm_op);
int atm_get_permission(unsigned long long *uperm_op);

int atm_get_hap_parent_tokenid(unsigned long long *uquery_op);
int atm_get_family_tokenids(unsigned long long *uquery_op);
#endif /* ATM_IOCTL_OPS_H */

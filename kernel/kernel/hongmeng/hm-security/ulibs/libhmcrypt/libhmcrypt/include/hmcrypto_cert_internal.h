/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: hand cert
 * Author: Huawei OS Kernel Lab
 * Create: Create: Tue July 25 12:10:24 2025
 */

#ifndef ULIBS_HMCRYPTO_CERT_INTERNAL_H
#define ULIBS_HMCRYPTO_CERT_INTERNAL_H

struct hmcert_sig_info_s;
int get_pluginid_nid(bool create);
int find_pluginid(void* _asn1_type, struct hmcert_sig_info_s *sig_info);
#endif
/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: hand cert
 * Author: Huawei OS Kernel Lab
 * Create: Create: Tue July 25 12:10:24 2025
 */

#include <ctype.h>
#include <openssl/x509.h>
#include <openssl/x509v3.h>
#include <openssl/x509_vfy.h>
#include <openssl/pem.h>
#include <openssl/asn1t.h>
#include <openssl/ec.h>
#include <openssl/bio.h>
#include <openssl/bn.h>
#include <openssl/asn1.h>
#include <openssl/pkcs7.h>
#include <openssl/objects.h>
#include <openssl/err.h>
#include <crypto/x509.h>
#include <stdint.h>

#include <libhwsecurec/securec.h>
#include <hongmeng/errno.h>
#include <libhmlog/hmlog.h>
#include <libhmcrypt/hmcert.h>
#include <libhmcrypt/hmplugin.h>
#include <libkeymgr/fsverity_api.h>
#include <libhmsrv_key/key.h>
#include <vsync/atomic.h>
#include "hmcrypto_cert_internal.h"

int find_pluginid(void* _asn1_type, struct hmcert_sig_info_s *sig_info)
{
	ASN1_TYPE *asn1_type = (ASN1_TYPE *)_asn1_type;
	ASN1_STRING *result = NULL;
	size_t len;
	uint32_t count = 0;
	char *next_token = NULL;
	char pluginid_str[CS_MAX_PLUGINID_LIST_LEN + 1] = {0};

	if (asn1_type == NULL || asn1_type->type != V_ASN1_UTF8STRING) {
		return E_HM_INVAL;
	}

	result = asn1_type->value.asn1_string;
	if (result == NULL) {
		return E_HM_INVAL;
	}
	len = (size_t)ASN1_STRING_length(result);
	if (len == 0 || len > CS_MAX_PLUGINID_LIST_LEN) {
		hm_info("fsverity: The length of pluginIDs is invalid.\n");
		return E_HM_INVAL;
	}
	NOFAIL(memcpy_s(pluginid_str, len, ASN1_STRING_get0_data(result), len));
	pluginid_str[len] = '\0';

	struct codesign_plugin_info *plugin_info = (struct codesign_plugin_info *)
						malloc(sizeof(struct codesign_plugin_info));
	if (plugin_info == NULL) {
		return E_HM_NOMEM;
	}

	char *plugin_id = strtok_s(pluginid_str, ",", &next_token);
	while (plugin_id != NULL) {
		if (strlen(plugin_id) != CS_PLUGINID_LEN || count >= CS_PLUGINID_NUM_MAX) {
			goto err_out;
		}
		plugin_info->plugin_list[count++] = strtoull(plugin_id, NULL, CS_PLUGINID_BASE);
		plugin_id = strtok_s(NULL, ",", &next_token);
	}

	if (count == 0) {
		goto err_out;
	}
	plugin_info->count = count;
	vatomic_fence();
	sig_info->plugin_info = plugin_info;
	return E_HM_OK;

err_out:
	free(plugin_info);
	return E_HM_INVAL;
}

#define PLUGINID_OID "1.3.6.1.4.1.2011.2.376.1.4.2"
#define PLUGINID_OID_SHORT_NAME "PluginID"
#define PLUGINID_OID_LONG_NAME "Code Signature Plugin ID"
int get_pluginid_nid(bool create)
{
	int nid;
	nid = OBJ_txt2nid(PLUGINID_OID);
	if (nid == NID_undef && create) {
		OBJ_create(PLUGINID_OID, PLUGINID_OID_SHORT_NAME, PLUGINID_OID_LONG_NAME);
		nid = OBJ_txt2nid(PLUGINID_OID);
	}
	return nid;
}

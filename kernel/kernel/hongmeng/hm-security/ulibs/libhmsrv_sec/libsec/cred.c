/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2019-2021. All rights reserved.
 * Description: Credential base functions
 * Author: Huawei OS Kernel Lab
 * Create: Thu Apr 25 10:58:09 2019
 */
#include "libsec/cred.h"

#include <hongmeng/errno.h>
#include <libhmlog/hmlog.h>
#include <libhmsrv_sys/hm_security.h>
#include "libsec/audit.h"

#ifndef __HOST_LLT__
static vatomic32_t sec_cred_inited = VATOMIC_INIT(0U);
#endif
int sec_cred_init(bool is_creator)
{
#ifndef __HOST_LLT__
	if (vatomic32_cmpxchg(&sec_cred_inited, 0U, 1U) == 1U) {
		return E_HM_OK;
	}
#endif
	int rc;

	rc = sec_cocred_init((is_creator == true) ? CRED_OWNER : CRED_USER);
	if (rc != E_HM_OK) {
		hm_error("cocred init failed, error =%s\n", hmstrerror(rc));
	}

	return rc;
}

void sec_cred_fini(void)
{
}

int sec_cred_groups_search(const gid_t *group_list, uint32_t size, gid_t gid)
{
	int left;
	int right;
	int mid;
	int rc = E_HM_POSIX_NOENT;

	if (group_list == NULL) {
		rc = E_HM_INVAL;
	} else {
		left = 0;
		right = (int)size - 1;
		/*
		 * Loop termination condition:
		 * Following loop terminate when left is larger than rignt, Since left keep increasing
		 * or the right keep decreasing in loop body, it has a bound.
		 * Loop condition is constant and reasonable: right is dac_cred->groups.offset,
		 * which is limited, so the loop condition is reasonable.
		 */
		while (left <= right) {
			mid = (right - left) / 2 + left; /* 2 for binary search */
			if (gid > group_list[mid]) {
				left = mid + 1;
			} else if (gid < group_list[mid]) {
				right = mid - 1;
			} else {
				rc = E_HM_OK;
				break;
			}
		}
	}

	return rc;
}

/* Check whether the gid is in the group of the dac */
int sec_cred_dac_in_group_check(const struct sec_cred_dac *dac_cred, gid_t gid)
{
	if (dac_cred != NULL) {
		return gid_in_group(dac_cred, gid);
	}
	return E_HM_INVAL;
}

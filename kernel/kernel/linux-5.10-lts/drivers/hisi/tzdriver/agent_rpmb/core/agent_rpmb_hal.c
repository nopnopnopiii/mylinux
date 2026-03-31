/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: function for rpmb
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */
#include "agent_rpmb_hal.h"
#if defined(CONFIG_BOOTDEVICE) && defined(CONFIG_NPOP_VRPMB_SUPPORT)
#include <linux/bootdevice/bootdevice.h>
#endif
#include <linux/list.h>
#include "tc_ns_log.h"
#include <securec.h>
#include "cmdmonitor.h"

enum rpmb_type {
	RPMB = 0,
	VRPMB = 1
};

static int get_rpmb_type(enum rpmb_type *rtype)
{
#ifdef CONFIG_SSD_VRPMB_SUPPORT
    /* vrpmb for pc ssd */
    *rtype = VRPMB;
#elif defined(CONFIG_NPOP_VRPMB_SUPPORT)
#ifdef CONFIG_BOOTDEVICE
    /* watch has two type of rpmb:
     * EPOP: EMMC device, use legacy rpmb
     * NPOP: UFS device, use vrpmb
     * */
    int curr_rtype = get_bootdevice_type();
    if (curr_rtype == BOOT_DEVICE_EMMC) {
        *rtype = RPMB;
    } else if (curr_rtype == BOOT_DEVICE_UFS) {
        *rtype = VRPMB;
    } else {
        tloge("get invalid boot device type %d\n", curr_rtype);
        return -1;
    }
#else
    tloge("bootdevice is not supported here!\n");
    return -1;
#endif
#else
    *rtype = RPMB;
#endif
    return 0;
}

#ifdef CONFIG_TEE_LOG_EXCEPTION_SINGLE
void report_rpmb_timeout(const char *description)
{
	const char module_name[] = "agent_rpmb";
	const char err_code[] = "no need";
	int rc = 0;
	char timestamp[MAX_TIMESTAMP_LEN] = { 0 };
	uint64_t cur_time = ktime_get_real_seconds();

	rc = snprintf_s(timestamp, sizeof(timestamp), sizeof(timestamp) - 1,
			"%llu", cur_time);
	if (rc <= 0)
		tloge("append timestamp info failed\n");

	send_behavior_event(module_name, err_code, description, timestamp);
}
#endif

int rpmb_agent_register(void)
{
    enum rpmb_type rtype = 0;
    if (get_rpmb_type(&rtype) != 0) {
        tloge("checking rpmb existance fails\n");
        return -1;
    }

    if (rtype == RPMB) {
        tee_agent_kernel_register_rpmb();
    } else {
        tee_agent_kernel_register_vrpmb();
    }
	return 0;
}
EXPORT_SYMBOL(rpmb_agent_register);

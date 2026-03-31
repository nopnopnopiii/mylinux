/*
 * Copyright (c) Hisilicon Technologies Co., Ltd. 2022-2022. All rights reserved.
 * This file is the dvfs implementation of the PM module.
 *
 * This program is free software and is provided to you under the terms of the
 * GNU General Public License version 2 as published by the Free Software
 * Foundation, and any use by you of this program is subject to the terms
 * of such GNU licence.
 */

#include "hvgr_dm_api.h"
#include "hvgr_mem_api.h"
#include "hvgr_log_api.h"
#include "hvgr_pm_api.h"
#include "hvgr_regmap.h"
#include "hvgr_hts_api.h"

#include "hvgr_pm_defs.h"
#include "hvgr_pm_dfx.h"

#include "hvgr_pm_driver.h"
#include "hvgr_pm_driver_base.h"
#include "hvgr_pm_driver_adapt_defs.h"

bool hvgr_pm_driver_unreset_cores(struct hvgr_device *gdev)
{
	bool ret = true;
	uint64_t start_time;
	uint64_t dfx_time;

	start_time = hvgr_start_timing();
	dfx_time = hvgr_pm_dfx_get_curtime(gdev);

	ret = hvgr_pm_driver_gpc_pwr_on_cc(gdev);

	hvgr_pm_dfx_core_on_statistics(gdev, dfx_time);
	hvgr_end_timing_and_log(gdev, HVGR_PM, start_time, "Unreset core");

	return ret;
}

bool hvgr_pm_driver_reset_cores(struct hvgr_device *gdev)
{
	bool ret = true;
	uint64_t start_time;
	uint64_t dfx_time;

	dfx_time = hvgr_pm_dfx_get_curtime(gdev);
	start_time = hvgr_start_timing();

	ret = hvgr_pm_driver_gpc_pwr_off_cc(gdev);

	hvgr_pm_dfx_core_off_statistics(gdev, dfx_time);
	hvgr_end_timing_and_log(gdev, HVGR_PM, start_time, "Reset core");

	return ret;
}

bool hvgr_pm_wait_gpc_poweroff_ready(struct hvgr_device *gdev, bool force)
{
	unused(force);
	return hvgr_pm_driver_wait_gpc_pwr_off_cc(gdev);
}

bool hvgr_pm_driver_gpu_config(struct hvgr_device *gdev)
{
	return hvgr_pm_driver_gpu_config_base(gdev);
}

void hvgr_pm_driver_set_core_mask(struct hvgr_device *gdev)
{
	hvgr_pm_driver_set_core_mask_cc(gdev);
}

#if (hvgr_version_eq(300) && defined(CONFIG_DFX_DEBUG_FS))
void hvgr_pm_cbit_cache_bypass(struct hvgr_device *gdev, enum hvgr_pm_cbit_cfg status)
{
	uint32_t config;

	if (status == HVGR_PM_CBIT_CFG_BEFORE_BL) {
		config = hvgr_read_reg(gdev, misc_control_reg(gdev, BTC_CONFIG_3));
		config |= BTC_CONFIG_3_CACHE_BYPASS;
		hvgr_write_reg(gdev, misc_control_reg(gdev, BTC_CONFIG_3), config);

		config = hvgr_read_reg(gdev, misc_control_reg(gdev, BTC_CONFIG_7));
		config |= BTC_CONFIG_7_CACHE_BYPASS;
		hvgr_write_reg(gdev, misc_control_reg(gdev, BTC_CONFIG_7), config);
	} else if (status == HVGR_PM_CBIT_CFG_AFTER_BL) {
		config = hvgr_read_reg(gdev, misc_control_reg(gdev, FCM_CONFIG_0));
		config |= FCM_CONFIG_0_CACHE_BYPASS;
		hvgr_write_reg(gdev, misc_control_reg(gdev, FCM_CONFIG_0), config);

		config = hvgr_read_reg(gdev, misc_control_reg(gdev, GPC_CONFIG_0));
		config |= GPC_CONFIG_0_CACHE_BYPASS;
		hvgr_write_reg(gdev, misc_control_reg(gdev, GPC_CONFIG_0), config);

		config = hvgr_read_reg(gdev, misc_control_reg(gdev, GPC_CONFIG_2));
		config |= GPC_CONFIG_2_CACHE_BYPASS;
		hvgr_write_reg(gdev, misc_control_reg(gdev, GPC_CONFIG_2), config);

		config = hvgr_read_reg(gdev, misc_control_reg(gdev, GPC_CONFIG_5));
		config |= GPC_CONFIG_5_CACHE_BYPASS;
		hvgr_write_reg(gdev, misc_control_reg(gdev, GPC_CONFIG_5), config);

		config = hvgr_read_reg(gdev, misc_control_reg(gdev, GPC_CONFIG_6));
		config |= GPC_CONFIG_6_CACHE_BYPASS;
		hvgr_write_reg(gdev, misc_control_reg(gdev, GPC_CONFIG_6), config);

		config = hvgr_read_reg(gdev, misc_control_reg(gdev, GPC_CONFIG_7));
		config |= GPC_CONFIG_7_CACHE_BYPASS;
		hvgr_write_reg(gdev, misc_control_reg(gdev, GPC_CONFIG_7), config);

		config = hvgr_read_reg(gdev, misc_control_reg(gdev, FF_CONFIG_0));
		config |= FF_CONFIG_0_CACHE_BYPASS;
		hvgr_write_reg(gdev, misc_control_reg(gdev, FF_CONFIG_0), config);

		config = hvgr_read_reg(gdev, misc_control_reg(gdev, CCE_CBI_CBIT));
		config |= CCE_CBI_CBIT_CACHE_BYPASS;
		hvgr_write_reg(gdev, misc_control_reg(gdev, CCE_CBI_CBIT), config);
	}
}
#endif

void hvgr_pm_driver_cbit_config(struct hvgr_device *gdev)
{
#if hvgr_version_eq(300)
	uint32_t cfg;
	cfg = hvgr_read_reg(gdev, misc_control_reg(gdev, TU_CONFIG_0));
	cfg = cfg | TU_CFG0_TCC_CLOCK;
	hvgr_write_reg(gdev, misc_control_reg(gdev, TU_CONFIG_0), cfg);

#ifdef CONFIG_DFX_DEBUG_FS
	if (hvgr_mem_gpu_cahce_bypass(gdev))
		hvgr_pm_cbit_cache_bypass(gdev, HVGR_PM_CBIT_CFG_AFTER_BL);
#endif
#endif

	hvgr_pm_driver_cbit_config_base(gdev);

	hvgr_write_reg(gdev, (uint64_t)fcp_mb_reg(gdev, FCP_MB_EDMA2MCU_CF_MASKINT),
		FCP_INT_MASK); /* DMA channel 0~31 default mask */
	hvgr_write_reg(gdev, (uint64_t)fcp_mb_reg(gdev, FCP_MB_EDMA2MCU_CQ_MASKINT),
		FCP_INT_MASK); /* DMA channel 0~31 default mask */
	hvgr_write_reg(gdev, (uint64_t)fcp_mb_reg(gdev, FCP_MB_EDMA2JM_MASKINT),
		FCP_INT_UNMASK); /* DMA channel 0~31 default unmask */
	hvgr_write_reg(gdev, (uint64_t)fcp_mb_reg(gdev, FCP_MB_EDMA2HOST_MASKINT),
		FCP_INT_MASK); /* DMA channel 0~31 default mask */
}

int hvgr_pm_driver_clock_on(struct hvgr_device *gdev)
{
	if (hvgr_pm_driver_clock_on_base(gdev) != HVGR_PM_OK)
		return HVGR_PM_CORE_FAIL;

	hvgr_hts_load_event_table(gdev);

	return HVGR_PM_OK;
}

int hvgr_pm_driver_clock_off(struct hvgr_device *gdev)
{
	return hvgr_pm_driver_clock_off_base(gdev);
}

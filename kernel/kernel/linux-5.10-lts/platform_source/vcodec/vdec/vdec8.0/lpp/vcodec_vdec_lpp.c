/*
 * Copyright (c) 2025-2025 Huawei Technologies CO., Ltd.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 */
#include <linux/iommu.h>
#include "dbg.h"
#include "vcodec_vdec_lpp.h"
#include "vcodec_mcu_ddr_map.h"
#include "vcodec_vdec_regulator.h"

static uint32_t g_valid_lpp_vctrl_table[] = {
	VFMW_CID_SET_TARGET_PTS
};

bool is_lpp_vctrl_valid(uint32_t cmd_id)
{
	uint32_t index;
	uint32_t lpp_vctrl_num = sizeof(g_valid_lpp_vctrl_table) / sizeof(uint32_t);
	for (index = 0; index < lpp_vctrl_num; index++)
		if (cmd_id == g_valid_lpp_vctrl_table[index])
			return true;
	dprint(PRN_ALWS, "invalid lpp vctrl cmd %u", cmd_id);
	return false;
}

int32_t vdec_map_lpp_memory(void)
{
	int32_t ret = 0;
	uint32_t lpp_mem_phy_addr;
	uint32_t lpp_mem_total_size;
	vdec_entry *vdec = vdec_get_entry();
	vdec_plat *plt_info = vdec_plat_get_entry();
	struct iommu_domain *domain = iommu_get_domain_for_dev(vdec->device);
	check_return(domain, "domain is null");

	lpp_mem_phy_addr = plt_info->dts_info.vdec_lpp_reserved_memory_start;
	lpp_mem_total_size = plt_info->dts_info.vdec_lpp_reserved_memory_size;
	if (lpp_mem_total_size < LPP_RING_BUFFER_SIZE) {
		dprint(PRN_ERROR, "lpp reserved memory size is not enough");
		return -ENOMEM;
	}

	ret = iommu_map(domain, LPP_RING_BUFFER_BASE, lpp_mem_phy_addr, LPP_RING_BUFFER_SIZE, IOMMU_READ | IOMMU_WRITE);
	if (ret) {
		dprint(PRN_ERROR, "map lpp reserved memory error %d", ret);
		return ret;
	}

	dprint(PRN_ALWS, "map lpp reserved memory success");
	return 0;
}

void vdec_unmap_lpp_memory(void)
{
	size_t unmapped;
	vdec_entry *vdec = vdec_get_entry();
	struct iommu_domain *domain = iommu_get_domain_for_dev(vdec->device);

	unmapped = iommu_unmap(domain, LPP_RING_BUFFER_BASE, LPP_RING_BUFFER_SIZE);
	if (unmapped != LPP_RING_BUFFER_SIZE)
		dprint(PRN_ERROR, "unmap lpp reserved memory error %lx", unmapped);
}

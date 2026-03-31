/*
 * Copyright (c) Hisilicon Technologies Co., Ltd. 2022-2022. All rights reserved.
 */

#include "hvgr_platform_api.h"

#include <linux/of.h>
#include <linux/io.h>
#include <linux/errno.h>
#include "hvgr_mem_api.h"

int hvgr_platform_map_reg_addr(struct platform_device *pdev, struct hvgr_device *gdev)
{
#ifdef HVGR_FEATURE_SYSTEM_CACHE
	struct hvgr_scs_resource *scs_reg = &gdev->dm_dev.scs_reg;

	if (of_property_read_u32_array(gdev->dev->of_node, "scs-reg",
		(uint32_t *)scs_reg, HVGR_SCS_REG_PARA_NUM) != 0) {
		dev_err(gdev->dev, "Can't find gpu scs-reg register config");
		return 0;
	}

	scs_reg->reg_base = devm_ioremap(&pdev->dev, scs_reg->reg_start, scs_reg->reg_size);
	if (scs_reg->reg_base == NULL)
		dev_err(gdev->dev, "map scs-reg register failed");
#endif

	return 0;
}

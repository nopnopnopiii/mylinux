/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: ldk update
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr 22 12:54:32 2024
 */

#include "ldk_update.h"

#include <hmkernel/interrupt/kvic.h>
#include <hmkernel/trigger.h>

struct trigger_source_ops *settime_trigger_source_ops_of(void);

static
void settime_kvic_trigger_init(void)
{
	struct trigger_source_s *source = NULL;

	source = kvic_trigger_source_of((unsigned int)__KVIC_SOURCE_ID_SETTIME);
	trigger_source_init(source, settime_trigger_source_ops_of(), true);
}

static
void settime_kvic_trigger_fire(void)
{
	struct trigger_source_s *source = NULL;
	source = kvic_trigger_source_of((unsigned int)__KVIC_SOURCE_ID_SETTIME);
	trigger_source_fire(source);
}

void timerctl_ldk_update_settime(const struct hmk_timeholdspec_s *ths)
{
	UNUSED(ths);
	settime_kvic_trigger_fire();
}

void timerctl_ldk_update_setzone(const struct hmk_timeholdzone_s *thz)
{
	UNUSED(thz);
	settime_kvic_trigger_fire();
}

void timerctl_ldk_update_init(void)
{
	settime_kvic_trigger_init();
}

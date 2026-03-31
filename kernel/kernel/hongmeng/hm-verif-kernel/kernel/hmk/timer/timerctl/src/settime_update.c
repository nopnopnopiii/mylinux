/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: ldk update
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr 22 12:54:32 2024
 */

#include "settime_update.h"

#include <hmk/log.h>
#include <hmkernel/interrupt/kvic.h>
#include <hmkernel/trigger.h>

#ifdef CONFIG_SETTIME_KVIC_TRIGGER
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
	struct hmk_timereal_s curr_real_unit = hmk_time_real_read();
	hmk_time_log1("timer.kvic_trigger", "fire", curr_real_unit);
	source = kvic_trigger_source_of((unsigned int)__KVIC_SOURCE_ID_SETTIME);
	trigger_source_fire(source);
}

void timerctl_settime_update_init(void)
{
	settime_kvic_trigger_init();
}

void timerctl_settime_update_handle(const struct hmk_timeholdspec_s *ths)
{
	UNUSED(ths);
	settime_kvic_trigger_fire();
}

void timerctl_setzone_update_handle(const struct hmk_timeholdzone_s *thz)
{
	UNUSED(thz);
	settime_kvic_trigger_fire();
}
#else
void timerctl_settime_update_init(void)
{
}
void timerctl_settime_update_handle(const struct hmk_timeholdspec_s *ths)
{
	UNUSED(ths);
}
void timerctl_setzone_update_handle(const struct hmk_timeholdzone_s *thz)
{
	UNUSED(thz);
}
#endif

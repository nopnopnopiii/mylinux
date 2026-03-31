/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: timer twheel
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr  8 20:14:06 2024
 */
#ifndef HMK_TIMER_TIMER_TIMERCTNR_TWHEEL_H
#define HMK_TIMER_TIMER_TIMERCTNR_TWHEEL_H

#include "timerctnr_def.h"
#include "timer.h"

#include <lib/dlist.h>

struct hmk_timerctnr_twheel_s {
	struct hmk_timerctnr_base_s base;
};

void hmk_timerctnr_twheel_do_init_nolock(struct hmk_timerctnr_twheel_s *ctnr, enum hmk_timeunit_clockid_e clkid);

struct hmk_timer_s *hmk_timerctnr_twheel_do_first_nolock(struct hmk_timerctnr_twheel_s *ctnr);

struct hmk_timer_s *hmk_timerctnr_twheel_do_next_nolock(struct hmk_timerctnr_twheel_s *ctnr, struct hmk_timer_s *timer);

void hmk_timerctnr_twheel_do_attach_nolock(struct hmk_timerctnr_twheel_s *ctnr, struct hmk_timer_s *timer);

void hmk_timerctnr_twheel_do_detach_nolock(struct hmk_timerctnr_twheel_s *ctnr, struct hmk_timer_s *timer);

hmk_bool_t hmk_timerctnr_twheel_is_empty_nolock(struct hmk_timerctnr_twheel_s *ctnr);

hmk_timerctnr_define(twheel)

#endif

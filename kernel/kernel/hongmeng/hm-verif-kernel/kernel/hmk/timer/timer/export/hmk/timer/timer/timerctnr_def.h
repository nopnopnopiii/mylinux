/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: timer ctnr
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr  8 20:13:31 2024
 */
#ifndef HMK_TIMER_TIMER_TIMERCTNR_DEF_H
#define HMK_TIMER_TIMER_TIMERCTNR_DEF_H

struct hmk_timerctnr_base_s {
	int clkid;
};

#define hmk_timerctnr_define(classname) \
	static inline \
	struct hmk_timerctnr_##classname##_s *hmk_timerctnr_##classname(struct hmk_timerctnr_base_s *base) \
	{ \
		struct hmk_timerctnr_##classname##_s *ctnr = container_of(base, struct hmk_timerctnr_##classname##_s, base); \
		return ctnr; \
	} \
	static inline \
	void hmk_timerctnr_##classname##_init_nolock(struct hmk_timerctnr_base_s *base, enum hmk_timeunit_clockid_e clkid) \
	{ \
		struct hmk_timerctnr_##classname##_s *ctnr = hmk_timerctnr_##classname(base); \
		hmk_timerctnr_##classname##_do_init_nolock(ctnr, clkid); \
	} \
	static inline \
	struct hmk_timer_s *hmk_timerctnr_##classname##_first_nolock(struct hmk_timerctnr_base_s *base) \
	{ \
		struct hmk_timerctnr_##classname##_s *ctnr = hmk_timerctnr_##classname(base); \
		struct hmk_timer_s *ret = hmk_timerctnr_##classname##_do_first_nolock(ctnr); \
		return ret; \
	} \
	static inline \
	struct hmk_timer_s *hmk_timerctnr_##classname##_next_nolock( \
			struct hmk_timerctnr_base_s *base, struct hmk_timer_s *timer) \
	{ \
		struct hmk_timerctnr_##classname##_s *ctnr = hmk_timerctnr_##classname(base); \
		struct hmk_timer_s *ret = hmk_timerctnr_##classname##_do_next_nolock(ctnr, timer); \
		return ret; \
	} \
	static inline \
	void hmk_timerctnr_##classname##_attach_nolock(struct hmk_timerctnr_base_s *base, struct hmk_timer_s *timer) \
	{ \
		struct hmk_timerctnr_##classname##_s *ctnr = hmk_timerctnr_##classname(base); \
		hmk_timerctnr_##classname##_do_attach_nolock(ctnr, timer); \
	} \
	static inline \
	void hmk_timerctnr_##classname##_detach_nolock(struct hmk_timerctnr_base_s *base, struct hmk_timer_s *timer) \
	{ \
		struct hmk_timerctnr_##classname##_s *ctnr = hmk_timerctnr_##classname(base); \
		hmk_timerctnr_##classname##_do_detach_nolock(ctnr, timer); \
	} \
	static inline \
	hmk_bool_t hmk_timerctnr_##classname##_empty_nolock(struct hmk_timerctnr_base_s *base) \
	{ \
		struct hmk_timerctnr_##classname##_s *ctnr = hmk_timerctnr_##classname(base); \
		return hmk_timerctnr_##classname##_is_empty_nolock(ctnr); \
	}

#endif

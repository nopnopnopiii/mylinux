/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: timer
 * Author: Huawei OS Kernel Lab
 * Create: Mon Apr  8 20:15:08 2024
 */
#ifndef HMK_TIMER_TIMER_TIMER_H
#define HMK_TIMER_TIMER_TIMER_H

#include <hmk/timer/time.h>

#include <lib/dlist.h>
#include <lib/rbtree.h>

#define HMK_TIMER_CTNRLINKDATA_SIZE		0x3
struct hmk_timer_ctnrlinkdata_s {
	union {
		struct rbt_node rbt_node;
		struct dlist_node list_node;

		unsigned long ctnrlinkdata[HMK_TIMER_CTNRLINKDATA_SIZE];
	} u;
};

enum hmk_timer_state_e {
	HMK_TIMER_STATE_UNINIT,
	HMK_TIMER_STATE_INIT,
	HMK_TIMER_STATE_PENDING,
	HMK_TIMER_STATE_INHDLR,
};

enum hmk_timer_usage_e {
	HMK_TIMER_USAGE_INVALID = 0x40,
	HMK_TIMER_USAGE_PTIMER,			// = 1
	HMK_TIMER_USAGE_PTIMER_ALARM,
	HMK_TIMER_USAGE_TIMERFD,
	HMK_TIMER_USAGE_TIMERFD_ALARM,
	HMK_TIMER_USAGE_LSYSCALL_FUTEX,		// = 5
	HMK_TIMER_USAGE_LSYSCALL_SLEEP,
	HMK_TIMER_USAGE_LSYSCALL_EPOLL,
	HMK_TIMER_USAGE_LSYSCALL_PPOLL,
	HMK_TIMER_USAGE_LSYSCALL_SELECT,
	HMK_TIMER_USAGE_INTERNAL_TICK,		// = 10
	HMK_TIMER_USAGE_INTERNAL_KVIC,
	HMK_TIMER_USAGE_INTERNAL_HWDOGFEED,
	HMK_TIMER_USAGE_INTERNAL_ACTV_BINDER,
	HMK_TIMER_USAGE_INTERNAL_ICES,
	HMK_TIMER_USAGE_INTERNAL_HMLT,		// = 15

	HMK_TIMER_USAGE_LSYSCALL_BEGIN = HMK_TIMER_USAGE_LSYSCALL_FUTEX,
	HMK_TIMER_USAGE_LSYSCALL_END = HMK_TIMER_USAGE_LSYSCALL_SELECT + 1,
	HMK_TIMER_USAGE_INTERNAL_BEGIN = HMK_TIMER_USAGE_INTERNAL_TICK,
	HMK_TIMER_USAGE_INTERNAL_END = HMK_TIMER_USAGE_INTERNAL_HMLT + 1,
};

struct hmk_timer_s;
struct hmk_timer_handler_ret_s {
	struct hmk_timeunit_s next_expire_clkid_unit;
};

typedef struct hmk_timer_handler_ret_s (*hmk_timer_handler_fn)(
		struct hmk_timer_s *timer,
		struct hmk_timeunit_s curr_unit);

typedef struct hmk_timer_handler_ret_s (*hmk_timer_handler_hwcnt_fn)(
		struct hmk_timer_s *timer,
		u64 rato_hwcnt_data);

struct hmk_timer_s {
	struct hmk_timer_ctnrlinkdata_s ctnrlinkdata;
	struct hmk_timeunit_s soft_expire_unit;
	struct hmk_timeunit_s hard_expire_unit;
	union {
		hmk_timer_handler_fn handler;
		hmk_timer_handler_hwcnt_fn handler_hwcnt;
	};
	enum hmk_timer_usage_e usage;
	unsigned char lsys_clkid;
	unsigned char clkid;
	unsigned char flags;
	unsigned char state;
	unsigned int cpuid;
};
hmk_state(hmk_timer_s);

static inline
bool hmk_timer_hard_expire_unit_lt(struct hmk_timer_s *lhs, struct hmk_timer_s *rhs)
{
	bool ret = hmk_timeunit_lt(lhs->hard_expire_unit, rhs->hard_expire_unit);
	return ret;
}

static inline
struct rbt_node *hmk_timer_rbt_node_of(struct hmk_timer_s *timer)
{
	return &timer->ctnrlinkdata.u.rbt_node;
}

static inline
struct hmk_timer_s *hmk_timer_rbt_node_entry(struct rbt_node *node)
{
	return rbt_entry(node, struct hmk_timer_s, ctnrlinkdata.u.rbt_node);
}

#define HMK_TIMER_DEFINE_OPS(prefix, classname, field_type, field_name) \
	static inline \
	void prefix##_set_##field_name(classname *timer, field_type field_name) \
	{ \
		timer->field_name = (typeof(timer->field_name))field_name; \
	} \
	static inline \
	field_type prefix##_##field_name##_of(const classname *timer) \
	{ \
		return (field_type)timer->field_name; \
	}

HMK_TIMER_DEFINE_OPS(hmk_timer, struct hmk_timer_s, struct hmk_timer_ctnrlinkdata_s, ctnrlinkdata);
HMK_TIMER_DEFINE_OPS(hmk_timer, struct hmk_timer_s, struct hmk_timeunit_s, soft_expire_unit);
HMK_TIMER_DEFINE_OPS(hmk_timer, struct hmk_timer_s, struct hmk_timeunit_s, hard_expire_unit);
HMK_TIMER_DEFINE_OPS(hmk_timer, struct hmk_timer_s, hmk_timer_handler_fn, handler);
HMK_TIMER_DEFINE_OPS(hmk_timer, struct hmk_timer_s, hmk_timer_handler_hwcnt_fn, handler_hwcnt);
HMK_TIMER_DEFINE_OPS(hmk_timer, struct hmk_timer_s, enum hmk_timer_usage_e, usage);
HMK_TIMER_DEFINE_OPS(hmk_timer, struct hmk_timer_s, int, lsys_clkid);
HMK_TIMER_DEFINE_OPS(hmk_timer, struct hmk_timer_s, enum hmk_timeunit_clockid_e, clkid);
HMK_TIMER_DEFINE_OPS(hmk_timer, struct hmk_timer_s, int, flags);
HMK_TIMER_DEFINE_OPS(hmk_timer, struct hmk_timer_s, enum hmk_timer_state_e, state);
HMK_TIMER_DEFINE_OPS(hmk_timer, struct hmk_timer_s, unsigned int, cpuid);

static inline
void hmk_timer_set_expire_unit(
		struct hmk_timer_s *timer,
		struct hmk_timeunit_s soft_unit,
		struct hmk_timeunit_s hard_unit)
{
	hmk_timer_set_soft_expire_unit(timer, soft_unit);
	hmk_timer_set_hard_expire_unit(timer, hard_unit);
}

#define HMK_TIMER_LOGFMT \
	"usage=%d lsys_clkid=%d clkid=%d " \
	"flags=%d state=%d cpu=%d " \
	"softunit=%lu.%09lu " \
	"hardunit=%lu.%09lu " \
	"softreal=%lu.%09lu " \
	"hardreal=%lu.%09lu"
#define hmk_timer_logarg(timer) \
	(int)hmk_timer_usage_of(timer), (int)hmk_timer_lsys_clkid_of(timer), (int)hmk_timer_clkid_of(timer), \
	(int)hmk_timer_flags_of(timer), (int)hmk_timer_state_of(timer), (int)hmk_timer_cpuid_of(timer), \
	(unsigned long)hmk_timeunit_sec_of(hmk_timer_soft_expire_unit_of(timer)), \
	(unsigned long)hmk_timeunit_nsec_of(hmk_timer_soft_expire_unit_of(timer)), \
	(unsigned long)hmk_timeunit_sec_of(hmk_timer_hard_expire_unit_of(timer)), \
	(unsigned long)hmk_timeunit_nsec_of(hmk_timer_hard_expire_unit_of(timer)), \
	(unsigned long)hmk_timeunit_sec_of(hmk_timereal_of(hmk_timer_unify_expire_real_unit(timer, \
					hmk_timer_soft_expire_unit_of(timer)))), \
	(unsigned long)hmk_timeunit_nsec_of(hmk_timereal_of(hmk_timer_unify_expire_real_unit(timer, \
					hmk_timer_soft_expire_unit_of(timer)))), \
	(unsigned long)hmk_timeunit_sec_of(hmk_timereal_of(hmk_timer_unify_expire_real_unit(timer, \
					hmk_timer_hard_expire_unit_of(timer)))), \
	(unsigned long)hmk_timeunit_nsec_of(hmk_timereal_of(hmk_timer_unify_expire_real_unit(timer, \
					hmk_timer_hard_expire_unit_of(timer))))

static inline
bool hmk_timer_state_is_pending_nolock(struct hmk_timer_s *timer)
{
	return hmk_timer_state_of(timer) == HMK_TIMER_STATE_PENDING;
}

static inline
struct hmk_timemono_s hmk_timer_unify_soft_expire_mono_unit(
		struct hmk_timer_s *timer)
{
	struct hmk_timemono_s ret =
		hmk_time_clockid_to_mono(hmk_timer_clkid_of(timer), hmk_timer_soft_expire_unit_of(timer));
	return ret;
}

static inline
struct hmk_timemono_s hmk_timer_unify_hard_expire_mono_unit(
		const struct hmk_timer_s *timer)
{
	struct hmk_timemono_s ret =
		hmk_time_clockid_to_mono(hmk_timer_clkid_of(timer), hmk_timer_hard_expire_unit_of(timer));
	return ret;
}

static inline
struct hmk_timereal_s hmk_timer_unify_expire_real_unit(
		struct hmk_timer_s *timer,
		struct hmk_timeunit_s unit)
{
	struct hmk_timereal_s ret = hmk_time_clockid_to_real(hmk_timer_clkid_of(timer), unit);
	return ret;
}

static inline
struct hmk_timeunit_s hmk_timer_unify_expire_to_clockid_unit(
		struct hmk_timer_s *timer,
		struct hmk_timemono_s mono_unit)
{
	struct hmk_timeunit_s ret = hmk_time_mono_to_clockid(hmk_timer_clkid_of(timer), mono_unit);
	return ret;
}

static inline
struct hmk_timeunit_s hmk_timer_remain(
		const struct hmk_timer_s *timer)
{
	struct hmk_timemono_s clk_mono_unit = hmk_timer_unify_hard_expire_mono_unit(timer);
	struct hmk_timemono_s curr_mono_unit = hmk_time_mono_read();
	struct hmk_timeunit_s remain_unit = hmk_timemono_diff_saturation(clk_mono_unit, curr_mono_unit);
	return remain_unit;
}

#endif

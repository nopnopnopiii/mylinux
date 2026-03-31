/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2021. All rights reserved.
 * Description: lnxbase time related helper
 * Author: Huawei OS Kernel Lab
 * Create: Fri May 28 10:44:55 2021
 */
#include <lnxbase/lnxbase.h>

#include <sys/auxv.h>
#include <hmkernel/mm/udata.h>
#include <hmkernel/vtimekeep.h>
#include <hongmeng/syscall.h>
#ifdef __aarch64__
#include <hmasm/barrier.h> /* for isb() */
#include <hmasm/pmu.h> /* for read_sysreg() */
#endif

#include <devhost/log.h>

static const struct kshare_udata_s *vdata = NULL;

static __u64 __sysfast_tock_read(void)
{
	__u64 tock;

#ifdef __aarch64__
	/* prefer cntpct_el0 for aarch64 */
	isb();
#ifdef CONFIG_TIMER_HARDEN_S4
#ifdef CONFIG_SUPPORT_CDC_ACE_VTIMER
	tock = read_sysreg("cntvct_el0") + vdata->pcs4offset;
#else
	tock = read_sysreg("cntpct_el0") + vdata->pcs4offset;
#endif
#else
#ifdef CONFIG_SUPPORT_CDC_ACE_VTIMER
	tock = read_sysreg("cntvct_el0");
#else
	tock = read_sysreg("cntpct_el0");
#endif
#endif
#else
	/* fall back to sysfast tock */
	if (sysfast_tock_read(VTIMEKEEP_CLOCK_MONOTONIC, (__u64 *)&tock) < 0) {
#if defined(CONFIG_TIMERKIT_MODE_LEG)
		tock = vdata->tock_last;
#elif defined(CONFIG_TIMERKIT_LEVEL_TIME)
		tock = hmk_timehwcnt_of(hmk_timeholdspec_rato_lare_nolock(&vdata->hmk_time_spec));
#else
#error "Unknown timer mode"
#endif
	}
#endif
	return tock;
}

static struct lnxbase_clocksource default_cs = {
	.read = __sysfast_tock_read,
	.mult = 0U,
	.shift = 0U,
};

const struct lnxbase_clocksource *lnxbase_default_clocksource(void)
{
	if (vdata == NULL) {
		unsigned long vdso_base = getauxval(AT_SYSINFO_EHDR);
		/* query kshare udata and init default clocksource */
		if (vdso_base != 0) {
			vdata = (struct kshare_udata_s *)(vdso_base - UDATA_PMEM_SIZE);
#if defined(CONFIG_TIMERKIT_MODE_LEG)
			default_cs.mult = vdata->mul;
			default_cs.shift = vdata->mov;
#elif defined(CONFIG_TIMERKIT_LEVEL_TIME)
			default_cs.mult = hmk_timeholdspec_cvter_ms32_mul(&vdata->hmk_time_spec);
			default_cs.shift = hmk_timeholdspec_cvter_ms32_shr(&vdata->hmk_time_spec);
#else
#error "Unknown timer mode"
#endif
		} else {
			dh_error("lnxbase: get auxv AT_SYSINFO_EHDR failed\n");
			return NULL;
		}
	}

	return &default_cs;
}

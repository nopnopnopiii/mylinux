// SPDX-License-Identifier: GPL-2.0

#include <hmkernel/mm/udata.h>
#include <libhmsrv_sys/hm_timer.h>
#include <libhmsrv_sys/hm_vdso.h>
#include <devhost/log.h>

#ifdef PAC_FWCFI_SYSSERVICE
#include <lib/pac.h>
#endif
#include "time.h"

long long tock_to_ns(__u64 tock, __u64 freq)
{
	return ((tock / freq) * NSEC_PER_SEC) + ((tock % freq) * NSEC_PER_SEC / freq);
}

static int do_gettimeudata_vdso(struct kshare_udata_s *udata)
{
	int ret = E_HM_NOSYS;
	static int (*fun)(struct kshare_udata_s*) = NULL;

	if (fun == NULL) {
		void *fun_addr = hm_lookup_vdso_sym("__kernel_gettimeudata");
		if (fun_addr != NULL) {
			fun = fun_addr;
		}
	}
	if (fun != NULL) {
#ifdef PAC_FWCFI_SYSSERVICE
		PAC_FECFI_XPAC_SIGN(fun, int(*)(struct kshare_udata_s*));
#endif
		ret = fun(udata);
		ret = posix2hmerrno(ret);
	}

	return ret;
}

int liblinux_read_time_udata(struct liblinux_time_udata *data)
{
	int ret;
	struct kshare_udata_s udata;

	mem_zero_s(udata);
	ret = do_gettimeudata_vdso(&udata);
	if (ret < 0) {
		dh_warn("get time udata failed: %s\n", hmstrerror(ret));
		return ret;
	}
#if defined(CONFIG_TIMERKIT_LEVEL_TIME)
	struct hmk_timezone_s zone = hmk_timeread_timezone_nolock(&udata.hmk_time_zone);
	struct hmk_timehwcnt_s rato_coarse_unit = hmk_timeread_rato_coarse_nolock(&udata.hmk_time_spec);
	struct hmk_timeunit_s mono_coarse_unit = hmk_timemono_of(hmk_timeread_mono_coarse_nolock(&udata.hmk_time_spec));
	struct hmk_timeunit_s real_coarse_unit = hmk_timereal_of(hmk_timeread_real_coarse_nolock(&udata.hmk_time_spec));
	struct hmk_timeunit_s boot_coarse_unit = hmk_timeboot_of(hmk_timeread_boot_coarse_nolock(&udata.hmk_time_spec));
	data->offs_real = hmk_timeunit_of(hmk_timeunit_sub(real_coarse_unit, mono_coarse_unit));
	data->offs_boot = hmk_timeunit_of(hmk_timeunit_sub(boot_coarse_unit, mono_coarse_unit));;
	data->real = hmk_timeunit_of(real_coarse_unit);
	data->cycle_last = hmk_timehwcnt_of(rato_coarse_unit);
	data->rtc_offset = 0;
	data->rtc_lastts = data->real / NSEC_PER_SEC;;
	data->tz_minuteswest = hmk_timezone_minuteswest_of(zone);
	data->tz_dsttime = hmk_timezone_dsttime_of(zone);
	data->mono_sec = hmk_timeunit_sec_of(mono_coarse_unit);
	data->mono_nsec = hmk_timeunit_nsec_of(mono_coarse_unit);
#else
	data->offs_real = tock_to_ns(udata.tock_offset, udata.freq);
	data->real = udata.tock_mono_sec * NSEC_PER_SEC + udata.tock_mono_nsec + data->offs_real;
	data->cycle_last = udata.tock_last;
	data->offs_boot = tock_to_ns(udata.offs_boot_tock, udata.freq);
	data->rtc_offset = udata.rtc_offset;
	data->rtc_lastts = data->real / NSEC_PER_SEC;
	data->tz_minuteswest = udata.tz_minuteswest;
	data->tz_dsttime = udata.tz_dsttime;
	data->mono_sec = udata.tock_mono_sec;
	data->mono_nsec = udata.tock_mono_nsec;
#endif
	data->only_update_timezone = udata.only_update_timezone;
	return 0;
}

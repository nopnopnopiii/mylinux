/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Provide user interfaces for lperf
 * Author: Huawei OS Kernel Lab
 * Create: Tue Apr 8 14:14:03 2025
 */

#ifndef ULIBS_LIBPERF_LPERF_H
#define ULIBS_LIBPERF_LPERF_H

#include <sys/ioctl.h>
#include <stddef.h>
#include <hmasm/types.h>

struct lperf_init_arg_s {
	/* size of the sample ringbuffer in kb */
	__u32 rb_size_in_kb;
	/* sample period in ms */
	__u32 sample_freq;
	/* sample interval in ms */
	__u32 sample_interval;
	__u32 watermark;
	__u32 reserved1;

	/* ringbuffer address mapped to user space */
	__u64 rb_vaddr;
};

struct lperf_thread_input_arg_s {
	__u32 tid_count;
	__u32 tids[0];
};

struct lperf_context_summary_s {
	__u32 lperf_inst_count;
	__u32 lperf_thread_count;
	__u32 lperf_thread_count_total;
	__u32 state;
	__u32 rb_size;
	__u32 sample_freq;
	__u32 sample_interval;
	__u32 reserved1;
	__u64 rb_vaddr;
};

#define LPERF_IOCTL_INIT	 _IOW('l', 1, struct lperf_init_arg_s)
#define LPERF_IOCTL_PROFILE      _IOR('l', 2, unsigned long)
#define LPERF_IOCTL_SUMMARY      _IOR('l', 3, struct lperf_context_summary_s)
#define LPERF_IOCTL_ADD_THREADS  _IOW('l', 4, struct lperf_thread_input_arg_s)

#endif

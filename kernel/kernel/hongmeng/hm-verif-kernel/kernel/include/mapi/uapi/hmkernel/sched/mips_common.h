#ifndef UAPI_HMKERNEL_SCHED_MIPS_COMMON_H
#define UAPI_HMKERNEL_SCHED_MIPS_COMMON_H

#define __MIPS_TRACKING_MODULE_NAME "mips_class"
#include <hmkernel/types.h>

#define __MIPS_SET_ENABLE 0UL
#define __MIPS_SET_TASK_ENABLE 1UL
#define __MIPS_SET_CPU_REPORT_POLICY 2UL
#define __MIPS_SET_TASK_REPORT_POLICY 3UL
#define __MIPS_SET_WINDOW_SIZE 4UL
#define __MIPS_SET_PID_ENABLE 5UL

enum dfc_mem_type {
	DFC_MEM_TYPE_DDR,
	DFC_MEM_TYPE_L3C,
	DFC_MEM_TYPE_NUM,
};

struct mem_freq_map {
	unsigned int core_freq;
	unsigned int dev_freq;
};
#endif

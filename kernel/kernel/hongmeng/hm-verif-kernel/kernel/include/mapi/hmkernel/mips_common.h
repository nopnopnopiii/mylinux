#ifndef HMKERNEL_MIPS_COMMON_H
#define HMKERNEL_MIPS_COMMON_H
#ifdef CONFIG_HISI_MODULE_MIPS_MEM
#include <cee/hmkernel/uapi/mips_common.h>
#endif

unsigned int mipslt_task_enabled(void);

#endif

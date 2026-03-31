#define CREATE_TRACE_POINTS
#include "hvgr_trace.h"
#include <linux/sched/task.h>
#include <securec.h>
#include "hvgr_defs.h"

#define MAX_TRACE_TAG_LEN 512

void hvgr_systrace_begin(const char *fmt, ...)
{
#ifdef CONFIG_DFX_DEBUG_FS
	char trace_tag[MAX_TRACE_TAG_LEN];
	va_list ap;
	if (!trace_tracing_mark_write_enabled())
		return;

	va_start(ap, fmt);
	(void)vsprintf_s(trace_tag, MAX_TRACE_TAG_LEN, fmt, ap);
	va_end(ap);

	trace_tracing_mark_write(current->tgid, trace_tag, true);
#else
	unused(fmt);
#endif
}

void hvgr_systrace_end(void)
{
#ifdef CONFIG_DFX_DEBUG_FS
	trace_tracing_mark_write(current->tgid, "", false);
#endif
}

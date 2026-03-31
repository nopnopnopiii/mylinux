/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _SYSBUNCH_H
#define _SYSBUNCH_H

int save_cur_stack_trace_tsk(int tid, char *buff, int size, bool unwind_arkts);

#endif /* _SYSBUNCH_H__ */

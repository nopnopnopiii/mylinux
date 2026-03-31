/* SPDX-License-Identifier: GPL-2.0 */
#ifndef __LINUX_DUBAI_PROXY_DRIVERSTAT_H__
#define __LINUX_DUBAI_PROXY_DRIVERSTAT_H__

int dubai_proc_io_per_process_request(char *buf, int len);
int dubai_proc_abnormal_io_request(char *buf, int len);
int dubai_proc_io_per_process_send_cmd(int cmd_id);
#endif /* __LINUX_DUBAI_PROXY_CPUSTAT_H__ */
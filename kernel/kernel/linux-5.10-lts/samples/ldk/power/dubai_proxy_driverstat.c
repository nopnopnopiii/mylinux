// SPDX-License-Identifier: GPL-2.0
#include <errno.h>
#include "dubai_proxy_driverstat.h"
#include <libhmsrv_sys/hm_procmgr.h>

int dubai_proc_io_per_process_request(char *buf, int len)
{
    return hm_dubai_driver_stats_request(STATE_IO_PER_PID, buf, len);
}

int dubai_proc_abnormal_io_request(char *buf, int len)
{
	return hm_dubai_driver_stats_request(STATE_HIGH_LATENCY_IO, buf, len);
}

int dubai_proc_io_per_process_send_cmd(int cmd_id)
{
	return hm_dubai_send_cmd_to_udk_dfx(STATE_IO_PER_PID, cmd_id);
}
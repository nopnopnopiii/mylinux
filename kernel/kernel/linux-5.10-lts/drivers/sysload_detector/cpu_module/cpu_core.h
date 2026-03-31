/*
 * Copyright (c) 2025-2025 Huawei Device Co., Ltd.
 * Get account memory infomation
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 */
#ifndef DFX_SYSLOAD_DETECTOR_CPU_CORE_H
#define DFX_SYSLOAD_DETECTOR_CPU_CORE_H

#define CPU_NAME_SIZE           16
#define LOAD_AVG_FRAC_PRECISION 10

struct cpu_core_info {
	char cpu_name[CPU_NAME_SIZE];
	u64 now_idle;
	u32 utilization;
};

struct loadavg_info {
	unsigned int load_1min;
	unsigned int load_5min;
	unsigned int load_15min;
	char load_1min_frac[LOAD_AVG_FRAC_PRECISION];
	char load_5min_frac[LOAD_AVG_FRAC_PRECISION];
	char load_15min_frac[LOAD_AVG_FRAC_PRECISION];
	unsigned int running;
	unsigned int total;
	unsigned int last_pid;
};

bool collect_loadavg_info(struct loadavg_info *info);
int get_total_cpu_utilization(void);
int collect_cpu_usage(struct cpu_core_info *cores);
unsigned long long get_cpu_idle_time(unsigned int cpuid, unsigned long long *wall, int io_busy);
#endif /* DFX_SYSLOAD_DETECTOR_CPU_CORE_H */

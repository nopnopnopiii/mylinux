/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2021. All rights reserved.
 * Description: API of broadcast timer
 * Author: Huawei OS Kernel Lab
 * Create: Wed Sep 29 16:50:52 2021
 */

#include <hmk/timer/timerctl.h>
#include <hmk/timer/time/timeunit.h>
#include <hmasm/smp.h>
#include <hmkernel/cpu.h>
#include <hmkernel/spinlock.h>
#include <hmkernel/scheduler.h>
#include <hmkernel/mm/udata.h>
#include <hmkernel/timer/time.h>
#include <hmkernel/timer/timer.h>
#include <hmkernel/timer/vtimer.h>
#include <hmkernel/timer/vtimedev.h>
#include <hmk/log.h>

#if defined(CONFIG_TIMERKIT_LEVEL_TIMER)

struct broadcast_timer_s {
	struct ptimedev_s *pdev;
	u32 (*freq)(struct broadcast_timer_s *timer);
	void (*start)(struct broadcast_timer_s *timer);
	void (*cancel)(struct broadcast_timer_s *timer);
	void (*reprogram)(struct broadcast_timer_s *timer, unsigned int cpu,
			  u64 curr_time, u64 expire);
	struct tcb_s *preempted_tcb;
};

/* Spin lock broadcast_timer_lock is used to protect global variables broadcast_timer_mask,
 * broadcast_timer_on, global_div, percpu_broadcast_expire and global_broadcast_timer. */
struct spinlock_s broadcast_timer_lock __rw_after_init = SPINLOCK_INIT();

#define MAX_GLOBAL_TIMER_TOCK		0xFFFFFFFF

/* broadcast_timer_mask indicates which CPUs need to request the broadcast timer */
static cpuset_t broadcast_timer_mask __rw_after_init = cpuset_empty;
/* broadcast_timer_on indicates which CPUs already enable the broadcast timer */
static cpuset_t broadcast_timer_on __rw_after_init = cpuset_empty;

static u32 broadcast_timer_freq(struct broadcast_timer_s *timer);
static void start_broadcast_timer(struct broadcast_timer_s *timer);
static void cancel_broadcast_timer(struct broadcast_timer_s *timer);
static void reprogram_broadcast_timer(struct broadcast_timer_s *timer, unsigned int cpuinfo,
				      u64 curr_time, u64 expire);

static struct broadcast_timer_s global_broadcast_timer __rw_after_init = {
	.pdev = NULL,
	.freq = broadcast_timer_freq,
	.start = start_broadcast_timer,
	.cancel = cancel_broadcast_timer,
	.reprogram = reprogram_broadcast_timer,
	.preempted_tcb = NULL,
};

static u64 percpu_broadcast_expire[CONFIG_NR_CPUS] __rw_after_init = {
	[0 ... U(CONFIG_NR_CPUS) - 1U] = BROADCAST_TIMER_EXPIRE_MAX,
};

static struct divsor_s global_div __rw_after_init_bss = {0};

/* for debug, need delete */
static u64 g_bctimer_start_time_rato_tock;
static u64 g_bctimer_cancel_time_rato_tock;

static u64 g_bctimer_enter_expire_rato_tock[CONFIG_NR_CPUS];
static u64 g_bctimer_enter_time_rato_tock[CONFIG_NR_CPUS];
static u64 g_bctimer_exit_time_rato_tock[CONFIG_NR_CPUS];
static u64 g_bctimer_wakeup_time_rato_tock[CONFIG_NR_CPUS];
static unsigned int g_bctimer_wakeup_cpu[CONFIG_NR_CPUS];
static cpuset_t g_bctimer_enter_cpuset[CONFIG_NR_CPUS];
static cpuset_t g_bctimer_exit_cpuset[CONFIG_NR_CPUS];

static void bctimer_record_start_time(void)
{
	u64 curr_time = vtimekeep_tock();
	g_bctimer_start_time_rato_tock = curr_time;
}

static void bctimer_record_cancel_time(void)
{
	u64 curr_time = vtimekeep_tock();
	g_bctimer_cancel_time_rato_tock = curr_time;
}

static void bctimer_record_enter(unsigned int cpu, u64 expire_rato_tock, u64 curr_time_rato_tock)
{
	g_bctimer_enter_expire_rato_tock[cpu] = expire_rato_tock;
	g_bctimer_enter_time_rato_tock[cpu] = curr_time_rato_tock;
	g_bctimer_enter_cpuset[cpu] = broadcast_timer_on;
}

static void bctimer_record_exit(unsigned int cpu)
{
	u64 curr_time = vtimekeep_tock();
	g_bctimer_exit_time_rato_tock[cpu] = curr_time;
	g_bctimer_exit_cpuset[cpu] = broadcast_timer_on;
}

static void bctimer_record_wakeup(unsigned int cpu, u64 curr_time)
{
	unsigned int from_cpu = smp_current_cpu_id();
	g_bctimer_wakeup_time_rato_tock[cpu] = curr_time;
	g_bctimer_wakeup_cpu[cpu] = from_cpu;
}

#define BCTIMER_CPUINFO(cur_cpu, attach_cpu, from) \
	(((cur_cpu) & 0xff) | (((attach_cpu) & 0xff) << 8) | (((from) & 0xff) << 16))
#define BCTIMER_CUR_CPU(cpuinfo) ((cpuinfo) & 0xff)
#define BCTIMER_ATTACH_CPU(cpuinfo) (((cpuinfo) >> 8) & 0xff)
#define BCTIMER_FROM(cpuinfo) (((cpuinfo) >> 16) & 0xff)

enum bctimer_program_from {
	BCTIMER_EXIT,
	BCTIMER_ENTER,
	BCTIMER_INTR,
};

#define STEP 4
#define ARRAY_LEN_MULTIPLE_OF_STEP ((CONFIG_NR_CPUS + STEP - 1) / STEP * STEP)
struct bctimer_program_log_entry {
	u64 cpu_info;
	u64 time_rato_tock;
	u64 expire_rato_tock;
	u64 expire_bctimer;
	u64 percpu_exp_rato_tock[ARRAY_LEN_MULTIPLE_OF_STEP];
};

#define LOG_NR_MAX 8
static struct bctimer_program_log_entry bctime_program_logs[LOG_NR_MAX];
static int bctimer_log_index = 0;

static void bctimer_record_program(u64 cpuinfo, u64 time_rato_tock, u64 expire_rato_tock, u64 expire_bctimer)
{
	bctime_program_logs[bctimer_log_index % LOG_NR_MAX].cpu_info = cpuinfo;
	bctime_program_logs[bctimer_log_index % LOG_NR_MAX].time_rato_tock = time_rato_tock;
	bctime_program_logs[bctimer_log_index % LOG_NR_MAX].expire_rato_tock = expire_rato_tock;
	bctime_program_logs[bctimer_log_index % LOG_NR_MAX].expire_bctimer = expire_bctimer;
	for (int idx = 0; idx < CONFIG_NR_CPUS; idx++) {
		bctime_program_logs[bctimer_log_index % LOG_NR_MAX].percpu_exp_rato_tock[idx] = percpu_broadcast_expire[idx];
	}
	bctimer_log_index = (bctimer_log_index + 1) % LOG_NR_MAX;
}

static void bctimer_program_log(int count, struct bctimer_program_log_entry *entry)
{
	struct time_mono_t mt_time;
	struct time_mono_t mt_exp;
	const char *from_strs[] = {"exit", "enter", "intr"};

	if (entry->time_rato_tock > 0) {
		mt_time = time_tock_to_mono_nolock(entry->time_rato_tock);
		mt_exp = time_tock_to_mono_nolock(entry->expire_rato_tock);
		klog_error("program %2d: cpu:%llu atta_cpu:%llu %s, time:%lld.%06lld (tock: %llu),"
			   " exp:%lld.%06lld (tock: %llu), bc_exp:%llu\n",
			   count, BCTIMER_CUR_CPU(entry->cpu_info), BCTIMER_ATTACH_CPU(entry->cpu_info),
			   from_strs[BCTIMER_FROM(entry->cpu_info)],
			   mt_time.sec, mt_time.nsec / __NSEC_PER_USEC, entry->time_rato_tock,
			   mt_exp.sec, mt_exp.nsec / __NSEC_PER_USEC, entry->expire_rato_tock,
			   entry->expire_bctimer);
#define STEP_IDX2 2
#define STEP_IDX3 3
		for (int idx = 0; idx < CONFIG_NR_CPUS; idx += STEP) {
			klog_error("  program %2d exp tock: cpu%d (%llu) cpu%d (%llu) cpu%d (%llu) cpu%d (%llu)\n", count,
				   idx, entry->percpu_exp_rato_tock[idx], idx + 1, entry->percpu_exp_rato_tock[idx + 1],
				   idx + STEP_IDX2, entry->percpu_exp_rato_tock[idx + STEP_IDX2],
				   idx + STEP_IDX3, entry->percpu_exp_rato_tock[idx + STEP_IDX3]);
		}
	}
}

static void bctimer_output_program_logs(void)
{
	for (int idx = 0; idx < LOG_NR_MAX; idx++) {
		bctimer_program_log(idx, &bctime_program_logs[(idx + bctimer_log_index) % LOG_NR_MAX]);
	}
}

static void bctimer_output_time(u64 time_rato_toc, const char *name, unsigned int cpu)
{
	struct time_mono_t mtime;
	mtime = time_tock_to_mono_nolock(time_rato_toc);
	klog_error_nolock("[broadcast timer]cpu%2u %18s : %lld.%06lld (tock: %llu)\n",
			  cpu, name, mtime.sec, mtime.nsec / __NSEC_PER_USEC, time_rato_toc);
}

static void bctimer_percpu_info(unsigned int cpu)
{
	struct time_mono_t mtime_enter, mtime_exit, mtime_p_enter, mtime_wake;
	mtime_p_enter = time_tock_to_mono_nolock(g_bctimer_enter_expire_rato_tock[cpu]);
	mtime_enter = time_tock_to_mono_nolock(g_bctimer_enter_time_rato_tock[cpu]);
	mtime_exit = time_tock_to_mono_nolock(g_bctimer_exit_time_rato_tock[cpu]);
	mtime_wake = time_tock_to_mono_nolock(g_bctimer_wakeup_time_rato_tock[cpu]);
	klog_error_nolock("cpu%2u: enter: %lld.%06lld (tock: %llu) enter exp: %lld.%06lld (tock: %llu) enter cpuset: 0x%x;"
			" exit: %lld.%06lld (tock: %llu) exit cpuset: 0x%x; wakeup by cpu %u on %lld.%06lld (tock: %llu)\n",
			  cpu, mtime_enter.sec, mtime_enter.nsec / __NSEC_PER_USEC, g_bctimer_enter_time_rato_tock[cpu],
			  mtime_p_enter.sec, mtime_p_enter.nsec / __NSEC_PER_USEC, g_bctimer_enter_expire_rato_tock[cpu],
			  g_bctimer_enter_cpuset[cpu].__bits,
			  mtime_exit.sec, mtime_exit.nsec / __NSEC_PER_USEC, g_bctimer_exit_time_rato_tock[cpu],
			  g_bctimer_exit_cpuset[cpu].__bits, g_bctimer_wakeup_cpu[cpu],
			  mtime_wake.sec, mtime_wake.nsec / __NSEC_PER_USEC, g_bctimer_wakeup_time_rato_tock[cpu]);
}

static struct broadcast_timer_s *current_broadcast_timer(void)
{
	return &global_broadcast_timer;
}

void output_broadcast_timer(void)
{
	struct broadcast_timer_s *bctimer = current_broadcast_timer();
	if (bctimer != NULL && bctimer->pdev != NULL && bctimer->pdev->dump != NULL) {
		bctimer->pdev->dump(bctimer->pdev);
	}

	bctimer_output_time(g_bctimer_start_time_rato_tock, "start time", CONFIG_NR_CPUS);
	bctimer_output_time(g_bctimer_cancel_time_rato_tock, "cancel time", CONFIG_NR_CPUS);

	for (unsigned int cpu = 0u; cpu < CONFIG_NR_CPUS; cpu++) {
		bctimer_percpu_info(cpu);
	}
	bctimer_output_program_logs();
}
/* debug end */

static unsigned int cpu_of_next_expire(u64 *expire)
{
	unsigned int cpu = CONFIG_NR_CPUS;

	*expire = BROADCAST_TIMER_EXPIRE_MAX;

	for (unsigned int i = 0u; i < CONFIG_NR_CPUS; i++) {
		if (percpu_broadcast_expire[i] < *expire) {
			*expire = percpu_broadcast_expire[i];
			cpu = i;
		}
	}

	return cpu;
}

static void wake_up_cpu(unsigned int cpu)
{
	(void)notify_cpu_resched(cpu);
}

/*
 * Need to check the chip features. If the current CPU does not support
 * the C3_STOP state, the current CPU will not be recorded in broadcast_timer_mask
 * and broadcast_timer_on.
 */
void enable_broadcast_timer(void)
{
	unsigned int cpu;

	cpu = smp_current_cpu_id();

	spinlock_acquire(&broadcast_timer_lock);
	broadcast_timer_mask = cpuset_add(broadcast_timer_mask, cpu);
	spinlock_release(&broadcast_timer_lock);
}

void disable_broadcast_timer(void)
{
	unsigned int cpu;
	struct broadcast_timer_s *bctimer = NULL;

	cpu = smp_current_cpu_id();
	spinlock_acquire(&broadcast_timer_lock);
	broadcast_timer_mask = cpuset_del(broadcast_timer_mask, cpu);
	if (cpuset_is_empty(broadcast_timer_mask)) {
		bctimer = current_broadcast_timer();
		if (bctimer->pdev != NULL) {
			/* disable clockevent */
			bctimer->cancel(bctimer);
		} else {
			klog_error("broadcast timer is NULL\n");
		}
	}
	spinlock_release(&broadcast_timer_lock);
}

/* Caller should hold the broadcast_timer_lock */
static u64 tock_to_global_timer_tock(u64 expire)
{
	u32 global_timer_freq = 0;
	u32 percpu_timer_freq = 0;
	u64 ret_expire = 0;
	struct broadcast_timer_s *bctimer = NULL;

	if (global_div.mul == 0 && global_div.mov == 0) {
		percpu_timer_freq = vtimekeep_freq();
		bctimer = current_broadcast_timer();
		if (bctimer->pdev != NULL) {
			global_timer_freq = bctimer->freq(bctimer);
		} else {
			global_timer_freq = percpu_timer_freq;
			klog_error("broadcast timer is NULL\n");
		}
		global_div = div_cal_exp_divsor(percpu_timer_freq, global_timer_freq);
	}

	ret_expire = div_cal(expire, &global_div);
	if (ret_expire > MAX_GLOBAL_TIMER_TOCK) {
		ret_expire = MAX_GLOBAL_TIMER_TOCK;
	}

	return ret_expire;
}

int enter_broadcast_timer(void)
{
	int err = E_HM_OK;
	unsigned int cpu;
	u64 curr_time;
	struct broadcast_timer_s *bctimer = NULL;
	u64 expire = 0ULL;

	cpu = smp_current_cpu_id();

	spinlock_acquire(&broadcast_timer_lock);

	if (!cpuset_has(broadcast_timer_mask, cpu)) {
		err = E_HM_INVAL;
	}

	if (err == E_HM_OK) {
		bctimer = current_broadcast_timer();
		if (bctimer->pdev == NULL) {
			klog_error("broadcast timer is NULL\n");
			err = E_HM_INVAL;
		}
	}

	if (err == E_HM_OK) {
		curr_time = vtimekeep_tock();
		expire = timer_rbt_first_timeout(cpu);
		if (curr_time >= expire) {
			err = E_HM_INVAL;
		}
	}

	if (err == E_HM_OK) {
		if (cpuset_is_empty(broadcast_timer_on)) {
			/* enable clockevent */
			bctimer->start(bctimer);
		}

		broadcast_timer_on = cpuset_add(broadcast_timer_on, cpu);
		percpu_broadcast_expire[cpu] = expire;
		bctimer->reprogram(bctimer, BCTIMER_CPUINFO(cpu, 0, BCTIMER_ENTER), curr_time, expire);
		bctimer_record_enter(cpu, expire, curr_time);
	}

	spinlock_release(&broadcast_timer_lock);

	return err;
}

static void wake_up_expired_cpu(struct broadcast_timer_s *bctimer)
{
	unsigned int cpu;
	u64 curr_time;
	u64 next_expire;

	curr_time = vtimekeep_tock();
	for (;;) {
		cpu = cpu_of_next_expire(&next_expire);
		if (next_expire <= curr_time) {
			bctimer_record_wakeup(cpu, curr_time);
			wake_up_cpu(cpu);
			broadcast_timer_on = cpuset_del(broadcast_timer_on, cpu);
			percpu_broadcast_expire[cpu] = BROADCAST_TIMER_EXPIRE_MAX;
		} else if (next_expire != BROADCAST_TIMER_EXPIRE_MAX) {
			bctimer->reprogram(bctimer, BCTIMER_CPUINFO(cpu, 0, BCTIMER_EXIT), curr_time, next_expire);
			break;
		} else {
			break;
		}
	}
}

int exit_broadcast_timer(void)
{
	unsigned int cpu;
	struct broadcast_timer_s *bctimer = NULL;
	int err = E_HM_OK;

	bctimer = current_broadcast_timer();
	if (bctimer->pdev == NULL) {
		klog_error("broadcast timer is NULL\n");
		err = E_HM_INVAL;
	}

	if (err == E_HM_OK) {
		cpu = smp_current_cpu_id();
		spinlock_acquire(&broadcast_timer_lock);

		bctimer_record_exit(cpu);
		if (cpuset_has(broadcast_timer_on, cpu)) {
			broadcast_timer_on = cpuset_del(broadcast_timer_on, cpu);
			percpu_broadcast_expire[cpu] = BROADCAST_TIMER_EXPIRE_MAX;
		}

		wake_up_expired_cpu(bctimer);
		if (cpuset_is_empty(broadcast_timer_on)) {
			/* disable clockevent */
			bctimer->cancel(bctimer);
		}

		spinlock_release(&broadcast_timer_lock);
	}

	return err;
}

static u32 broadcast_timer_freq(struct broadcast_timer_s *timer)
{
	struct ptimedev_s *pdev = timer->pdev;

	return pdev->freq(pdev);
}

static void start_broadcast_timer(struct broadcast_timer_s *timer)
{
	struct ptimedev_s *pdev = timer->pdev;

	bctimer_record_start_time();
	pdev->start(pdev);
}

static void cancel_broadcast_timer(struct broadcast_timer_s *timer)
{
	struct ptimedev_s *pdev = timer->pdev;

	bctimer_record_cancel_time();
	(void)pdev->cancel(pdev);
}

static void reprogram_broadcast_timer(struct broadcast_timer_s *timer, unsigned int cpuinfo,
				      u64 curr_time, u64 expire)
{
	u64 next_expire;
	unsigned int next_cpu;
	unsigned int curr_cpu = smp_current_cpu_id();
	struct ptimedev_s *pdev = timer->pdev;
	u64 global_expire;
	unsigned int from_enter = BCTIMER_FROM(cpuinfo);

	unsigned int broadcast_cpu = BCTIMER_CUR_CPU(cpuinfo);

	next_cpu = cpu_of_next_expire(&next_expire);
	if ((broadcast_cpu == next_cpu) && (expire == next_expire)) {
		global_expire = tock_to_global_timer_tock(expire - curr_time);
		/* the minimum valid value is 1 */
		global_expire = global_expire == 0ULL ? 1ULL : global_expire;
		pdev->attr_cpu = broadcast_cpu;
		bctimer_record_program(BCTIMER_CPUINFO(curr_cpu, broadcast_cpu, from_enter), curr_time, expire, global_expire);
		pdev->program(pdev, curr_time, global_expire);
	}
}

static unsigned long handle_intr(struct ptimedev_s *pdev, u64 global_time, struct tcb_s *tcb, void *arg)
{
	u64 curr_time;
	u64 next_expire;
	u64 global_next_expire;
	unsigned int cpu;
	unsigned int curr_cpu = smp_current_cpu_id();
	struct broadcast_timer_s *bctimer = NULL;

	UNUSED(pdev);
	UNUSED(global_time);
	bctimer = (struct broadcast_timer_s *)(uptr_t)(arg);
	bctimer->preempted_tcb = tcb;

	spinlock_acquire(&broadcast_timer_lock);
	for (;;) {
		cpu = cpu_of_next_expire(&next_expire);
		curr_time = vtimekeep_tock();
		if (next_expire <= curr_time) {
			/* wake up the CPU that has expired */
			if (cpuset_has(broadcast_timer_on, cpu)) {
				/* CPUidle wake up cpu */
				bctimer_record_wakeup(cpu, curr_time);
				wake_up_cpu(cpu);
			}
			broadcast_timer_on = cpuset_del(broadcast_timer_on, cpu);
			percpu_broadcast_expire[cpu] = BROADCAST_TIMER_EXPIRE_MAX;
		} else if (next_expire == BROADCAST_TIMER_EXPIRE_MAX) {
			bctimer_record_cancel_time();
			bctimer->pdev->cancel(bctimer->pdev);
			break;
		} else {
			next_expire -= curr_time;
			global_next_expire = tock_to_global_timer_tock(next_expire);
			/* the minimum valid value is 1 */
			global_next_expire = global_next_expire == 0ULL ? 1ULL : global_next_expire;
			bctimer->pdev->attr_cpu = cpu;
			bctimer_record_program(BCTIMER_CPUINFO(curr_cpu, cpu, BCTIMER_INTR), curr_time,
					       next_expire + curr_time, global_next_expire);
			bctimer->pdev->program(bctimer->pdev, curr_time, global_next_expire);
			break;
		}
	}
	spinlock_release(&broadcast_timer_lock);

	return 0ULL;
}

void register_broadcast_timer(struct ptimedev_s *pdev)
{
	int err;

	if (pdev != NULL) {
		global_broadcast_timer.pdev = pdev;
		BUG_ON(pdev->init_oneshot == NULL);
		err = pdev->init_oneshot(pdev, handle_intr, &global_broadcast_timer);
		BUG_ON(err != 0);
	}
}

#endif

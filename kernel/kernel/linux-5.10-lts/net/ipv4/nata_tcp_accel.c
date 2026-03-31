// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 *
 * Network and Application-driven Transport Augmentation (NATA):
 * TCP transmission acceleration.
 * Authors: yuhui
 */
#if defined(CONFIG_TCP_NATA_ACCEL)
#include <linux/spinlock.h>
#include <linux/timer.h>
#include <linux/string.h>
#include <net/inet_sock.h>
#include <net/sock.h>
#include <net/nata_tcp_accel.h>
#include <net/tcp.h>

#define NATA_TCP_INVALID_UID 0xffffffff
#define NATA_TCP_ACCEL_MSS 1500
#define NATA_TCP_ACCEL_STATS_INTERVAL 1000
#define NATA_TCP_ACCEL_TIMEORT_INTERVAL 300000

static uid_t nata_tcp_accel_uid __read_mostly = NATA_TCP_INVALID_UID;
MODULE_PARM_DESC(nata_tcp_accel_uid, "uid accelerated by tcp");

static bool nata_tcp_accel_flag __read_mostly;
MODULE_PARM_DESC(nata_tcp_accel_flag, "switch tcp accel enable, default false");

int nata_abnormal_min_cwnd __read_mostly = 200;
module_param(nata_abnormal_min_cwnd, int, 0644);
MODULE_PARM_DESC(nata_abnormal_min_cwnd, "tcp accel config abnormal min cwnd, default 200");

int nata_normal_min_cwnd __read_mostly = 600;
module_param(nata_normal_min_cwnd, int, 0644);
MODULE_PARM_DESC(nata_normal_min_cwnd, "tcp accel config nomorl min cwnd, default 600");

static DEFINE_SPINLOCK(nata_tcp_accel_lock);

unsigned int nata_tcp_accel_srtt __read_mostly = 50000;
module_param(nata_tcp_accel_srtt, uint, 0644);
MODULE_PARM_DESC(nata_tcp_accel_srtt, "tcp accel config srtt threshold, the unit is microsecond, default 50ms");

static bool tcp_accel_proc_flag;

static unsigned int nata_tcp_accel_time;

static struct nata_tcp_accel_info *tcp_accel_record;

static nata_tcp_report_callback tcp_accel_report_func;

struct tcp_accel_timers {
	struct timer_list stats_timer;
	atomic_t stats_active;
};

static struct tcp_accel_timers *accel_timers;

bool nata_tcp_accel_check(struct sock *sk)
{
	uid_t uid;
	struct tcp_sock *tp;

	if (!sk_fullsock(sk))
		return false;

	if (!nata_tcp_accel_flag) {
		tp = tcp_sk(sk);
		tp->tcp_accel_flag = false;
		return false;
	}

	uid = sock_net_uid(sock_net(sk), sk).val;
	if (uid != nata_tcp_accel_uid) {
		tp = tcp_sk(sk);
		tp->tcp_accel_flag = false;
		return false;
	}

	return true;
}

void nata_tcp_accel_proc(struct sock *sk, enum nata_tcp_accel_stage stage)
{
	struct tcp_sock *tp = tcp_sk(sk);

	if (!tp->snd_wnd || !tp->snd_cwnd)
		return;

	/* If the RTT is smaller than the threshold, acceleration is not performed. */
	if ((tp->srtt_us >> 3) < nata_tcp_accel_srtt) {
		tp->tcp_accel_flag = false;
		return;
	}

	if (tp->bytes_acked < (nata_normal_min_cwnd * NATA_TCP_ACCEL_MSS))
		return;

	if (stage == NATA_TCP_ACCEL_STAGE_SSTHRESH) {
		if (tp->snd_cwnd < nata_abnormal_min_cwnd) {
			/* Enables the current TCP flow to enter the acceleration state. */
			if (!tp->tcp_accel_flag)
				tp->tcp_accel_flag = true;
			tp->snd_cwnd = max_t(u32, nata_abnormal_min_cwnd, tp->snd_cwnd);
		}
	} else {
		if (tp->snd_cwnd < nata_normal_min_cwnd) {
			/* Enables the current TCP flow to enter the acceleration state. */
			if (!tp->tcp_accel_flag)
				tp->tcp_accel_flag = true;

			tp->snd_cwnd = max_t(u32, nata_normal_min_cwnd, tp->snd_cwnd);
		}
	}

	if (!tp->tcp_accel_flag)
		return;

	/* Used to collect statistics on the effective duration. */
	if (READ_ONCE(tcp_accel_proc_flag) == false)
		WRITE_ONCE(tcp_accel_proc_flag, true);
}

static void tcp_time_record(struct nata_tm *time)
{
	struct timespec64 ts;
	struct tm tm;

	ktime_get_real_ts64(&ts);
	time64_to_tm(ts.tv_sec, 0, &tm);
	time->tm_sec = tm.tm_sec;
	time->tm_min = tm.tm_min;
	time->tm_hour = tm.tm_hour;
	time->tm_mday = tm.tm_mday;
	time->tm_mon = tm.tm_mon;
	time->tm_year = tm.tm_year;
}

static void tcp_accel_record_start_phase(void)
{
	tcp_accel_record->valid = true;
	tcp_accel_record->uid = nata_tcp_accel_uid;
	tcp_time_record(&tcp_accel_record->start_time);
}

static void tcp_accel_record_end_phase(enum nata_tcp_accel_close reason)
{
	if (!tcp_accel_record->valid)
		return;

	tcp_time_record(&tcp_accel_record->end_time);
	tcp_accel_record->duration = nata_tcp_accel_time;
	tcp_accel_record->reason = reason;

	if (tcp_accel_report_func)
		tcp_accel_report_func(tcp_accel_record);
	tcp_accel_record->valid = false;
}

static void tcp_accel_start_stats_timer(void)
{
	if (atomic_read(&accel_timers->stats_active) == true)
		return;

	mod_timer(&accel_timers->stats_timer, jiffies +
		msecs_to_jiffies(NATA_TCP_ACCEL_STATS_INTERVAL));
	atomic_set(&accel_timers->stats_active, 1);
}

static void tcp_accel_stop_stats_timer(void)
{
	if (atomic_read(&accel_timers->stats_active) == 0)
		return;

	(void)del_timer_sync(&accel_timers->stats_timer);
	atomic_set(&accel_timers->stats_active, 0);
}

static void tcp_accel_stats_timer_pro(struct timer_list *t)
{
	struct tcp_accel_timers *tmr = from_timer(tmr, t, stats_timer);

	if (READ_ONCE(tcp_accel_proc_flag)) {
		if (!tcp_accel_record->valid) {
			tcp_accel_record_start_phase();
			nata_tcp_accel_time = 0;
		}

		nata_tcp_accel_time++;
		WRITE_ONCE(tcp_accel_proc_flag, false);
	}

	mod_timer(&tmr->stats_timer, jiffies + msecs_to_jiffies(NATA_TCP_ACCEL_STATS_INTERVAL));
}

int nata_tcp_accel_start(uid_t uid)
{
	spin_lock(&nata_tcp_accel_lock);

	if (nata_tcp_accel_flag) {
		if (nata_tcp_accel_uid != NATA_TCP_INVALID_UID && nata_tcp_accel_uid != uid) {
			tcp_accel_stop_stats_timer();
			tcp_accel_record_end_phase(NATA_TCP_ACCEL_CLOSE_SWITCH);
		} else {
			spin_unlock(&nata_tcp_accel_lock);
			return 0;
		}
	}

	nata_tcp_accel_uid = uid;
	nata_tcp_accel_flag = true;

	tcp_accel_start_stats_timer();

	spin_unlock(&nata_tcp_accel_lock);
	return 0;
}

int nata_tcp_accel_stop(enum nata_tcp_accel_close reason)
{
	spin_lock(&nata_tcp_accel_lock);

	if (nata_tcp_accel_flag) {
		tcp_accel_stop_stats_timer();
		nata_tcp_accel_flag = false;
		nata_tcp_accel_uid = NATA_TCP_INVALID_UID;
		tcp_accel_record_end_phase(reason);
	}

	spin_unlock(&nata_tcp_accel_lock);
	return 0;
}

int nata_tcp_accel_config(bool accel_flag, uid_t uid, enum nata_tcp_accel_close reason)
{
	if (!accel_flag)
		return nata_tcp_accel_stop(reason);

	return  nata_tcp_accel_start(uid);
}
EXPORT_SYMBOL(nata_tcp_accel_config);

int nata_tcp_accel_reg_report(nata_tcp_report_callback report)
{
	if (!report)
		return -EINVAL;
	tcp_accel_report_func = report;
	return 0;
}
EXPORT_SYMBOL(nata_tcp_accel_reg_report);

static int __init nata_tcp_accel_init(void)
{
	accel_timers = kmalloc(sizeof(*accel_timers), GFP_KERNEL);
	if (!accel_timers)
		return -ENOMEM;

	atomic_set(&accel_timers->stats_active, 0);
	timer_setup(&accel_timers->stats_timer, tcp_accel_stats_timer_pro, 0);

	tcp_accel_record = kmalloc(sizeof(*tcp_accel_record), GFP_KERNEL);
	if (!tcp_accel_record) {
		kfree(accel_timers);
		accel_timers = NULL;
		return -ENOMEM;
	}

	(void)memset((void *)tcp_accel_record, 0, sizeof(*tcp_accel_record));
	return 0;
}

static void __exit nata_tcp_accel_exit(void)
{
	tcp_accel_stop_stats_timer();

	kfree(accel_timers);
	accel_timers = NULL;

	kfree(tcp_accel_record);
	tcp_accel_record = NULL;
}

module_init(nata_tcp_accel_init);
module_exit(nata_tcp_accel_exit);
#endif

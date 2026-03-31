/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#ifndef __HTP_TIMER_H__
#define __HTP_TIMER_H__

#include <linux/version.h>
#include <net/sock.h>

enum {
	HTP_RETRANS_TIMER,	  /* 重传定时器 */
	HTP_KEEPALIVE_TIMER,   /* 保活定时器 */
	HTP_CONNECT_TIMER,	  /* 连接重传定时器*/
	HTP_MAX_TIMER,
};

enum htp_enum {
	HTP_MSQ_THROTTLED,
	HTP_MSQ_QUEUED,
	HTP_MSQ_DEFERRED,	   /* htp_tasklet_func() found socket was owned */
	HTP_WRITE_TIMER_DEFERRED,  /* htp_write_timer() found socket was owned */
	HTP_DELACK_TIMER_DEFERRED, /* htp_delack_timer() found socket was owned */
};

struct rtx_timer_data {
	__u8	pend : 7,
		frto : 1;
	__u8	 retransmits;
	__u8	 backoff;
	__u8	probes;
	__u32	rto;
	unsigned long	timeout;
};

/* 定时器回调注册模块 */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5,10,0)
typedef struct timer_list *htp_timer_ptr;
typedef void (*timer_func)(htp_timer_ptr);
static inline void htp_setup_timer(struct timer_list *timer, timer_func func)
{
	timer_setup(timer, func, 0);
}
#else
typedef unsigned long htp_timer_ptr;
typedef void (*timer_func)(htp_timer_ptr);
static inline void htp_setup_timer(struct timer_list *timer, timer_func func)
{
	setup_timer(timer, func, (unsigned long)timer);
}
#endif

struct rtx_timer_handler {
	struct timer_list timer;
	struct rtx_timer_data timer_data;
};

typedef void (*timer_handler_func)(struct sock *);

struct timer_handler_ops {
	timer_handler_func init;
	timer_handler_func destroy;
};

extern const struct timer_handler_ops htp_retrans_timer_ops;

void htp_init_timer(struct sock *sk, u8 timer_type); /* 定时器初始化 */
void htp_destroy_timer(struct sock *sk, u8 timer_type); /* 定时器销毁 */
#endif /* __HTP_TIMER_H__ */
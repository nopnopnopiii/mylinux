/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * License terms: GNU General Public License Version 2(GPL-2.0)
 * Author: HTP
 * Hml Transmission Protocol.
 * Part of the code refers to the Linux tcpip stack
 */

#ifndef __HTP_LOG_H__
#define __HTP_LOG_H__

#ifdef pr_fmt
#undef pr_fmt
#endif
#define pr_fmt(fmt) "[htp]%s[%d] : " fmt, __func__, __LINE__
#define pr_sk_fmt(sk, fmt) "[htp]%s[%d]%d:%d : " fmt, __func__, __LINE__, (sk)->src_port, (sk)->dst_port

extern int sysctl_htp_debug;

#ifdef HTP_DEBUG_FTRACE
#define htp_printk(fmt, lvl, ...) trace_printk("[nstack_htp]"fmt, ##__VA_ARGS__)
#define htp_sk_printk(sk, fmt, lvl, ...) trace_printk("[nstack_htp]%d:%d "fmt, (sk)->src_port, (sk)->dst_port, \
													  ##__VA_ARGS__)
#else
#define htp_printk(fmt, lvl, ...) printk(lvl pr_fmt(fmt), ##__VA_ARGS__)
#define htp_sk_printk(sk, fmt, lvl, ...)  printk(lvl pr_sk_fmt(sk, fmt), ##__VA_ARGS__)
#endif

/* htp_debug also use KERN_INFO for kenrel is not print level KERN_DEBUG */
#define htp_debug(fmt, ...)	\
	do {	\
		if (unlikely(sysctl_htp_debug >= LOGLEVEL_DEBUG))	\
			htp_printk(fmt, KERN_INFO, ##__VA_ARGS__); \
	} while (0)

#define htp_info(fmt, ...)	\
	do {	\
		if (likely(sysctl_htp_debug >= LOGLEVEL_INFO))		\
			htp_printk(fmt, KERN_INFO, ##__VA_ARGS__); \
	} while (0)

#define htp_warn(fmt, ...)	\
	do {	\
		if (likely(sysctl_htp_debug >= LOGLEVEL_WARNING))	\
			htp_printk(fmt, KERN_WARNING, ##__VA_ARGS__); \
	} while (0)

#define htp_err(fmt, ...)	\
	do {	\
		if (likely(sysctl_htp_debug >= LOGLEVEL_ERR))		\
			htp_printk(fmt, KERN_ERR, ##__VA_ARGS__); \
	} while (0)

#define htp_sk_debug(sk, fmt, ...)	\
	do {	\
		if (unlikely(sysctl_htp_debug >= LOGLEVEL_DEBUG))	\
			htp_sk_printk(sk, fmt, KERN_INFO, ##__VA_ARGS__); \
	} while (0)

#define htp_sk_info(sk, fmt, ...)	\
	do {	\
		if (likely(sysctl_htp_debug >= LOGLEVEL_INFO))		\
			htp_sk_printk(sk, fmt, KERN_INFO, ##__VA_ARGS__); \
	} while (0)

#define htp_sk_warn(sk, fmt, ...)	\
	do {	\
		if (likely(sysctl_htp_debug >= LOGLEVEL_WARNING))	\
			htp_sk_printk(sk, fmt, KERN_WARNING, ##__VA_ARGS__); \
	} while (0)

#define htp_sk_err(sk, fmt, ...)	\
	do {	\
		if (likely(sysctl_htp_debug >= LOGLEVEL_ERR))		\
			htp_sk_printk(sk, fmt, KERN_ERR, ##__VA_ARGS__); \
	} while (0)

#define MACFMT "%02x:%02x:%02x:%02x:**:**"
#define MACDATA(mac) (mac)[0], (mac)[1], (mac)[2], (mac)[3]

#endif /* __HTP_LOG_H__ */

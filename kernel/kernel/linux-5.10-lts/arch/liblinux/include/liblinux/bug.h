/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef __LIBLINUX_BUG_H__
#define __LIBLINUX_BUG_H__

#ifdef CONFIG_LIBLINUX_DEBUG
# define DEBUG_BUG_ON(...)	BUG_ON(__VA_ARGS__)
#else
# define DEBUG_BUG_ON(...)
#endif

#endif /* __LIBLINUX_BUG_H__ */

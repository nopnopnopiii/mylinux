/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Perf unwind intapi in sysmgr
 * Author: Huawei OS Kernel Lab
 * Create: Apr Sun 27 10:05:16 2025
 */

#ifndef SYSMGR_INTAPI_INSPECTOR_UNWIND_UNWIND_H
#define SYSMGR_INTAPI_INSPECTOR_UNWIND_UNWIND_H

#include <lib/unwind/unwind_user.h>
#include <hmkernel/types.h>
#include <hongmeng/errno.h>

struct thread_s;
struct unwind_configer_s {
	void (*init)(void);
	bool (*config_unwind)(struct thread_s *thread, struct unwind_user_context_data_s *context_data);
};

struct unwind_configer_section_data_s {
	unsigned int unwind_class;
	const struct unwind_configer_s *configer;
};

#define unwind_register_configer(__unwind_class, __unwind_configer) \
	static struct unwind_configer_section_data_s __unwind_configer_##__unwind_class  __used \
	__attribute__((section("__sysmgr_unwind_configer"))) = { \
		.unwind_class = (__unwind_class), \
		.configer = (__unwind_configer), \
	}

typedef int (*unwind_config_post)(unsigned int unwind_class,
				  struct unwind_user_config_data_s *config_data, void *post_arg);
int unwind_config(struct thread_s *thread, struct unwind_user_config_data_s *config_data,
		  unwind_config_post post_func, void *post_arg, bool break_on_succ);
int unwind_config_on_mask(struct thread_s *thread, struct unwind_user_config_data_s *config_data,
			  unwind_config_post post_func, void *post_arg,
			  bool break_on_succ, unsigned int unwind_user_mask);

#endif

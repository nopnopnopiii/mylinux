/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Definition for user stack unwind
 * Author: Huawei OS Kernel Lab
 * Create: Wed Feb 19 11:58:46 2025
 */

#ifndef KLIBS_UNWIND_UNWIND_USER_H
#define KLIBS_UNWIND_UNWIND_USER_H

#include <hmkernel/types.h>
#include <lib/unwind/unwind.h>
#include <hmkernel/types.h>

struct unwind_user_class_s;
struct unwind_user_context_s;
enum {
	UNWIND_USER_CLASS_ARKTS = 0,
	UNWIND_USER_CLASS_MAX
};

#define UNWIND_USER_CLASS_FULL_MASK (unsigned int)((1U << UNWIND_USER_CLASS_MAX) - 1U)
#define unwind_user_build_class_mask(user_class) (unsigned int)(1U << (user_class))
#define unwind_user_class_in_mask(class_mask, user_class) \
	(((class_mask) & unwind_user_build_class_mask(user_class)) != 0U)

typedef int (*unwind_mem_read_func)(const struct unwind_user_context_s *context,
		__uptr_t addr, void *data, unsigned int len);

#define UNWIND_USER_CONTEXT_DATA_LEN_MAX 16
struct unwind_user_context_data_s {
	__u8 data[UNWIND_USER_CONTEXT_DATA_LEN_MAX] __attribute__((aligned(sizeof(__u64))));
};
#define unwind_user_data_to_type(__data, __type) ptr_to_type(&((__data)->data[0]), __type)

struct unwind_user_config_data_s {
	unsigned int unwind_class;
	struct unwind_user_context_data_s context_data;
};

struct unwind_user_context_s {
	const struct unwind_user_class_s *unwinder;
	/* private data used by the class */
	const struct unwind_user_context_data_s *data;

	unwind_mem_read_func read_mem;
	void *mem_read_arg;

	/* this unwinder is used to unwind frames currently,
	 * should set to false by the unwinder when unwind finshed */
	__bool in_use;
};

#define unwind_user_context_data_of(__context, __type) unwind_user_data_to_type((__context)->data, __type)

struct unwind_user_class_s {
	__bool (*frame_matched)(const struct unwind_user_context_s *context,
				const struct stack_frame_s *cur_frame);
	struct stack_frame_s (*unwind_next)(struct unwind_user_context_s *context,
					    const struct stack_frame_s *cur_frame);
};

static inline int unwind_user_read_data(const struct unwind_user_context_s *context,
		__uptr_t addr, void *data, unsigned int len)
{
	return context->read_mem(context, addr, data, len);
}

/* end this unwinder, should be called by the unwinder when no any frame can be unwinded */
static inline void unwind_user_finish(struct unwind_user_context_s *context)
{
	context->in_use = __false;
}

static inline int unwind_user_should_use_current(struct unwind_user_context_s *context,
						 struct stack_frame_s *cur_frame)
{
	__bool ret = __false;
	if (context->in_use) {
		ret = __true;
	}  else {
		if ((cur_frame != __NULL) && context->unwinder->frame_matched(context, cur_frame)) {
			context->in_use = __true;
			ret = __true;
		}
	}
	return ret;
}

void unwind_user_register_class(unsigned int unwind_class, const struct unwind_user_class_s *unwinder);
const struct unwind_user_class_s *unwind_user_find_class(unsigned int unwind_class);

#endif

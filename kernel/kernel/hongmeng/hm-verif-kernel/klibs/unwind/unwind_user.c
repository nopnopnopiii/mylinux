/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Implementation user unwind framework
 * Author: Huawei OS Kernel Lab
 * Create: Thu Feb 20 15:37:49 2025
 */

#include <lib/unwind/unwind_user.h>
#include <hmkernel/panic.h>

static const struct unwind_user_class_s *g_unwinders[UNWIND_USER_CLASS_MAX];

void unwind_user_register_class(unsigned int unwind_class, const struct unwind_user_class_s *unwinder)
{
	BUG_ON(unwinder == NULL);
	BUG_ON(unwind_class >= UNWIND_USER_CLASS_MAX, "unwind class out of range:%u\n", unwind_class);
	BUG_ON(g_unwinders[unwind_class] != NULL &&
			g_unwinders[unwind_class] != unwinder, "unwind class already registered");
	g_unwinders[unwind_class] = unwinder;
}

const struct unwind_user_class_s *unwind_user_find_class(unsigned int unwind_class)
{
	const struct unwind_user_class_s *unwinder = NULL;
	if (unwind_class < UNWIND_USER_CLASS_MAX) {
		unwinder = g_unwinders[unwind_class];
	}

	return unwinder;
}

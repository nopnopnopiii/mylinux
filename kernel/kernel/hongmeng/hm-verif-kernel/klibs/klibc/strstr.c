/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: strstr
 * Author: Huawei OS Kernel Lab
 * Create: Wed May 14 16:29:50 2025
 */
#ifdef __KERNEL__
#include <lib/string.h>
#else
#include <string.h>
#endif

char *strstr(const char *h, const char *n)
{
	const char *res = NULL;
	const char *str = h;

	if (n[0] == '\0') {
		res = str;
	}

	if (res == NULL) {
		size_t len = strlen(n);
		do {
			str = strchr(str, *n);
			if (str == NULL) {
				break;
			}
			if (strncmp(str, n, len) == 0) {
				res = str;
				break;
			}
			str++;
		} while (*str != '\0');
	}
	return ptr_remove_const(char, res);
}

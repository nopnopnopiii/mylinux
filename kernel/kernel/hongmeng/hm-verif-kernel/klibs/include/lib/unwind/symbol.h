/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Common declarations for symbol used by unwind modules
 * Author: Huawei OS Kernel Lab
 * Create: Tue May 13 21:42:52 2025
 */

#ifndef KLIBS_UNWIND_SYMBOL_H
#define KLIBS_UNWIND_SYMBOL_H

#define SYMBOL_NAME_MAX_LEN 128U
struct symbol_entry {
	const char *fname; /* symbol in which binary file */
	unsigned long load_offset; /* load offset of this binary file */

	char name[SYMBOL_NAME_MAX_LEN];
	unsigned long offset; /* offset to start of the function */
	unsigned long size;
	unsigned long value;
};

#endif

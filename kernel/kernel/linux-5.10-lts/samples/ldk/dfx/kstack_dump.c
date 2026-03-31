/* SPDX-License-Identifier: GPL-2.0-only */
#undef pr_fmt
#define __tag_str(tag) #tag
#define __module_prefix(tag) "[" __tag_str(tag) "]"
#define pr_fmt(fmt) __module_prefix(PR_LOG_TAG) fmt

#include <linux/syscalls.h>
#include <linux/slab.h>
#include <securec.h>
#include <liblinux/pal.h>

#ifdef CONFIG_LIBLINUX_KSTACK_DUMP
#include "blackbox/rdr_inner.h"

void liblinux_dump_hm_kstack(const char *dst_dir_str, const char *bin_file_name)
{
	u64 kstack_addr = 0ULL;
	u32 kstack_size = 0U;
	int ret = liblinux_read_kstack_memory_config(&kstack_addr, &kstack_size);
	if (ret < 0) {
		pr_err("Failed to read kstack config ret: %d\n", ret);
		return;
	}

	void *kstack_buf = ioremap_wc(kstack_addr, kstack_size);
	if (kstack_buf == NULL) {
		pr_err("Failed to mmap kstack\n");
		return;
	}

	ret = rdr_savebuf2fs(dst_dir_str, bin_file_name, kstack_buf, kstack_size, 0);
	if (ret != 0) {
		pr_err("Failed to dump kstack bin ret: %d\n", ret);
	}

	iounmap(kstack_buf);
}
#else /* !CONFIG_LIBLINUX_KSTACK_DUMP */
void liblinux_dump_hm_kstack(const char *dst_dir_str, const char *bin_file_name) {};
#endif /* CONFIG_LIBLINUX_KSTACK_DUMP */

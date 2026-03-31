// SPDX-License-Identifier: GPL-2.0-only
#include <trace/hooks/liblinux.h>
#include <linux/fs.h>

static void hook_fs_acmtime_init(void *args, struct inode *inode, unsigned long magic)
{
	if (magic == SELINUX_MAGIC) {
		struct timespec64 zero_time = {0};
		inode->i_atime = inode->i_mtime = inode->i_ctime = zero_time;
	} else {
		inode->i_atime = inode->i_mtime = inode->i_ctime = current_time(inode);
	}
}
INIT_VENDOR_HOOK(ldk_vh_fs_acmtime_init, hook_fs_acmtime_init);
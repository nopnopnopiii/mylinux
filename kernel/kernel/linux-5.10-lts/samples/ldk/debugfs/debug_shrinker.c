// SPDX-License-Identifier: GPL-2.0-only
#include <linux/mm.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <liblinux/pal.h>

static bool shrinker_status = false;
static ssize_t shrinker_status_write(struct file *file,
				     const char __user *user_buf,
				     size_t count, loff_t *ppos)
{
	int value, ret;

	ret = kstrtoint_from_user(user_buf, count, 10, &value);
	if (ret) {
		return ret;
	}

	if (value == 0) {
		liblinux_set_buddy_shrinker_status(false);
		liblinux_set_dmapage_pool_shrinker_status(false);
		shrinker_status = false;
	} else {
		liblinux_set_buddy_shrinker_status(true);
		liblinux_set_dmapage_pool_shrinker_status(true);
		shrinker_status = true;
	}

	return count;
}

static int shrinker_status_show(struct seq_file *m, void *v)
{
	(void)seq_printf(m, "%d\n", shrinker_status);
	return 0;
}

static int shrinker_status_open(struct inode *inode, struct file *file)
{
	return single_open(file, shrinker_status_show, NULL);
}

static const struct proc_ops shrinker_status_ops = {
	.proc_open = shrinker_status_open,
	.proc_read = seq_read,
	.proc_lseek = seq_lseek,
	.proc_release = single_release,
	.proc_write = shrinker_status_write,
};

static int __init shrinker_debug_init(void)
{
	struct proc_dir_entry *shrinker_entry, *kbytes_entry;

	shrinker_entry = proc_create_data("shrinker_status", 0644, NULL, &shrinker_status_ops, NULL);
	if (shrinker_entry == NULL) {
		pr_err("shrinker procfs init failed\n");
		return -ENOMEM;
	}

	return 0;
}
late_initcall(shrinker_debug_init);

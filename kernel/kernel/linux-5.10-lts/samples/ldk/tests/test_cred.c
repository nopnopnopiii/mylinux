// SPDX-License-Identifier: GPL-2.0
#include <linux/miscdevice.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/mm.h>
#include <linux/cred.h>
#include <linux/spinlock.h>
#include <linux/mutex.h>
#include <linux/ioctl.h>

#define IOC_TYPE_CRED		'c'
#define CMD_CRED_GET		_IO(IOC_TYPE_CRED, 0x01)
#define CMD_CRED_RELEASE_ALL	_IO(IOC_TYPE_CRED, 0x02)

#define MAX_CACHED_CRED 10000
static struct cred *cred_cached_array[MAX_CACHED_CRED];
static int g_cred_array_ptr = 0;

static DEFINE_MUTEX(g_cred_array_lock);

static DEFINE_SPINLOCK(test_preempt_disable_lock);

static int cached_current_cred(void)
{
	int ret = 0;
	mutex_lock(&g_cred_array_lock);
	if (g_cred_array_ptr >= 0 && g_cred_array_ptr < MAX_CACHED_CRED) {
		spin_lock(&test_preempt_disable_lock);
		cred_cached_array[g_cred_array_ptr++] = (struct cred *)get_current_cred();
		spin_unlock(&test_preempt_disable_lock);
	} else {
		ret = -EBUSY;
	}
	mutex_unlock(&g_cred_array_lock);
	return ret;
}

static int release_all_creds(void)
{
	int i;
	struct cred *cred = NULL;
	mutex_lock(&g_cred_array_lock);
	for (i = 0; i < g_cred_array_ptr; i++) {
		cred = cred_cached_array[i];
		cred_cached_array[i] = NULL;
		/* ensure cred still can access after process exit */
		BUG_ON(atomic_read(&cred->usage) != 1);
		put_cred(cred);
	}
	mutex_unlock(&g_cred_array_lock);
	return 0;
}

static long ldk_cred_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
	int ret;

	switch (cmd) {
	case CMD_CRED_GET:
		ret = cached_current_cred();
		break;

	case CMD_CRED_RELEASE_ALL:
		ret = release_all_creds();
		break;

	default:
		ret = -EINVAL;
		break;
	}

	return ret;
}

static const struct file_operations ldk_cred_fops = {
	.unlocked_ioctl	= ldk_cred_ioctl,
};

static struct miscdevice ldk_cred_dev = {
	.minor	= MISC_DYNAMIC_MINOR,
	.name	= "ldk_cred_dev",
	.fops	= &ldk_cred_fops,
	.mode	= 0666,
};

static int __init liblinux_test_cred_init(void)
{
	int ret;

	ret = misc_register(&ldk_cred_dev);
	if (ret < 0) {
		pr_err("%s: misc_register failed, ret=%d\n", __func__, ret);
		return ret;
	}

	pr_info("%s initialized\n", __func__);

	return ret;
}

static void __exit liblinux_test_cred_exit(void)
{
	misc_deregister(&ldk_cred_dev);
	pr_info("%s deinit\n", __func__);
}

module_init(liblinux_test_cred_init);
module_exit(liblinux_test_cred_exit);

MODULE_LICENSE("GPL");

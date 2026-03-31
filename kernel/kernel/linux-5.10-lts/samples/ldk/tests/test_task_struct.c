#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>
#include <linux/slab.h>
#include <linux/ioctl.h>
#include <linux/miscdevice.h>

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Test for liblinux task_struct");

#define DEV_NAME "test_task_struct"

static int test_open(struct inode *inode, struct file *filp)
{
	return 0;
}

static ssize_t test_read(struct file *file, char __user *buf, size_t count, loff_t *off)
{
	return 0;
}

static ssize_t test_write(struct file *filp, const char __user *buf, size_t count, loff_t *off)
{

	return count;
}

#define TASK_STRUCT_GET_TID 1
static long test_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{

	switch (cmd) {
	case TASK_STRUCT_GET_TID:
		if (copy_to_user((pid_t *) __user arg, &current->pid, sizeof(pid_t))) {
			return -EFAULT;
		}
		break;
	default:
		return -ENOTTY;
	}
	return 0;
}

static const struct file_operations test_fops = {
	.owner = THIS_MODULE,
	.open = test_open,
	.read = test_read,
	.write = test_write,
	.unlocked_ioctl = test_ioctl,
};

static struct miscdevice test_dev = {
	.minor	= MISC_DYNAMIC_MINOR,
	.name	= DEV_NAME,
	.fops	= &test_fops,
};

static int __init test_init(void)
{
	return misc_register(&test_dev);
}

static void __exit test_exit(void)
{
	misc_deregister(&test_dev);
}

module_init(test_init);
module_exit(test_exit);

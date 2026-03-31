// SPDX-License-Identifier: GPL-2.0
#include <linux/fs.h>
#include <linux/miscdevice.h>
#include <linux/mm.h>
#include <linux/namei.h>
#include <linux/file.h>
#include <linux/module.h>
#include <linux/kthread.h>
#include <linux/mutex.h>
#include <linux/rwsem.h>
#include <linux/delay.h>

#include <trace/hooks/liblinux.h>

#define LOCK_TYPE_MUTEX			1
#define LOCK_TYPE_RWSEM			2

#define CMD_LOCK_HOLDER_KTHREAD		1
#define CMD_LOCK_HOLDER_APP		2
#define CMD_LOCK_TEST			3
#define CMD_LOCK_TEST_RESULT		4

#define __WAITER_CNT_TOTAL		2
#define RST_INVALID			-1

#define __TAKE_A_BREAK()	\
({				\
	msleep(100);		\
	msleep(100);		\
	msleep(100);		\
})

#define __WAIT_HOLDER(flag)	\
do {				\
	msleep(100);		\
} while ((flag) != RST_INVALID)

#define __WAIT_HOLDER_EXIT(flag)\
do {				\
	msleep(100);		\
} while ((flag) == RST_INVALID)

static DEFINE_MUTEX(qos_mutex);
static DECLARE_RWSEM(qos_rwsem);

int lock_mutex_rst = 0;
int lock_rwsem_rst = 0;

static void __result_check(int lock_type, int *rst)
{
	bool rst_lock_stage = false;
	bool rst_unlock_stage = false;
	bool rst_sched_trans = false;

	__TAKE_A_BREAK();

	if (atomic_long_read(&current->lock))
		rst_sched_trans = true;
	else
		pr_warn("%s: sched_trans failed\n", __func__);

	if (rst_sched_trans) {
		liblinux_current_priority_get();
		if (current->rt_priority > 0)
			rst_lock_stage = true;
	}

	if (lock_type == LOCK_TYPE_MUTEX)
		mutex_unlock(&qos_mutex);
	else if (lock_type == LOCK_TYPE_RWSEM)
		up_write(&qos_rwsem);

	__TAKE_A_BREAK();

	if (rst_sched_trans) {
		liblinux_current_priority_get();
		if (current->rt_priority == 0)
			rst_unlock_stage = true;
	}

	if (rst_sched_trans)
		*rst = !(rst_lock_stage && rst_unlock_stage);
	else
		*rst = 0;
}

static void __mutex_lock_wait(void)
{
	struct list_head *pos = NULL;
	int wait_cnt;

	mutex_lock(&qos_mutex);
	lock_mutex_rst = RST_INVALID;
	do {
		wait_cnt = 0;
		list_for_each(pos, &qos_mutex.wait_list) {
			wait_cnt++;
		}
		msleep(100);
	} while (wait_cnt < __WAITER_CNT_TOTAL);

	__result_check(LOCK_TYPE_MUTEX, &lock_mutex_rst);
}

static int test_func_mutex(void *data)
{
	lock_mutex_rst = 0;
	__mutex_lock_wait();
	return 0;
}

static void __rwsem_lock_wait(void)
{
	struct list_head *pos = NULL;
	int wait_cnt;

	down_write(&qos_rwsem);
	lock_rwsem_rst = RST_INVALID;
	do {
		wait_cnt = 0;
		list_for_each(pos, &qos_rwsem.wait_list) {
			wait_cnt++;
		}
		msleep(100);
	} while (wait_cnt < __WAITER_CNT_TOTAL);

	__result_check(LOCK_TYPE_RWSEM, &lock_rwsem_rst);
}

static int test_func_rwsem(void *data)
{
	lock_rwsem_rst = 0;
	__rwsem_lock_wait();
	return 0;
}

static long ldk_qos_ioctl(struct file *fdev, unsigned int cmd, unsigned long args)
{
	int ret = 0;
	struct task_struct *thr;
	int lock_type;
	int rst;

	if (copy_from_user(&lock_type, (int __user *)args, sizeof(int)) != 0)
		return -EFAULT;
	if (lock_type != LOCK_TYPE_MUTEX && lock_type != LOCK_TYPE_RWSEM)
		return -EINVAL;

	switch (cmd) {
	case CMD_LOCK_HOLDER_KTHREAD:
		if (lock_type == LOCK_TYPE_MUTEX)
			thr = kthread_create(test_func_mutex, NULL, "mutex_holder");
		else if (lock_type == LOCK_TYPE_RWSEM)
			thr = kthread_create(test_func_rwsem, NULL, "rwsem_holder");
		if (IS_ERR_OR_NULL(thr)) {
			ret = PTR_ERR(thr);
			pr_err("%s: kthread_create failed, ret=%d\n", __func__, ret);
			ret = -EFAULT;
		} else {
			wake_up_process(thr);
		}
		break;
	case CMD_LOCK_HOLDER_APP:
		if (lock_type == LOCK_TYPE_MUTEX)
			(void)test_func_mutex(NULL);
		else if (lock_type == LOCK_TYPE_RWSEM)
			(void)test_func_rwsem(NULL);
		break;
	case CMD_LOCK_TEST:
		if (lock_type == LOCK_TYPE_MUTEX) {
			__WAIT_HOLDER(lock_mutex_rst);
			mutex_lock(&qos_mutex);
			msleep(20);
			mutex_unlock(&qos_mutex);
		} else if (lock_type == LOCK_TYPE_RWSEM) {
			__WAIT_HOLDER(lock_rwsem_rst);
			down_write(&qos_rwsem);
			msleep(20);
			up_write(&qos_rwsem);
		}
		break;
	case CMD_LOCK_TEST_RESULT:
		if (lock_type == LOCK_TYPE_MUTEX) {
			__WAIT_HOLDER_EXIT(lock_mutex_rst);
			rst = lock_mutex_rst;
		} else if (lock_type == LOCK_TYPE_RWSEM) {
			__WAIT_HOLDER_EXIT(lock_rwsem_rst);
			rst = lock_rwsem_rst;
		}
		if (copy_to_user((int __user *)args, &rst, sizeof(int)) != 0)
			ret = -EFAULT;
		break;
	default:
		ret = -EINVAL;
		break;
	}

	return ret;
}

static const struct file_operations ldk_qos_fops = {
	.unlocked_ioctl	= ldk_qos_ioctl,
};

static struct miscdevice ldk_qos_dev = {
	.minor	= MISC_DYNAMIC_MINOR,
	.name	= "ldk_qos_dev",
	.fops	= &ldk_qos_fops,
};

static int __init liblinux_qos_test_init(void)
{
	int ret;

	ret = misc_register(&ldk_qos_dev);
	if (ret) {
		pr_err("%s: misc_register failed, ret=%d\n", __func__, ret);
		return ret;
	}

	pr_info("liblinux_qos_test case\n");
	return ret;
}

static void __exit liblinux_qos_test_deinit(void)
{
	misc_deregister(&ldk_qos_dev);
}

module_init(liblinux_qos_test_init);
module_exit(liblinux_qos_test_deinit);

MODULE_LICENSE("GPL");

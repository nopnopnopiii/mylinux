/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: For LDK fget test. This test case is used to test fget in the
 *              LDK DMA & fence process.
 * Author: Huawei OS Kernel Lab
 * Create: Wed Apr 09 11:26:30 2025
 */

#include <linux/module.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/file.h>
#include <linux/slab.h>
#include <linux/ktime.h>
#include <linux/timekeeping.h>
#include <linux/sync_file.h>
#include <uapi/linux/sync_file.h>

#define TEST_DEVICE_NAME "fget_test"
#define TEST_CLASS_NAME "test_fget"

#define TEST_DEV_PATH "/dev/fget_test"
#define TEST_SYNC_NAME_SIZE 32
#define TEST_SYNC_DRIVER_NAME "test"
#define TEST_SYNC_TIMELINE_NAME "test_timeline"
#define TEST_NS_PRE_US 1000
#define TEST_NS_PRE_ONE_TENTH_US 100

#ifndef UNUSED
#define UNUSED(x) (void)(x)
#endif

struct test_fence {
	struct dma_fence base;
	char name[TEST_SYNC_NAME_SIZE];
	struct list_head fence_list;
};

struct test_fget_loop {
	int fd;
	unsigned int loop_num;
	unsigned long long avg_ns; /* [out] average time(ns) it takes to fget */
};

static DEFINE_SPINLOCK(g_fence_lock);

static const char *test_fence_get_driver_name(struct dma_fence *fence)
{
	UNUSED(fence);
	return TEST_SYNC_DRIVER_NAME;
}

static const char *test_fence_get_timeline_name(struct dma_fence *fence)
{
	UNUSED(fence);
	return TEST_SYNC_TIMELINE_NAME;
}

static struct dma_fence_ops test_fence_ops = {
	.get_driver_name = test_fence_get_driver_name,
	.get_timeline_name = test_fence_get_timeline_name,
};

static struct test_fence *__get_sync_fence(const char *fence_name)
{
	struct test_fence *f = NULL;

	f = kzalloc(sizeof(struct test_fence), GFP_KERNEL);
	if (!f) {
		pr_err("LDK get_sync_fence kzalloc failed\n");
		return ERR_PTR(-ENOMEM);;
	}
	INIT_LIST_HEAD(&f->fence_list);
	dma_fence_init(&f->base, &test_fence_ops, &g_fence_lock, 0, 0);
	snprintf(f->name, sizeof(f->name), "%s_%u", fence_name, 0);

	return f;
}

static void __put_sync_fence(struct test_fence *fence)
{
	if (!fence) {
		pr_err("LDK %s:invalid parameters\n", __func__);
		return;
	}
	dma_fence_put((struct dma_fence *) fence);
}

static int __get_sync_fence_fd(struct test_fence *fence)
{
	int fd;
	struct sync_file *sync_file = NULL;

	if (!fence) {
		pr_err("LDK %s:invalid parameters\n", __func__);
		return -EINVAL;
	}

	fd = get_unused_fd_flags(O_CLOEXEC);
	if (fd < 0) {
		pr_err("LDK get_unused_fd_flags failed, error=%d\n", fd);
		return fd;
	}

	sync_file = sync_file_create((struct dma_fence *) fence);
	if (!sync_file) {
		put_unused_fd(fd);
		pr_err("LDK failed to create sync file\n");
		return -ENOMEM;
	}

	fd_install(fd, sync_file->file);

	return fd;
}

static int test_create_fence(void)
{
	struct test_fence *fence = NULL;
	int fence_fd = -1;

	/* create test fence */
	fence = __get_sync_fence("testfence");
	if (IS_ERR_OR_NULL(fence)) {
		pr_err("LDK failed to __get_sync_fence\n");
		return -1;
	}

	/* get fence fd */
	fence_fd = __get_sync_fence_fd(fence);
	if (fence_fd < 0) {
		pr_err("LDK failed to __get_sync_fence_fd, error=%d\n", fence_fd);
		__put_sync_fence(fence);
	}

	pr_info("LDK create fence %s fd %d\n", fence->name, fence_fd);
	return fence_fd;
}

static int test_get_unused_fd_with_timing_loop(unsigned long arg)
{
	int *fds = NULL;
	struct timespec64 ts_start, ts_end;
	unsigned long long avg_ns, total_ns = 0;
	int ret = 0;
	int i = 0;
	unsigned int loop_num;
	struct test_fget_loop data;

	if (copy_from_user(&data, (void __user *)arg, sizeof(data))) {
			return -EFAULT;
	}

	loop_num = data.loop_num;
	if (loop_num == 0) {
		return -EINVAL;
	}

	fds = (int *)kzalloc(sizeof(int) * loop_num, GFP_KERNEL);
	if (!fds) {
		pr_err("LDK failed to alloc fds\n");
		return -ENOMEM;
	}


	for (; i < loop_num; i++) {
		ktime_get_ts64(&ts_start);
		fds[i] = get_unused_fd_flags(O_CLOEXEC);
		ktime_get_ts64(&ts_end);
		if(fds[i] < 0) {
			pr_err("LDK %s(): for(%d) get_unused_fd_flags() failed, error=%d\n",
				i, __func__, fds[i]);
			ret = fds[i];
			break;
		}
		total_ns += timespec64_to_ns(&ts_end) - timespec64_to_ns(&ts_start);
	}

	/* Print Time Statistics */
	if (!ret) {
		avg_ns = total_ns / loop_num;
		pr_info("===========================================================\n");
		pr_info("LDK get_unused_fd_flags test times %u, time cost result: \n", loop_num);
		pr_info("\t->total cost time: %llu ns (%llu.%u us)\n", total_ns, total_ns / TEST_NS_PRE_US,
			(unsigned int)((total_ns % TEST_NS_PRE_US)/ TEST_NS_PRE_ONE_TENTH_US));
		pr_info("\t->average cost time per time: %llu ns (%llu.%u us)\n", avg_ns, avg_ns / TEST_NS_PRE_US,
			(unsigned int)((avg_ns % TEST_NS_PRE_US)/ TEST_NS_PRE_ONE_TENTH_US));
		pr_info("===========================================================\n");

		data.avg_ns = avg_ns;
		if (copy_to_user((void __user *)arg, &data, sizeof(data))) {
			ret = -EFAULT;
		}
	}

	/*
	 * Clearing Applied Resources
	 * Because i increases automatically in the for loop above,
	 * you need to subtract one here.
	 */
	i--;
	for (; i >= 0; i--) {
		if (fds[i] > 0) {
			put_unused_fd(fds[i]);
		}
	}

	kfree(fds);
	return ret;
}

static int test_get_fd_sync_fence(int fd)
{
	int ret = -EINVAL;
	struct test_fence *fence = NULL;

	fence = (struct test_fence *)sync_file_get_fence(fd);
	if (!IS_ERR_OR_NULL(fence)) {
		pr_info("LDK fence name is %s\n", fence->name);
		dma_fence_put((struct dma_fence *)fence);
		ret = 0;
	}

	return ret;
}

static int test_fget_fd(int fd)
{
	int ret = -EINVAL;
	struct file *file = NULL;

	file = fget(fd);
	if (IS_ERR_OR_NULL(file)) {
		pr_err("LDK fget(%d) failed\n", fd);
	} else {
		fput(file);
		ret = 0;
	}

	return ret;
}

static int test_fget_with_timing_loop(unsigned long arg)
{
	struct file **files = NULL;
	struct timespec64 ts_start, ts_end;
	unsigned long long avg_ns, total_ns = 0;
	int ret = 0;
	int i = 0;
	int fd;
	unsigned int loop_num;
	struct test_fget_loop data;

	if (copy_from_user(&data, (void __user *)arg, sizeof(data))) {
			return -EFAULT;
	}

	fd = data.fd;
	loop_num = data.loop_num;

	if (fd < 0 || loop_num == 0) {
		return -EINVAL;
	}

	files = (struct file **)kzalloc(sizeof(struct file *) * loop_num, GFP_KERNEL);
	if (!files) {
		pr_err("LDK failed to alloc files\n");
		return -ENOMEM;
	}

	for (; i < loop_num; i++) {
		ktime_get_ts64(&ts_start);
		files[i] = fget(fd);
		ktime_get_ts64(&ts_end);
		if(!files[i]) {
			pr_err("LDK %s(): for(%d) fget(%d) failed\n", i, __func__, fd);
			ret = -EBADF;
			break;
		}
		total_ns += timespec64_to_ns(&ts_end) - timespec64_to_ns(&ts_start);
	}

	/* Print Time Statistics */
	if (!ret) {
		avg_ns = total_ns / loop_num;
		pr_info("===========================================================\n");
		pr_info("LDK fget test times %u, time cost result: \n", loop_num);
		pr_info("\t->total cost time: %llu ns (%llu.%u us)\n", total_ns, total_ns / TEST_NS_PRE_US,
			(unsigned int)((total_ns % TEST_NS_PRE_US)/ TEST_NS_PRE_ONE_TENTH_US));
		pr_info("\t->average cost time per time: %llu ns (%llu.%u us)\n", avg_ns, avg_ns / TEST_NS_PRE_US,
			(unsigned int)((avg_ns % TEST_NS_PRE_US)/ TEST_NS_PRE_ONE_TENTH_US));
		pr_info("===========================================================\n");

		data.avg_ns = avg_ns;
		if (copy_to_user((void __user *)arg, &data, sizeof(data))) {
			ret = -EFAULT;
		}
	}

	/*
	 * Clearing Applied Resources
	 * Because i increases automatically in the for loop above,
	 * you need to subtract one here.
	 */
	i--;
	for (; i >= 0; i--) {
		if (files[i]) {
			fput(files[i]);
		}
	}

	kfree(files);
	return ret;
}

#define IOCTL_GET_FENCE_FD                     _IOR('F', 1, int)
#define IOCTL_TEST_GET_UNUSED_FD_WITH_TIMING   _IOR('F', 2, int)
#define IOCTL_TEST_FGET_FENCE_FD               _IOR('F', 3, int)
#define IOCTL_TEST_FGET_WITH_TIMING            _IOR('F', 4, int)
#define IOCTL_TEST_FGET_FD                     _IOR('F', 5, int)

static long test_dev_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{
	int ret = 0;
	int fd;

	switch (cmd) {
	case IOCTL_GET_FENCE_FD:
		fd = test_create_fence();
		if (fd < 0) {
			pr_err("LDK %s test_create_fence failed, error=%d\n", __func__, fd);
			ret = fd;
			break;
		}

		if (copy_to_user((int __user *)arg, &fd, sizeof(fd))) {
			put_unused_fd(fd);
			ret = -EFAULT;
		}
		break;
	case IOCTL_TEST_GET_UNUSED_FD_WITH_TIMING:
		ret = test_get_unused_fd_with_timing_loop(arg);
		if (ret < 0) {
			pr_err("LDK %s test_get_unused_fd_with_timing_loop() failed, error=%d\n", __func__, ret);
		}
		break;
	case IOCTL_TEST_FGET_FENCE_FD:
		fd = (int)arg;
		ret = test_get_fd_sync_fence(fd);
		if (ret < 0) {
			pr_err("LDK %s test_get_fd_sync_fence(fd=%d) failed, error=%d\n", __func__, fd, ret);
		}
		break;
	case IOCTL_TEST_FGET_WITH_TIMING:
		ret = test_fget_with_timing_loop(arg);
		if (ret < 0) {
			pr_err("LDK %s test_fget_with_timing_loop() failed, error=%d\n", __func__, ret);
		}
		break;
	case IOCTL_TEST_FGET_FD:
		fd = (int)arg;
		ret = test_fget_fd(fd);
		break;
	default:
		pr_err("LDK Not support cmd %#x\n", cmd);
		ret = -ENOTTY;
		break;
	}

	return ret;
}

static int test_dev_open(struct inode *node, struct file *filp)
{
	UNUSED(node);
	UNUSED(filp);
	pr_info("LDK open %s success!\n", TEST_DEV_PATH);
	return 0;
}

static struct file_operations g_fget_test_fops = {
	.unlocked_ioctl = test_dev_ioctl,
	.compat_ioctl = test_dev_ioctl,
	.open = test_dev_open,
	.owner = THIS_MODULE,
};

static struct cdev g_fget_cdev;
static struct class *g_fget_class;
static int g_major_num;

static int __init fget_test_init(void)
{
	int ret;

	/* 1. alloc char region */
	ret = alloc_chrdev_region(&g_major_num, 0, 1, TEST_DEVICE_NAME);
	if (ret) {
		pr_err("LDK alloc chrdev region failed, error=%d\n", ret);
		return ret;
	}

	/* 2. create class file */
	g_fget_class = class_create(THIS_MODULE, TEST_CLASS_NAME);
	if (IS_ERR(g_fget_class)) {
		unregister_chrdev_region(g_major_num, 1);
		return PTR_ERR(g_fget_class);
	}

	/* 3. init cdev */
	cdev_init(&g_fget_cdev, &g_fget_test_fops);
	if (cdev_add(&g_fget_cdev, g_major_num, 1) < 0) {
		class_destroy(g_fget_class);
		unregister_chrdev_region(g_major_num, 1);
		return -1;
	}

	/* 4. create device */
	device_create(g_fget_class, NULL, g_major_num, NULL, TEST_DEVICE_NAME);
	pr_info("LDK fget test init module done!\n");
    return 0;
}

static void __exit fget_test_exit(void)
{
	device_destroy(g_fget_class, g_major_num);
	class_destroy(g_fget_class);
	cdev_del(&g_fget_cdev);
	unregister_chrdev_region(g_major_num, 1);
	pr_info("LDK fget test module exit!\n");
}

module_init(fget_test_init);
module_exit(fget_test_exit);
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("test LDK fget module");

// SPDX-License-Identifier: GPL-2.0

#include <linux/gfp.h>
#include <linux/mm.h>
#include <linux/init.h>
#include <linux/list.h>
#include <linux/module.h>
#include <linux/uaccess.h>
#include <linux/kallsyms.h>
#include <linux/miscdevice.h>
#include <linux/timekeeping.h>

enum state {
	DO_FREE = 0x01,
	DO_ALLOC = 0x02,
	DO_COMPACT = 0x04,
	DO_CONCURRENCY = 0x08,
	DO_NOSLOW = 0x10,
	DO_NO_OOM = 0x20,
	DO_ALLOW_FAIL = 0x40,
	DO_MEMZERO = 0x80,
	DO_TIME_LIMIT = 0x100,
	DO_END,
};

enum lat_range_e {
	LAT_RANGE1 = 0,
	LAT_RANGE2,
	LAT_RANGE3,
	LAT_RANGE4,
	LAT_RANGE5,
	LAT_RANGE6,
	LAT_RANGE7,
	LAT_RANGE8,
	LAT_RANGE9,
	LAT_RANGE10,
	LAT_RANGE11,
	LAT_RANGE12,
	LAT_RANGE13,
	LAT_RANGE14,
	NR_LAT_RANGE,
	LAT_ALL_SUCC = NR_LAT_RANGE,
	LAT_ALL_FAIL,
	LAT_ALL,
	NR_LAT_METADATA,
};

enum nsec_time_e {
	NSEC_BOUND1 = 200000ULL, // 200us
	NSEC_BOUND2 = 1000000ULL, // 1ms
	NSEC_BOUND3 = 10000000ULL,  // 10ms
	NSEC_BOUND4 = 20000000ULL,  // 20ms
	NSEC_BOUND5 = 30000000ULL,  // 30ms
	NSEC_BOUND6 = 40000000ULL,  // 40ms
	NSEC_BOUND7 = 50000000ULL,  // 50ms
	NSEC_BOUND8 = 60000000ULL,  // 60ms
	NSEC_BOUND9 = 70000000ULL,  // 70ms
	NSEC_BOUND10 = 80000000ULL,  // 80ms
	NSEC_BOUND11 = 90000000ULL,  // 90ms
	NSEC_BOUND12 = 100000000ULL, // 100ms
	NSEC_BOUND13 = 1000000000ULL, // 1s
};

struct lat_stat_s {
	u64 lat_sum;
	u64 lat_avg;
	u64 lat_min;
	u64 lat_max;
	long count;
};

struct test_ioctl_args_s {
	enum state do_state;
	unsigned int order;
	union {
		long nr_pages; /* Set to -1 if need infinite alloc until fail. */
		long long time_limit_ns;
	};
	struct lat_stat_s stat[NR_LAT_METADATA];
};

static LIST_HEAD(pages_list);

typedef u64 (*ktime_fn)(void);
static ktime_fn g_ktime_fn_ns = NULL;

static int ktime_fn_fetch(void)
{
	g_ktime_fn_ns = (ktime_fn)kallsyms_lookup_name("ktime_get_boot_fast_ns");
	if (g_ktime_fn_ns == NULL) {
		pr_err("[DBG] ktime fn get fail\n");
		return -ENOENT;
	}
	return 0;
}

static void lat_stat_init(struct test_ioctl_args_s *args)
{
	int i;

	for (i = 0; i < NR_LAT_METADATA; i++) {
		args->stat[i].lat_max = 0ULL;
		args->stat[i].lat_min = (u64)-1;
		args->stat[i].lat_avg = 0ULL;
		args->stat[i].lat_sum = 0ULL;
		args->stat[i].count = 0L;
	}
}

static void lat_stat_add_with_idx(struct lat_stat_s *stat, u64 lat)
{
	stat->lat_sum += lat;
	stat->count += 1L;
	if (lat > stat->lat_max) {
		stat->lat_max = lat;
	}
	if (lat < stat->lat_min) {
		stat->lat_min = lat;
	}
	stat->lat_avg = stat->lat_sum / stat->count;
}

static void lat_stat_add(struct test_ioctl_args_s *args, u64 lat, bool succ)
{
	if (succ) {
		lat_stat_add_with_idx(&args->stat[LAT_ALL_SUCC], lat);
	} else {
		lat_stat_add_with_idx(&args->stat[LAT_ALL_FAIL], lat);
	}
	if (lat < NSEC_BOUND1) {
		lat_stat_add_with_idx(&args->stat[LAT_RANGE1], lat);
	} else if (lat < NSEC_BOUND2) {
		lat_stat_add_with_idx(&args->stat[LAT_RANGE2], lat);
	} else if (lat < NSEC_BOUND3) {
		lat_stat_add_with_idx(&args->stat[LAT_RANGE3], lat);
	} else if (lat < NSEC_BOUND4) {
		lat_stat_add_with_idx(&args->stat[LAT_RANGE4], lat);
	} else if (lat < NSEC_BOUND5) {
		lat_stat_add_with_idx(&args->stat[LAT_RANGE5], lat);
	} else if (lat < NSEC_BOUND6) {
		lat_stat_add_with_idx(&args->stat[LAT_RANGE6], lat);
	} else if (lat < NSEC_BOUND7) {
		lat_stat_add_with_idx(&args->stat[LAT_RANGE7], lat);
	} else if (lat < NSEC_BOUND8) {
		lat_stat_add_with_idx(&args->stat[LAT_RANGE8], lat);
	} else if (lat < NSEC_BOUND9) {
		lat_stat_add_with_idx(&args->stat[LAT_RANGE9], lat);
	} else if (lat < NSEC_BOUND10) {
		lat_stat_add_with_idx(&args->stat[LAT_RANGE10], lat);
	} else if (lat < NSEC_BOUND11) {
		lat_stat_add_with_idx(&args->stat[LAT_RANGE11], lat);
	} else if (lat < NSEC_BOUND12) {
		lat_stat_add_with_idx(&args->stat[LAT_RANGE12], lat);
	} else if (lat < NSEC_BOUND13) {
		lat_stat_add_with_idx(&args->stat[LAT_RANGE13], lat);
	} else {
		lat_stat_add_with_idx(&args->stat[LAT_RANGE14], lat);
	}

	lat_stat_add_with_idx(&args->stat[LAT_ALL], lat);
}

/* For single-thread ioctl caller. */
static long loop_alloc_pages(struct test_ioctl_args_s *args, gfp_t gfp_mask)
{
	long ret = 0;
	long long time_limit = args->time_limit_ns;
	struct page *page = NULL;
	u64 st, ed;
	bool allow_fail = ((args->do_state & DO_ALLOW_FAIL) != 0);
	bool has_time_limit = ((args->do_state & DO_TIME_LIMIT) != 0);

	lat_stat_init(args);
	while ((!has_time_limit && (ret < args->nr_pages || args->nr_pages < 0)) ||
			(has_time_limit && time_limit > 0)) {
		st = g_ktime_fn_ns();
		page = alloc_pages(gfp_mask, args->order);
		ed = g_ktime_fn_ns();
		if (page != NULL) {
			list_add_tail(&page->lru, &pages_list);
			lat_stat_add(args, ed - st, true);
		} else {
			lat_stat_add(args, ed - st, false);
			if (!allow_fail) {
				pr_warn("[DBG] Break the loop due to alloc_pages fail, cnt = %ld\n", ret);
				break;
			}
		}
		ret++;
		if (has_time_limit) {
			time_limit -= (long long)(ed - st);
		}
	}

	return ret;
}

static void loop_free_pages(void)
{
	struct page *page = NULL;
	struct page *tmp = NULL;

	list_for_each_entry_safe(page, tmp, &pages_list, lru) {
		list_del(&page->lru);
		__free_pages(page, compound_order(page));
	}
	return;
}

/* For multi-threads ioctl caller. */
static long loop_alloc_free_for_conc(struct test_ioctl_args_s *args, gfp_t gfp_mask)
{
	long ret = 0;
	long long time_limit = args->time_limit_ns;
	struct page *page = NULL;
	struct page *tmp = NULL;
	LIST_HEAD(tmp_pages_list);
	u64 st, ed;
	bool allow_fail = ((args->do_state & DO_ALLOW_FAIL) != 0);
	bool has_time_limit = ((args->do_state & DO_TIME_LIMIT) != 0);

	lat_stat_init(args);
	while ((!has_time_limit && (ret < args->nr_pages || args->nr_pages < 0)) ||
			(has_time_limit && time_limit > 0)) {
		st = g_ktime_fn_ns();
		page = alloc_pages(gfp_mask, args->order);
		ed = g_ktime_fn_ns();
		if (page != NULL) {
			list_add_tail(&page->lru, &tmp_pages_list);
			lat_stat_add(args, ed - st, true);
		} else {
			lat_stat_add(args, ed - st, false);
			if (!allow_fail) {
				pr_warn("[DBG][conc] alloc_pages fail\n");
				break;
			}
		}
		ret++;
		if (has_time_limit) {
			time_limit -= (long long)(ed - st);
		}
	}

	list_for_each_entry_safe(page, tmp, &tmp_pages_list, lru) {
		list_del(&page->lru);
		__free_pages(page, compound_order(page));
	}
	return ret;
}

/* allow alloc and free in one ioctl 
 * allow multi alloc, but only free all in one ioctl
 */
static long loop_alloc_test(struct test_ioctl_args_s *args)
{
	long ret = 0UL;
	gfp_t gfp_mask = GFP_KERNEL | __GFP_COMP;

	if (args->do_state & DO_NOSLOW) {
		gfp_mask &= ~GFP_KERNEL;
		gfp_mask |= GFP_ATOMIC;
	}
	if (args->do_state & DO_NO_OOM) {
		gfp_mask |= __GFP_RETRY_MAYFAIL;
	}
	if (args->do_state & DO_MEMZERO) {
		gfp_mask |= __GFP_ZERO;
	}
	if (args->do_state & DO_COMPACT) {
		/* XXX: Reserved for a hack compact gfp flag. */
	}
	if (args->do_state & DO_CONCURRENCY) {
		ret = loop_alloc_free_for_conc(args, gfp_mask);
		goto out;
	}
	if (args->do_state & DO_ALLOC) {
		ret = loop_alloc_pages(args, gfp_mask);
	}
	if (args->do_state & DO_FREE) {
		loop_free_pages();
	}
out:
	pr_info("[DBG] contiguous alloc order=%u, cnt=%ld\n",
			args->order, ret);
	return ret;
}

static long dev_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
	struct test_ioctl_args_s data = {0};
	int ret = 0;

	if (copy_from_user(&data, (void __user *)arg, sizeof(struct test_ioctl_args_s)) != 0) {
		pr_err("[DBG] copy from user fail\n");
		return -EFAULT;
	}
	ret = loop_alloc_test(&data);
	if (copy_to_user((void __user *)arg, &data, sizeof(struct test_ioctl_args_s)) != 0) {
		pr_err("[DBG] copy to user fail\n");
		return -EFAULT;
	}
	return ret;
}

static const struct file_operations dev_fops = {
	.owner = THIS_MODULE,
	.unlocked_ioctl = dev_ioctl,
#ifdef CONFIG_COMPAT
	.compat_ioctl = dev_ioctl,
#endif
};

struct miscdevice test_dev = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = "ldk_test_compact",
	.fops = &dev_fops,
	.parent = NULL,
};

static int __init ldk_test_init(void)
{
	int ret;

	ret = misc_register(&test_dev);
	if (ret != 0) {
		pr_err("misc register failed\n");
	}
	if (ret == 0) {
		ret = ktime_fn_fetch();
		if (ret != 0) {
			pr_err("[DBG] fetch ktime fn fail\n");
		}
	}

	return ret;
}

static void __exit ldk_test_exit(void)
{
	misc_deregister(&test_dev);
}

module_init(ldk_test_init);
module_exit(ldk_test_exit);

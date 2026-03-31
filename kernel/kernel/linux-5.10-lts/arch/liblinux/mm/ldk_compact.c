// SPDX-License-Identifier: GPL-2.0-only
/*
 * helper APIs for native buddy support
 *  - ldk_compact.c
 */

#include "page_alloc.h"
#include "vmemmap.h"
#include <liblinux/pal.h>

#define block_start_pfn(pfn, order)	round_down(pfn, 1UL << (order))
#define block_end_pfn(pfn, order)	ALIGN((pfn) + 1, 1UL << (order))

static unsigned long g_kcompactd_stop_time = 0;
#define MAX_COMPACT_RETRIES 16 /* kcompactd max failure times */
/* when kcompactd failure times is bigger than MAX_COMPACT_RETRIES, delay 5s */
#define KCOMPACTD_DELAY_TIME (5 * 1000 * 1000)

static inline bool kcompactd_suit_wakeup(pg_data_t *pgdat)
{
	bool ret = true;
	if (pgdat->kcompactd_failures > MAX_COMPACT_RETRIES) {
		if ((liblinux_get_time_us() - g_kcompactd_stop_time) < KCOMPACTD_DELAY_TIME)
			ret = false;
	}
	return ret;
}

static inline bool kcompactd_work_requested(pg_data_t *pgdat)
{
	return (pgdat->kcompactd_max_order > 0 || kthread_should_stop()) &&
		kcompactd_suit_wakeup(pgdat);
}

static unsigned long __zone_order_stat(struct zone *zone, int order)
{
	int i = 0;
	unsigned long pages_stat = 0;
	for (i = order; i < MAX_ORDER; i++) {
		pages_stat += (zone->free_area[i].nr_free);
	}
	return pages_stat;
}

static bool __compaction_suitable(struct zone *zone, int order)
{
	unsigned long wmark = high_wmark_pages(zone);
	unsigned long free = zone_page_state(zone, NR_FREE_PAGES);
	/* free is bigger than high wm and >= order 3 is zero */
	if ((free > wmark) && (__zone_order_stat(zone, PAGE_ALLOC_COSTLY_ORDER) == 0))
		return true;

	return false;
}

#define ZONE_COMPACT_ARRAY_LEN	16
static int compact_freepages(struct compact_control *cc)
{
	struct page *page, *next;
	unsigned long num = 0;
	unsigned long nr_pages = 0;
	unsigned int cc_order = cc->order;
	int ret = 0;
	unsigned int pa_num = 0;
	unsigned long long paddr_array_impl[ZONE_COMPACT_ARRAY_LEN] = { 0 };
	unsigned long long *paddr_array = NULL;

	if ((cc->nr_migratepages) > ZONE_COMPACT_ARRAY_LEN) {
		paddr_array = vzalloc(sizeof(unsigned long long) * (cc->nr_migratepages));
		if (paddr_array == NULL) {
			pr_err("%s, alloc paddr_array failed order:%u\n", __func__, cc_order);
			return -ENOMEM;
		}
	} else {
		paddr_array = paddr_array_impl;
	}

	list_for_each_entry_safe(page, next, &(cc->migratepages), lru) {
		unsigned long pfn = page_to_pfn(page);
		unsigned long order = page_private(page);
		list_del(&page->lru);
		page_prepare_free(page, order);
		paddr_array[num++] = (pfn << PAGE_SHIFT) | (order & (~PAGE_MASK));
	}
	cc->nr_migratepages = 0;

	ret = liblinux_iofast_compact_pfn_v(cc_order, paddr_array, num, 0, &pa_num);
	if (ret == 0) {
		unsigned int fail_num = 0;
		unsigned int i = 0;
		for (i = 0; i < pa_num; i++) {
			unsigned long pfn = PHYS_PFN(paddr_array[i]);
			unsigned int order = paddr_array[i] & (~PAGE_MASK);
			unsigned long size = 1 << (order + PAGE_SHIFT);
			enum zone_type ztype = ZONE_DMA;
			if (__populate_vmemmap(PFN_PHYS(pfn), size, ztype) == NULL) {
				pr_err("compact_freepages populate vmemmap error 0x%lx 0x%lx\n", pfn, size);
				/*
				* The fail_num is less than i, so overwrite extend_array to
				* record the memory that failed to prepared vmemmap.
				*/
				paddr_array[fail_num++] = paddr_array[i];
				continue;
			}
			add_memblock_locked(NULL, ztype, pfn, order);
			nr_pages += (1UL << order);
		}
		if (fail_num > 0) {
			ret = liblinux_iofast_free_pfn_v(paddr_array, fail_num);
			if (ret != 0) {
				pr_warn("compact_freepages: free pfn failed\n");
			}
		}
	} else {
		pr_warn_ratelimited("liblinux_iofast_compact_pfn_v failed:%d\n", ret);
	}

	if ((paddr_array != paddr_array_impl) && (paddr_array != NULL)) {
		vfree(paddr_array);
	}
	liblinux_iofast_stat_inc(LIBLINUX_IOFAST_PAGE_BUDDY, nr_pages);
	atomic_long_add(nr_pages, &g_native_gfp_alloc);

	return ret;
}

static bool __get_compact_page_block(struct compact_control *cc, unsigned long start_pfn,
				     unsigned long end_pfn, unsigned long *fast_step)
{
	unsigned long pfn = 0;
	unsigned long step = 0;
	struct page *page = NULL;
	unsigned int order;
	unsigned long flags = 0;

	*fast_step = 0;
	for (pfn = start_pfn; pfn < end_pfn; pfn += step) {
		int isolated;
		if (!pfn_valid(pfn)) {
			step = 1;
			continue;
		}
		page = pfn_to_page(pfn);
		/*
		 * For compound pages such as THP and hugetlbfs, we can save
		 * potentially a lot of iterations if we skip them at once.
		 * The check is racy, but we can consider only valid values
		 * and the only danger is skipping too much.
		 */
		if (PageCompound(page)) {
			goto err;
		}
		if (!PageBuddy(page)) {
			goto err;
		}
		spin_lock_irqsave(&cc->zone->lock, flags);
		if (!PageBuddy(page)) {
			goto unlock;
		}
		/* Found a free page, will break it into order-0 pages */
		order = buddy_order(page);
		if (order >= cc->order) {
			*fast_step = (1UL << order);
			if (order >= MAX_ORDER) {
				pr_err("%s page:0x%lx, pfn:0x%lx, order:%u error\n",
					__func__, (uintptr_t)page, pfn, order);
			}
			goto unlock;
		}
		isolated = __isolate_free_page(page, order);
		if (!isolated) {
			goto unlock;
		}

		set_page_private(page, order);
		list_add_tail(&page->lru, &cc->migratepages);
		step = 1 << order;
		cc->nr_migratepages += step;
		spin_unlock_irqrestore(&cc->zone->lock, flags);
	}

	*fast_step = (end_pfn - start_pfn);
	return true;

unlock:
	spin_unlock_irqrestore(&cc->zone->lock, flags);
err:
	*fast_step = max((*fast_step), (end_pfn - start_pfn));
	split_map_pages(&cc->migratepages);
	(void)release_freepages(&cc->migratepages);
	cc->nr_migratepages = 0;
	return false;
}

static void compact_migrateblock(struct compact_control *cc)
{
	unsigned long pfn = cc->migrate_pfn;
	pg_data_t *pgdat = cc->zone->zone_pgdat;
	int order = cc->order;
	int ret = 0;
	unsigned long fast_step = 0;

	pfn = block_start_pfn(pfn, cc->order);
	if (__get_compact_page_block(cc, pfn, (pfn + (1UL << order)), &fast_step)) {
		if (cc->nr_migratepages > 0) {
			ret = compact_freepages(cc);
			if (ret != 0) {
				if (!cc->whole_zone)
					pgdat->kcompactd_failures++;

				pr_err_ratelimited("%s compact failed: %d, migrate_pfn:0x%llx, order:%u,"
						   "nr_migratepages:%u, total_migrate_scanned:%lu\n",
						   __func__, ret, cc->migrate_pfn, cc->order,
						   cc->nr_migratepages, cc->total_migrate_scanned);
			} else {
				if (!cc->whole_zone)
					pgdat->kcompactd_failures = 0;
			}
		}
	}
	cc->migrate_pfn = pfn + fast_step;
	cc->total_migrate_scanned += fast_step;
	if (cc->migrate_pfn < zone_end_pfn(cc->zone))
		cc->migrate_pfn = vmemmap_jump_invalid_pfn(cc->migrate_pfn, cc->order);
	cc->total_migrate_scanned += (cc->migrate_pfn - (pfn + fast_step));
}

static enum compact_result compact_finished(struct compact_control *cc)
{
	enum compact_result ret = COMPACT_SUCCESS;
	int kcompactd_failures = cc->zone->zone_pgdat->kcompactd_failures;
	unsigned long end_pfn = zone_end_pfn(cc->zone);
	if (block_end_pfn(cc->migrate_pfn, cc->order) > end_pfn ||
	    (cc->migrate_pfn >= end_pfn)) {
		ret = COMPACT_COMPLETE;
		goto out;
	}

	if (cc->whole_zone) {
		ret = COMPACT_CONTINUE;
		goto out;
	} else {
		if (kcompactd_failures > MAX_COMPACT_RETRIES) {
			ret = COMPACT_NO_SUITABLE_PAGE;
			g_kcompactd_stop_time = liblinux_get_time_us();
		} else if (__compaction_suitable(cc->zone, cc->order)) {
			ret = COMPACT_CONTINUE;
		}
	}
out:
	trace_mm_compaction_finished(cc->zone, cc->order, ret);
	return ret;
}

static enum compact_result
compact_zone(struct compact_control *cc, struct capture_control *capc)
{
	enum compact_result ret;
	unsigned long start_pfn = cc->zone->zone_start_pfn;
	unsigned long end_pfn = zone_end_pfn(cc->zone);
	const bool sync = cc->mode != MIGRATE_ASYNC;
	bool update_cached;

	/*
	 * These counters track activities during zone compaction.  Initialize
	 * them before compacting a new zone.
	 */
	cc->total_migrate_scanned = 0;
	cc->total_free_scanned = 0;
	cc->nr_migratepages = 0;
	cc->nr_freepages = 0;
	INIT_LIST_HEAD(&cc->freepages);
	INIT_LIST_HEAD(&cc->migratepages);

	cc->migratetype = gfp_migratetype(cc->gfp_mask);

	/*
	 * Setup to move all movable pages to the end of the zone. Used cached
	 * information on where the scanners should start (unless we explicitly
	 * want to compact the whole zone), but check that it is initialised
	 * by ensuring the values are within zone boundaries.
	 */
	cc->fast_start_pfn = 0;
	if (cc->whole_zone) {
		cc->migrate_pfn = ALIGN(start_pfn, (1UL << cc->order));
	} else {
		cc->migrate_pfn = ALIGN(cc->zone->compact_cached_migrate_pfn[sync], (1UL << cc->order));
		if (cc->migrate_pfn < start_pfn || cc->migrate_pfn >= end_pfn) {
			cc->migrate_pfn = ALIGN(start_pfn, (1UL << cc->order));
			cc->zone->compact_cached_migrate_pfn[0] = cc->migrate_pfn;
			cc->zone->compact_cached_migrate_pfn[1] = cc->migrate_pfn;
		}
	}

	trace_mm_compaction_begin(start_pfn, cc->migrate_pfn,
				cc->free_pfn, end_pfn, sync);

	while ((ret = compact_finished(cc)) == COMPACT_CONTINUE) {
		compact_migrateblock(cc);
	}
	cc->zone->compact_cached_migrate_pfn[0] = cc->migrate_pfn;
	cc->zone->compact_cached_migrate_pfn[1] = cc->migrate_pfn;

	count_compact_events(COMPACTMIGRATE_SCANNED, cc->total_migrate_scanned);

	trace_mm_compaction_end(start_pfn, cc->migrate_pfn,
				cc->free_pfn, end_pfn, sync, ret);

	return ret;
}

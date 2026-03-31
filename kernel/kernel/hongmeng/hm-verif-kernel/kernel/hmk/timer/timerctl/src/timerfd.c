/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: timerfd
 * Author: Huawei OS Kernel Lab
 * Create: Wed May  8 23:22:30 2024
 */

#include <hmkernel/timer/time.h>
#include <hmkernel/timer/timerfd.h>
#include <hmkernel/page_pool/page_pool.h>
#include <hmkernel/eventpoll/polllist.h>
#include <hmkernel/debug/dumpstack.h>
#include <hmasm/stackunwind.h>
#include <hmkernel/capability/cap_fdtable.h>
#include <hmkernel/trace/events/trace_list.h>

#include <hmkernel/tcb.h>
#include <hmk/timer/timerctl_utils.h>
#include <hmk/log.h>

static
void timerfd_timer_lock(
		struct timerfd_timer_s *timerfd_timer)
{
	UNUSED(timerfd_timer);
	lock_timerfd();
}

static
void timerfd_timer_unlock(
		struct timerfd_timer_s *timerfd_timer)
{
	UNUSED(timerfd_timer);
	unlock_timerfd();
}

struct timerfd_cell_s {
	union {
		struct dlist_node node;
		struct timerfd_timer_s timerfd_timer;
	};
};

struct timerfd_page_head_s {
	u32 free_cnt;
};
#define TIMERFD_CELL_CNT \
	((unsigned int)((PAGE_SIZE - sizeof(struct timerfd_page_head_s)) / sizeof(struct timerfd_cell_s)))
struct timerfd_page_s {
	struct timerfd_page_head_s head;
	struct timerfd_cell_s cell_list[TIMERFD_CELL_CNT];
};

struct timerfd_ator_s {
	struct dlist_node free_head;
	u64 free_size;
	u64 limit_size;
} timerfd_ator = {
	.free_head = DLIST_HEAD_INIT(timerfd_ator.free_head),
	.free_size = 0,
	.limit_size = 0,
};

static struct dlist_node g_cancel_notify_list = DLIST_HEAD_INIT(g_cancel_notify_list);

static inline
struct timerfd_page_s *timerfd_page_of(struct timerfd_timer_s *timerfd_timer)
{
	struct timerfd_page_s *page = (struct timerfd_page_s *)(((uptr_t)timerfd_timer / PAGE_SIZE) * PAGE_SIZE);
	return page;
}

static
struct timerfd_page_s *timerfd_page_alloc_nolock(void)
{
	struct actv_s *caller_actv = arch_actv_of_current_cpu();
	struct timerfd_page_s *page = (struct timerfd_page_s *)page_pool_pop(caller_actv, POOL_PAGE_TYPE_TIMERFD);
	if (IS_PTR_ERR(page)) {
		page = __ERR_TO_PTR_TYPE(PTR_TO_ERR(page), struct timerfd_page_s);
	} else {
		page->head.free_cnt = TIMERFD_CELL_CNT;
		for (unsigned int i = 0; i < TIMERFD_CELL_CNT; i++) {
			dlist_insert(&timerfd_ator.free_head, &page->cell_list[i].node);
			timerfd_ator.limit_size++;
			timerfd_ator.free_size++;
		}
	}
	return page;
}

static
struct timerfd_timer_s *timerfd_ator_alloc_head_nolock(void)
{
	struct timerfd_timer_s *ret = NULL;
	if (!dlist_empty(&timerfd_ator.free_head)) {
		struct dlist_node *node = dlist_get_first(&timerfd_ator.free_head);
		dlist_delete(node);
		timerfd_ator.free_size--;

		struct timerfd_cell_s *cell = container_of(node, struct timerfd_cell_s, node);
		ret = &cell->timerfd_timer;

		struct timerfd_page_s *page = timerfd_page_of(ret);
		page->head.free_cnt--;
	}

	return ret;
}

static
struct timerfd_timer_s *timerfd_ator_alloc_nolock(void)
{
	struct timerfd_timer_s *timerfd_timer = timerfd_ator_alloc_head_nolock();
	if (timerfd_timer == NULL) {
		struct timerfd_page_s *page = timerfd_page_alloc_nolock();
		if (IS_PTR_ERR(page)) {
			timerfd_timer = __ERR_TO_PTR_TYPE(PTR_TO_ERR(page), struct timerfd_timer_s);
		} else {
			timerfd_timer = timerfd_ator_alloc_head_nolock();
		}
	}
	return timerfd_timer;
}

static
void timerfd_ator_free_nolock(struct timerfd_timer_s *timerfd_timer)
{
	struct timerfd_cell_s *cell = container_of(timerfd_timer, struct timerfd_cell_s, timerfd_timer);

	dlist_insert_head(&timerfd_ator.free_head, &cell->node);
	timerfd_ator.free_size++;

	struct timerfd_page_s *page = timerfd_page_of(timerfd_timer);
	page->head.free_cnt++;

	if (page->head.free_cnt == TIMERFD_CELL_CNT) {
		for (unsigned int i = 0; i < TIMERFD_CELL_CNT; i++) {
			dlist_delete(&page->cell_list[i].node);
		}
		page_pool_push((struct pool_page_node_s *)page, POOL_PAGE_TYPE_TIMERFD);

		timerfd_ator.free_size -= TIMERFD_CELL_CNT;
		timerfd_ator.limit_size -= TIMERFD_CELL_CNT;
	}
}

static
struct timerfd_timer_s *timerfd_timer_alloc_nolock(
		void)
{
	struct timerfd_timer_s *timerfd_timer = timerfd_ator_alloc_nolock();
	return timerfd_timer;
}

static
void timerfd_timer_free_nolock(
		struct timerfd_timer_s *timerfd_timer)
{
	timerfd_ator_free_nolock(timerfd_timer);
}

static
void timerfd_timer_notify_epoll_nolock(struct timerfd_timer_s *timerfd_timer, __u32 revents)
{
	if (timerfd_timer->block_epoll_polllist != NULL) {
		polllist_handle_items_revents(timerfd_timer->block_epoll_polllist, revents);

		polllist_handle_items(timerfd_timer->block_epoll_polllist, revents, __POLLLIST_UPDATE_REVENTS);
	}
}

static
void timerfd_timer_notify_nolock(struct timerfd_timer_s *timerfd_timer, bool notify_epoll)
{
	trace_timerfd_wakeup(timerfd_timer);
	(void)futex_wake(&timerfd_timer->block_read_futex, 1, 0, NULL);

	if (notify_epoll) {
		timerfd_timer_notify_epoll_nolock(timerfd_timer, POLLIN);
	}
}

#define MIN_INTERVAL_UNIT				hmk_timeunit(HMK_TIMEUNIT_NSEC_PER_SEC / CONFIG_VTIMEDEV_PERIODIC_HZ)

static
struct hmk_timer_handler_ret_s timerfd_timer_handler(struct hmk_timer_s *timer, struct hmk_timeunit_s curr_unit)
{
	UNUSED(curr_unit);
	struct hmk_generic_timer_s *generic_timer = hmk_generic_timer_of_timer(timer);
	struct timerfd_timer_s *timerfd_timer = container_of(generic_timer, struct timerfd_timer_s, generic_timer);

	struct hmk_timer_handler_ret_s ret = {0};
	ret.next_expire_clkid_unit = HMK_TIMEUNIT_MAX;

	timerfd_timer_lock(timerfd_timer);

	timerfd_timer->expired = true;
	timerfd_timer->expire_count++;

	timerfd_timer_notify_nolock(timerfd_timer, true);

	timerfd_timer_unlock(timerfd_timer);
	return ret;
}

static
struct timerfd_timer_s *timerfd_timer_create_nolock(
		int lsys_clkid, int flags,
		struct futex_s block_read_futex,
		struct ctrlmem_kobj_polllist_s *block_epoll_polllist)
{
	UNUSED(flags);

	struct timerfd_timer_s *timerfd_timer = timerfd_timer_alloc_nolock();
	if (!IS_PTR_ERR(timerfd_timer)) {
		mem_zero_s(*timerfd_timer);
		struct hmk_generic_timer_s *generic_timer = hmk_generic_timer_create(timerfd_timer_handler,
			HMK_TIMER_USAGE_TIMERFD, lsys_clkid, &timerfd_timer->generic_timer);
		if (generic_timer != NULL) {
			timerfd_timer->lsys_clkid = lsys_clkid;
			timerfd_timer->block_read_futex = block_read_futex;
			if (block_epoll_polllist != NULL) {
				timerfd_timer->block_epoll_polllist = block_epoll_polllist;
			}
			dlist_init(&timerfd_timer->cancel_notify_node);
			timerfd_timer->is_canceled_on_set = false;
			timerfd_timer->is_disarmed = true;
			__refcnt_set(&timerfd_timer->refcnt, 0);
		} else {
			timerfd_timer_free_nolock(timerfd_timer);
			timerfd_timer = NULL;
		}
	}

	return timerfd_timer;
}

struct timerfd_timer_s *timerfd_timer_create(
		int lsys_clkid, int flags,
		struct futex_s block_read_futex,
		struct ctrlmem_kobj_polllist_s *block_epoll_polllist)
{
	struct timerfd_timer_s *ret = NULL;
	timerfd_timer_lock(NULL);
	ret = timerfd_timer_create_nolock(lsys_clkid, flags, block_read_futex, block_epoll_polllist);
	timerfd_timer_unlock(NULL);
	return ret;
}

static
int timerfd_timer_settime_unit_nolock(
		struct timerfd_timer_s *timerfd_timer,
		int lsys_flags, bool it_interval_zero,
		struct hmk_timeunit_s it_interval_unit, struct hmk_timeunit_s it_value_unit)
{
	UNUSED(it_interval_zero);
	int err = E_HM_OK;
	timerfd_timer->interval_unit = it_interval_unit;

	struct hmk_generic_timer_s *generic_timer = &timerfd_timer->generic_timer;

	err = hmk_generic_timer_attach(generic_timer, lsys_flags, it_value_unit, HMK_TIMEUNIT_ZERO);
	return err;
}

#define TIMERFD_RESTART_RETRY_CNT_MAX		4096

static int timerfd_timer_may_restart_inlock(struct timerfd_timer_s *timerfd_timer)
{
	int err = E_HM_OK;
	struct hmk_generic_timer_s *generic_timer = &timerfd_timer->generic_timer;
	struct hmk_timer_s *timer = hmk_generic_timer_of(generic_timer);

	if (timerfd_timer->expired && !hmk_timeunit_eq(timerfd_timer->interval_unit, HMK_TIMEUNIT_ZERO)) {
		struct hmk_timeunit_s curr_unit =
			hmk_timer_unify_expire_to_clockid_unit(timer, hmk_time_mono_read());
		struct hmk_timeunit_s next_expire_unit = HMK_TIMEUNIT_MAX;
		int restart_retry_cnt = 0;
		int cpu_relax_curr_round = 0;
		hmk_u64_t next_step_count = hmk_interval_timer_next_step_count(
			hmk_timer_soft_expire_unit_of(timer), curr_unit, timerfd_timer->interval_unit, HMK_TIMEUNIT_ZERO,
			&next_expire_unit);
		timerfd_timer->expire_count += next_step_count - 1;
		timerfd_timer->expired = false;
		err = hmk_generic_timer_attach_directly(generic_timer, next_expire_unit, HMK_TIMEUNIT_ZERO);
		while (err == E_HM_BUSY) {
			timerfd_timer_unlock(timerfd_timer);
			hmk_log("timerctl.timerfd", "timerfd restart failed with error code busy, will retry timerfd restart", "\n");
			cpu_relax_round(&cpu_relax_curr_round);
			timerfd_timer_lock(timerfd_timer);
			err = hmk_generic_timer_attach_directly(generic_timer, next_expire_unit, HMK_TIMEUNIT_ZERO);
			restart_retry_cnt++;
			BUG_ON(restart_retry_cnt > TIMERFD_RESTART_RETRY_CNT_MAX);
		}
	}

	return err;
}

int timerfd_timer_disarm_prolock(
		struct timerfd_timer_s *timerfd_timer)
{
	int err = E_HM_OK;
	struct hmk_generic_timer_s *generic_timer = &timerfd_timer->generic_timer;

	hmk_generic_timer_detach(generic_timer);
	mem_zero_s(timerfd_timer->thread_name);
	timerfd_timer->thread_pid = (s32)-1;
	timerfd_timer->thread_tid = (s32)-1;
	return err;
}

static inline
bool timerfd_timer_settime_is_disarmed_nolock(
		const struct kitimerspec *new_val)
{
	bool disarmed = true;
	if (new_val->it_value.tv_sec != 0 || new_val->it_value.tv_nsec != 0) {
		disarmed = false;
	}
	return disarmed;
}

static inline
bool timerfd_timer_settime_is_zero_nolock(
		const struct kitimerspec *new_val)
{
	bool zero = true;
	if (new_val->it_interval.tv_sec != 0 || new_val->it_interval.tv_nsec != 0) {
		zero = false;
	}
	return zero;
}

static
int timerfd_timer_settime_nolock(
		struct timerfd_timer_s *timerfd_timer, int lsys_flags,
		struct kitimerspec new_value, struct hmk_timeunit_s it_interval_unit,
		struct hmk_timeunit_s it_value_unit)
{
	int err = E_HM_OK;
	if (err == E_HM_OK) {
		/* When reset, count should be zero */
		timerfd_timer->expired = false;
		timerfd_timer->expire_count = 0;
		timerfd_timer->expire_count_last_read = 0;
		timerfd_timer->cancel_after_last_read = false;

		timerfd_cancel_on_set_add(&g_cancel_notify_list, timerfd_timer, lsys_flags);
		timerfd_timer->is_disarmed = timerfd_timer_settime_is_disarmed_nolock(&new_value);
		if (!timerfd_timer->is_disarmed) {
			bool it_interval_zero = timerfd_timer_settime_is_zero_nolock(&new_value);
			err = timerfd_timer_settime_unit_nolock(
					timerfd_timer, lsys_flags,
					it_interval_zero, it_interval_unit, it_value_unit);
		}
	}

	if (err == E_HM_OK) {
		/* After settime, epoll event should be cleaned */
		timerfd_timer_notify_epoll_nolock(timerfd_timer, 0);

		timerfd_timer->value = new_value;
	}
	return err;
}

static int timer_rmtime_ktimespec(struct hmk_timer_s *timer, struct ktimespec *kts_rp)
{
	int err = E_HM_OK;
	struct hmk_timeunit_s rem = HMK_TIMEUNIT_ZERO;

	if (hmk_timer_state_is_pending_nolock(timer)) {
		rem = hmk_timer_remain(timer);
	}
	*kts_rp = timeunit_to_ktimespec(rem);
	return err;
}

static int timerfd_timer_gettime_inlock(
		struct timerfd_timer_s *timerfd_timer,
		struct kitimerspec *curr_value)
{
	int err = E_HM_OK;
	struct hmk_timer_s *timer = hmk_generic_timer_of(&timerfd_timer->generic_timer);
	err = timer_rmtime_ktimespec(timer, &curr_value->it_value);
	curr_value->it_interval = timerfd_timer->value.it_interval;
	return err;
}

int timerfd_timer_settime(
		struct timerfd_timer_s *timerfd_timer,
		int lsys_flags, struct kitimerspec new_value, struct kitimerspec *old_value, struct tcb_s *tcb)
{
	int err = E_HM_OK;
	if (err == E_HM_OK) {
		err = timerfd_request_check(new_value.it_value);
	}
	if (err == E_HM_OK) {
		err = timerfd_request_check(new_value.it_interval);
	}

	if (err == E_HM_OK) {
		struct hmk_timeunit_s it_interval_unit = ktimespec_to_timeunit(new_value.it_interval);
		struct hmk_timeunit_s it_value_unit = ktimespec_to_timeunit(new_value.it_value);

		if (old_value != NULL) {
			timerfd_timer_lock(timerfd_timer);
			(void)timerfd_timer_gettime_inlock(timerfd_timer, old_value);
			timerfd_timer_unlock(timerfd_timer);
		}

		/* Whether or not the new_value means disarm, we should remove the timerfd */
		timerfd_timer_disarm_prolock(timerfd_timer);

		timerfd_timer_lock(timerfd_timer);
		err = timerfd_timer_settime_nolock(
				timerfd_timer, lsys_flags, new_value,
				it_interval_unit, it_value_unit);
		(void)strncpy(timerfd_timer->thread_name, tcb_name_of(tcb), HMCAP_THREAD_NAME_SIZE - 1);
		timerfd_timer->thread_pid = (s32)(*tcb_miscdata_of(tcb, MISCDATA_TCB_PID));
		timerfd_timer->thread_tid = (s32)(*tcb_miscdata_of(tcb, MISCDATA_TCB_TID));
		if (!timerfd_is_disarmed(timerfd_timer) && timerfd_is_canceled(timerfd_timer)) {
			err = E_HM_CANCELED;
		}
		timerfd_timer_unlock(timerfd_timer);
	}
	return err;
}

int timerfd_timer_gettime(
		struct timerfd_timer_s *timerfd_timer,
		struct kitimerspec *curr_value)
{
	int err = E_HM_OK;
	timerfd_timer_lock(timerfd_timer);
	err = timerfd_timer_may_restart_inlock(timerfd_timer);
	if (err != E_HM_OK) {
		hmk_log("timerctl.timerfd", "timerfd_timer_may_restart_inlock failed", "\n");
	} else {
		err = timerfd_timer_gettime_inlock(timerfd_timer, curr_value);
	}
	timerfd_timer_unlock(timerfd_timer);
	return err;
}

/* There are three situations in which a thread waiting to be read is awakened.
 * The first is to be awakened by expiration,
 * the second is to be awakened by cancel_on_set,
 * and the third is that the futex is interrupted by a signal.
 * In the first case, if cancel_after_last_read is set to true,
 * then cancel_on_set must have occurred after wait_for_read. This time read will return ECANCEL,
 * so we need to set cancel_after_last_read to false.
 * In the second case, the same as the first case, this read must return ECANCEL,
 * so we also need to set cancel_on_set to false.
 * In the third case, the call flow will not reach timerfd_timer_get_expire_count
 * and will return ERESTARTSYS in advance.
 */
static
int timerfd_timer_get_expire_count_inlock(
		struct timerfd_timer_s *timerfd_timer,
		u64 *curr_expire_count)
{
	int err = E_HM_OK;
	*curr_expire_count = timerfd_timer->expire_count;
	if (timerfd_timer->cancel_after_last_read) {
		timerfd_timer->cancel_after_last_read = false;
		timerfd_timer->expire_count = 0;
		/* After consuming cancel_after_last_read, epoll event should be cleaned */
		timerfd_timer_notify_epoll_nolock(timerfd_timer, 0);
	}
	return err;
}

static
int timerfd_timer_read_expire_count_inlock(
		struct timerfd_timer_s *timerfd_timer,
		u64 *curr_expire_count)
{
	int err = E_HM_OK;

	err = timerfd_timer_may_restart_inlock(timerfd_timer);
	if (err != E_HM_OK) {
		hmk_log("timerctl.timerfd", "timerfd_timer_may_restart_inlock failed", "\n");
	}
	*curr_expire_count = timerfd_timer->expire_count;
	timerfd_timer->expire_count = 0;

	/* After read, epoll event should be cleaned */
	timerfd_timer_notify_epoll_nolock(timerfd_timer, 0);
	return err;
}

int timerfd_timer_expire_count(
		struct timerfd_timer_s *timerfd_timer,
		u64 *curr_expire_count, bool is_read)
{
	int err = E_HM_OK;
	timerfd_timer_lock(timerfd_timer);
	if (is_read) {
		if (timerfd_is_canceled(timerfd_timer)) {
			err = E_HM_CANCELED;
		} else {
			err = timerfd_timer_read_expire_count_inlock(timerfd_timer, curr_expire_count);
		}
	} else {
		err = timerfd_timer_get_expire_count_inlock(timerfd_timer, curr_expire_count);
	}
	timerfd_timer_unlock(timerfd_timer);
	return err;
}

static
int timerfd_timer_destroy_inlock(
		struct timerfd_timer_s *timerfd_timer)
{
	int err = E_HM_OK;

	timerfd_timer_unlock(timerfd_timer);
	timerfd_timer_disarm_prolock(timerfd_timer);
	timerfd_timer_lock(timerfd_timer);
	dlist_delete(&timerfd_timer->cancel_notify_node);

	timerfd_timer_free_nolock(timerfd_timer);
	return err;
}

static
int timerfd_timer_ref_add_nolock(
		struct timerfd_timer_s **timerfd_timer_ptr,
		struct timerfd_timer_s **timerfd_timer_src)
{
	struct timerfd_timer_s *timerfd_timer = *timerfd_timer_src;
	int ret = 0;
	if (timerfd_timer != NULL) {
		ret = __refcnt_inc(&timerfd_timer->refcnt);
		if (timerfd_timer_ptr != NULL) {
			*timerfd_timer_ptr = timerfd_timer;
		}
	}
	return ret;
}

int timerfd_timer_ref_add(
		struct timerfd_timer_s **timerfd_timer_ptr,
		struct timerfd_timer_s **timerfd_timer_src)
{
	int err = E_HM_OK;
	timerfd_timer_lock(NULL);
	err = timerfd_timer_ref_add_nolock(timerfd_timer_ptr, timerfd_timer_src);
	timerfd_timer_unlock(NULL);
	return err;
}

static
int timerfd_timer_ref_del_nolock(
		struct timerfd_timer_s **timerfd_timer_ptr)
{
	struct timerfd_timer_s *timerfd_timer = *timerfd_timer_ptr;
	*timerfd_timer_ptr = NULL;

	int ret = 0;
	if (timerfd_timer != NULL) {
		ret = __refcnt_dec(&timerfd_timer->refcnt);
		if (ret == 0) {
			timerfd_timer_destroy_inlock(timerfd_timer);
		}
	}
	return ret;
}

int timerfd_timer_ref_del(
		struct timerfd_timer_s **timerfd_timer_ptr)
{
	int err = E_HM_OK;
	timerfd_timer_lock(NULL);
	err = timerfd_timer_ref_del_nolock(timerfd_timer_ptr);
	timerfd_timer_unlock(NULL);
	return err;
}

/*
 * Called when the realtime clock was set to cancel the timer.
 * This will wake up processes waiting on the timer. The
 * wake-up requires expire_count to be non zero, therefore we increment
 * it before calling timerfd_timer_get_expire_count.
 */
static
int timerfd_timer_cancel_on_set_nolock(
		struct timerfd_timer_s *timerfd_timer)
{
	int err = E_HM_OK;
	timerfd_timer_notify_nolock(timerfd_timer, true);

	/* cancel_on_set generates a cancel operation */
	timerfd_timer->cancel_after_last_read = true;
	timerfd_timer->expire_count++;
	return err;
}

int timerfd_timer_cancel_on_set(void)
{
	int err = E_HM_OK;

	struct timerfd_timer_s *timerfd_timer = NULL;
	struct timerfd_timer_s *tmp = NULL;

	lock_timerfd();
	dlist_for_each_entry_safe(timerfd_timer, tmp, &g_cancel_notify_list,
				  struct timerfd_timer_s, cancel_notify_node) {
		/*
		 * The previous version used the function timerfd_is_need_cancel_on_set
		 * for judgment, which is no longer needed.
		 */
		timerfd_timer->is_canceled_on_set = true;
		(void)timerfd_timer_cancel_on_set_nolock(timerfd_timer);
	}
	unlock_timerfd();

	return err;
}

static
int timerfd_timer_update_polllist_nolock(
	struct timerfd_timer_s *timerfd_timer,
	struct ctrlmem_kobj_polllist_s *block_epoll_polllist)
{
	int err = E_HM_OK;
	timerfd_timer->block_epoll_polllist = block_epoll_polllist;

	return err;
}

int timerfd_timer_update_polllist(
		struct timerfd_timer_s *timerfd_timer,
		struct ctrlmem_kobj_polllist_s *block_epoll_polllist)
{
	int err = E_HM_OK;

	timerfd_timer_lock(timerfd_timer);
	timerfd_timer_update_polllist_nolock(timerfd_timer, block_epoll_polllist);
	timerfd_timer_unlock(timerfd_timer);

	return err;
}

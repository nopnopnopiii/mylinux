/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2024-2024. All rights reserved.
 * Description: adjust time
 * Author: Huawei OS Kernel Lab
 * Create: Fri Jul 19 16:05:32 2024
 */
#ifndef HMK_TIMER_TIME___TIMEKEEP_ADJ_H
#define HMK_TIMER_TIME___TIMEKEEP_ADJ_H

#include <hmkernel/errno.h>

#include <hmk/timer/time.h>

struct hmk_timeholdadjt_s {
	/* The original convter */
	struct hmk_timehwcnt_cvter_s		init_cvter;
	hmk_s64_t				adj_freq;
	hmk_s64_t				adj_round;
};

static inline
void hmk_timeholdadjt_init(
		struct hmk_timeholdadjt_s *adjt,
		struct hmk_timehwcnt_cvter_s *init_cvter)
{
	adjt->init_cvter = *init_cvter;
	adjt->adj_freq = 0;
	adjt->adj_round = 0;
}

#define HMK_TIMEHOLDADJT_FREQ_MAX_PERCENT	20ULL
#define HMK_TIMEHOLDADJT_FREQ_PERCENT		100ULL

static inline
int hmk_timeholdadjt_chkarg(
		hmk_u32_t hwfreq,
		hmk_s64_t adj_freq,
		hmk_s64_t adj_round)
{
	int err = E_HM_OK;
	if (err == E_HM_OK) {
		if (adj_freq < 0) {
			err = E_HM_INVAL;
		}
	}
	if (err == E_HM_OK) {
		hmk_s64_t hwfreq_bound = (hmk_s64_t)((hmk_u64_t)hwfreq *
					 HMK_TIMEHOLDADJT_FREQ_MAX_PERCENT / HMK_TIMEHOLDADJT_FREQ_PERCENT);
		if (!(((hmk_s64_t)hwfreq - hwfreq_bound <= adj_freq) && (adj_freq <= (hmk_s64_t)hwfreq + hwfreq_bound))) {
			err = E_HM_INVAL;
		}
	}
	if (err == E_HM_OK) {
		if (adj_round <= 0 && adj_round != -1) {
			err = E_HM_INVAL;
		}
	}
	return err;
}

static inline
void hmk_timeholdadjt_start(
		struct hmk_timeholdadjt_s *adjt,
		hmk_s64_t adj_freq,
		hmk_s64_t adj_round,
		struct hmk_timehwcnt_cvter_s *cvter,
		struct hmk_timehwcnt_calib_s *calib)
{
	adjt->adj_freq = adj_freq;
	adjt->adj_round = adj_round;

	/* setup the cvter */
	*cvter = hmk_timehwcnt_cvter_init((hmk_u32_t)adj_freq);
	/* clean the calib */
	*calib = hmk_timehwcnt_calib(0);
}

enum hmk_timeholdadjt_update_e {
	HMK_TIMEHOLDADJT_UPDATE_NOADJ,
	HMK_TIMEHOLDADJT_UPDATE_INADJ,
	HMK_TIMEHOLDADJT_UPDATE_FINISH,
};

static inline
enum hmk_timeholdadjt_update_e hmk_timeholdadjt_maybe_update(
		struct hmk_timeholdadjt_s *adjt,
		struct hmk_timehwcnt_cvter_s *cvter,
		struct hmk_timehwcnt_calib_s *calib)
{
	enum hmk_timeholdadjt_update_e update = HMK_TIMEHOLDADJT_UPDATE_NOADJ;
	if (adjt->adj_round > 0) {
		adjt->adj_round--;
		update = HMK_TIMEHOLDADJT_UPDATE_INADJ;
		if (adjt->adj_round == 0) {
			/* We don't clean up last adj_freq */

			/* restore last cvter */
			*cvter = adjt->init_cvter;
			/* clean the calib */
			*calib = hmk_timehwcnt_calib(0);

			update = HMK_TIMEHOLDADJT_UPDATE_FINISH;
		}
	}
	return update;
}

#endif

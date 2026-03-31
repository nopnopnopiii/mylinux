/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: module for kernel loaded bin
 * Author: Huawei OS Kernel Lab
 * Create: Tue Apri 1 20:00:13 2025
 */

#ifndef __HMKERNEL_KLOABIN_H__
#define __HMKERNEL_KLOABIN_H__
#include <hmasm/memory.h>
#include <hmkernel/types.h>

enum {
	KLOADBIN_MAP_RO,
	KLOADBIN_MAP_RW,
	KLOADBIN_MAP_RX,
	KLOADBIN_MAP_RWX,
};

struct kloadbin_s;
struct kloadbin_ops_s {
/**
 * @brief map kloadbin  interface [reserved for future use]
 *
 * @param kloadbin [IN] the kloadbin object that the input va region belongs.
 * @param vastart [IN]  the start of va region.
 * @param vaend [IN]    the end of va region.
 * @param flag [IN]     the attribute of kloadbin. see KLOADBIN_MAP_***.
 * @return #E_HM_OK     map kloadbin successfully.
 */
	int (*kloadbin_map)(const struct kloadbin_s *kloadbin, vaddr_t vastart, vaddr_t vaend, unsigned int flag);
/**
 * @brief kloadbin remap interface
 *
 * @param kloadbin [IN] the kloadbin object that the input va region belongs.
 * @param vastart [IN]  the start of va region.
 * @param vaend [IN]    the end of va region.
 * @param flag [IN]     the attribute of kloadbin. see KLOADBIN_MAP_***.
 * @return #E_HM_OK     remap kloadbin successfully.
 * @return #E_HM_INVAL  the input is illegal, see the information in klog.
 * @attention           1. the input va MUST be on aligned to 4k page.
 *                      2. the input va MUST be included in the range of kloadbin.
 */
	int (*kloadbin_remap)(const struct kloadbin_s *kloadbin, vaddr_t vastart, vaddr_t vaend, unsigned int flag);
/**
 * @brief kloadbin unmap interface [reserved for future use]
 *
 * @param kloadbin [IN] the kloadbin object that the input va region belongs.
 * @param vastart [IN]  the start of va region.
 * @param vaend [IN]    the end of va region.
 * @return #E_HM_OK     unmap kloadbin successfully.
 */
	int (*kloadbin_unmap)(const struct kloadbin_s *kloadbin, vaddr_t vastart, vaddr_t vend);
};

struct kloadbin_s {
	vaddr_t vastart;
	vaddr_t vaend;
	u64 pv_offset;
	const struct kloadbin_ops_s *ops;
};

/**
 * @brief create kloadbin, get va from kaslr and map elf with RWX by defalut.
 *
 * @param pastart [IN]       the start of elf pa region.
 * @param paend [IN]         the end of elf pa region.
 * @param ret_kloadbin [OUT] the result of kloadbin.
 * @return #E_HM_OK          create kloadbin successfully, and the ret_kloadbin is available.
 * @return #E_HM_INVAL       the input pa are illegal, and the ret_kloadbin is inavailable.
 * @attention                the input elf MUST be on consecutive physical pages, and
 *                           the start of .TEXT, .RODATA and .DATA segment MUST be 4k page aligned.
 */
int kloadbin_create(paddr_t pastart, paddr_t paend, struct kloadbin_s *ret_kloadbin);
#endif

/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023. All rights reserved.
 * Description: Rangeop is kobj_vspace method with va-range as argument - mapi
 * Author: Huawei OS Kernel Lab
 * Create: Wed Nov 15 23:00:23 2023
 */

#ifndef MAPI_HMKERNEL_CTRLMEM_KOBJS_VSPACE_RANGEOP_H
#define MAPI_HMKERNEL_CTRLMEM_KOBJS_VSPACE_RANGEOP_H

#include <uapi/hmkernel/ctrlmem/kobjs/vspace/rangeop.h>

/*
 * Unmap parec:
 */
#define __ctrlmem_kobj_vspace_rangeop_unmap_urecord_mkparec(_pa, _is_present, _is_fragile, _order)	\
	(((_pa) | ((_is_present) ? __CTRLMEM_KOBJ_VSPACE_RANGEOP_UNMAP_URECORD_PAREC_PRESENT : (__u64)(0UL))) \
		| ((_is_fragile) ? __CTRLMEM_KOBJ_VSPACE_RANGEOP_UNMAP_URECORD_PAREC_FRAGILE : (__u64)(0ULL)) \
		| ((_is_present) ? ((__u64)(_order) << __CTRLMEM_KOBJ_VSPACE_RANGEOP_UNMAP_URECORD_PAREC_SHIFT_P) : \
				(__u64)(0ULL)))

#define __ctrlmem_kobj_vspace_rangeop_unmap_urecord_mkvarec(_va, _n)	\
	(((_va) & __CTRLMEM_KOBJ_VSPACE_RANGEOP_UNMAP_URECORD_VAREC_MASK) | \
	 ((_n) & __CTRLMEM_KOBJ_VSPACE_RANGEOP_UNMAP_URECORD_VAREC_N))

/*
 * forkvs: varec:
 */
#define __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_mkvarec_va(_val, _va_sz) \
	(((__u64)(unsigned long)(_val) & __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_URECORD_VAREC_MASK) | \
	 ((__u64)(unsigned int)(__builtin_ffsl((long)(_va_sz)) - 1)))
 
#define __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_mkvarec_pg(_val, _va_sz, _is_fragile, _is_reprotected) \
	(__ctrlmem_kobj_vspace_rangeop_forkvs_urecord_mkvarec_va(_val, _va_sz) | \
	 __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_URECORD_VAREC_PRESENT | \
	 ((_is_fragile) ? __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_URECORD_VAREC_FRAGILE : (__u64)0UL) | \
	 ((_is_reprotected) ? __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_URECORD_VAREC_REPROTECTED : (__u64)0UL))
 
#define __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_mkvarec_tbl(_val, _va_sz, _is_canceled) \
	(__ctrlmem_kobj_vspace_rangeop_forkvs_urecord_mkvarec_va(_val, _va_sz) | \
	 __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_URECORD_VAREC_PGTBL | \
	 ((_is_canceled) ? __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_URECORD_VAREC_CANCELED : (__u64)0UL))
 
#define __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_mkvarec_val(_val, _va_sz)	\
	__ctrlmem_kobj_vspace_rangeop_forkvs_urecord_mkvarec_va(_val, _va_sz)
 
/*
 * forkvs: parec:
 */
#define __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_mkparec_pg(_val, _n) \
	(((_val) & __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_URECORD_PG_PAREC_MASK) | (_n))

#define __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_mkparec_tbl(_val) \
	(_val)

#define __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_mkparec_val(_val) \
	(_val)

#endif

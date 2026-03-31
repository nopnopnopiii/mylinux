/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023. All rights reserved.
 * Description: Rangeop is kobj_vspace method with va-range as argument - uapi
 * Author: Huawei OS Kernel Lab
 * Create: Wed Nov 15 23:00:23 2023
 */

#ifndef MAPI_UAPI_HMKERNEL_CTRLMEM_KOBJS_VSPACE_RANGEOP_H
#define MAPI_UAPI_HMKERNEL_CTRLMEM_KOBJS_VSPACE_RANGEOP_H

#include <hmasm/page.h>
#include <hmasm/memory.h>
#include <hmkernel/types.h>
#include <hmkernel/strict.h>
#include <hmkernel/macro.h>
#include <hmkernel/mm/kstack.h>

struct __ctrlmem_kobj_vspace_rangeop_op_s {
	__u32 op;
};

/* when write to rangeop_op, 'value' is the operation to be done. */
#define __KOBJVS_RANGEOP_OP_MADVFREE		0x00000000
#define __KOBJVS_RANGEOP_OP_MUNMAP		0x00000001
#define __KOBJVS_RANGEOP_OP_MPROTECT		0x00000002
#define __KOBJVS_RANGEOP_OP_VSCPY		0x00000003
#define __KOBJVS_RANGEOP_OP_CLEAR_REFS		0x00000004
#define __KOBJVS_RANGEOP_OP_REAPING		0x00000005

#define __KOBJVS_RANGEOP_VAL_OP_MASK		0xe0000000
#define __KOBJVS_RANGEOP_VAL_OP_SHIFT		29

#define __KOBJVS_RANGEOP_VAL_FLAGS_ANON		0x4
#define __KOBJVS_RANGEOP_VAL_FLAGS_PMPROTECT	0x2
#define __KOBJVS_RANGEOP_VAL_FLAGS_CHANNELPG	0x1
#define __KOBJVS_RANGEOP_VAL_FLAGS_MASK		0x1f000000
#define __KOBJVS_RANGEOP_VAL_FLAGS_SHIFT	24

#define __KOBJVS_RANGEOP_VAL_MODELID_MASK	0x00ff0000
#define __KOBJVS_RANGEOP_VAL_MODELID_SHIFT	16

#define __KOBJVS_RANGEOP_VAL_NRPTES_MASK	0x0000ffff
#define __KOBJVS_RANGEOP_VAL_NRPTES_SHIFT	0

#define __kobjvs_rangeop_mkval(x, r, m, n)	(((__U(__KOBJVS_RANGEOP_OP_##x) << __KOBJVS_RANGEOP_VAL_OP_SHIFT) & \
										   __KOBJVS_RANGEOP_VAL_OP_MASK) | \
						 (((unsigned int)(r) << __KOBJVS_RANGEOP_VAL_FLAGS_SHIFT) & \
									__KOBJVS_RANGEOP_VAL_FLAGS_MASK) | \
						 (((unsigned int)(m) << __KOBJVS_RANGEOP_VAL_MODELID_SHIFT) & \
									__KOBJVS_RANGEOP_VAL_MODELID_MASK) | \
						 (((unsigned int)(n) << __KOBJVS_RANGEOP_VAL_NRPTES_SHIFT) & \
									__KOBJVS_RANGEOP_VAL_NRPTES_MASK))

struct __ctrlmem_kobj_vspace_rangeop_unmap_urecord_s {
	__u64 varec;
	__u64 parec;
};

#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_UNMAP_URECORD_PAREC_MASK		(~(__u64)(3UL))
#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_UNMAP_URECORD_PAREC_PRESENT	((__u64)(1UL))
#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_UNMAP_URECORD_PAREC_FRAGILE	((__u64)(2UL))

/* When present, use 6 bits to encode page order (1-64) */
#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_UNMAP_URECORD_PAREC_MASK_P	(~(__u64)(0xfffUL))
#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_UNMAP_URECORD_PAREC_SHIFT_P	(2)
#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_UNMAP_URECORD_PAREC_ORDER_P	((__u64)(0x0fcUL))

#define __ctrlmem_kobj_vspace_rangeop_unmap_urecord_pa_from_parec(v)	\
	(((v)) & __CTRLMEM_KOBJ_VSPACE_RANGEOP_UNMAP_URECORD_PAREC_MASK_P)
#define __ctrlmem_kobj_vspace_rangeop_unmap_urecord_is_pa_present(v)	\
	____IS((v) & __CTRLMEM_KOBJ_VSPACE_RANGEOP_UNMAP_URECORD_PAREC_PRESENT)
#define __ctrlmem_kobj_vspace_rangeop_unmap_urecord_is_pa_fragile(v)	\
	____IS((v) & __CTRLMEM_KOBJ_VSPACE_RANGEOP_UNMAP_URECORD_PAREC_FRAGILE)
#define __ctrlmem_kobj_vspace_rangeop_unmap_urecord_order_from_present_parec(v)	\
	((((v)) & __CTRLMEM_KOBJ_VSPACE_RANGEOP_UNMAP_URECORD_PAREC_ORDER_P) >> \
	 __CTRLMEM_KOBJ_VSPACE_RANGEOP_UNMAP_URECORD_PAREC_SHIFT_P)

#define __ctrlmem_kobj_vspace_rangeop_unmap_urecord_size_from_present_parec(v)	\
	(1ULL << __ctrlmem_kobj_vspace_rangeop_unmap_urecord_order_from_present_parec(v))

#define __ctrlmem_kobj_vspace_rangeop_unmap_urecord_size_from_parec(v)	\
	(__ctrlmem_kobj_vspace_rangeop_unmap_urecord_is_pa_present(v) ? \
	 __ctrlmem_kobj_vspace_rangeop_unmap_urecord_size_from_present_parec(v) : __PAGE_SIZE)

/*
 * One urecord at most encode 1024 pages so use 10 bits is enough.
 * Since VA_BITS is 39 or 48, MSB of VAREC and PAREC are also useable if required.
 */
#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_UNMAP_URECORD_VAREC_MASK	(~(__u64)(0xfffUL))
#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_UNMAP_URECORD_VAREC_N	((__u64)(0x7ffUL))

#define __ctrlmem_kobj_vspace_rangeop_unmap_urecord_va_from_varec(v)	\
	((v) & __CTRLMEM_KOBJ_VSPACE_RANGEOP_UNMAP_URECORD_VAREC_MASK)
#define __ctrlmem_kobj_vspace_rangeop_unmap_urecord_n_from_varec(v)	\
	((v) & __CTRLMEM_KOBJ_VSPACE_RANGEOP_UNMAP_URECORD_VAREC_N)

/*
 * If result goes to kstack channel page lockable area, records[0].va should be this.
 */
#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_UNMAP_URECORD_VAREC_INVAL	(~(__u64)(0ULL))

static inline void __ctrlmem_kobj_vspace_rangeop_unmap_urecord_advance(
		struct __ctrlmem_kobj_vspace_rangeop_unmap_urecord_s *x)
{
	unsigned long sz = __ctrlmem_kobj_vspace_rangeop_unmap_urecord_size_from_parec(x->parec);
	x->varec = (x->varec - 1UL) + sz;
	x->parec += sz;
}

#define __for_each_ctrlmem_kobj_vspace_rangeop_unmap_urecord(_vn, _arr, _n)	\
	for (unsigned int __##_vn##_i = 0U; __##_vn##_i < (_n); __##_vn##_i++)	\
	for (struct __ctrlmem_kobj_vspace_rangeop_unmap_urecord_s _vn = (_arr)[__##_vn##_i]; \
	     __ctrlmem_kobj_vspace_rangeop_unmap_urecord_n_from_varec((_vn).varec) != 0UL; \
	     __ctrlmem_kobj_vspace_rangeop_unmap_urecord_advance(&(_vn))) \

#define __ctrlmem_kobj_vspace_rangeop_unmap_urecord_size_of_urec(_urec)	\
	(__ctrlmem_kobj_vspace_rangeop_unmap_urecord_n_from_varec((_urec)->varec) * \
	 __ctrlmem_kobj_vspace_rangeop_unmap_urecord_size_from_parec((_urec)->parec))

#define __ctrlmem_kobj_vspace_rangeop_unmap_urecord_next_va(_urec)	\
	(__ctrlmem_kobj_vspace_rangeop_unmap_urecord_va_from_varec((_urec)->varec) + \
	 __ctrlmem_kobj_vspace_rangeop_unmap_urecord_size_of_urec(_urec))

struct __ctrlmem_kobj_vspace_rangeop_unmap_urecords_page_s {
	struct __ctrlmem_kobj_vspace_rangeop_unmap_urecord_s urecords[
		__PAGE_SIZE / sizeof(struct __ctrlmem_kobj_vspace_rangeop_unmap_urecord_s)];
};

/* forkvs related uapi definitions */

struct __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_s {
	__u64 varec;
	__u64 parec;
};

/*
 * parec
 * pg record: [pa : n]
 * other record: pa
 */
#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_URECORD_PG_PAREC_MASK	(~(__u64)((1UL << 12) - 1UL))
#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_URECORD_PG_PAREC_N		((__u64)(0x3ffUL))
static inline __paddr_t
__ctrlmem_kobj_vspace_rangeop_forkvs_urecord_pg_parec_to_pa(__u64 parec)
{
	return (__paddr_t)(parec & __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_URECORD_PG_PAREC_MASK);
}

/*
 * varec: record action of one operation.
 */
#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_URECORD_VAREC_MASK		(~(__u64)((1UL << 12) - 1UL))
#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_URECORD_VAREC_ORDER	((__u64)((1UL << 5) - 1UL))
#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_URECORD_VAREC_PRESENT	((__u64)((1UL << 5)))
#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_URECORD_VAREC_FRAGILE	((__u64)((1UL << 6)))
#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_URECORD_VAREC_REPROTECTED	((__u64)((1UL << 7)))
#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_URECORD_VAREC_PGTBL	((__u64)((1UL << 8)))
#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_URECORD_VAREC_CANCELED	((__u64)((1UL << 9)))

#define __define_ctrlmem_kobj_vspace_rangeop_forkvs_urecord_varec_decoder(x, X) \
static inline __bool \
__ctrlmem_kobj_vspace_rangeop_forkvs_urecord_is_##x( \
		const struct __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_s *urecord) \
{ \
	return (((urecord)->varec & __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_URECORD_VAREC_##X) != (__u64)(0UL)) ? \
		__true : __false; \
}

__define_ctrlmem_kobj_vspace_rangeop_forkvs_urecord_varec_decoder(present, PRESENT)
__define_ctrlmem_kobj_vspace_rangeop_forkvs_urecord_varec_decoder(fragile, FRAGILE)
__define_ctrlmem_kobj_vspace_rangeop_forkvs_urecord_varec_decoder(reprotected, REPROTECTED)
__define_ctrlmem_kobj_vspace_rangeop_forkvs_urecord_varec_decoder(pgtbl, PGTBL)
__define_ctrlmem_kobj_vspace_rangeop_forkvs_urecord_varec_decoder(canceled, CANCELED)

#define __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_is_mergerecs(_urec) \
	__ctrlmem_kobj_vspace_rangeop_forkvs_urecord_is_present(_urec)

static inline __bool
__ctrlmem_kobj_vspace_rangeop_forkvs_urecord_is_val(
		const struct __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_s *urecord)
{
	return (!__ctrlmem_kobj_vspace_rangeop_forkvs_urecord_is_pgtbl(urecord)) &&
		(!__ctrlmem_kobj_vspace_rangeop_forkvs_urecord_is_present(urecord));
}

static inline void*
__ctrlmem_kobj_vspace_rangeop_forkvs_urecord_va_of(
		const struct __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_s *urecord)
{
	return (void *)(unsigned long)
		(urecord->varec & __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_URECORD_VAREC_MASK);
}

static inline unsigned int
__ctrlmem_kobj_vspace_rangeop_forkvs_urecord_order_of(
		const struct __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_s *urecord)
{
	return (unsigned int)(urecord->varec & __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_URECORD_VAREC_ORDER);
}

static inline unsigned long
__ctrlmem_kobj_vspace_rangeop_forkvs_urecord_item_sz(
		const struct __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_s *urecord)
{
	return 1UL << __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_order_of(urecord);
}

static inline unsigned int
__ctrlmem_kobj_vspace_rangeop_forkvs_urecord_items_nr(
		const struct __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_s *urecord)
{
	unsigned int n = 0U;
	if (__ctrlmem_kobj_vspace_rangeop_forkvs_urecord_is_mergerecs(urecord)) {
		n = (urecord->parec & __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_URECORD_PG_PAREC_N);
	}
	return n;
}

static inline void*
__ctrlmem_kobj_vspace_rangeop_forkvs_urecord_va_end_of(
		const struct __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_s *urecord)
{
	void *va_st = __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_va_of(urecord);
	unsigned long item_sz = __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_item_sz(urecord);

	if (__ctrlmem_kobj_vspace_rangeop_forkvs_urecord_is_mergerecs(urecord)) {
		unsigned int n = __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_items_nr(urecord);
		return (void *)(((unsigned long)(va_st) + (item_sz * n)) & ~(item_sz - 1UL));
	} else {
		return (void *)(((unsigned long)(va_st) + item_sz) & ~(item_sz - 1UL));
	}
}

static inline void*
__ctrlmem_kobj_vspace_rangeop_forkvs_urecord_next_item_va(
		const struct __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_s *urecord, void *va_now)
{
	unsigned long item_sz = __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_item_sz(urecord);
	return (void*)((unsigned long)(va_now) + item_sz);
}

static inline __paddr_t
__ctrlmem_kobj_vspace_rangeop_forkvs_urecord_next_item_pa(
		const struct __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_s *urecord, __paddr_t pa_now)
{
	unsigned long item_sz = __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_item_sz(urecord);
	return (__paddr_t)((unsigned long)(pa_now) + item_sz);
}


#define __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_for_each_item(_urec, _i) \
	for (unsigned int (_i) = 0; \
	     (_i) < __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_items_nr(_urec); \
	     (_i)++)

struct __ctrlmem_kobj_vspace_rangeop_forkvs_tblpage_s {
	__u64 pgstr_uptr;
	__u64 pa;
};

#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_URECORD_PRFMT	"%s%s%s%s: va=%p-%p, parec=%"__PRIxpaddr""
#define __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_prval(r) \
	__ctrlmem_kobj_vspace_rangeop_forkvs_urecord_is_present((r)) ? \
		"MAP" : (__ctrlmem_kobj_vspace_rangeop_forkvs_urecord_is_pgtbl((r)) ? \
				"TBL" : "VAL"), \
	__ctrlmem_kobj_vspace_rangeop_forkvs_urecord_is_canceled((r)) ? " canceled" : "", \
	__ctrlmem_kobj_vspace_rangeop_forkvs_urecord_is_fragile((r)) ? " fragile" : "", \
	__ctrlmem_kobj_vspace_rangeop_forkvs_urecord_is_reprotected((r)) ? " reprotected" : " noreprotect", \
	__ctrlmem_kobj_vspace_rangeop_forkvs_urecord_va_of((r)), \
	__ctrlmem_kobj_vspace_rangeop_forkvs_urecord_va_end_of((r)), \
	((r)->parec)

struct __ctrlmem_kobj_vspace_rangeop_forkvs_s {
	/* output here. size of result buf is returned from syscall return value */
	/*
	 * NOTE: when urecords_actual_paddr == 0, use urecords after tblpages as output.
	 * when urecords_actual_paddr != 0, it is physical address pointing to kstack
	 * channel per-cpu channel pages. In all cases, urecords_count is
	 * number of urecords actually output. urecords_count can be larger
	 * than urecords_nleft passed to __define_ctrlmem_kobj_vspace_rangeop_forkvs.
	 *
	 * urecords_nleft in in_out area is set to unused urecords in
	 * structure built by __define_ctrlmem_kobj_vspace_rangeop_forkvs.
	 * if channelpg is allocated, urecords_nleft is untouched.
	 */
	__u64 urecords_paddr;
	__u32 tblpages_nneeded;

	/* bi-direction */
	__u32 urecords_count;
	__u32 urecords_nleft;
	__u32 tblpages_nused;
	__u32 tblpages_nleft;
#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_FLAGS_SEL_NEWTBL		1U
#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_FLAGS_SEL_CLSTBL		2U
#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_FLAGS_SEL_FORKPTE		4U
#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_FLAGS_SEL_NOREPROTECT	8U
#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_FLAGS_SEL_REPROTECT	16U
#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_FLAGS_SEL_ALL \
	(__CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_FLAGS_SEL_NEWTBL | \
	 __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_FLAGS_SEL_CLSTBL | \
	 __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_FLAGS_SEL_FORKPTE | \
	 __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_FLAGS_SEL_NOREPROTECT | \
	 __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_FLAGS_SEL_REPROTECT)
#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_FLAGS_SEL_NO		0U

#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_FLAGS_CHANNELPG	32U
#define __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_FLAGS_TBLPGNNEEDED	64U

	/* Input only */
	__u32 flags;
};

/*
 * tblpages_nleft is inited as 0 and reused as loop index in
 * __ctrlmem_kobj_vspace_rangeop_forkvs_append_tblpage, finally reached to
 * ntblpages.
 */
#define ____define_ctrlmem_kobj_vspace_rangeop_forkvs_head(nurecords, ntblpages, ...) \
		.head.urecords_paddr = ~(__u64)(0UL), \
		.head.urecords_count = 0ULL, \
		.head.urecords_nleft = (nurecords), \
		.head.tblpages_nused = (ntblpages), \
		.head.tblpages_nleft = 0ULL, \
		.head.flags = __ctrlmem_kobj_vspace_rangeop_forkvs_flags(__VA_ARGS__)

#define ____define_ctrlmem_kobj_vspace_rangeop_forkvs(name, ntblpages, _a, nurecords, ...) \
	struct { \
		struct __ctrlmem_kobj_vspace_rangeop_forkvs_s head; \
		struct __ctrlmem_kobj_vspace_rangeop_forkvs_tblpage_s tblpages[(ntblpages)]; \
		struct __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_s urecords[(nurecords)]; \
	} name __attribute__((aligned(_a))) = { \
		____define_ctrlmem_kobj_vspace_rangeop_forkvs_head(nurecords, ntblpages, ##__VA_ARGS__), \
		.tblpages[ 0 ... (ntblpages) - 1U ] = { .pgstr_uptr = 0ULL, .pa = 0ULL, }, \
		.urecords[ 0 ... (nurecords) - 1U ] = { .varec = (__u64)(0UL), .parec = (__u64)(0UL), }, \
	}

#define __ctrlmem_kobj_vspace_rangeop_forkvs_oneflag(x)  | __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_FLAGS_##x
#define __ctrlmem_kobj_vspace_rangeop_forkvs_flags(...)	\
	((0 __hmkernel_macro_simple_map_vaargs(__ctrlmem_kobj_vspace_rangeop_forkvs_oneflag, ##__VA_ARGS__)) ? : \
	 __CTRLMEM_KOBJ_VSPACE_RANGEOP_FORKVS_FLAGS_SEL_ALL)

#define __define_ctrlmem_kobj_vspace_rangeop_forkvs_page(name, ntblpages, nurecords, ...) \
	____define_ctrlmem_kobj_vspace_rangeop_forkvs(name, ntblpages, __PAGE_SIZE, nurecords, \
						      __VA_ARGS__)

#define __define_ctrlmem_kobj_vspace_rangeop_forkvs_local(name, ntblpages, nurecords, ...) \
	____define_ctrlmem_kobj_vspace_rangeop_forkvs(name, ntblpages, sizeof(__u64), nurecords, \
						      __VA_ARGS__)

#define __ctrlmem_kobj_vspace_rangeop_forkvs_reuse(head)	\
	do { \
		(head)->urecords_nleft += (((head)->urecords_paddr != ~(__u64)(0UL)) ? \
					   0U : (head)->urecords_count); \
		(head)->urecords_count = 0ULL; \
		(head)->urecords_paddr = ~(__u64)(0UL); \
	} while(0)

#define __ctrlmem_kobj_vspace_rangeop_forkvs_ubuffer_reuse(name)	\
	do { \
		__ctrlmem_kobj_vspace_rangeop_forkvs_reuse(&(name).head); \
	} while(0)

#define __ctrlmem_kobj_vspace_rangeop_forkvs_reset(head) \
	do { \
		__ctrlmem_kobj_vspace_rangeop_forkvs_reuse(head); \
		(head)->tblpages_nused += (head)->tblpages_nleft; \
		(head)->tblpages_nleft = 0ULL; \
	} while(0)

#define __ctrlmem_kobj_vspace_rangeop_forkvs_ubuffer_reset(name) \
	do { \
		__ctrlmem_kobj_vspace_rangeop_forkvs_reset(&(name).head); \
	} while(0)

#define __ctrlmem_kobj_vspace_rangeop_forkvs_can_append_tblpage(head) \
	((head)->tblpages_nused > 0)

#define __ctrlmem_kobj_vspace_rangeop_forkvs_ubuffer_can_append_tblpage(name) \
	__ctrlmem_kobj_vspace_rangeop_forkvs_can_append_tblpage(&(name).head)

#define __ctrlmem_kobj_vspace_rangeop_forkvs_append_tblpage(_head, _tblpages, _pgstr, _pa)	\
	do { \
		struct __ctrlmem_kobj_vspace_rangeop_forkvs_tblpage_s __tblpage = { \
			.pgstr_uptr = (__u64)(unsigned long)(_pgstr), \
			.pa = (__u64)(_pa), \
		}; \
		(_tblpages)[--((_head)->tblpages_nused)] = __tblpage; \
		(_head)->tblpages_nleft++; \
	} while(0)

#define __ctrlmem_kobj_vspace_rangeop_forkvs_ubuffer_append_tblpage(name, _pgstr, _pa)	\
	__ctrlmem_kobj_vspace_rangeop_forkvs_append_tblpage(&((name).head), &((name).tblpages[0]), _pgstr, _pa)

#define __ctrlmem_kobj_vspace_rangeop_forkvs_ubuffer_urecords(name, _pa2va) \
	((((name).head.urecords_paddr == ~(__u64)(0UL)) ? \
	 ((const struct __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_s *)(&(name).urecords[0])) : \
	 ((const struct __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_s *)_pa2va((name).head.urecords_paddr))))

#define __ctrlmem_kobj_vspace_rangeop_forkvs_ubuffer_for_each_urecord(var, name, _pa2va) \
	for (const struct __ctrlmem_kobj_vspace_rangeop_forkvs_urecord_s *(var) = \
			__ctrlmem_kobj_vspace_rangeop_forkvs_ubuffer_urecords(name, _pa2va), \
			*_p_##var##_end = &((var)[(name).head.urecords_count]); \
		(var) < _p_##var##_end; \
		(var) = &((var)[1]))

#define __ctrlmem_kobj_vspace_rangeop_forkvs_ubuffer_for_each_unused_tblpage(var, name) \
	for (const struct __ctrlmem_kobj_vspace_rangeop_forkvs_tblpage_s *(var) = \
			&((name).tblpages[(name).head.tblpages_nused]); \
			(var) < &((name).tblpages[(name).head.tblpages_nused + (name).head.tblpages_nleft]); \
			(var) = &(var)[1])

#define ____ctrlmem_kobj_vspace_rangeop_forkvs_ubuffer_pop_unused_tblpage(name, n) \
	(((name).head.tblpages_nleft >= (n)) ? \
	 &((name).tblpages[(name).head.tblpages_nleft -= (n), (name).head.tblpages_nused += (n)]) : \
	 0)

#define __ctrlmem_kobj_vspace_rangeop_forkvs_ubuffer_pop_unused_tblpage(name) \
	____ctrlmem_kobj_vspace_rangeop_forkvs_ubuffer_pop_unused_tblpage(name, 1U)

#endif

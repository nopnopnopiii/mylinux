/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024. All rights reserved.
 * Description: Kernel and sysmgr comanage page descriptor - kernel
 * Author: Huawei OS Kernel Lab
 * Create: Mon Jul 29 08:32:38 2024
 */

#ifndef HMKERNEL_COPGSTR_H
#define HMKERNEL_COPGSTR_H

#include <mapi/hmkernel/copgstr.h>
#include <hmkernel/compiler.h>
#include <hmkernel/strict.h>
#include <hmasm/memory.h>

struct ctrlmem_sysconf_copgstr_s;
struct ptecache_s;
struct pgstr_s;

#ifdef CONFIG_ENABLE_COPGSTR

extern void copgstr_init(void);
extern void copgstr_sysconf_init(struct ctrlmem_sysconf_copgstr_s *sysconf);
extern paddr_t copgstr_booting_add_page(struct ptecache_s *ptec, paddr_t pa,
					struct pgstr_s *pgstr, unsigned long sz);
extern void copgstr_booting_done(void);

JAM_INLINE u64 copgstr_kva_st_val(void);
JAM_INLINE u64 copgstr_kva_ed_val(void);

extern int copgstr_register_syspg(paddr_t dst, paddr_t copgstr_pg,
				  paddr_t expect_pa);
#ifdef CONFIG_COPGSTR_TWOLVS
extern int copgstr_unregister_syspg(paddr_t dst, paddr_t copgstr_pg, struct pgstr_s *copgstr_pgstr,
				    paddr_t expect_pa);
#else
static inline int copgstr_unregister_syspg(paddr_t dst, paddr_t copgstr_pg, struct pgstr_s *copgstr_pgstr,
					   paddr_t expect_pa)
{
	UNUSED(dst, copgstr_pg, copgstr_pgstr, expect_pa);
	return 0;
}
#endif

extern struct copgstr_s *copgstr_from_pa(paddr_t pa, u32 *pflags);

#else

static inline void copgstr_init(void) { }
static inline void copgstr_sysconf_init(struct ctrlmem_sysconf_copgstr_s *sysconf) { }
static inline paddr_t copgstr_booting_add_page(struct ptecache_s *ptec, paddr_t pa,
					       struct pgstr_s *pgstr, unsigned long sz)
{
	UNUSED(ptec, pgstr);
	return pa + (paddr_t)sz;
}
static inline void copgstr_booting_done(void) { }

static inline u64 copgstr_kva_st_val(void)
{
	return 0;
}

static inline u64 copgstr_kva_ed_val(void)
{
	return 0;
}

static inline int copgstr_register_syspg(paddr_t dst, paddr_t copgstr_pg,
					 paddr_t expect_pa)
{
	UNUSED(dst, copgstr_pg, expect_pa);
	return 0;
}

static inline int copgstr_unregister_syspg(paddr_t dst, paddr_t copgstr_pg,
					   struct pgstr_s *copgstr_pgstr,
					   paddr_t expect_pa)
{
	UNUSED(dst, copgstr_pg, copgstr_pgstr, expect_pa);
	return 0;
}

static inline struct copgstr_s *copgstr_from_pa(paddr_t pa, u32 *pflags)
{
	UNUSED(pa);
	if (pflags != NULL) {
		*pflags = 0U;
	}
	return NULL;
}

#endif

static inline u32 copgstr_flags_from_pa(paddr_t pa)
{
	u32 flags = 0U;
	const struct copgstr_s *copgstr = copgstr_from_pa(pa, &flags);
	return (copgstr != NULL) ? flags : 0U;
}

static inline bool copgstr_is_pin(const struct copgstr_s *copgstr, u32 flags)
{
	UNUSED(flags);
	return vatomic32_read_rlx((vatomic32_t *)&copgstr->u.page.refcnt) > __COPGSTR_REFCNT_DENY_RECLAIM_REFCNT;
}

static inline bool copgstr_is_anon(const struct copgstr_s *copgstr, u32 flags)
{
	UNUSED(copgstr);
	return ((flags & COPGSTR_TYPE_MASK) == COPGSTR_TYPE_ANON) ? true : false;
}

static inline bool copgstr_is_file(const struct copgstr_s *copgstr, u32 flags)
{
	UNUSED(copgstr);
	return ((flags & COPGSTR_TYPE_MASK) == COPGSTR_TYPE_FILE) ? true : false;
}
#endif

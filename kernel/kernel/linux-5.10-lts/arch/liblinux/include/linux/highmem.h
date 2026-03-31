#ifndef _LIBLINUX_HIGHMEM_INTERNAL_H
#define _LIBLINUX_HIGHMEM_INTERNAL_H

#define is_kmap_addr __is_kmap_addr

#include_next <linux/highmem.h>

#undef is_kmap_addr

static inline bool is_kmap_addr(const void *x)
{
	unsigned long addr = (unsigned long)x;
	unsigned long k_start = (unsigned long)phys_to_virt(PHYS_OFFSET);
	unsigned long k_end = k_start + LIBLINUX_KMAP_SIZE;

	return addr >= k_start && addr < k_end;
}


#endif

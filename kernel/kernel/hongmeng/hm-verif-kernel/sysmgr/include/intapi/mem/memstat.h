/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2019-2020. All rights reserved.
 * Description: Memstat function declaration
 * Author: Huawei OS Kernel Lab
 * Create: Mon Oct 14 11:03:40 2019
 */
#ifndef SYSMGR_MEM_MEMSTAT_H
#define SYSMGR_MEM_MEMSTAT_H

#include <libmem/mstat.h>
#include <libmem/memm_slab.h>
#include <intapi/process/process.h>

#define MEM_NODE_TYPE_MAX_NUMBER	4U

struct meminfo_s {
	uint64_t mlocked;
	uint64_t commit_as;
	uint64_t pagetables;
};

void memstat_write_bunch(const struct mem_size_info *mem_size,
			 struct bunch *bunch, bool is_uvmm);
void memstat_process_vregion(struct vspace_s *vspace, struct bunch *bunch);
void memstat_slab(struct memm_slab_info *slab_info);
void memstat_process(struct process_s *process, struct mem_size_info *pmem_size_info);
void memstat_process_shortcut(struct process_s *process, struct mem_size_info *pmem_size_info);
void memstat_process_and_summary(struct process_s *process, bool need_vrstat, struct bunch *bunch);
void memstat_process_nolock(struct vspace_s *vspace, struct process_s *process,
			    struct mem_size_info *pmem_size_info);
void memstat_calculate(struct memstat_deviation *deviation);
unsigned long long memstat_cal_kernel_stack(void);
void memstat_cal_free_avail(uint64_t *free, uint64_t *avail);

struct mem_stat_s {
	uint64_t total;
	uint64_t free;
	uint64_t cache;
};

struct memstat_mem_bank_stat_s {
	uint64_t node_count[MEM_NODE_TYPE_MAX_NUMBER];
};

struct memstat_vm_stat_s {
	uint64_t total_mem;
	uint64_t anon_mem;
	uint64_t file_mem;
	uint64_t static_shm;
	uint64_t dynamic_shm;
	uint64_t reserve_mem;
};

struct memstat_phy_range_s {
	uint64_t pstart;
	uint64_t pend;
};

struct memstat_hgtlb_ator_s {
	uint64_t nr_huge_pages_total;
	uint64_t nr_huge_pages_free;
	uint64_t nr_huge_pages_rsvd;
	uint64_t nr_huge_pages_surp;
	uint64_t nr_huge_pages_overcommit;
	uint64_t huge_page_size;
};

/*
 * Obtains information about the physical memory of system, for example, total
 * and free memory size.
 *
 * @param stat      [I] Pointer to memory used to store system physical memory
 *                      information.
 *
 * @note            The memory pointed by @stat must be cleared by the caller.
 */
void memstat_summary(struct memstat_summary_stat_s *stat);
void memstat_summary_snapshot(struct memstat_summary_stat_s *stat);
void memstat_bank(struct memstat_mem_bank_stat_s *stat);
void memstat_vm(struct memstat_vm_stat_s *stat);
void memstat_phy_range_of(struct memstat_phy_range_s *range);
void memstat_huge_tlb(unsigned int order, struct memstat_hgtlb_ator_s *huge_tlb_stat);
void memstat_huge_tlb_all(struct memstat_hgtlb_all_s *stat);
/*
 * Get total size of physical memory
 *
 * @return  Size of the memory sysmgr managed
 */
uint64_t memstat_total(void);
/*
 * Get size of available physical memory
 *
 * @return  Size of the memory available
 *
 * @note: Available memory is memory space that is either free or can be freed
 */
uint64_t memstat_avail(void);

struct memstat_process_entry {
	uint64_t swap;
	uint64_t drv;
	uint64_t kmem;
	uint64_t vm;
	uint64_t rss;
	char name[HMCAP_THREAD_NAME_SIZE];
} __attribute__((packed));

int memstat_process_mem_entry(struct process_s *process,
			      struct memstat_process_entry *process_stat_entry);

struct memstat_vm_entry_s {
	uint64_t vm_stack;
	uint64_t vm_data;
	uint64_t vm_exe;
	uint64_t vm_lib;
	char name[HMCAP_THREAD_NAME_SIZE];
} __attribute__((packed));

int memstat_mem_vm_entry(struct process_s *process, struct memstat_vm_entry_s *vm_entry);

struct memstat_kmem_entry_s {
	uint64_t kmem_pgtable;
	uint64_t kmem_kobject;
	uint64_t kmem_stack;
	uint64_t thread_cnt;
	uint64_t vregion_cnt;
	char name[HMCAP_THREAD_NAME_SIZE];
} __attribute__((packed));

int memstat_mem_kmem_entry(struct process_s *process, struct memstat_kmem_entry_s *kmem_entry);

struct memstat_rss_entry_s {
	uint64_t rss_anon;
	uint64_t rss_file;
	uint64_t rss_shmm;
	uint64_t rss_gpu;
	uint64_t rss_dma;
	uint64_t rss_swap;
	uint64_t rss_ashm;
	int oom_score_adj;
	char name[HMCAP_THREAD_NAME_SIZE];
} __attribute__((packed));

int memstat_mem_rss_entry(struct process_s *process, struct memstat_rss_entry_s *rss_entry);

struct memstat_page_entry_s {
	uint64_t free;
	uint64_t cache;
	uint64_t anon_lru_active;
	uint64_t anon_lru_inactive;
	uint64_t anon_lru_inevictable;
	uint64_t anon_others;
	uint64_t file_lru_active;
	uint64_t file_lru_inactive;
	uint64_t file_protect;
	uint64_t ashmem;
	uint64_t slab;
	uint64_t page_table;
	uint64_t kmem_object;
	uint64_t kmem_share;
	uint64_t kmem_shm;
	uint64_t huge_h_page;
	uint64_t hugetlb_anon;
	uint64_t hugetlb_file;
	uint64_t iomem_iofast;
	uint64_t iomem_cma;
	uint64_t iomem_others;
	uint64_t iomem_smmu_pt;
	uint64_t prehis;
	uint64_t reserved;
} __attribute__((packed));

int memstat_mem_page_entry(struct memstat_page_entry_s *page_entry);

#define HP_NO_COMPRESS_SHIFT 8U

typedef struct memstat_reclaim_entry {
	uint64_t watermark;
	uint64_t avail_buf;
	uint64_t async_requested;
	uint64_t async_reclaimed;
	uint64_t sync_requested;
	uint64_t sync_reclaimed;
	uint64_t hyperhold_stat;
} __attribute__((packed)) memstat_reclaim_entry_t;

int memstat_mem_recalim_entry(memstat_reclaim_entry_t *reclaim_entry);
uint64_t memstat_process_gpu_size(struct process_s *process);
#endif

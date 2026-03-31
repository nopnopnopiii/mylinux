/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Interfaces of smaps for outside modules(of sysmgr) for memmgr
 * Author: Huawei OS Kernel Lab
 * Create: Thurs Oct 30 15:22:32 2025
 */
#ifndef INTAPI_MEM_SMAPS_H
#define INTAPI_MEM_SMAPS_H

#include <hmkernel/capability.h>

struct vregion_s;
struct process_s;

struct map_info {
	char *segname;
	struct process_s *process;
	uintptr_t	vaddr_start;
	uintptr_t	vaddr_end;
	uint32_t	perms;
	uint64_t	flags;
	uint64_t	offset;
	uint64_t	devid;
	uint16_t	dev_major;
	uint16_t	dev_minor;
	uint32_t	cnode_idx;
	uint64_t	inode;
	uint32_t	segname_pos;
	rref_t		vfs_rref;
	uint64_t	fid;
	bool		skip_dynfile;
};

void smaps_extract_map_info(const struct vregion_s *vr, struct map_info *vr_map);

#endif /* INTAPI_MEM_SMAPS_H */

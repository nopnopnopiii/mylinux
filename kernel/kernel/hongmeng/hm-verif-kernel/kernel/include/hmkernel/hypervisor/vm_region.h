/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023. All rights reserved.
 * Description: Header file for dynamic memory regions page fault handler
 * Author: Huawei OS Kernel Lab, Dresden Research Center
 * Create: Tue Aug 01 13:59:29 2023
 */

#ifndef HMKERNEL_HYPERVISOR_VM_REGION_H
#define HMKERNEL_HYPERVISOR_VM_REGION_H

#include <hmkernel/errno.h>
#include <uapi/hmkernel/drivers/hypervisor.h>
#include <hmkernel/activation/struct.h>

struct hyp_vcpu_s;

int hyp_handle_vm_page_fault(struct hyp_vcpu_s *vcpu);
#endif

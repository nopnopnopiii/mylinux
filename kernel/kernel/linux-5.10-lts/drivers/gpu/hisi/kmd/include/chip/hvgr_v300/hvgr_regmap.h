/*
 * Copyright (c) Hisilicon Technologies Co., Ltd. 2021-2022. All rights reserved.
 *
 * This program is free software and is provided to you under the terms of the
 * GNU General Public License version 2 as published by the Free Software
 * Foundation, and any use by you of this program is subject to the terms
 * of such GNU licence.
 */

#ifndef HVGR_REGMAP_H
#define HVGR_REGMAP_H

#include <linux/types.h>

#include "hvgr_regmap_fcp.h"
#include "hvgr_regmap_cq.h"
#include "hvgr_regmap_misc_ctrl.h"

/* register address */
/* COM_CTRL */
#define COM_CONTROL_BASE        0x0

#define GPU_ID                  0x000
#define GPU_VERSION             0x004
#define L2RW_FEATURES           0x008
#define GPU_STATUS              0x010
#define GPU_PROT_MODE           0x014
#define CC_IRQ_CLEAR            0x01C
#define CC_IRQ_MASK             0x020
#define CC_IRQ_STATUS           0x024
#define GPC_PRESENT             0x400
#define BL_PRESENT              0x404
#define GPC_PWR_STATUS          0x408
#define BL_PWR_STATUS           0x40C
#define GPC_PWRON_CMD           0x410
#define BL_PWRON_CMD            0x414
#define GPC_PWROFF_CMD          0x418
#define BL_PWROFF_CMD           0x41C
#define SOFT_RESET_CMD          0x420

#define PWR_KEY                 0x600
#define PWR_CTRL0               0x604
#define PWR_CTRL1               0x608

#define GPU_DBG_CFG             0x810
#define GPU_DBG_STATUS          0x814
#define GPU_DBG_RDATA           0x818

/* FCM_JOB */
#define JOB_CONTROL_BASE        0x4000

#define FCM_SLOT_IRQ_STATUS     0x000

#define job_slot_x_reg(p, x, r) \
	((uint64_t)((p)->dm_dev.dev_reg.reg_base[2]) + JOB_CONTROL_BASE - HVGR_REG_BASE2_LEN + \
	((x) << 5) + (r))
#define JSX_IRQ_RAWSTAT         0x004
#define JSX_IRQ_MASK            0x008
#define JSX_IRQ_CLEAR           0x00C
#define JSX_IRQ_STATUS          0x010

#define job_jc_y_reg(p, y, r) \
	((uint64_t)((p)->dm_dev.dev_reg.reg_base[2]) + JOB_CONTROL_BASE - HVGR_REG_BASE2_LEN + \
	((y) << 5) + ((y) << 4) + (r))
#define JSX_JCY_HEAD_LO         0x200
#define JSX_JCY_HEAD_HI         0x204
#define JSX_JCY_AFFINITY        0x208
#define JSX_JCY_CONFIG          0x20C
#define JSX_JCY_COMMAND         0x210
#define JSX_JCY_JCD_LO          0x214
#define JSX_JCY_JCD_HI          0x218
#define JSX_JCY_JD_MSB          0x21C
#define JSX_JCY_WAIT_CYCLE      0x220

#define JOB_RJD_OS_CONFIG       0xF00

/* MMU */
#define MMU_BASE  0x1000

#define MMU_CONFIG              0x04
#define MMU_IRQ_CLEAR           0x08
#define MMU_IRQ_MASK            0x0C
#define MMU_IRQ_RAWSTAT         0x10
#define MMU_IRQ_STATUS          0x14
#define MMU_FEATURES            0x18
#define MMU_INVALID_STATE       0x20
#define MMU_CMD_CFG_WARN        0x24
#define MMU_CMD_DONE            0x30

#define mmu_as_reg(n, r)         (((n) << 7) + (r))
#define AS_COMMAND              0x34
#define AS_TRANSCFG_LO          0x38
#define AS_TRANSTAB_LO          0x40
#define AS_TRANSTAB_HI          0x44
#define AS_TRANSCFG_HI          0x48
#define AS_MEMATTR_LO           0x50
#define AS_MEMATTR_HI           0x54
#define AS_LOCK_START_ADDR      0x60
#define AS_LOCK_END_ADDR        0x64
#define AS_FAULTSTATUS          0x68
#define AS_FAULTADDRESS_LO      0x70
#define AS_FAULTADDRESS_HI      0x74

/* register vaulues */
/* COM_CTRL */
/* GPU_STATUS values */
#define GPU_STATUS_CQ_ACTIVE               ((u32)1 << 2)

/* GPU_PROT_MODE values */
#define GPU_COMMAND_SET_PROTECTED_MODE 0x01

/* CC IRQ flags */
#define RESET_COMPLETED         ((u32)1 << 19)
#define CC_IRQ_REG_ALL          (RESET_COMPLETED)

/* SOFT_RESET_CMD values */
#define GPU_COMMAND_SOFT_RESET         0x01

/* Bits 11 of PWR_CTRL0 are bvh clk gate enable, so the power trans number value is 0x800. */
#define HVGR_PWR_TRANS_NUM_VALUE 0x800

#define HVGR_PWR_KEY_VALUE             0x2968a819
#define HVGR_ICG_CLK_ON                0x1000

/* FCM_JOB */
#define MAX_JOB_SLOT_NR              8
#define MAX_JOB_SLOT_CHAIN_NR        4

#define JS_JC_COMMAND_START        0x01
#define JS_JC_CONFIG_BARRIER                        (1u << 4)
#define JS_JC_CONFIG_END_FLUSH_L2_CLEAN_INVALIDATE  (3u << 8)
#define JS_JC_CONFIG_END_FLUSH_L1_CLEAN_INVALIDATE  (3u << 14)
#define JS_JC_CONFIG_END_FLUSH_BINNING              (1u << 10)
#define JS_JC_CONFIG_END_FLUSH_RENDERING            (1u << 11)
#define JS_JC_CONFIG_END_FLUSH_COMPUTE              (1u << 12)
#define JS_JC_CONFIG_END_FLUSH_RAYTRACING           (1u << 13)
#define JS_JC_CONFIG_END_FLUSH_NO_OPERATION         0u
#define JS_JC_CONFIG_END_FLUSH_ALL                  (0xFu << 10)

/* MMU */
/* MMU_CONFIG */
#define MMU_SC_MODE_OFFSET  10
#define MMU_MEM_ATTRIDX_MASK ((u32)0xFFu << 11)
#define MMU_MEM_ATTRIDX_BITMAP ((u32)0xFFu << 11)

/* AARCH64 MMU TRANSTAB */
#define AS_TRANSTAB_ADDR_SPACE_MASK   ((u64)0x7ffffffff0u)

/* MMU STATUS */
#define AS_EXCEPTION_CODE_OFFSET    15
#define AS_EXCEPTION_CODE_MASK      0xFFu
#define AS_SOURCE_ID_OFFSET         11
#define AS_SOURCE_ID_MASK           0xFu

#define TRANSLATION_FAULT_LOW    0xC1
#define TRANSLATION_FAULT_HIGH   0xC3
#define PERMISSION_FAULT_LOW     0xC9
#define PERMISSION_FAULT_HIGH    0xCB
#define ADDR_SZ_FAULT            0xE4
#define BLOCK_AT_SL_FAULT        0xC5
#define ACCESS_FLAG_FAULT_LOW    0xD9
#define ACCESS_FLAG_FAULT_HIGH   0xDB
#define MEMATTR_INDEX_FAULT_LOW  0xE9
#define MEMATTR_INDEX_FAULT_HIGH 0xEB

#define AS_ACCESS_TYPE_OFFSET                0
#define AS_ACCESS_TYPE_MASK                  3
#define AS_ACCESS_TYPE_ATOMIC                0
#define AS_ACCESS_TYPE_EX                    1
#define AS_ACCESS_TYPE_READ                  2
#define AS_ACCESS_TYPE_WRITE                 3

/* MMU TRANSCFG */
#define AS_TRANSCFG_PTW_MEMATTR_MASK              ((u32)0xFF)
#define AS_TRANSCFG_PTW_MEMATTR_NON_CACHEABLE     ((u32)0xCC)
#define AS_TRANSCFG_PTW_MEMATTR_WRITE_BACK        ((u32)0xC7)
#define AS_TRANSCFG_PTW_MEMATTR_SHAREABLE_MASK    ((u32)3 << 17)
#define AS_TRANSCFG_PTW_MEMATTR_OUT_SHAREABLE     ((u32)2 << 17)
#define AS_TRANSCFG_PTW_SC_MASK                   ((u32)0xF << 24)
#define as_transcfg_ptw_sc_id(id)                 ((u32)(id) << 24)

#define AS_TRANSCFG_ADRMODE_UNMAPPED      1
#define AS_TRANSCFG_ADRMODE_AARCH64_4K    6
#define AS_TRANSCFG_ADRMODE_LEGACY_TABLE  15
#define AS_TRANSCFG_ADRMODE_MASK          0xFU
#define AS_TRANSCFG_LPAE_READ_INNER       (1u << 19)

/* AS commands */
#define AS_MMU_COMMAND_DONE     0xFF

/* AS_COMMAND commands */
#define AS_COMMAND_UPDATE       0x01
#define AS_COMMAND_LOCK         0x02
#define AS_COMMAND_UNLOCK       0x03
#define AS_COMMAND_FLUSH_PT     0x04

/* AS<n>_MEMATTR values */
/* 7:RW allocate; 6:R allocate W not allocate; 5: R not allocate W allocate 0:RW not allocate */
#define AS_MEMATTR_AARCH64                    ((u64)0xFCECDCCCC7CCCCCC)

#define MMU_STREAM_ID_OFFSET      2u
#define MMU_STREAM_ID_MASK        0x1Fu
#define MMU_UTLB_ID_OFFSET        7u
#define MMU_UTLB_ID_MASK          0xFu
#define MMU_ADRMODE_OFFSET        23u
#define MMU_ADRMODE_MASK          0xFu
#define MMU_MEM_INFO_OFFSET       27u
#define MMU_MEM_INFO_MASK         0x7u

/* others */
static inline bool hvgr_is_job_slot_support(void)
{
	return false;
}

#define HVGR_MMU_SID_START_OFFSET 0

#define HVGR_REG_BASE_SIZE 3
#define HVGR_REG_BASE1_LEN  0x1000
#define HVGR_REG_BASE2_LEN  0x2000
#define HVGR_REG_MMU_INDEX 1
#define HVGR_REG_COM_CTRL_INDEX 0

struct hvgr_wait_entry_info {
	uint32_t resv0 : 15;
	uint32_t hts_en : 1;
	uint32_t event_id : 10;
	uint32_t resv1 : 6;
	uint32_t resv2[4];
	uint32_t entry_id : 14;
	uint32_t resv3 : 18;
	uint32_t resv4[2];
};

#endif /* HVGR_REGMAP_H */

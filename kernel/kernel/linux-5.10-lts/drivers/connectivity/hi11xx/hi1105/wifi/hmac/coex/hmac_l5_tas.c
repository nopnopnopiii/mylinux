/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2024-2025. All rights reserved.
 * 功能说明 : l5 tas天线切换host侧功能
 * 作    者 : y30077478
 * 创建日期 : 2025年12月10日
 */
#include "hmac_l5_tas.h"
#include "host_hal_tas.h"
#include "wlan_cfg_id_1.h"
#include "hmac_config.h"
uint8_t g_l5_tas_switch_flag = OAL_FALSE; // 等待device消息上报的标志位
uint8_t g_l5_tas_switch_status = OAL_FALSE; // L5 TAS开关状态位
 
oal_bool_enum_uint8 *hmac_get_l5_tas_switch_flag(void)
{
    /* 每次获取等待上报标志位时，需清空其状态 */
    g_l5_tas_switch_flag = OAL_FALSE;
    return &g_l5_tas_switch_flag;
}

void hmac_set_l5_tas_switch_status(uint8_t status)
{
    g_l5_tas_switch_status = status;
}

uint32_t hmac_l5_tas_ant_switch_notify(mac_vap_stru *mac_vap, uint8_t len, uint8_t *param)
{
    g_l5_tas_switch_flag = OAL_TRUE;
    return OAL_SUCC;
}
 
uint32_t hmac_l5_tas_ant_switch_config(uint8_t l5_tas_ant_switch_status)
{
    hal_wifi_l5_tas_set(l5_tas_ant_switch_status);
    return OAL_SUCC;
}
 
uint32_t hmac_l5_tas_ant_switch(mac_vap_stru *mac_vap, uint8_t len, uint8_t *param)
{
    uint32_t ret;
 
    if (oal_any_null_ptr2(mac_vap, param)) {
        return OAL_ERR_CODE_PTR_NULL;
    }
 
    /***************************************************************************
        抛事件到DMAC层, 同步DMAC数据
    ***************************************************************************/
    ret = hmac_config_send_event(mac_vap, WLAN_CFGID_L5_TAS_ANT_SWITCH_CFG, len, param);
    if (oal_unlikely(ret != OAL_SUCC)) {
        oam_warning_log1(mac_vap->uc_vap_id, OAM_SF_CFG,
                         "hmac_config_l5_tas_ant_switch::hmac_config_send_event failed, error no[%d]!", ret);
        return ret;
    }
    return OAL_SUCC;
}

void hmac_l5_tas_wifi_open_protect(void)
{
    if (g_l5_tas_switch_status == OAL_TRUE) {
        hmac_l5_tas_ant_switch_config(OAL_FALSE);
        g_l5_tas_switch_status = OAL_FALSE;
    }
}
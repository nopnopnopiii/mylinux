/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2024. All rights reserved.
 * Description: esim sim det
 */

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wincompatible-pointer-types-discards-qualifiers"

#include "sim_adapt.h"
#include <platform_include/basicplatform/linux/util.h>


#ifdef CONFIG_SIM_ADAPT

static u32 g_hw_card_det_result[MAX_SIMHP_NUM] = {0};
static irqreturn_t sim_data_irq_handler(int irq, void *data);
static int sim_data_gpio_irq_reg(struct hw_sim_hardware_info *info);
bool g_is_power_on_det = true;
bool g_is_sim_detecting[MAX_SIMHP_NUM] = {false, false};

static irqreturn_t sim_data_irq_handler(int irq, void *data)
{
	struct hw_sim_hardware_info *info = data;
	if (info == NULL) {
		hwsim_loge("info is NULL\n");
		return IRQ_HANDLED;
	}
	info->sim_card_det = true;
	hwsim_loge("sim%u_data_irq_handler\n", info->sim_id);
	return IRQ_HANDLED;
}

static int sim_data_gpio_irq_reg(struct hw_sim_hardware_info *info)
{
	int ret;
	u32 data_gpio = info->esim_phy_card_det[ESIM_DET_DATA_IO];
	if (info->sim_id == SIM0)
		ret = gpio_request(data_gpio, SIM0_DATA_GPIO_STR);
	else
		ret = gpio_request(data_gpio, SIM1_DATA_GPIO_STR);
	if (ret < 0) {
		hwsim_loge("gpio request failed, ret = %d\n", ret);
		return ret;
	}

	ret = gpio_direction_input(data_gpio);
	if (ret < 0) {
		hwsim_loge("failed to set gpio_data to input, ret = %d\n", ret);
		return ret;
	}

	info->sim_data_irq = gpio_to_irq(data_gpio);
	if (info->sim_id == SIM0)
		ret = request_irq(info->sim_data_irq, sim_data_irq_handler, IRQF_TRIGGER_FALLING, "sim0_data", info);
	else
		ret = request_irq(info->sim_data_irq, sim_data_irq_handler, IRQF_TRIGGER_FALLING, "sim1_data", info);
	if (ret < 0) {
		hwsim_loge("failed to request sim%d_data_irq, irq = %d\n", info->sim_id, info->sim_data_irq);
		return ret;
	}
	return HW_SIM_OK;
}

static sci_hw_op_result_e phy_card_det_set_iomax_power(struct hw_sim_hardware_info *info)
{
	info->sim_det_vcc_io = devm_regulator_get(info->spmidev, "sim_vcc");
	if (info->sim_det_vcc_io == NULL) {
		hwsim_loge("devm_regulator_get failed to get regulator\n");
		return HW_SIM_ERR;
	}
	if (regulator_set_voltage(info->sim_det_vcc_io, VCC_1_8V, VCC_1_8V) != HW_SIM_OK) {
		hwsim_loge("regulator_set_voltage fail\n");
		return HW_SIM_ERR;
	}

	if (regulator_enable(info->sim_det_vcc_io) != HW_SIM_OK) {
		hwsim_loge("regulator_enable fail\n");
		return HW_SIM_ERR;
	}
	return HW_SIM_OK;
}

static void phy_card_det_free_iomax_power(struct hw_sim_hardware_info *info)
{
	gpio_free(info->esim_phy_card_det[ESIM_DET_RST_IO]);
	gpio_free(info->esim_phy_card_det[ESIM_DET_DATA_IO]);
	if (info->sim_data_irq != 0)
		free_irq(info->sim_data_irq,info);
	info->sim_data_irq = 0;

	if (info->lv_shift_switch == 0) {
		if (info->sim_det_vcc_io != NULL) {
			if (regulator_disable(info->sim_det_vcc_io) != 0)
				hwsim_loge("regulator_disable sim_det_vcc_io fail\n");
			devm_regulator_put(info->sim_det_vcc_io);
			info->sim_det_vcc_io = NULL;
		}
	} else {
		if (info->sim_pmu_hardware.hard_cfg.single_sim_pmu.sim_vcc_io != NULL) {
			if (regulator_disable(info->sim_pmu_hardware.hard_cfg.single_sim_pmu.sim_vcc_io) != 0)
				hwsim_loge("regulator_disable sim_vcc_io fail\n");
			devm_regulator_put(info->sim_pmu_hardware.hard_cfg.single_sim_pmu.sim_vcc_io);
			info->sim_pmu_hardware.hard_cfg.single_sim_pmu.sim_vcc_io = NULL;
			g_hw_regulator_flags[info->sim_id][SIM_VCC_IO_FLAG] = 0;
		}
	}
}

static void phy_sim_simulate_power_on(struct hw_sim_hardware_info *info)
{
	int ret;

	u32 sim_rst_gpio = info->esim_phy_card_det[ESIM_DET_RST_IO];
	gpio_free(sim_rst_gpio);
	if (info->sim_id == SIM0)
		ret = gpio_request(sim_rst_gpio, SIM0_RST_GPIO_STR);
	else
		ret = gpio_request(sim_rst_gpio, SIM1_RST_GPIO_STR);
	if (ret < 0) {
		hwsim_loge("failed to request sim%d_rst_gpio\n", info->sim_id);
		return;
	}

	ret = gpio_direction_output(sim_rst_gpio, 0);
	if (ret < 0) {
		hwsim_loge("sim%d rst gpio output 0 failed\n", info->sim_id);
		return;
	}

	ret = sim_data_gpio_irq_reg(info);
	if (ret < 0) {
		hwsim_loge("sim%d data to irq failed\n", info->sim_id);
		return;
	}

	udelay(ESIM_RESER_LOW_TIME);
	udelay(ESIM_RESER_LOW_TIME);
	udelay(ESIM_RESER_LOW_TIME);
	info->sim_card_det = false;

	ret = gpio_direction_output(sim_rst_gpio, 1);
	if (ret < 0) {
		hwsim_loge("sim%d rst gpio output 1 failed\n", info->sim_id);
		return;
	}

	udelay(ESIM_RESER_HIGH_MAX_STEP);
	int delay_time = 0;
	while (delay_time < ESIM_RESER_HIGH_MAX_TIME) {
		hwsim_logi("phy_sim_simulate_power_on delay_time[%d]\n", delay_time);
		delay_time += ESIM_RESER_HIGH_MAX_STEP;
		udelay(ESIM_RESER_HIGH_MAX_STEP);
		if (info->sim_card_det) {
			free_irq(info->sim_data_irq, info);
			info->sim_data_irq = 0;
			break;
		}
	}

	ret = gpio_direction_output(sim_rst_gpio, 0);
	if (ret < 0)
		hwsim_loge("sim%d rst gpio output 0 failed\n", info->sim_id);
}

static sci_hw_op_result_e phy_card_one_det(struct hw_sim_hardware_info *info)
{
	int ret;
	if (info->sim_card_start_det == true) {
		hwsim_loge("det not allow");
		return SIM_HW_CARD_NO_EXIST_WHILE_ESIM;
	}

	info->sim_card_start_det = true;
	info->sim_card_det = false;

	if (info->lv_shift_switch == 0) {
		ret = phy_card_det_set_iomax_power(info);
	} else {
		ret = hw_sim_read_regulator_by_type(info);
		ret += hw_sim_protectlvshift_enable_regulator(info,
			info->sim_pmu_hardware.hard_cfg.single_sim_pmu.sim_vcc_io,
			info->sim_pmu_hardware.hard_cfg.single_sim_pmu.sim_protectlvshift_io, VCC_1_8V, VCC_1_2V);
	}
	hwsim_logi("get vcc_regulator result: %d\n", ret);
	if (ret == HW_SIM_OK)
		phy_sim_simulate_power_on(info);

	phy_card_det_free_iomax_power(info);

	info->sim_card_start_det = false;
	if (info->sim_card_det) {
		hwsim_loge("sim%d with a card\n", info->sim_id);
		return SIM_HW_CARD_EXIST_WHILE_ESIM;
	} else {
		hwsim_loge("sim%d no card\n", info->sim_id);
		return SIM_HW_CARD_NO_EXIST_WHILE_ESIM;
	}
}

static void switch_card_after_det(struct hw_sim_hardware_info *info, sci_hw_op_result_e det_result)
{
	hwsim_logi("switch_card_after_det start sim_%u, det_result:%u\n", info->sim_id, det_result);
	s32 ret = HW_SIM_OK;
	g_hw_card_det_result[info->sim_id] = det_result;

	if ((g_hw_card_det_result[SIM0] == SIM_HW_CARD_NO_EXIST_WHILE_ESIM &&
		g_hw_card_det_result[SIM1] == SIM_HW_CARD_NO_EXIST_WHILE_ESIM) ||
		(g_hw_card_det_result[SIM0] == SIM_HW_CARD_EXIST_WHILE_ESIM &&
		g_hw_card_det_result[SIM1] == SIM_HW_CARD_NO_EXIST_WHILE_ESIM)) {
		ret = set_hw_sim_io_mux(info, SIM_IO_MUX_3TO2_ESIM_NOSD_REQUEST);
		if (ret == HW_SIM_OK)
			g_esim_switch_type = SWITCH_TYPE_ESIM;
		else
			hwsim_loge("set_hw_sim_io_mux g_esim_switch_type = 1, error\n");
	}

	if (g_hw_card_det_result[SIM0] == SIM_HW_CARD_NO_EXIST_WHILE_ESIM &&
		g_hw_card_det_result[SIM1] == SIM_HW_CARD_EXIST_WHILE_ESIM) {
		ret = set_hw_sim_io_mux(info, SIM_IO_MUX_3TO2_SCI0_CONN_USIM1_NOSD_REQUEST);
		if (ret == HW_SIM_OK)
			g_esim_switch_type = SWITCH_TYPE_SCI0_CONN_USIM1;
		else
			hwsim_loge("set_hw_sim_io_mux g_esim_switch_type = 2,error\n");
	}
	if (g_hw_card_det_result[SIM0] != SIM_HW_CARD_NOT_DETECT &&
		g_hw_card_det_result[SIM1] != SIM_HW_CARD_NOT_DETECT) {

		if (g_is_power_on_det) {
			for (int sim_id = SIM0; sim_id < MAX_SIMHP_NUM; ++sim_id) {
				struct hw_sim_hardware_info *info_ = g_hw_simhw_info[sim_id];
				int ret = sim_inquire_card_type(sim_id, info_);
				hwsim_logi("switch_card_after_det recover sim%d gpio: %d\n", sim_id, ret);
				ret = hw_sim_pmu_power_on(sim_id, info_, VCC_1_8V);
				hwsim_logi("switch_card_after_det power_on sim%d: %d\n", sim_id, ret);
			}
			g_is_sim_detecting[SIM0] = false;
			g_is_sim_detecting[SIM1] = false;
			g_is_power_on_det = false;
		}
		g_hw_card_det_result[SIM0] = SIM_HW_CARD_NOT_DETECT;
		g_hw_card_det_result[SIM1] = SIM_HW_CARD_NOT_DETECT;
	}
}

sci_hw_op_result_e esim_no_sd_phy_card_det(struct hw_sim_hardware_info *info)
{
	hwsim_logi("esim_no_sd_phy_card_det start sim_id: %u, g_esim_switch_type: %d\n",
		info->sim_id, g_esim_switch_type);
	if (g_esim_switch_type == SWITCH_TYPE_USIM)
		return SIM_HW_CARD_NO_EXIST_WHILE_ESIM;

	set_sim0_func(info, GPIO_FUNC_INDEX);
	if (info->sim_id == SIM1)
		set_sim1_func_use_sim0_clk(info);

	sci_hw_op_result_e ret = phy_card_one_det(info);
	if (ret == SIM_HW_CARD_NO_EXIST_WHILE_ESIM) {
		hwsim_loge("second detection start\n");
		ret = phy_card_one_det(info);
	}
	switch_card_after_det(info, ret);
	return ret;
}

#endif
#pragma GCC diagnostic pop

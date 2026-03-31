# SPDX-License-Identifier: GPL-2.0-only
# Makefile for the Sysload Detector modules.
ifeq ($(CONFIG_DFX_OHOS),y)
ccflags-$(CONFIG_DFX_SYSLOAD_DETECTOR) += -I$(srctree)/$(src)/interface

$(info sysload_detector Current directory src: $(src))
$(info sysload_detector Current directory srctree: $(srctree))
$(info sysload_detector Current directory PWD: $(PWD))

obj-$(CONFIG_DFX_SYSLOAD_DETECTOR) += \
	core/sysload_detector_core.o \
	core/sysload_detector_common.o \
	core/ringbuff_log.o \
	core/log_store.o \
	core/driver.o

obj-$(CONFIG_DFX_SYSLOAD_DETECTOR_MEM) += mem_module/mem_detector.o
obj-$(CONFIG_DFX_SYSLOAD_DETECTOR_MEM) += mem_module/mem_information.o
obj-$(CONFIG_DFX_SYSLOAD_DETECTOR_MEM) += mem_module/mem_dma.o

obj-$(CONFIG_DFX_SYSLOAD_DETECTOR_CPU) += cpu_module/cpu_detector.o
obj-$(CONFIG_DFX_SYSLOAD_DETECTOR_CPU) += cpu_module/cpu_process.o
obj-$(CONFIG_DFX_SYSLOAD_DETECTOR_CPU) += cpu_module/cpu_core.o
endif
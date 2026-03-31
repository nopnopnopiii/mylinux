/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2019-2020. All rights reserved.
 * Description: UDK I/O routines
 * Author: Huawei OS Kernel Lab
 * Create: Wed Jul 03 09:34:05 2019
 */
#ifndef __UDK_IOLIB_H__
#define __UDK_IOLIB_H__

#include <stdint.h>
#include <wchar.h>
#include <udk/types.h>
#include <udk/module.h>
#include <udk/log.h>

void *__udk_malloc_ex(size_t size, uint32_t paf, const char *module_name);
void *__udk_malloc(size_t size, const char *module_name);
void *__udk_zalloc(size_t size, const char *module_name);
void *__udk_calloc(size_t nmemb, size_t size, const char *module_name);
#define udk_malloc_ex(size, paf) __udk_malloc_ex(size, paf, MODULE_NAME)
#define udk_malloc(size) __udk_malloc(size, MODULE_NAME)
#define udk_zalloc(size) __udk_zalloc(size, MODULE_NAME)
#define udk_calloc(nmemb, size) __udk_calloc(nmemb, size, MODULE_NAME)

void __udk_free(void *ptr, const char *module_name);
#define udk_free(size) __udk_free(size, MODULE_NAME)

int udk_wctomb(char *s, wchar_t wc);

/* little-endian read/write */
void udk_write8(volatile void *addr, uint8_t val);
void udk_write16(volatile void *addr, uint16_t val);
void udk_write32(volatile void *addr, uint32_t val);
void udk_write64(volatile void *addr, uint64_t val);
uint8_t udk_read8(const volatile void *addr);
uint16_t udk_read16(const volatile void *addr);
uint32_t udk_read32(const volatile void *addr);
uint64_t udk_read64(const volatile void *addr);

/* big-endian read/write */
void udk_write_be8(volatile void *addr, uint8_t val);
void udk_write_be16(volatile void *addr, uint16_t val);
void udk_write_be32(volatile void *addr, uint32_t val);
void udk_write_be64(volatile void *addr, uint64_t val);
uint8_t udk_read_be8(const volatile void *addr);
uint16_t udk_read_be16(const volatile void *addr);
uint32_t udk_read_be32(const volatile void *addr);
uint64_t udk_read_be64(const volatile void *addr);

#endif /* __UDK_IOLIB_H__ */

/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025. All rights reserved.
 * Description: Define macros to be used for log tags
 * Author: Huawei OS Kernel Lab
 * Create: Tue Jan 14 9:13:43 2025
 */

#ifndef MAPI_UAPI_HMKERNEL_LOGTAG_H
#define MAPI_UAPI_HMKERNEL_LOGTAG_H

#define __TAG_EMPTY_VAL 0x1
#define ___TAG_EMPTY_COMMA___ ,
#define __tag_empty_take_second(junk, val, ...)  val
#define ___is_tag_empty(comma_or_junk)    __tag_empty_take_second(comma_or_junk __TAG_EMPTY_VAL, 0)
#define __is_tag_empty(tag) ___is_tag_empty(___TAG_EMPTY_COMMA___##tag)
#define __tag_empty(tag) __is_tag_empty(tag)

#define ___tag_str(tag) #tag
#define __tag_str(tag) ___tag_str(tag)

#define __module_prefix(tag) "[" __tag_str(tag) ":" __tag_str(__LINE__) "]"
#if defined(__MODULE_TAG__) && __tag_empty(__MODULE_TAG__) != __TAG_EMPTY_VAL &&        \
    defined (CONFIG_HMBUILD_KLOG_ENABLE_LOGTAG)
/* MODULE_TAG must be defined at start of a file before include section, or in Makefile/HMBuild */
#define __log_tag_fmt __module_prefix(__MODULE_TAG__)
#define __log_tag_defined
#else
#define __log_tag_fmt
#endif

#endif

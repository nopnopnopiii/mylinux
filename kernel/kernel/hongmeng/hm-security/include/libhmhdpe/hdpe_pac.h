/*
* Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
* Description: HDPE header for PAC
* Author: 2012 CSPL
* Create: Wed May 14 16:45:00 2025
*/

#ifndef LIBHMHDPE_PAC_H
#define LIBHMHDPE_PAC_H

#ifdef PAC_DFI_PTR
#define __sec_hdpe_ptr ___pac_ptr
#else

#define __sec_hdpe_ptr

#endif

#ifdef PAC_DFI_DATA

#define __sec_hdpe_data ___pac_data

#else

#define __sec_hdpe_data

#endif

#ifdef PAC_DFI_HDPE

#define ___sec_hdpe_ptr  __sec_hdpe_ptr
#define ___sec_hdpe_data  __sec_hdpe_data

#else

#define ___sec_hdpe_ptr
#define ___sec_hdpe_data

#endif

#endif

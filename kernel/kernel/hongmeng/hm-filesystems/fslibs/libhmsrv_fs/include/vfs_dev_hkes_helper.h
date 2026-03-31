/*
 * Copyright (C) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: usefull but ugly macros for hkes
 * Author: Huawei OS Kernel Lab
 * Create: Wed Apr 23 18:13:35 2025
 */
#ifndef VFS_DEV_HKES_HELPER_H
#define VFS_DEV_HKES_HELPER_H

#define __HKES_PP_NARG(...) \
	__HKES_PP_NARG_(__VA_ARGS__, __PP_RSEQ_N())
#define __HKES_PP_NARG_(...) \
	PP_ARG_N(__VA_ARGS__)
#define PP_ARG_N(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, \
	_23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, \
	_45, _46, _47, _48, _49, _50, _51, _52, _53, _54, _55, _56, _57, _58, _59, _60, _61, _62, _63, _64, N, ...) N
#define __PP_RSEQ_N() 64, 63, 62, 61, 60, 59, 58, 57, 56, 55, 54, 53, 52, 51, 50, 49, 48, 47, 46, 45, 44, 43, 42, 41, \
	40, 39, 38, 37, 36, 35, 34, 33, 32, 31, 30, 29, 28, 27, 26, 25, 24, 23, 22, 21, 20, 19, 18, 17, 16, 15, 14, 13,\
	12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0
#define __HKES_APPLY_1(action, var, a1) action(var, 0, a1)
#define __HKES_APPLY_2(action, var, a1, a2) __HKES_APPLY_1(action, var, a1) ; action(var, 1, a2)
#define __HKES_APPLY_3(action, var, a1, a2, a3) __HKES_APPLY_2(action, var, a1, a2) ; action(var, 2, a3)
#define __HKES_APPLY_4(action, var, a1, a2, a3, a4) __HKES_APPLY_3(action, var, a1, a2, a3) ; action(var, 3, a4)
#define __HKES_APPLY_5(action, var, a1, a2, a3, a4, a5) __HKES_APPLY_4(action, var, a1, a2, a3, a4) ; action(var, 4, a5)
#define __HKES_APPLY_6(action, var, a1, a2, a3, a4, a5, a6) __HKES_APPLY_5(action, var, a1, a2, a3, a4, a5) ; \
	action(var, 5, a6)
#define __HKES_APPLY_7(action, var, a1, a2, a3, a4, a5, a6, a7) __HKES_APPLY_6(action, var, a1, a2, a3, a4, a5, a6) ; \
	action(var, 6, a7)
#define __HKES_APPLY_8(action, var, a1, a2, a3, a4, a5, a6, a7, a8) __HKES_APPLY_7(action, var, a1, a2, a3, a4, a5, a6,\
	a7) ; action(var, 7, a8)
#define __HKES_APPLY_9(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9) __HKES_APPLY_8(action, var, a1, a2, a3, a4, a5,\
	a6, a7, a8) ; action(var, 8, a9)
#define __HKES_APPLY_10(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10) __HKES_APPLY_9(action, var, a1, a2, a3,\
	a4, a5, a6, a7, a8, a9) ; action(var, 9, a10)
#define __HKES_APPLY_11(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11) __HKES_APPLY_10(action, var, a1, a2,\
	a3, a4, a5, a6, a7, a8, a9, a10) ; action(var, 10, a11)
#define __HKES_APPLY_12(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12) __HKES_APPLY_11(action, var, \
	a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11) ; action(var, 11, a12)
#define __HKES_APPLY_13(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13) __HKES_APPLY_12(action, \
	var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12) ; action(var, 12, a13)
#define __HKES_APPLY_14(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14) __HKES_APPLY_13(\
	action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13) ; action(var, 13, a14)
#define __HKES_APPLY_15(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15) __HKES_APPLY_14(\
	action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14) ; action(var, 14, a15)
#define __HKES_APPLY_16(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16) \
	__HKES_APPLY_15(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15) ; \
	action(var, 15, a16)
#define __HKES_APPLY_17(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17) \
	__HKES_APPLY_16(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16) ; \
	action(var, 16, a17)
#define __HKES_APPLY_18(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18) \
	__HKES_APPLY_17(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17) ; \
	action(var, 17, a18)
#define __HKES_APPLY_19(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19) __HKES_APPLY_18(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, \
	a18) ; action(var, 18, a19)
#define __HKES_APPLY_20(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20) __HKES_APPLY_19(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, \
	a17, a18, a19) ; action(var, 19, a20)
#define __HKES_APPLY_21(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21) __HKES_APPLY_20(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, \
	a16, a17, a18, a19, a20) ; action(var, 20, a21)
#define __HKES_APPLY_22(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22) __HKES_APPLY_21(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, \
	a15, a16, a17, a18, a19, a20, a21) ; action(var, 21, a22)
#define __HKES_APPLY_23(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23) __HKES_APPLY_22(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, \
	a14, a15, a16, a17, a18, a19, a20, a21, a22) ; action(var, 22, a23)
#define __HKES_APPLY_24(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24) __HKES_APPLY_23(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, \
	a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23) ; action(var, 23, a24)
#define __HKES_APPLY_25(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25) __HKES_APPLY_24(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, \
	a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24) ; action(var, 24, a25)
#define __HKES_APPLY_26(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26) __HKES_APPLY_25(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, \
	a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25) ; action(var, 25, a26)
#define __HKES_APPLY_27(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27) __HKES_APPLY_26(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, \
	a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26) ; action(var, 26, a27)
#define __HKES_APPLY_28(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28) __HKES_APPLY_27(action, var, a1, a2, a3, a4, a5, a6, a7, a8, \
	a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27) ; \
	action(var, 27, a28)
#define __HKES_APPLY_29(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29) __HKES_APPLY_28(action, var, a1, a2, a3, a4, a5, a6, a7,\
	a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28) ; \
	action(var, 28, a29)
#define __HKES_APPLY_30(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30) __HKES_APPLY_29(action, var, a1, a2, a3, a4, a5, \
	a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, \
	a29) ; action(var, 29, a30)
#define __HKES_APPLY_31(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31) __HKES_APPLY_30(action, var, a1, a2, a3, a4, \
	a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, \
	a28, a29, a30) ; action(var, 30, a31)
#define __HKES_APPLY_32(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32) __HKES_APPLY_31(action, var, a1, a2, a3, \
	a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, \
	a27, a28, a29, a30, a31) ; action(var, 31, a32)
#define __HKES_APPLY_33(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33) __HKES_APPLY_32(action, var, a1, a2,\
	a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, \
	a26, a27, a28, a29, a30, a31, a32) ; action(var, 32, a33)
#define __HKES_APPLY_34(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34) __HKES_APPLY_33(action, var, \
	a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, \
	a25, a26, a27, a28, a29, a30, a31, a32, a33) ; action(var, 33, a34)
#define __HKES_APPLY_35(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35) __HKES_APPLY_34(action, \
	var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, \
	a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34) ; action(var, 34, a35)
#define __HKES_APPLY_36(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36) __HKES_APPLY_35(\
	action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, \
	a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35) ; action(var, 35, a36)
#define __HKES_APPLY_37(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37) __HKES_APPLY_36(\
	action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, \
	a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36) ; action(var, 36, a37)
#define __HKES_APPLY_38(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38) \
	__HKES_APPLY_37(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37) ; \
	action(var, 37, a38)
#define __HKES_APPLY_39(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39) \
	__HKES_APPLY_38(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38) ; \
	action(var, 38, a39)
#define __HKES_APPLY_40(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40) \
	__HKES_APPLY_39(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39) ; \
	action(var, 39, a40)
#define __HKES_APPLY_41(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41) __HKES_APPLY_40(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, \
	a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, \
	a40) ; action(var, 40, a41)
#define __HKES_APPLY_42(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42) __HKES_APPLY_41(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, \
	a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, \
	a39, a40, a41) ; action(var, 41, a42)
#define __HKES_APPLY_43(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42, a43) __HKES_APPLY_42(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, \
	a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, \
	a38, a39, a40, a41, a42) ; action(var, 42, a43)
#define __HKES_APPLY_44(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42, a43, a44) __HKES_APPLY_43(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, \
	a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, \
	a37, a38, a39, a40, a41, a42, a43) ; action(var, 43, a44)
#define __HKES_APPLY_45(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42, a43, a44, a45) __HKES_APPLY_44(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, \
	a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, \
	a36, a37, a38, a39, a40, a41, a42, a43, a44) ; action(var, 44, a45)
#define __HKES_APPLY_46(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42, a43, a44, a45, a46) __HKES_APPLY_45(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, \
	a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, \
	a35, a36, a37, a38, a39, a40, a41, a42, a43, a44, a45) ; action(var, 45, a46)
#define __HKES_APPLY_47(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42, a43, a44, a45, a46, a47) __HKES_APPLY_46(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, \
	a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, \
	a34, a35, a36, a37, a38, a39, a40, a41, a42, a43, a44, a45, a46) ; action(var, 46, a47)
#define __HKES_APPLY_48(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42, a43, a44, a45, a46, a47, a48) __HKES_APPLY_47(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, \
	a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, \
	a33, a34, a35, a36, a37, a38, a39, a40, a41, a42, a43, a44, a45, a46, a47) ; action(var, 47, a48)
#define __HKES_APPLY_49(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42, a43, a44, a45, a46, a47, a48, a49) __HKES_APPLY_48(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, \
	a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, \
	a32, a33, a34, a35, a36, a37, a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48) ; action(var, 48, a49)
#define __HKES_APPLY_50(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42, a43, a44, a45, a46, a47, a48, a49, a50) __HKES_APPLY_49(action, var, a1, a2, a3, a4, a5, a6, a7, a8,\
	a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, \
	a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48, a49) ; \
	action(var, 49, a50)
#define __HKES_APPLY_51(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42, a43, a44, a45, a46, a47, a48, a49, a50, a51) __HKES_APPLY_50(action, var, a1, a2, a3, a4, a5, a6, a7,\
	a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, \
	a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48, a49, a50) ; \
	action(var, 50, a51)
#define __HKES_APPLY_52(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52) __HKES_APPLY_51(action, var, a1, a2, a3, a4, a5, \
	a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, \
	a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48, a49, a50, \
	a51) ; action(var, 51, a52)
#define __HKES_APPLY_53(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53) __HKES_APPLY_52(action, var, a1, a2, a3, a4, \
	a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, \
	a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48, a49, \
	a50, a51, a52) ; action(var, 52, a53)
#define __HKES_APPLY_54(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54) __HKES_APPLY_53(action, var, a1, a2, a3, \
	a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, \
	a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, a48, \
	a49, a50, a51, a52, a53) ; action(var, 53, a54)
#define __HKES_APPLY_55(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54, a55) __HKES_APPLY_54(action, var, a1, a2,\
	a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, \
	a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41, a42, a43, a44, a45, a46, a47, \
	a48, a49, a50, a51, a52, a53, a54) ; action(var, 54, a55)
#define __HKES_APPLY_56(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54, a55, a56) __HKES_APPLY_55(action, var, \
	a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, \
	a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41, a42, a43, a44, a45, a46, \
	a47, a48, a49, a50, a51, a52, a53, a54, a55) ; action(var, 55, a56)
#define __HKES_APPLY_57(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54, a55, a56, a57) __HKES_APPLY_56(action, \
	var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23,\
	a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41, a42, a43, a44, a45, \
	a46, a47, a48, a49, a50, a51, a52, a53, a54, a55, a56) ; action(var, 56, a57)
#define __HKES_APPLY_58(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54, a55, a56, a57, a58) __HKES_APPLY_57(\
	action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, \
	a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41, a42, a43, \
	a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54, a55, a56, a57) ; action(var, 57, a58)
#define __HKES_APPLY_59(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54, a55, a56, a57, a58, a59) __HKES_APPLY_58(\
	action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, \
	a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, a41, a42, a43, \
	a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54, a55, a56, a57, a58) ; action(var, 58, a59)
#define __HKES_APPLY_60(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54, a55, a56, a57, a58, a59, a60) \
	__HKES_APPLY_59(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54, a55, a56, a57, a58, a59) ; \
	action(var, 59, a60)
#define __HKES_APPLY_61(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54, a55, a56, a57, a58, a59, a60, a61) \
	__HKES_APPLY_60(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54, a55, a56, a57, a58, a59, a60) ; \
	action(var, 60, a61)
#define __HKES_APPLY_62(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54, a55, a56, a57, a58, a59, a60, a61, a62) \
	__HKES_APPLY_61(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54, a55, a56, a57, a58, a59, a60, a61) ; \
	action(var, 61, a62)
#define __HKES_APPLY_63(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54, a55, a56, a57, a58, a59, a60, a61, a62, \
	a63) __HKES_APPLY_62(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, \
	a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, \
	a40, a41, a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54, a55, a56, a57, a58, a59, a60, a61, \
	a62) ; action(var, 62, a63)
#define __HKES_APPLY_64(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, \
	a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, a39, a40, \
	a41, a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54, a55, a56, a57, a58, a59, a60, a61, a62, \
	a63, a64) __HKES_APPLY_63(action, var, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, \
	a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32, a33, a34, a35, a36, a37, a38, \
	a39, a40, a41, a42, a43, a44, a45, a46, a47, a48, a49, a50, a51, a52, a53, a54, a55, a56, a57, a58, a59, a60, \
	a61, a62, a63) ; action(var, 63, a64)
#define __HKES_GET_APPLY_MACRO(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, \
	_20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, \
	_42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52, _53, _54, _55, _56, _57, _58, _59, _60, _61, _62, _63, \
	_64, NAME, ...) NAME
#define __HKES_APPLY(action, var, ...) __HKES_GET_APPLY_MACRO(__VA_ARGS__, __HKES_APPLY_64, __HKES_APPLY_63, \
	__HKES_APPLY_62, __HKES_APPLY_61, __HKES_APPLY_60, __HKES_APPLY_59, __HKES_APPLY_58, __HKES_APPLY_57, \
	__HKES_APPLY_56, __HKES_APPLY_55, __HKES_APPLY_54, __HKES_APPLY_53, __HKES_APPLY_52, __HKES_APPLY_51, \
	__HKES_APPLY_50, __HKES_APPLY_49, __HKES_APPLY_48, __HKES_APPLY_47, __HKES_APPLY_46, __HKES_APPLY_45, \
	__HKES_APPLY_44, __HKES_APPLY_43, __HKES_APPLY_42, __HKES_APPLY_41, __HKES_APPLY_40, __HKES_APPLY_39, \
	__HKES_APPLY_38, __HKES_APPLY_37, __HKES_APPLY_36, __HKES_APPLY_35, __HKES_APPLY_34, __HKES_APPLY_33, \
	__HKES_APPLY_32, __HKES_APPLY_31, __HKES_APPLY_30, __HKES_APPLY_29, __HKES_APPLY_28, __HKES_APPLY_27, \
	__HKES_APPLY_26, __HKES_APPLY_25, __HKES_APPLY_24, __HKES_APPLY_23, __HKES_APPLY_22, __HKES_APPLY_21, \
	__HKES_APPLY_20, __HKES_APPLY_19, __HKES_APPLY_18, __HKES_APPLY_17, __HKES_APPLY_16, __HKES_APPLY_15, \
	__HKES_APPLY_14, __HKES_APPLY_13, __HKES_APPLY_12, __HKES_APPLY_11, __HKES_APPLY_10, __HKES_APPLY_9, \
	__HKES_APPLY_8, __HKES_APPLY_7, __HKES_APPLY_6, __HKES_APPLY_5, __HKES_APPLY_4, __HKES_APPLY_3, __HKES_APPLY_2,\
	__HKES_APPLY_1)(action, var, __VA_ARGS__)
#endif

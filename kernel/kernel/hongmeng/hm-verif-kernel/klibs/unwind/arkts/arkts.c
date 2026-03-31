/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Implement unwinder of arkts
 * Author: Huawei OS Kernel Lab
 * Create: Fri Apr 25 20:28:58 2025
 */

#include <hmkernel/types.h>
#include <hmkernel/errno.h>
#include <lib/unwind/unwind_arkts.h>
#include <lib/unwind/unwind_user.h>

#define LAZY_DEOPT_FLAG_BIT 30

#define mask_of_frame_type(frame_type) (1UL << (frame_type))
#define build_frame_type_mask0 0
#define build_frame_type_mask1(frame_type)  mask_of_frame_type(frame_type)
#define build_frame_type_mask2(frame_type, ...) mask_of_frame_type(frame_type) | build_frame_type_mask1(__VA_ARGS__)
#define build_frame_type_mask3(frame_type, ...) mask_of_frame_type(frame_type) | build_frame_type_mask2(__VA_ARGS__)
#define build_frame_type_mask4(frame_type, ...) mask_of_frame_type(frame_type) | build_frame_type_mask3(__VA_ARGS__)
#define build_frame_type_mask5(frame_type, ...) mask_of_frame_type(frame_type) | build_frame_type_mask4(__VA_ARGS__)
#define build_frame_type_mask6(frame_type, ...) mask_of_frame_type(frame_type) | build_frame_type_mask5(__VA_ARGS__)
#define build_frame_type_mask7(frame_type, ...) mask_of_frame_type(frame_type) | build_frame_type_mask6(__VA_ARGS__)
#define build_frame_type_mask8(frame_type, ...) mask_of_frame_type(frame_type) | build_frame_type_mask7(__VA_ARGS__)
#define build_frame_type_mask9(frame_type, ...) mask_of_frame_type(frame_type) | build_frame_type_mask8(__VA_ARGS__)
#define build_frame_type_mask10(frame_type, ...) mask_of_frame_type(frame_type) | build_frame_type_mask9(__VA_ARGS__)
#define build_frame_type_mask11(frame_type, ...) mask_of_frame_type(frame_type) | build_frame_type_mask10(__VA_ARGS__)
#define build_frame_type_mask12(frame_type, ...) mask_of_frame_type(frame_type) | build_frame_type_mask11(__VA_ARGS__)
#define build_frame_type_mask13(frame_type, ...) mask_of_frame_type(frame_type) | build_frame_type_mask12(__VA_ARGS__)
#define build_frame_type_mask14(frame_type, ...) mask_of_frame_type(frame_type) | build_frame_type_mask13(__VA_ARGS__)
#define build_frame_type_mask15(frame_type, ...) mask_of_frame_type(frame_type) | build_frame_type_mask14(__VA_ARGS__)
#define build_frame_type_mask16(frame_type, ...) mask_of_frame_type(frame_type) | build_frame_type_mask15(__VA_ARGS__)
#define build_frame_type_mask17(frame_type, ...) mask_of_frame_type(frame_type) | build_frame_type_mask16(__VA_ARGS__)
#define build_frame_type_mask18(frame_type, ...) mask_of_frame_type(frame_type) | build_frame_type_mask17(__VA_ARGS__)

#define __build_frame_type_mask(n, ...) (build_frame_type_mask##n(__VA_ARGS__))
#define build_frame_type_mask(n, ...) __build_frame_type_mask(n, __VA_ARGS__)
#define is_frame_type(frame_type, max_frame_type, ...) (((frame_type) <= (max_frame_type)) \
		&& ((mask_of_frame_type(frame_type) & \
				build_frame_type_mask(VA_ARGS_NUM(__VA_ARGS__), __VA_ARGS__)) != 0UL))

enum arkts_frame_type {
	OPTIMIZED_FRAME = 0,
	OPTIMIZED_ENTRY_FRAME,
	OPTIMIZED_JS_FUNCTION_FRAME,
	OPTIMIZED_JS_FAST_CALL_FUNCTION_FRAME,
	FASTJIT_FUNCTION_FRAME,
	FASTJIT_FAST_CALL_FUNCTION_FRAME,
	ASM_BRIDGE_FRAME,
	LEAVE_FRAME,
	LEAVE_FRAME_WITH_ARGV,
	BUILTIN_CALL_LEAVE_FRAME,
	INTERPRETER_FRAME,
	ASM_INTERPRETER_FRAME,
	INTERPRETER_CONSTRUCTOR_FRAME,
	BUILTIN_FRAME,
	BUILTIN_FRAME_WITH_ARGV,
	BUILTIN_ENTRY_FRAME,
	INTERPRETER_BUILTIN_FRAME,
	INTERPRETER_FAST_NEW_FRAME,
	INTERPRETER_ENTRY_FRAME,
	ASM_INTERPRETER_ENTRY_FRAME,
	ASM_INTERPRETER_BRIDGE_FRAME,
	OPTIMIZED_JS_FUNCTION_ARGS_CONFIG_FRAME,
	OPTIMIZED_JS_FUNCTION_UNFOLD_ARGV_FRAME,
	BUILTIN_FRAME_WITH_ARGV_STACK_OVER_FLOW_FRAME,
	BASELINE_BUILTIN_FRAME,
	FRAME_TYPE_MAX,

	FRAME_TYPE_FIRST = OPTIMIZED_FRAME,
	FRAME_TYPE_LAST = OPTIMIZED_JS_FUNCTION_UNFOLD_ARGV_FRAME,
	INTERPRETER_FIRST = INTERPRETER_FRAME,
	INTERPRETER_LAST = INTERPRETER_FAST_NEW_FRAME,
	BUILTIN_FIRST = BUILTIN_FRAME,
	BUILTIN_LAST = BUILTIN_ENTRY_FRAME,
};

struct frame_offset_s {
	int type_offset;
	int fp_offset;
	int pc_offset;
};

#define define_offset(__type, __type_offset, __fp_offset, __pc_offset) \
[__type] = \
{ \
	.type_offset = (__type_offset), \
	.fp_offset = (__fp_offset), \
	.pc_offset = (__pc_offset), \
}

static struct frame_offset_s frame_offset_table64[] = {
	define_offset(OPTIMIZED_FRAME, 0, 8, 16),
	define_offset(OPTIMIZED_ENTRY_FRAME, 8, 0, -1),
	define_offset(OPTIMIZED_JS_FUNCTION_FRAME, 8, 16, 24),
	define_offset(OPTIMIZED_JS_FAST_CALL_FUNCTION_FRAME, 8, 16, 24),
	define_offset(FASTJIT_FUNCTION_FRAME, 16, 24, 0),
	define_offset(FASTJIT_FAST_CALL_FUNCTION_FRAME, 16, 24, 0),
	define_offset(ASM_BRIDGE_FRAME, 0, 8, 16),
	define_offset(LEAVE_FRAME, 0, 8, 16),
	define_offset(LEAVE_FRAME_WITH_ARGV, 0, 8, 16),
	define_offset(BUILTIN_CALL_LEAVE_FRAME, 0, 8, 16),
	define_offset(INTERPRETER_FRAME, 64, 56, 48),
	define_offset(ASM_INTERPRETER_FRAME, 64, 56, 48),
	define_offset(INTERPRETER_CONSTRUCTOR_FRAME, 64, 56, 48),
	define_offset(BUILTIN_FRAME, 0, 8, 16),
	define_offset(BUILTIN_FRAME_WITH_ARGV, 0, 8, 16),
	define_offset(BUILTIN_ENTRY_FRAME, 0, 8, 16),
	define_offset(INTERPRETER_BUILTIN_FRAME, 24, 16, -1),
	define_offset(INTERPRETER_FAST_NEW_FRAME, 64, 56, 48),
	define_offset(INTERPRETER_ENTRY_FRAME, 16, 8, -1),
	define_offset(ASM_INTERPRETER_ENTRY_FRAME, 16, 8, -1),
	define_offset(ASM_INTERPRETER_BRIDGE_FRAME, 16, 8, 24),
	define_offset(OPTIMIZED_JS_FUNCTION_ARGS_CONFIG_FRAME, 8, 16, 24),
	define_offset(OPTIMIZED_JS_FUNCTION_UNFOLD_ARGV_FRAME, 8, 16, 24),
	define_offset(BUILTIN_FRAME_WITH_ARGV_STACK_OVER_FLOW_FRAME, 0, 8, 16),
	define_offset(BASELINE_BUILTIN_FRAME, 0, 8, 16),
};

static bool is_entry_frame(unsigned int frame_type)
{
	return is_frame_type(frame_type, FRAME_TYPE_MAX,
			     OPTIMIZED_ENTRY_FRAME,
			     ASM_INTERPRETER_ENTRY_FRAME);
}

static bool is_js_function_frame(unsigned int frame_type)
{
	return is_frame_type(frame_type, FRAME_TYPE_MAX,
			     ASM_INTERPRETER_FRAME,
			     INTERPRETER_CONSTRUCTOR_FRAME,
			     INTERPRETER_FRAME,
			     INTERPRETER_FAST_NEW_FRAME);
}

static bool is_native_function_frame(unsigned int frame_type)
{
	return is_frame_type(frame_type, FRAME_TYPE_MAX,
			     OPTIMIZED_FRAME,
			     BASELINE_BUILTIN_FRAME,
			     ASM_BRIDGE_FRAME,
			     OPTIMIZED_JS_FUNCTION_UNFOLD_ARGV_FRAME,
			     OPTIMIZED_JS_FUNCTION_ARGS_CONFIG_FRAME,
			     OPTIMIZED_JS_FAST_CALL_FUNCTION_FRAME,
			     OPTIMIZED_JS_FUNCTION_FRAME,
			     LEAVE_FRAME,
			     LEAVE_FRAME_WITH_ARGV,
			     BUILTIN_CALL_LEAVE_FRAME,
			     BUILTIN_FRAME,
			     BUILTIN_ENTRY_FRAME,
			     BUILTIN_FRAME_WITH_ARGV,
			     BUILTIN_FRAME_WITH_ARGV_STACK_OVER_FLOW_FRAME,
			     ASM_INTERPRETER_BRIDGE_FRAME);
}

static uptr_t calc_pc_addr_from_fp_addr(uptr_t fp_addr, unsigned int frame_type)
{
	/* move up for type addr */
	uptr_t type_addr = fp_addr - sizeof(uptr_t);
	uptr_t addr = type_addr - (uptr_t)frame_offset_table64[frame_type].type_offset;
	addr += (uptr_t)frame_offset_table64[frame_type].pc_offset;
	return addr;
}

static uptr_t calc_fp_addr_from_fp_addr(uptr_t fp_addr, unsigned int frame_type)
{
	/* move up for type addr */
	uptr_t type_addr = fp_addr - sizeof(uptr_t);
	uptr_t addr = type_addr - (uptr_t)frame_offset_table64[frame_type].type_offset;
	addr += (uptr_t)frame_offset_table64[frame_type].fp_offset;
	return addr;
}

static uptr_t clear_lazy_deopt_flag(uptr_t frame_type_raw)
{
	return (frame_type_raw & (uptr_t)(~(1UL << LAZY_DEOPT_FLAG_BIT)));
}

static int __next_ark_frame(struct unwind_user_context_s *ctx, uptr_t fp_addr, unsigned int curr_frame_type,
			    struct stack_frame_s *frame, bool *ret_frame_avail)
{
	int err = E_HM_OK;
	uptr_t next_pc_addr = 0;
	uptr_t next_fp_addr = 0;
	uptr_t pc = 0UL;
	uptr_t fp = 0UL;

	if (is_entry_frame(curr_frame_type)) {
		next_fp_addr = fp_addr;
		next_pc_addr = (uptr_t)(fp_addr + sizeof(uptr_t));
	} else {
		if (is_js_function_frame(curr_frame_type) || is_native_function_frame(curr_frame_type)) {
			next_pc_addr = calc_pc_addr_from_fp_addr(fp_addr, curr_frame_type);
		}
		next_fp_addr = calc_fp_addr_from_fp_addr(fp_addr, curr_frame_type);
	}

	if (next_fp_addr != 0UL) {
		err = ctx->read_mem(ctx, next_fp_addr, &fp, sizeof(uptr_t));
		if (err == E_HM_OK && fp <= fp_addr) {
			/* do not continue to unwind when stack fp is not increasing */
			err = E_HM_FAULT;
		}
	}
	if (err == E_HM_OK && next_pc_addr != 0UL) {
		err = ctx->read_mem(ctx, next_pc_addr, &pc, sizeof(uptr_t));
		/* frame is valid when pc is available */
		*ret_frame_avail = (err == E_HM_OK);
	}
	frame->fp = fp;
	frame->pc = pc;

	return err;
}

#define MAX_UNWIND_LOOP_COUNT 10U
static int next_ark_frame(struct unwind_user_context_s *ctx, uptr_t input_fp_addr,
			  struct stack_frame_s *frame, unsigned int *ret_frame_type)
{
	int err = E_HM_OK;
	uptr_t frame_type = 0UL;
	uptr_t fp_addr = input_fp_addr;
	unsigned int unwind_count = 0U;
	while (err == E_HM_OK) {
		bool frame_avail = false;
		uptr_t type_addr = (uptr_t)(fp_addr - sizeof(uptr_t));
		err = ctx->read_mem(ctx, type_addr, &frame_type, sizeof(uptr_t));
		if (err == E_HM_OK) {
			frame_type = clear_lazy_deopt_flag(frame_type);
			if (frame_type > BASELINE_BUILTIN_FRAME) {
				err = E_HM_INVAL;
				break;
			}
		}
		if (err == E_HM_OK) {
			err = __next_ark_frame(ctx, fp_addr, (unsigned int)frame_type, frame, &frame_avail);
		}
		if (err == E_HM_OK) {
			/* move to next frame */
			fp_addr = frame->fp;
			if (frame_avail) {
				*ret_frame_type = (unsigned int)frame_type;
				break;
			}
		}
		unwind_count++;
		if (unwind_count >= MAX_UNWIND_LOOP_COUNT) {
			err = E_HM_INVAL;
			break;
		}
	}

	return err;
}

static struct stack_frame_s step_ark_frame(struct unwind_user_context_s *ctx, const struct stack_frame_s *cur_frame)
{
	unsigned int frame_type = 0U;
	struct stack_frame_s frame = UNWIND_FRAME_EMPTY;
	int err = E_HM_OK;

	err = next_ark_frame(ctx, cur_frame->fp, &frame, &frame_type);
	if (err == E_HM_OK) {
		if (is_entry_frame(frame_type) || !is_js_function_frame(frame_type)) {
			unwind_user_finish(ctx);
		}
	}
	if (err != E_HM_OK) {
		mem_zero_s(frame);
	}

	return frame;
}

static bool is_arkts_frame(const struct unwind_user_context_s *context, const struct stack_frame_s *cur_frame)
{
	bool is_arkts = false;
	const struct unwind_mem_range_s *range = NULL;
	if (context != NULL) {
		__uptr_t pc = cur_frame->pc;
		range = unwind_user_context_data_of(context, const struct unwind_mem_range_s *);
		/* pc within map of stub.an */
		is_arkts = (pc >= range->start && pc < range->end);
	}

	return is_arkts;
}

static struct stack_frame_s unwind_arkts(struct unwind_user_context_s *context, const struct stack_frame_s *cur_frame)
{
	struct stack_frame_s frame = UNWIND_FRAME_EMPTY;
	if (context != NULL && cur_frame != NULL) {
		/* fill lr if next frame is native or pc if next frame is arkts */
		frame = step_ark_frame(context, cur_frame);
	}
	return frame;
}

static struct unwind_user_class_s g_arkts_class = {
	.frame_matched = is_arkts_frame,
	.unwind_next = unwind_arkts,
};

void arkts_register_unwind_class(void)
{
	unwind_user_register_class(UNWIND_USER_CLASS_ARKTS, &g_arkts_class);
}

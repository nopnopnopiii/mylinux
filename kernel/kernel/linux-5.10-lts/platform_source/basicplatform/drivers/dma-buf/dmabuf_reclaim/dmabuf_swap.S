	.text
	.section	.note.gnu.property,"a",@note
	.p2align	3
	.word	4
	.word	16
	.word	5
	.asciz	"GNU"
	.word	3221225472
	.word	4
	.word	2
	.word	0
.Lsec_end0:
	.text
	.file	"dmabuf_swap.c"
	.globl	set_alloc_free_ext_all_enable   // -- Begin function set_alloc_free_ext_all_enable
	.p2align	2
	.type	set_alloc_free_ext_all_enable,@function
set_alloc_free_ext_all_enable:          // @set_alloc_free_ext_all_enable
// %bb.0:
	adrp	x8, alloc_free_ext_all_enable
	strb	w0, [x8, :lo12:alloc_free_ext_all_enable]
	ret
.Lfunc_end0:
	.size	set_alloc_free_ext_all_enable, .Lfunc_end0-set_alloc_free_ext_all_enable
                                        // -- End function
	.globl	get_alloc_free_ext_all_enable   // -- Begin function get_alloc_free_ext_all_enable
	.p2align	2
	.type	get_alloc_free_ext_all_enable,@function
get_alloc_free_ext_all_enable:          // @get_alloc_free_ext_all_enable
// %bb.0:
	adrp	x8, alloc_free_ext_all_enable
	ldrb	w0, [x8, :lo12:alloc_free_ext_all_enable]
	ret
.Lfunc_end1:
	.size	get_alloc_free_ext_all_enable, .Lfunc_end1-get_alloc_free_ext_all_enable
                                        // -- End function
	.globl	set_dmabuf_resume_batch_enable  // -- Begin function set_dmabuf_resume_batch_enable
	.p2align	2
	.type	set_dmabuf_resume_batch_enable,@function
set_dmabuf_resume_batch_enable:         // @set_dmabuf_resume_batch_enable
// %bb.0:
	adrp	x8, dmabuf_resume_batch_enable
	strb	w0, [x8, :lo12:dmabuf_resume_batch_enable]
	ret
.Lfunc_end2:
	.size	set_dmabuf_resume_batch_enable, .Lfunc_end2-set_dmabuf_resume_batch_enable
                                        // -- End function
	.globl	get_dmabuf_resume_batch_enable  // -- Begin function get_dmabuf_resume_batch_enable
	.p2align	2
	.type	get_dmabuf_resume_batch_enable,@function
get_dmabuf_resume_batch_enable:         // @get_dmabuf_resume_batch_enable
// %bb.0:
	adrp	x8, dmabuf_resume_batch_enable
	ldrb	w0, [x8, :lo12:dmabuf_resume_batch_enable]
	ret
.Lfunc_end3:
	.size	get_dmabuf_resume_batch_enable, .Lfunc_end3-get_dmabuf_resume_batch_enable
                                        // -- End function
	.globl	set_mem_swap_debug_enable       // -- Begin function set_mem_swap_debug_enable
	.p2align	2
	.type	set_mem_swap_debug_enable,@function
set_mem_swap_debug_enable:              // @set_mem_swap_debug_enable
// %bb.0:
	adrp	x8, mem_swap_debug_enable
	strb	w0, [x8, :lo12:mem_swap_debug_enable]
	ret
.Lfunc_end4:
	.size	set_mem_swap_debug_enable, .Lfunc_end4-set_mem_swap_debug_enable
                                        // -- End function
	.globl	get_mem_swap_debug_enable       // -- Begin function get_mem_swap_debug_enable
	.p2align	2
	.type	get_mem_swap_debug_enable,@function
get_mem_swap_debug_enable:              // @get_mem_swap_debug_enable
// %bb.0:
	adrp	x8, mem_swap_debug_enable
	ldrb	w0, [x8, :lo12:mem_swap_debug_enable]
	ret
.Lfunc_end5:
	.size	get_mem_swap_debug_enable, .Lfunc_end5-get_mem_swap_debug_enable
                                        // -- End function
	.globl	mm_gpu_page_array_out           // -- Begin function mm_gpu_page_array_out
	.p2align	2
	.type	mm_gpu_page_array_out,@function
mm_gpu_page_array_out:                  // @mm_gpu_page_array_out
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	x29, sp
	bl	__mm_gpu_page_array_out
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	hint	#31
	ret
.Lfunc_end6:
	.size	mm_gpu_page_array_out, .Lfunc_end6-mm_gpu_page_array_out
                                        // -- End function
	.p2align	2                               // -- Begin function __mm_gpu_page_array_out
	.type	__mm_gpu_page_array_out,@function
__mm_gpu_page_array_out:                // @__mm_gpu_page_array_out
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-96]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #80]             // 16-byte Folded Spill
	adrp	x20, db_swap_space+16
	add	x20, x20, :lo12:db_swap_space+16
	stp	x22, x21, [sp, #64]             // 16-byte Folded Spill
	mov	x22, x0
	mov	x0, x20
	str	x27, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	stp	x26, x25, [sp, #32]             // 16-byte Folded Spill
	mov	x19, x2
	stp	x24, x23, [sp, #48]             // 16-byte Folded Spill
	mov	w21, w1
	bl	mutex_lock
	mov	x0, x20
	ldrb	w23, [x20, #64]
	bl	mutex_unlock
	cbz	w23, .LBB7_19
// %bb.1:
	cbz	x22, .LBB7_20
// %bb.2:
	cbz	x19, .LBB7_20
// %bb.3:
	mov	w8, #-16385
	add	w9, w21, w8
	cmp	w9, w8
	b.ls	.LBB7_22
// %bb.4:
	mov	w27, w21
	lsl	x0, x27, #3
	bl	vzalloc
	cbz	x0, .LBB7_23
// %bb.5:
	adrp	x26, alloc_free_ext_all_enable
	ldrb	w8, [x26, :lo12:alloc_free_ext_all_enable]
	cbnz	w8, .LBB7_17
// %bb.6:
	mov	x20, x0
	mov	x23, xzr
	mov	x25, x19
.LBB7_7:                                // =>This Inner Loop Header: Depth=1
	mov	w0, wzr
	mov	x1, x25
	bl	liblinux_pal_mem_swap_alloc_extentid
	cbnz	w0, .LBB7_26
// %bb.8:                               //   in Loop: Header=BB7_7 Depth=1
	add	x23, x23, #1
	add	x25, x25, #4
	cmp	x27, x23
	b.ne	.LBB7_7
// %bb.9:
	mov	w23, w27
.LBB7_10:
	adrp	x8, mem_swap_debug_enable
	ldrb	w8, [x8, :lo12:mem_swap_debug_enable]
	cbnz	w8, .LBB7_24
// %bb.11:
	cmp	w21, #1
	b.lt	.LBB7_14
.LBB7_12:
	adrp	x8, :got:kmap_offset
	adrp	x9, :got:memstart_addr
	mov	x10, #264157668573184
	mov	x11, x20
	movk	x10, #65535, lsl #48
	ldr	x8, [x8, :got_lo12:kmap_offset]
	ldr	x9, [x9, :got_lo12:memstart_addr]
.LBB7_13:                               // =>This Inner Loop Header: Depth=1
	ldr	x12, [x9]
	subs	x27, x27, #1
	ldr	x14, [x8]
	ldr	x13, [x22], #8
	lsr	x12, x12, #6
	and	x12, x12, #0x3ffffffffffffc0
	sub	x12, x12, x14
	add	x12, x13, x12
	add	x12, x10, x12, lsl #6
	str	x12, [x11], #8
	b.ne	.LBB7_13
.LBB7_14:
	mov	w0, wzr
	mov	x1, x20
	mov	x2, x19
	mov	w3, w21
	mov	w4, wzr
	bl	liblinux_pal_mem_swap_out_range
	mov	w24, w0
	cbnz	w0, .LBB7_25
.LBB7_15:
	mov	x0, x20
	bl	vfree
.LBB7_16:
	mov	w0, w24
	ldr	x27, [sp, #16]                  // 8-byte Folded Reload
	ldp	x20, x19, [sp, #80]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #64]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #48]             // 16-byte Folded Reload
	ldp	x26, x25, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #96             // 16-byte Folded Reload
	hint	#31
	ret
.LBB7_17:
	mov	x20, x0
	mov	w0, wzr
	mov	x1, x19
	mov	w2, w21
	bl	liblinux_pal_mem_swap_alloc_extentid_all
	cbnz	w0, .LBB7_32
// %bb.18:
	mov	w23, #1
	b	.LBB7_10
.LBB7_19:
	adrp	x0, .L.str.21
	add	x0, x0, :lo12:.L.str.21
	b	.LBB7_21
.LBB7_20:
	adrp	x0, .L.str.22
	add	x0, x0, :lo12:.L.str.22
.LBB7_21:
	adrp	x1, .L__func__.__mm_gpu_page_array_out
	add	x1, x1, :lo12:.L__func__.__mm_gpu_page_array_out
	bl	printk
	mov	w24, #-22
	b	.LBB7_16
.LBB7_22:
	adrp	x0, .L.str.23
	add	x0, x0, :lo12:.L.str.23
	adrp	x1, .L__func__.__mm_gpu_page_array_out
	add	x1, x1, :lo12:.L__func__.__mm_gpu_page_array_out
	mov	w2, w21
	mov	w3, #16384
	bl	printk
	mov	w24, #-22
	b	.LBB7_16
.LBB7_23:
	adrp	x0, .L.str.11
	add	x0, x0, :lo12:.L.str.11
	adrp	x1, .L__func__.__mm_gpu_page_array_out
	add	x1, x1, :lo12:.L__func__.__mm_gpu_page_array_out
	mov	w2, w21
	bl	printk
	mov	w24, #-12
	b	.LBB7_16
.LBB7_24:
	sub	w8, w21, #1
	ldr	w3, [x19]
	adrp	x0, .L.str.24
	add	x0, x0, :lo12:.L.str.24
	adrp	x1, .L__func__.__mm_gpu_page_array_out
	add	x1, x1, :lo12:.L__func__.__mm_gpu_page_array_out
	ldr	w4, [x19, w8, uxtw #2]
	mov	w2, w21
	mov	w5, w23
	mov	w6, w21
	bl	printk
	cmp	w21, #1
	b.ge	.LBB7_12
	b	.LBB7_14
.LBB7_25:
	adrp	x0, .L.str.12
	add	x0, x0, :lo12:.L.str.12
	adrp	x1, .L__func__.__mm_gpu_page_array_out
	add	x1, x1, :lo12:.L__func__.__mm_gpu_page_array_out
	b	.LBB7_27
.LBB7_26:
	mov	w24, w0
	adrp	x0, .L.str.27
	add	x0, x0, :lo12:.L.str.27
	adrp	x1, .L__func__.__mem_swap_alloc_extentid
	add	x1, x1, :lo12:.L__func__.__mem_swap_alloc_extentid
.LBB7_27:
	bl	printk
	ldrb	w8, [x26, :lo12:alloc_free_ext_all_enable]
	cbnz	w8, .LBB7_31
// %bb.28:
	cmp	w23, #1
	b.lt	.LBB7_31
// %bb.29:
	mov	w21, w23
.LBB7_30:                               // =>This Inner Loop Header: Depth=1
	ldr	w1, [x19], #4
	mov	w0, wzr
	bl	liblinux_pal_mem_swap_free_extentid
	subs	x21, x21, #1
	b.ne	.LBB7_30
.LBB7_31:
	adrp	x0, .L.str.25
	add	x0, x0, :lo12:.L.str.25
	adrp	x1, .L__func__.__mm_gpu_page_array_out
	add	x1, x1, :lo12:.L__func__.__mm_gpu_page_array_out
	bl	printk
	b	.LBB7_15
.LBB7_32:
	mov	w24, w0
	adrp	x0, .L.str.26
	add	x0, x0, :lo12:.L.str.26
	adrp	x1, .L__func__.__mem_swap_alloc_extentid
	add	x1, x1, :lo12:.L__func__.__mem_swap_alloc_extentid
	bl	printk
	b	.LBB7_31
.Lfunc_end7:
	.size	__mm_gpu_page_array_out, .Lfunc_end7-__mm_gpu_page_array_out
                                        // -- End function
	.globl	mm_gpu_page_array_in            // -- Begin function mm_gpu_page_array_in
	.p2align	2
	.type	mm_gpu_page_array_in,@function
mm_gpu_page_array_in:                   // @mm_gpu_page_array_in
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	x29, sp
	bl	__mm_gpu_page_array_in
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	hint	#31
	ret
.Lfunc_end8:
	.size	mm_gpu_page_array_in, .Lfunc_end8-mm_gpu_page_array_in
                                        // -- End function
	.p2align	2                               // -- Begin function __mm_gpu_page_array_in
	.type	__mm_gpu_page_array_in,@function
__mm_gpu_page_array_in:                 // @__mm_gpu_page_array_in
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	adrp	x21, db_swap_space+16
	add	x21, x21, :lo12:db_swap_space+16
	mov	x22, x0
	mov	x0, x21
	stp	x24, x23, [sp, #16]             // 16-byte Folded Spill
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	mov	x29, sp
	mov	x20, x2
	mov	w19, w1
	bl	mutex_lock
	mov	x0, x21
	ldrb	w23, [x21, #64]
	bl	mutex_unlock
	cbz	w23, .LBB9_16
// %bb.1:
	cbz	x22, .LBB9_17
// %bb.2:
	cbz	x20, .LBB9_17
// %bb.3:
	mov	w8, #-16385
	add	w9, w19, w8
	cmp	w9, w8
	b.ls	.LBB9_19
// %bb.4:
	mov	w24, w19
	lsl	x23, x24, #3
	mov	x0, x23
	bl	vzalloc
	cbz	x0, .LBB9_20
// %bb.5:
	adrp	x10, :got:kmap_offset
	adrp	x11, :got:memstart_addr
	mov	x9, #264157668573184
	mov	x21, x0
	mov	x8, xzr
	movk	x9, #65535, lsl #48
	ldr	x10, [x10, :got_lo12:kmap_offset]
	ldr	x11, [x11, :got_lo12:memstart_addr]
.LBB9_6:                                // =>This Inner Loop Header: Depth=1
	ldr	x12, [x11]
	ldr	x13, [x22, x8]
	ldr	x14, [x10]
	lsr	x12, x12, #6
	and	x12, x12, #0x3ffffffffffffc0
	sub	x12, x12, x14
	add	x12, x13, x12
	add	x12, x9, x12, lsl #6
	str	x12, [x21, x8]
	add	x8, x8, #8
	cmp	x23, x8
	b.ne	.LBB9_6
// %bb.7:
	mov	w0, wzr
	mov	x1, x21
	mov	x2, x20
	mov	w3, w19
	mov	w4, wzr
	bl	liblinux_pal_mem_swap_in_range
	cbnz	w0, .LBB9_21
// %bb.8:
	adrp	x8, alloc_free_ext_all_enable
	ldrb	w8, [x8, :lo12:alloc_free_ext_all_enable]
	cbnz	w8, .LBB9_15
// %bb.9:
	mov	w22, w0
	mov	x23, x20
.LBB9_10:                               // =>This Inner Loop Header: Depth=1
	ldr	w1, [x23], #4
	mov	w0, wzr
	bl	liblinux_pal_mem_swap_free_extentid
	subs	x24, x24, #1
	b.ne	.LBB9_10
// %bb.11:
	mov	w5, w19
.LBB9_12:
	adrp	x8, mem_swap_debug_enable
	ldrb	w8, [x8, :lo12:mem_swap_debug_enable]
	cbnz	w8, .LBB9_22
.LBB9_13:
	mov	x0, x21
	bl	vfree
.LBB9_14:
	mov	w0, w22
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	hint	#31
	ret
.LBB9_15:
	mov	w22, w0
	mov	w0, wzr
	mov	x1, x20
	mov	w2, w19
	bl	liblinux_pal_mem_swap_free_extentid_all
	mov	w5, #1
	b	.LBB9_12
.LBB9_16:
	adrp	x0, .L.str.21
	add	x0, x0, :lo12:.L.str.21
	b	.LBB9_18
.LBB9_17:
	adrp	x0, .L.str.22
	add	x0, x0, :lo12:.L.str.22
.LBB9_18:
	adrp	x1, .L__func__.__mm_gpu_page_array_in
	add	x1, x1, :lo12:.L__func__.__mm_gpu_page_array_in
	bl	printk
	mov	w22, #-22
	b	.LBB9_14
.LBB9_19:
	adrp	x0, .L.str.23
	add	x0, x0, :lo12:.L.str.23
	adrp	x1, .L__func__.__mm_gpu_page_array_in
	add	x1, x1, :lo12:.L__func__.__mm_gpu_page_array_in
	mov	w2, w19
	mov	w3, #16384
	bl	printk
	mov	w22, #-22
	b	.LBB9_14
.LBB9_20:
	adrp	x0, .L.str.11
	add	x0, x0, :lo12:.L.str.11
	adrp	x1, .L__func__.__mm_gpu_page_array_in
	add	x1, x1, :lo12:.L__func__.__mm_gpu_page_array_in
	mov	w2, w19
	bl	printk
	mov	w22, #-12
	b	.LBB9_14
.LBB9_21:
	mov	w22, w0
	adrp	x0, .L.str.13
	add	x0, x0, :lo12:.L.str.13
	adrp	x1, .L__func__.__mm_gpu_page_array_in
	add	x1, x1, :lo12:.L__func__.__mm_gpu_page_array_in
	bl	printk
	b	.LBB9_13
.LBB9_22:
	sub	w8, w19, #1
	ldr	w3, [x20]
	adrp	x0, .L.str.28
	add	x0, x0, :lo12:.L.str.28
	adrp	x1, .L__func__.__mm_gpu_page_array_in
	add	x1, x1, :lo12:.L__func__.__mm_gpu_page_array_in
	ldr	w4, [x20, w8, uxtw #2]
	mov	w2, w19
	mov	w6, w19
	bl	printk
	b	.LBB9_13
.Lfunc_end9:
	.size	__mm_gpu_page_array_in, .Lfunc_end9-__mm_gpu_page_array_in
                                        // -- End function
	.globl	mm_gpu_page_array_zout          // -- Begin function mm_gpu_page_array_zout
	.p2align	2
	.type	mm_gpu_page_array_zout,@function
mm_gpu_page_array_zout:                 // @mm_gpu_page_array_zout
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	x29, sp
	bl	__mm_gpu_page_array_out
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	hint	#31
	ret
.Lfunc_end10:
	.size	mm_gpu_page_array_zout, .Lfunc_end10-mm_gpu_page_array_zout
                                        // -- End function
	.globl	mm_gpu_page_array_zin           // -- Begin function mm_gpu_page_array_zin
	.p2align	2
	.type	mm_gpu_page_array_zin,@function
mm_gpu_page_array_zin:                  // @mm_gpu_page_array_zin
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	x29, sp
	bl	__mm_gpu_page_array_in
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	hint	#31
	ret
.Lfunc_end11:
	.size	mm_gpu_page_array_zin, .Lfunc_end11-mm_gpu_page_array_zin
                                        // -- End function
	.globl	mm_gpu_page_array_sc_in         // -- Begin function mm_gpu_page_array_sc_in
	.p2align	2
	.type	mm_gpu_page_array_sc_in,@function
mm_gpu_page_array_sc_in:                // @mm_gpu_page_array_sc_in
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	w1, w2
	mov	x2, x3
	mov	x29, sp
	bl	__mm_gpu_page_array_in
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	hint	#31
	ret
.Lfunc_end12:
	.size	mm_gpu_page_array_sc_in, .Lfunc_end12-mm_gpu_page_array_sc_in
                                        // -- End function
	.globl	mm_gpu_page_array_free_extid    // -- Begin function mm_gpu_page_array_free_extid
	.p2align	2
	.type	mm_gpu_page_array_free_extid,@function
mm_gpu_page_array_free_extid:           // @mm_gpu_page_array_free_extid
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	x29, sp
	bl	__mm_gpu_page_array_free_extid
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	hint	#31
	ret
.Lfunc_end13:
	.size	mm_gpu_page_array_free_extid, .Lfunc_end13-mm_gpu_page_array_free_extid
                                        // -- End function
	.p2align	2                               // -- Begin function __mm_gpu_page_array_free_extid
	.type	__mm_gpu_page_array_free_extid,@function
__mm_gpu_page_array_free_extid:         // @__mm_gpu_page_array_free_extid
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-48]!           // 16-byte Folded Spill
	stp	x22, x21, [sp, #16]             // 16-byte Folded Spill
	adrp	x21, db_swap_space+16
	add	x21, x21, :lo12:db_swap_space+16
	stp	x20, x19, [sp, #32]             // 16-byte Folded Spill
	mov	w20, w0
	mov	x0, x21
	mov	x29, sp
	mov	x19, x1
	bl	mutex_lock
	mov	x0, x21
	ldrb	w22, [x21, #64]
	bl	mutex_unlock
	cbz	w22, .LBB14_6
// %bb.1:
	cbz	x19, .LBB14_7
// %bb.2:
	mov	w8, #-16385
	add	w8, w20, w8
	cmn	w8, #4, lsl #12                 // =16384
	b.lo	.LBB14_9
// %bb.3:
	mov	w20, w20
.LBB14_4:                               // =>This Inner Loop Header: Depth=1
	ldr	w1, [x19], #4
	mov	w0, wzr
	bl	liblinux_pal_mem_swap_free_extentid
	subs	x20, x20, #1
	b.ne	.LBB14_4
.LBB14_5:
	ldp	x20, x19, [sp, #32]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #48             // 16-byte Folded Reload
	hint	#31
	ret
.LBB14_6:
	adrp	x0, .L.str.21
	add	x0, x0, :lo12:.L.str.21
	b	.LBB14_8
.LBB14_7:
	adrp	x0, .L.str.22
	add	x0, x0, :lo12:.L.str.22
.LBB14_8:
	adrp	x1, .L__func__.__mm_gpu_page_array_free_extid
	add	x1, x1, :lo12:.L__func__.__mm_gpu_page_array_free_extid
	bl	printk
	b	.LBB14_5
.LBB14_9:
	adrp	x0, .L.str.23
	add	x0, x0, :lo12:.L.str.23
	adrp	x1, .L__func__.__mm_gpu_page_array_free_extid
	add	x1, x1, :lo12:.L__func__.__mm_gpu_page_array_free_extid
	mov	w2, w20
	mov	w3, #16384
	bl	printk
	b	.LBB14_5
.Lfunc_end14:
	.size	__mm_gpu_page_array_free_extid, .Lfunc_end14-__mm_gpu_page_array_free_extid
                                        // -- End function
	.globl	mm_gpu_page_array_free_zswap_extid // -- Begin function mm_gpu_page_array_free_zswap_extid
	.p2align	2
	.type	mm_gpu_page_array_free_zswap_extid,@function
mm_gpu_page_array_free_zswap_extid:     // @mm_gpu_page_array_free_zswap_extid
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	x29, sp
	bl	__mm_gpu_page_array_free_extid
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	hint	#31
	ret
.Lfunc_end15:
	.size	mm_gpu_page_array_free_zswap_extid, .Lfunc_end15-mm_gpu_page_array_free_zswap_extid
                                        // -- End function
	.globl	__mm_gpu_page_swap_space_init   // -- Begin function __mm_gpu_page_swap_space_init
	.p2align	2
	.type	__mm_gpu_page_swap_space_init,@function
__mm_gpu_page_swap_space_init:          // @__mm_gpu_page_swap_space_init
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	x2, x0
	mov	x8, #4294967297
	cmp	x0, x8
	mov	x29, sp
	b.hs	.LBB16_3
// %bb.1:
	tst	w1, #0x1
	mov	w8, #2
	csel	w0, w8, wzr, ne
	mov	x1, x2
	bl	mm_page_swap_space_init
.LBB16_2:
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	hint	#31
	ret
.LBB16_3:
	adrp	x0, .L.str
	add	x0, x0, :lo12:.L.str
	adrp	x1, .L__func__.__mm_gpu_page_swap_space_init
	add	x1, x1, :lo12:.L__func__.__mm_gpu_page_swap_space_init
	mov	x3, #4294967296
	bl	printk
	mov	w0, #-22
	b	.LBB16_2
.Lfunc_end16:
	.size	__mm_gpu_page_swap_space_init, .Lfunc_end16-__mm_gpu_page_swap_space_init
                                        // -- End function
	.p2align	2                               // -- Begin function mm_page_swap_space_init
	.type	mm_page_swap_space_init,@function
mm_page_swap_space_init:                // @mm_page_swap_space_init
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	mov	w8, #88
	adrp	x9, db_swap_space
	add	x9, x9, :lo12:db_swap_space
	stp	x24, x23, [sp, #16]             // 16-byte Folded Spill
	nop
	umaddl	x23, w0, w8, x9
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	mov	w20, w0
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	add	x19, x23, #16
	mov	x29, sp
	mov	x0, x19
	mov	x21, x1
	bl	mutex_lock
	ldrb	w8, [x23, #80]
	cbnz	x21, .LBB17_3
// %bb.1:
	cbnz	w8, .LBB17_4
// %bb.2:
	adrp	x0, .L.str.31
	add	x0, x0, :lo12:.L.str.31
	b	.LBB17_7
.LBB17_3:
	cbnz	w8, .LBB17_6
.LBB17_4:
	mov	w0, w20
	mov	x1, x21
	mov	w2, #4096
	mov	w24, #4096
	bl	liblinux_pal_mem_swap_space_init
	mov	w22, w0
	cbnz	w0, .LBB17_9
// %bb.5:
	cmp	x21, #0
	mov	x0, x19
	cset	w8, ne
	str	x21, [x23]
	str	w24, [x23, #8]
	strb	w8, [x23, #80]
	bl	mutex_unlock
	adrp	x0, .L.str.33
	add	x0, x0, :lo12:.L.str.33
	adrp	x1, .L__func__.mm_page_swap_space_init
	add	x1, x1, :lo12:.L__func__.mm_page_swap_space_init
	mov	w2, w20
	mov	x3, x21
	mov	w4, #4096
	bl	printk
	b	.LBB17_8
.LBB17_6:
	adrp	x0, .L.str.30
	add	x0, x0, :lo12:.L.str.30
.LBB17_7:
	adrp	x1, .L__func__.mm_page_swap_space_init
	add	x1, x1, :lo12:.L__func__.mm_page_swap_space_init
	mov	w2, w20
	bl	printk
	mov	x0, x19
	bl	mutex_unlock
	mov	w22, wzr
.LBB17_8:
	mov	w0, w22
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	hint	#31
	ret
.LBB17_9:
	adrp	x0, .L.str.32
	add	x0, x0, :lo12:.L.str.32
	adrp	x1, .L__func__.mm_page_swap_space_init
	add	x1, x1, :lo12:.L__func__.mm_page_swap_space_init
	mov	w2, w20
	mov	x3, x21
	bl	printk
	mov	x0, x19
	bl	mutex_unlock
	b	.LBB17_8
.Lfunc_end17:
	.size	mm_page_swap_space_init, .Lfunc_end17-mm_page_swap_space_init
                                        // -- End function
	.globl	mm_gpu_page_swap_space_init     // -- Begin function mm_gpu_page_swap_space_init
	.p2align	2
	.type	mm_gpu_page_swap_space_init,@function
mm_gpu_page_swap_space_init:            // @mm_gpu_page_swap_space_init
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	x2, x0
	mov	x8, #4294967297
	cmp	x0, x8
	mov	x29, sp
	b.hs	.LBB18_3
// %bb.1:
	mov	w0, wzr
	mov	x1, x2
	bl	mm_page_swap_space_init
.LBB18_2:
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	hint	#31
	ret
.LBB18_3:
	adrp	x0, .L.str
	add	x0, x0, :lo12:.L.str
	adrp	x1, .L__func__.__mm_gpu_page_swap_space_init
	add	x1, x1, :lo12:.L__func__.__mm_gpu_page_swap_space_init
	mov	x3, #4294967296
	bl	printk
	mov	w0, #-22
	b	.LBB18_2
.Lfunc_end18:
	.size	mm_gpu_page_swap_space_init, .Lfunc_end18-mm_gpu_page_swap_space_init
                                        // -- End function
	.globl	mm_gpu_page_zswap_space_init    // -- Begin function mm_gpu_page_zswap_space_init
	.p2align	2
	.type	mm_gpu_page_zswap_space_init,@function
mm_gpu_page_zswap_space_init:           // @mm_gpu_page_zswap_space_init
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	x2, x0
	mov	x8, #4294967297
	cmp	x0, x8
	mov	x29, sp
	b.hs	.LBB19_3
// %bb.1:
	mov	w0, wzr
	mov	x1, x2
	bl	mm_page_swap_space_init
.LBB19_2:
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	hint	#31
	ret
.LBB19_3:
	adrp	x0, .L.str
	add	x0, x0, :lo12:.L.str
	adrp	x1, .L__func__.__mm_gpu_page_swap_space_init
	add	x1, x1, :lo12:.L__func__.__mm_gpu_page_swap_space_init
	mov	x3, #4294967296
	bl	printk
	mov	w0, #-22
	b	.LBB19_2
.Lfunc_end19:
	.size	mm_gpu_page_zswap_space_init, .Lfunc_end19-mm_gpu_page_zswap_space_init
                                        // -- End function
	.globl	dmabuf_page_swap_alloc_extid    // -- Begin function dmabuf_page_swap_alloc_extid
	.p2align	2
	.type	dmabuf_page_swap_alloc_extid,@function
dmabuf_page_swap_alloc_extid:           // @dmabuf_page_swap_alloc_extid
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	adrp	x19, db_swap_space+104
	add	x19, x19, :lo12:db_swap_space+104
	mov	x20, x0
	mov	x0, x19
	stp	x24, x23, [sp, #16]             // 16-byte Folded Spill
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	mov	x29, sp
	bl	mutex_lock
	mov	x0, x19
	ldrb	w21, [x19, #64]
	bl	mutex_unlock
	cbz	w21, .LBB20_15
// %bb.1:
	ldr	x0, [x20, #152]
	bl	buffer_extid_table_get
	cbz	x0, .LBB20_16
// %bb.2:
	mov	x19, x0
	ldr	x0, [x20, #152]
	bl	buffer_extid_num_get
	cbz	w0, .LBB20_17
// %bb.3:
	mov	w20, w0
	adrp	x0, .L.str.5
	add	x0, x0, :lo12:.L.str.5
	adrp	x1, .L__func__.dmabuf_page_swap_alloc_extid
	add	x1, x1, :lo12:.L__func__.dmabuf_page_swap_alloc_extid
	mov	w2, w20
	bl	dmabuf_systrace_begin
	adrp	x0, db_swap_space+136
	add	x0, x0, :lo12:db_swap_space+136
	bl	mutex_lock
	adrp	x24, alloc_free_ext_all_enable
	ldrb	w8, [x24, :lo12:alloc_free_ext_all_enable]
	cbnz	w8, .LBB20_9
// %bb.4:
	cmp	w20, #1
	b.lt	.LBB20_11
// %bb.5:
	mov	x22, xzr
	mov	x23, x19
.LBB20_6:                               // =>This Inner Loop Header: Depth=1
	mov	w0, #1
	mov	x1, x23
	bl	liblinux_pal_mem_swap_alloc_extentid
	cbnz	w0, .LBB20_20
// %bb.7:                               //   in Loop: Header=BB20_6 Depth=1
	add	x22, x22, #1
	add	x23, x23, #4
	cmp	x20, x22
	b.ne	.LBB20_6
// %bb.8:
	mov	w22, w20
	b	.LBB20_12
.LBB20_9:
	mov	w0, #1
	mov	x1, x19
	mov	w2, w20
	mov	w22, #1
	bl	liblinux_pal_mem_swap_alloc_extentid_all
	cbz	w0, .LBB20_12
// %bb.10:
	mov	w21, w0
	adrp	x0, .L.str.7
	add	x0, x0, :lo12:.L.str.7
	adrp	x1, .L__func__.dmabuf_page_swap_alloc_extid
	add	x1, x1, :lo12:.L__func__.dmabuf_page_swap_alloc_extid
	bl	printk
	adrp	x0, db_swap_space+136
	add	x0, x0, :lo12:db_swap_space+136
	bl	mutex_unlock
	b	.LBB20_24
.LBB20_11:
	mov	w22, wzr
.LBB20_12:
	adrp	x8, mem_swap_debug_enable
	ldrb	w8, [x8, :lo12:mem_swap_debug_enable]
	cbnz	w8, .LBB20_19
.LBB20_13:
	adrp	x0, db_swap_space+136
	add	x0, x0, :lo12:db_swap_space+136
	bl	mutex_unlock
	bl	dmabuf_systrace_end
	mov	w21, wzr
.LBB20_14:
	mov	w0, w21
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	hint	#31
	ret
.LBB20_15:
	adrp	x0, .L.str.2
	add	x0, x0, :lo12:.L.str.2
	b	.LBB20_18
.LBB20_16:
	adrp	x0, .L.str.3
	add	x0, x0, :lo12:.L.str.3
	b	.LBB20_18
.LBB20_17:
	adrp	x0, .L.str.4
	add	x0, x0, :lo12:.L.str.4
.LBB20_18:
	adrp	x1, .L__func__.dmabuf_page_swap_alloc_extid
	add	x1, x1, :lo12:.L__func__.dmabuf_page_swap_alloc_extid
	bl	printk
	mov	w21, #-22
	b	.LBB20_14
.LBB20_19:
	sub	w8, w20, #1
	ldr	w3, [x19]
	adrp	x0, .L.str.8
	add	x0, x0, :lo12:.L.str.8
	adrp	x1, .L__func__.dmabuf_page_swap_alloc_extid
	add	x1, x1, :lo12:.L__func__.dmabuf_page_swap_alloc_extid
	ldr	w4, [x19, w8, sxtw #2]
	mov	w2, w20
	mov	w5, w22
	bl	printk
	b	.LBB20_13
.LBB20_20:
	mov	w21, w0
	adrp	x0, .L.str.6
	add	x0, x0, :lo12:.L.str.6
	adrp	x1, .L__func__.dmabuf_page_swap_alloc_extid
	add	x1, x1, :lo12:.L__func__.dmabuf_page_swap_alloc_extid
	mov	w2, w22
	mov	w3, w20
	bl	printk
	adrp	x0, db_swap_space+136
	add	x0, x0, :lo12:db_swap_space+136
	bl	mutex_unlock
	ldrb	w8, [x24, :lo12:alloc_free_ext_all_enable]
	cbnz	w8, .LBB20_24
// %bb.21:
	cbz	w22, .LBB20_24
// %bb.22:
	mov	x20, xzr
	mov	w23, #-1
.LBB20_23:                              // =>This Inner Loop Header: Depth=1
	lsl	x24, x20, #2
	mov	w0, #1
	ldr	w1, [x19, x24]
	bl	liblinux_pal_mem_swap_free_extentid
	add	x20, x20, #1
	str	w23, [x19, x24]
	cmp	x22, x20
	b.ne	.LBB20_23
.LBB20_24:
	bl	dmabuf_systrace_end
	b	.LBB20_14
.Lfunc_end20:
	.size	dmabuf_page_swap_alloc_extid, .Lfunc_end20-dmabuf_page_swap_alloc_extid
                                        // -- End function
	.globl	dmabuf_page_swap_out            // -- Begin function dmabuf_page_swap_out
	.p2align	2
	.type	dmabuf_page_swap_out,@function
dmabuf_page_swap_out:                   // @dmabuf_page_swap_out
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-96]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #80]             // 16-byte Folded Spill
	adrp	x19, db_swap_space+104
	add	x19, x19, :lo12:db_swap_space+104
	stp	x22, x21, [sp, #64]             // 16-byte Folded Spill
	mov	x21, x0
	mov	x0, x19
	str	x27, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	stp	x26, x25, [sp, #32]             // 16-byte Folded Spill
	stp	x24, x23, [sp, #48]             // 16-byte Folded Spill
	bl	mutex_lock
	mov	x0, x19
	ldrb	w20, [x19, #64]
	bl	mutex_unlock
	cbz	w20, .LBB21_22
// %bb.1:
	ldr	x0, [x21, #152]
	bl	buffer_extid_table_get
	cbz	x0, .LBB21_23
// %bb.2:
	mov	x19, x0
	ldr	x0, [x21, #152]
	bl	buffer_extid_num_get
	cbz	w0, .LBB21_24
// %bb.3:
	mov	w20, w0
	adrp	x0, .L.str.9
	add	x0, x0, :lo12:.L.str.9
	adrp	x1, .L__func__.dmabuf_page_swap_out
	add	x1, x1, :lo12:.L__func__.dmabuf_page_swap_out
	mov	w2, w20
	bl	dmabuf_systrace_begin
	ldr	x0, [x21, #152]
	bl	buffer_sgtable_get
	cbz	x0, .LBB21_26
// %bb.4:
	mov	x22, x0
	sbfiz	x0, x20, #3, #32
	bl	vzalloc
	cbz	x0, .LBB21_27
// %bb.5:
	mov	x21, x0
	ldr	w8, [x22, #8]
	cbnz	w8, .LBB21_10
.LBB21_6:
	mov	w0, #1
	mov	x1, x21
	mov	x2, x19
	mov	w3, w20
	mov	w4, wzr
	bl	liblinux_pal_mem_swap_out_range
	mov	w19, w0
	cbnz	w0, .LBB21_28
.LBB21_7:
	mov	x0, x21
	bl	vfree
.LBB21_8:
	bl	dmabuf_systrace_end
.LBB21_9:
	mov	w0, w19
	ldr	x27, [sp, #16]                  // 8-byte Folded Reload
	ldp	x20, x19, [sp, #80]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #64]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #48]             // 16-byte Folded Reload
	ldp	x26, x25, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #96             // 16-byte Folded Reload
	hint	#31
	ret
.LBB21_10:
	adrp	x24, :got:kmap_offset
	adrp	x25, :got:memstart_addr
	mov	x26, #264157668573184
	mov	w23, wzr
	mov	w27, wzr
	movk	x26, #65535, lsl #48
	ldr	x24, [x24, :got_lo12:kmap_offset]
	ldr	x25, [x25, :got_lo12:memstart_addr]
	ldr	x0, [x22]
	b	.LBB21_13
.LBB21_11:                              //   in Loop: Header=BB21_13 Depth=1
	mov	w27, w8
.LBB21_12:                              //   in Loop: Header=BB21_13 Depth=1
	add	w23, w23, #1
	bl	sg_next
	ldr	w8, [x22, #8]
	cmp	w23, w8
	b.hs	.LBB21_6
.LBB21_13:                              // =>This Loop Header: Depth=1
                                        //     Child Loop BB21_20 Depth 2
                                        //     Child Loop BB21_16 Depth 2
	ldr	w8, [x0, #12]
	cmp	w8, #1, lsl #12                 // =4096
	b.lo	.LBB21_12
// %bb.14:                              //   in Loop: Header=BB21_13 Depth=1
	ldr	x9, [x25]
	ldr	x10, [x0]
	ldr	x11, [x24]
	lsr	x9, x9, #6
	ldr	w13, [x0, #8]
	and	x9, x9, #0x3ffffffffffffc0
	and	x10, x10, #0x3fffffffffffffc
	sub	x9, x9, x11
	lsr	w11, w8, #12
	add	x9, x10, x9
	add	w8, w27, w11
	subs	w10, w11, #1
	add	x14, x26, x9, lsl #6
	add	x9, x14, x13
	b.ne	.LBB21_17
// %bb.15:                              //   in Loop: Header=BB21_13 Depth=1
	mov	w10, w27
.LBB21_16:                              //   Parent Loop BB21_13 Depth=1
                                        // =>  This Inner Loop Header: Depth=2
	str	x9, [x21, w10, sxtw #3]
	add	x9, x9, #1, lsl #12             // =4096
	add	w10, w10, #1
	cmp	w8, w10
	b.ne	.LBB21_16
	b	.LBB21_11
.LBB21_17:                              //   in Loop: Header=BB21_13 Depth=1
	add	w11, w11, w27
	sub	w11, w11, #1
	cmp	w11, w27
	b.ge	.LBB21_19
// %bb.18:                              //   in Loop: Header=BB21_13 Depth=1
	mov	w10, w27
	b	.LBB21_16
.LBB21_19:                              //   in Loop: Header=BB21_13 Depth=1
	add	x11, x10, #1
	add	x13, x14, x13
	and	x12, x11, #0x1fffffffe
	add	w10, w27, w12
	mov	x14, x12
	add	x9, x9, x12, lsl #12
.LBB21_20:                              //   Parent Loop BB21_13 Depth=1
                                        // =>  This Inner Loop Header: Depth=2
	add	w15, w27, #1
	add	x16, x13, #1, lsl #12           // =4096
	str	x13, [x21, w27, sxtw #3]
	add	x13, x13, #2, lsl #12           // =8192
	subs	x14, x14, #2
	add	w27, w27, #2
	str	x16, [x21, w15, sxtw #3]
	b.ne	.LBB21_20
// %bb.21:                              //   in Loop: Header=BB21_13 Depth=1
	cmp	x11, x12
	b.ne	.LBB21_16
	b	.LBB21_11
.LBB21_22:
	adrp	x0, .L.str.2
	add	x0, x0, :lo12:.L.str.2
	b	.LBB21_25
.LBB21_23:
	adrp	x0, .L.str.3
	add	x0, x0, :lo12:.L.str.3
	b	.LBB21_25
.LBB21_24:
	adrp	x0, .L.str.4
	add	x0, x0, :lo12:.L.str.4
.LBB21_25:
	adrp	x1, .L__func__.dmabuf_page_swap_out
	add	x1, x1, :lo12:.L__func__.dmabuf_page_swap_out
	bl	printk
	mov	w19, #-22
	b	.LBB21_9
.LBB21_26:
	adrp	x0, .L.str.10
	add	x0, x0, :lo12:.L.str.10
	adrp	x1, .L__func__.dmabuf_page_swap_out
	add	x1, x1, :lo12:.L__func__.dmabuf_page_swap_out
	bl	printk
	mov	w19, #-22
	b	.LBB21_8
.LBB21_27:
	adrp	x0, .L.str.11
	add	x0, x0, :lo12:.L.str.11
	adrp	x1, .L__func__.dmabuf_page_swap_out
	add	x1, x1, :lo12:.L__func__.dmabuf_page_swap_out
	mov	w2, w20
	bl	printk
	mov	w19, #-12
	b	.LBB21_8
.LBB21_28:
	adrp	x0, .L.str.12
	add	x0, x0, :lo12:.L.str.12
	adrp	x1, .L__func__.dmabuf_page_swap_out
	add	x1, x1, :lo12:.L__func__.dmabuf_page_swap_out
	bl	printk
	b	.LBB21_7
.Lfunc_end21:
	.size	dmabuf_page_swap_out, .Lfunc_end21-dmabuf_page_swap_out
                                        // -- End function
	.globl	dmabuf_page_swap_in             // -- Begin function dmabuf_page_swap_in
	.p2align	2
	.type	dmabuf_page_swap_in,@function
dmabuf_page_swap_in:                    // @dmabuf_page_swap_in
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-96]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #80]             // 16-byte Folded Spill
	adrp	x19, db_swap_space+104
	add	x19, x19, :lo12:db_swap_space+104
	stp	x22, x21, [sp, #64]             // 16-byte Folded Spill
	mov	x21, x0
	mov	x0, x19
	str	x27, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	stp	x26, x25, [sp, #32]             // 16-byte Folded Spill
	stp	x24, x23, [sp, #48]             // 16-byte Folded Spill
	bl	mutex_lock
	mov	x0, x19
	ldrb	w20, [x19, #64]
	bl	mutex_unlock
	cbz	w20, .LBB22_22
// %bb.1:
	ldr	x0, [x21, #152]
	bl	buffer_extid_table_get
	cbz	x0, .LBB22_23
// %bb.2:
	mov	x19, x0
	ldr	x0, [x21, #152]
	bl	buffer_extid_num_get
	cbz	w0, .LBB22_24
// %bb.3:
	mov	w20, w0
	adrp	x0, .L.str.9
	add	x0, x0, :lo12:.L.str.9
	adrp	x1, .L__func__.dmabuf_page_swap_in
	add	x1, x1, :lo12:.L__func__.dmabuf_page_swap_in
	mov	w2, w20
	bl	dmabuf_systrace_begin
	ldr	x0, [x21, #152]
	bl	buffer_sgtable_get
	cbz	x0, .LBB22_26
// %bb.4:
	mov	x22, x0
	sbfiz	x0, x20, #3, #32
	bl	vzalloc
	cbz	x0, .LBB22_27
// %bb.5:
	mov	x21, x0
	ldr	w8, [x22, #8]
	cbnz	w8, .LBB22_10
.LBB22_6:
	mov	w0, #1
	mov	x1, x21
	mov	x2, x19
	mov	w3, w20
	mov	w4, wzr
	bl	liblinux_pal_mem_swap_in_range
	mov	w19, w0
	cbnz	w0, .LBB22_28
.LBB22_7:
	mov	x0, x21
	bl	vfree
.LBB22_8:
	bl	dmabuf_systrace_end
.LBB22_9:
	mov	w0, w19
	ldr	x27, [sp, #16]                  // 8-byte Folded Reload
	ldp	x20, x19, [sp, #80]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #64]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #48]             // 16-byte Folded Reload
	ldp	x26, x25, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #96             // 16-byte Folded Reload
	hint	#31
	ret
.LBB22_10:
	adrp	x24, :got:kmap_offset
	adrp	x25, :got:memstart_addr
	mov	x26, #264157668573184
	mov	w23, wzr
	mov	w27, wzr
	movk	x26, #65535, lsl #48
	ldr	x24, [x24, :got_lo12:kmap_offset]
	ldr	x25, [x25, :got_lo12:memstart_addr]
	ldr	x0, [x22]
	b	.LBB22_13
.LBB22_11:                              //   in Loop: Header=BB22_13 Depth=1
	mov	w27, w8
.LBB22_12:                              //   in Loop: Header=BB22_13 Depth=1
	add	w23, w23, #1
	bl	sg_next
	ldr	w8, [x22, #8]
	cmp	w23, w8
	b.hs	.LBB22_6
.LBB22_13:                              // =>This Loop Header: Depth=1
                                        //     Child Loop BB22_20 Depth 2
                                        //     Child Loop BB22_16 Depth 2
	ldr	w8, [x0, #12]
	cmp	w8, #1, lsl #12                 // =4096
	b.lo	.LBB22_12
// %bb.14:                              //   in Loop: Header=BB22_13 Depth=1
	ldr	x9, [x25]
	ldr	x10, [x0]
	ldr	x11, [x24]
	lsr	x9, x9, #6
	ldr	w13, [x0, #8]
	and	x9, x9, #0x3ffffffffffffc0
	and	x10, x10, #0x3fffffffffffffc
	sub	x9, x9, x11
	lsr	w11, w8, #12
	add	x9, x10, x9
	add	w8, w27, w11
	subs	w10, w11, #1
	add	x14, x26, x9, lsl #6
	add	x9, x14, x13
	b.ne	.LBB22_17
// %bb.15:                              //   in Loop: Header=BB22_13 Depth=1
	mov	w10, w27
.LBB22_16:                              //   Parent Loop BB22_13 Depth=1
                                        // =>  This Inner Loop Header: Depth=2
	str	x9, [x21, w10, sxtw #3]
	add	x9, x9, #1, lsl #12             // =4096
	add	w10, w10, #1
	cmp	w8, w10
	b.ne	.LBB22_16
	b	.LBB22_11
.LBB22_17:                              //   in Loop: Header=BB22_13 Depth=1
	add	w11, w11, w27
	sub	w11, w11, #1
	cmp	w11, w27
	b.ge	.LBB22_19
// %bb.18:                              //   in Loop: Header=BB22_13 Depth=1
	mov	w10, w27
	b	.LBB22_16
.LBB22_19:                              //   in Loop: Header=BB22_13 Depth=1
	add	x11, x10, #1
	add	x13, x14, x13
	and	x12, x11, #0x1fffffffe
	add	w10, w27, w12
	mov	x14, x12
	add	x9, x9, x12, lsl #12
.LBB22_20:                              //   Parent Loop BB22_13 Depth=1
                                        // =>  This Inner Loop Header: Depth=2
	add	w15, w27, #1
	add	x16, x13, #1, lsl #12           // =4096
	str	x13, [x21, w27, sxtw #3]
	add	x13, x13, #2, lsl #12           // =8192
	subs	x14, x14, #2
	add	w27, w27, #2
	str	x16, [x21, w15, sxtw #3]
	b.ne	.LBB22_20
// %bb.21:                              //   in Loop: Header=BB22_13 Depth=1
	cmp	x11, x12
	b.ne	.LBB22_16
	b	.LBB22_11
.LBB22_22:
	adrp	x0, .L.str.2
	add	x0, x0, :lo12:.L.str.2
	b	.LBB22_25
.LBB22_23:
	adrp	x0, .L.str.3
	add	x0, x0, :lo12:.L.str.3
	b	.LBB22_25
.LBB22_24:
	adrp	x0, .L.str.4
	add	x0, x0, :lo12:.L.str.4
.LBB22_25:
	adrp	x1, .L__func__.dmabuf_page_swap_in
	add	x1, x1, :lo12:.L__func__.dmabuf_page_swap_in
	bl	printk
	mov	w19, #-22
	b	.LBB22_9
.LBB22_26:
	adrp	x0, .L.str.10
	add	x0, x0, :lo12:.L.str.10
	adrp	x1, .L__func__.dmabuf_page_swap_in
	add	x1, x1, :lo12:.L__func__.dmabuf_page_swap_in
	bl	printk
	mov	w19, #-22
	b	.LBB22_8
.LBB22_27:
	adrp	x0, .L.str.11
	add	x0, x0, :lo12:.L.str.11
	adrp	x1, .L__func__.dmabuf_page_swap_in
	add	x1, x1, :lo12:.L__func__.dmabuf_page_swap_in
	mov	w2, w20
	bl	printk
	mov	w19, #-12
	b	.LBB22_8
.LBB22_28:
	adrp	x0, .L.str.13
	add	x0, x0, :lo12:.L.str.13
	adrp	x1, .L__func__.dmabuf_page_swap_in
	add	x1, x1, :lo12:.L__func__.dmabuf_page_swap_in
	bl	printk
	b	.LBB22_7
.Lfunc_end22:
	.size	dmabuf_page_swap_in, .Lfunc_end22-dmabuf_page_swap_in
                                        // -- End function
	.globl	dmabuf_page_swap_get_pa_array   // -- Begin function dmabuf_page_swap_get_pa_array
	.p2align	2
	.type	dmabuf_page_swap_get_pa_array,@function
dmabuf_page_swap_get_pa_array:          // @dmabuf_page_swap_get_pa_array
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-96]!           // 16-byte Folded Spill
	stp	x22, x21, [sp, #64]             // 16-byte Folded Spill
	adrp	x22, .L.str.14
	add	x22, x22, :lo12:.L.str.14
	stp	x28, x27, [sp, #16]             // 16-byte Folded Spill
	stp	x26, x25, [sp, #32]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x24, x23, [sp, #48]             // 16-byte Folded Spill
	stp	x20, x19, [sp, #80]             // 16-byte Folded Spill
	cbz	x0, .LBB23_17
// %bb.1:
	cbz	x1, .LBB23_17
// %bb.2:
	cmp	w2, #1
	b.lt	.LBB23_17
// %bb.3:
	ldr	w8, [x0, #8]
	cbnz	w8, .LBB23_6
.LBB23_4:
	mov	w0, wzr
.LBB23_5:
	ldp	x20, x19, [sp, #80]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #64]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #48]             // 16-byte Folded Reload
	ldp	x26, x25, [sp, #32]             // 16-byte Folded Reload
	ldp	x28, x27, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #96             // 16-byte Folded Reload
	hint	#31
	ret
.LBB23_6:
	adrp	x25, :got:kmap_offset
	adrp	x26, :got:memstart_addr
	mov	x27, #264157668573184
	mov	w19, w2
	mov	x20, x0
	mov	x21, x1
	mov	w23, wzr
	mov	w28, wzr
	ldr	x0, [x0]
	add	x24, x1, #8
	ldr	x25, [x25, :got_lo12:kmap_offset]
	movk	x27, #65535, lsl #48
	ldr	x26, [x26, :got_lo12:memstart_addr]
	adrp	x22, .L.str.15
	add	x22, x22, :lo12:.L.str.15
	b	.LBB23_8
.LBB23_7:                               //   in Loop: Header=BB23_8 Depth=1
	add	w23, w23, #1
	bl	sg_next
	ldr	w8, [x20, #8]
	cmp	w23, w8
	b.hs	.LBB23_4
.LBB23_8:                               // =>This Loop Header: Depth=1
                                        //     Child Loop BB23_12 Depth 2
                                        //     Child Loop BB23_14 Depth 2
	ldr	w8, [x0, #12]
	cmp	w8, #1, lsl #12                 // =4096
	b.lo	.LBB23_7
// %bb.9:                               //   in Loop: Header=BB23_8 Depth=1
	ldr	x10, [x26]
	lsr	w9, w8, #12
	ldr	x11, [x0]
	cmp	w28, w19
	ldr	x12, [x25]
	sxtw	x14, w28
	lsr	x8, x10, #6
	ldr	w10, [x0, #8]
	and	x8, x8, #0x3ffffffffffffc0
	and	x11, x11, #0x3fffffffffffffc
	sub	x8, x8, x12
	sub	w12, w9, #1
	add	x8, x11, x8
	csel	w11, w28, w19, gt
	sub	w15, w11, w28
	add	x8, x27, x8, lsl #6
	cmp	w15, w12
	add	x13, x8, x10
	csel	w8, w15, w12, lo
	cmp	w8, #2
	b.hs	.LBB23_11
// %bb.10:                              //   in Loop: Header=BB23_8 Depth=1
	mov	w12, wzr
	mov	x8, x14
	mov	x10, x13
	b	.LBB23_13
.LBB23_11:                              //   in Loop: Header=BB23_8 Depth=1
	add	x8, x8, #1
	mov	w12, #2
	ands	x10, x8, #0x1
	csel	x10, x12, x10, eq
	sub	x12, x8, x10
	add	x8, x12, x14
	add	x14, x24, x14, lsl #3
	add	x10, x13, x12, lsl #12
	mov	x15, x12
.LBB23_12:                              //   Parent Loop BB23_8 Depth=1
                                        // =>  This Inner Loop Header: Depth=2
	add	x16, x13, #1, lsl #12           // =4096
	subs	x15, x15, #2
	stp	x13, x16, [x14, #-8]
	add	x13, x13, #2, lsl #12           // =8192
	add	x14, x14, #16
	b.ne	.LBB23_12
.LBB23_13:                              //   in Loop: Header=BB23_8 Depth=1
	sub	w11, w11, w12
	sub	w9, w9, w12
	sub	w11, w11, w28
.LBB23_14:                              //   Parent Loop BB23_8 Depth=1
                                        // =>  This Inner Loop Header: Depth=2
	cbz	w11, .LBB23_17
// %bb.15:                              //   in Loop: Header=BB23_14 Depth=2
	str	x10, [x21, x8, lsl #3]
	add	x10, x10, #1, lsl #12           // =4096
	add	x8, x8, #1
	sub	w11, w11, #1
	subs	w9, w9, #1
	b.ne	.LBB23_14
// %bb.16:                              //   in Loop: Header=BB23_8 Depth=1
	mov	w28, w8
	b	.LBB23_7
.LBB23_17:
	adrp	x1, .L__func__.dmabuf_page_swap_get_pa_array
	add	x1, x1, :lo12:.L__func__.dmabuf_page_swap_get_pa_array
	mov	x0, x22
	bl	printk
	mov	w0, #-22
	b	.LBB23_5
.Lfunc_end23:
	.size	dmabuf_page_swap_get_pa_array, .Lfunc_end23-dmabuf_page_swap_get_pa_array
                                        // -- End function
	.globl	dmabuf_page_swap_get_para       // -- Begin function dmabuf_page_swap_get_para
	.p2align	2
	.type	dmabuf_page_swap_get_para,@function
dmabuf_page_swap_get_para:              // @dmabuf_page_swap_get_para
// %bb.0:
	hint	#27
	sub	sp, sp, #112
	stp	x22, x21, [sp, #80]             // 16-byte Folded Spill
	adrp	x22, db_swap_space+104
	add	x22, x22, :lo12:db_swap_space+104
	mov	x21, x0
	mov	x0, x22
	stp	x29, x30, [sp, #16]             // 16-byte Folded Spill
	stp	x28, x27, [sp, #32]             // 16-byte Folded Spill
	add	x29, sp, #16
	stp	x26, x25, [sp, #48]             // 16-byte Folded Spill
	stp	x24, x23, [sp, #64]             // 16-byte Folded Spill
	mov	x23, x2
	stp	x20, x19, [sp, #96]             // 16-byte Folded Spill
	mov	x19, x1
	bl	mutex_lock
	mov	x0, x22
	ldrb	w20, [x22, #64]
	bl	mutex_unlock
	cbz	w20, .LBB24_22
// %bb.1:
	ldr	x0, [x21, #152]
	bl	buffer_extid_table_get
	cbz	x0, .LBB24_23
// %bb.2:
	mov	x20, x0
	ldr	x0, [x21, #152]
	bl	buffer_extid_num_get
	cbz	w0, .LBB24_24
// %bb.3:
	mov	w22, w0
	ldr	x0, [x21, #152]
	bl	buffer_sgtable_get
	cbz	x0, .LBB24_25
// %bb.4:
	mov	x25, x0
	sbfiz	x0, x22, #3, #32
	bl	vzalloc
	cbz	x0, .LBB24_27
// %bb.5:
	mov	x24, x0
	cmp	w22, #1
	b.lt	.LBB24_28
// %bb.6:
	ldr	w8, [x25, #8]
	stp	x20, x23, [sp]                  // 16-byte Folded Spill
	cbnz	w8, .LBB24_9
.LBB24_7:
	ldr	x8, [x19, #32]
	mov	w10, #40
	ldrsw	x9, [x19, #4]
	mov	w0, wzr
	madd	x8, x9, x10, x8
	ldr	x9, [sp, #8]                    // 8-byte Folded Reload
	stp	x9, x21, [x8]
	ldr	x9, [sp]                        // 8-byte Folded Reload
	stp	w22, wzr, [x8, #16]
	stp	x9, x24, [x8, #24]
	ldp	w9, w8, [x19, #4]
	add	w8, w8, w22
	add	w9, w9, #1
	stp	w9, w8, [x19, #4]
.LBB24_8:
	ldp	x20, x19, [sp, #96]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #80]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #64]             // 16-byte Folded Reload
	ldp	x26, x25, [sp, #48]             // 16-byte Folded Reload
	ldp	x28, x27, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp, #16]             // 16-byte Folded Reload
	add	sp, sp, #112
	hint	#31
	ret
.LBB24_9:
	adrp	x20, :got:memstart_addr
	mov	x23, #264157668573184
	mov	w27, wzr
	mov	w26, wzr
	ldr	x0, [x25]
	add	x28, x24, #8
	ldr	x20, [x20, :got_lo12:memstart_addr]
	movk	x23, #65535, lsl #48
	b	.LBB24_11
.LBB24_10:                              //   in Loop: Header=BB24_11 Depth=1
	add	w27, w27, #1
	bl	sg_next
	ldr	w8, [x25, #8]
	cmp	w27, w8
	b.hs	.LBB24_7
.LBB24_11:                              // =>This Loop Header: Depth=1
                                        //     Child Loop BB24_15 Depth 2
                                        //     Child Loop BB24_17 Depth 2
	ldr	w8, [x0, #12]
	cmp	w8, #1, lsl #12                 // =4096
	b.lo	.LBB24_10
// %bb.12:                              //   in Loop: Header=BB24_11 Depth=1
	adrp	x9, :got:kmap_offset
	ldr	x10, [x20]
	ldr	x11, [x0]
	cmp	w26, w22
	sxtw	x14, w26
	ldr	x9, [x9, :got_lo12:kmap_offset]
	and	x11, x11, #0x3fffffffffffffc
	ldr	x12, [x9]
	lsr	w9, w8, #12
	lsr	x8, x10, #6
	ldr	w10, [x0, #8]
	and	x8, x8, #0x3ffffffffffffc0
	sub	x8, x8, x12
	sub	w12, w9, #1
	add	x8, x11, x8
	csel	w11, w26, w22, gt
	sub	w15, w11, w26
	add	x8, x23, x8, lsl #6
	cmp	w15, w12
	add	x13, x8, x10
	csel	w8, w15, w12, lo
	cmp	w8, #2
	b.hs	.LBB24_14
// %bb.13:                              //   in Loop: Header=BB24_11 Depth=1
	mov	w12, wzr
	mov	x8, x14
	mov	x10, x13
	b	.LBB24_16
.LBB24_14:                              //   in Loop: Header=BB24_11 Depth=1
	add	x8, x8, #1
	mov	w12, #2
	ands	x10, x8, #0x1
	csel	x10, x12, x10, eq
	sub	x12, x8, x10
	add	x8, x12, x14
	add	x14, x28, x14, lsl #3
	add	x10, x13, x12, lsl #12
	mov	x15, x12
.LBB24_15:                              //   Parent Loop BB24_11 Depth=1
                                        // =>  This Inner Loop Header: Depth=2
	add	x16, x13, #1, lsl #12           // =4096
	subs	x15, x15, #2
	stp	x13, x16, [x14, #-8]
	add	x13, x13, #2, lsl #12           // =8192
	add	x14, x14, #16
	b.ne	.LBB24_15
.LBB24_16:                              //   in Loop: Header=BB24_11 Depth=1
	sub	w11, w11, w12
	sub	w9, w9, w12
	sub	w11, w11, w26
.LBB24_17:                              //   Parent Loop BB24_11 Depth=1
                                        // =>  This Inner Loop Header: Depth=2
	cbz	w11, .LBB24_20
// %bb.18:                              //   in Loop: Header=BB24_17 Depth=2
	str	x10, [x24, x8, lsl #3]
	add	x10, x10, #1, lsl #12           // =4096
	sub	w9, w9, #1
	add	x8, x8, #1
	sub	w11, w11, #1
	cbnz	w9, .LBB24_17
// %bb.19:                              //   in Loop: Header=BB24_11 Depth=1
	mov	w26, w8
	b	.LBB24_10
.LBB24_20:
	adrp	x0, .L.str.15
	add	x0, x0, :lo12:.L.str.15
.LBB24_21:
	adrp	x1, .L__func__.dmabuf_page_swap_get_pa_array
	add	x1, x1, :lo12:.L__func__.dmabuf_page_swap_get_pa_array
	bl	printk
	mov	x0, x24
	bl	vfree
	mov	w0, #-22
	b	.LBB24_8
.LBB24_22:
	adrp	x0, .L.str.2
	add	x0, x0, :lo12:.L.str.2
	b	.LBB24_26
.LBB24_23:
	adrp	x0, .L.str.3
	add	x0, x0, :lo12:.L.str.3
	b	.LBB24_26
.LBB24_24:
	adrp	x0, .L.str.4
	add	x0, x0, :lo12:.L.str.4
	b	.LBB24_26
.LBB24_25:
	adrp	x0, .L.str.10
	add	x0, x0, :lo12:.L.str.10
.LBB24_26:
	adrp	x1, .L__func__.dmabuf_page_swap_get_para
	add	x1, x1, :lo12:.L__func__.dmabuf_page_swap_get_para
	bl	printk
	mov	w0, #-22
	b	.LBB24_8
.LBB24_27:
	adrp	x0, .L.str.11
	add	x0, x0, :lo12:.L.str.11
	adrp	x1, .L__func__.dmabuf_page_swap_get_para
	add	x1, x1, :lo12:.L__func__.dmabuf_page_swap_get_para
	mov	w2, w22
	bl	printk
	mov	w0, #-12
	b	.LBB24_8
.LBB24_28:
	adrp	x0, .L.str.14
	add	x0, x0, :lo12:.L.str.14
	b	.LBB24_21
.Lfunc_end24:
	.size	dmabuf_page_swap_get_para, .Lfunc_end24-dmabuf_page_swap_get_para
                                        // -- End function
	.globl	dmabuf_page_swap_free_extid     // -- Begin function dmabuf_page_swap_free_extid
	.p2align	2
	.type	dmabuf_page_swap_free_extid,@function
dmabuf_page_swap_free_extid:            // @dmabuf_page_swap_free_extid
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	adrp	x20, db_swap_space+104
	add	x20, x20, :lo12:db_swap_space+104
	mov	x19, x0
	mov	x0, x20
	stp	x24, x23, [sp, #16]             // 16-byte Folded Spill
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	mov	x29, sp
	bl	mutex_lock
	mov	x0, x20
	ldrb	w21, [x20, #64]
	bl	mutex_unlock
	cbz	w21, .LBB25_14
// %bb.1:
	ldr	x0, [x19, #152]
	bl	buffer_extid_table_get
	cbz	x0, .LBB25_15
// %bb.2:
	mov	x22, x0
	ldr	x0, [x19, #152]
	bl	buffer_extid_num_get
	cbz	w0, .LBB25_16
// %bb.3:
	mov	w19, w0
	adrp	x0, .L.str.16
	add	x0, x0, :lo12:.L.str.16
	adrp	x1, .L__func__.dmabuf_page_swap_free_extid
	add	x1, x1, :lo12:.L__func__.dmabuf_page_swap_free_extid
	mov	w2, w19
	bl	dmabuf_systrace_begin
	sub	w8, w19, #1
	adrp	x9, alloc_free_ext_all_enable
	ldr	w21, [x22]
	ldr	w20, [x22, w8, sxtw #2]
	ldrb	w8, [x9, :lo12:alloc_free_ext_all_enable]
	cbnz	w8, .LBB25_11
// %bb.4:
	cmp	w19, #1
	b.lt	.LBB25_13
// %bb.5:
	mov	w23, w19
	mov	w24, #-1
.LBB25_6:                               // =>This Inner Loop Header: Depth=1
	ldr	w1, [x22]
	mov	w0, #1
	bl	liblinux_pal_mem_swap_free_extentid
	subs	x23, x23, #1
	str	w24, [x22], #4
	b.ne	.LBB25_6
// %bb.7:
	mov	w23, w19
.LBB25_8:
	adrp	x8, mem_swap_debug_enable
	ldrb	w8, [x8, :lo12:mem_swap_debug_enable]
	cbnz	w8, .LBB25_18
.LBB25_9:
	bl	dmabuf_systrace_end
	mov	w0, wzr
.LBB25_10:
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	hint	#31
	ret
.LBB25_11:
	mov	w0, #1
	mov	x1, x22
	mov	w2, w19
	mov	w23, #1
	bl	liblinux_pal_mem_swap_free_extentid_all
	cmp	w19, #1
	b.lt	.LBB25_8
// %bb.12:
	mov	w8, w19
	mov	x0, x22
	lsl	x2, x8, #2
	mov	w1, #255
	bl	memset
	mov	w23, #1
	b	.LBB25_8
.LBB25_13:
	mov	w23, wzr
	b	.LBB25_8
.LBB25_14:
	adrp	x0, .L.str.2
	add	x0, x0, :lo12:.L.str.2
	b	.LBB25_17
.LBB25_15:
	adrp	x0, .L.str.3
	add	x0, x0, :lo12:.L.str.3
	b	.LBB25_17
.LBB25_16:
	adrp	x0, .L.str.4
	add	x0, x0, :lo12:.L.str.4
.LBB25_17:
	adrp	x1, .L__func__.dmabuf_page_swap_free_extid
	add	x1, x1, :lo12:.L__func__.dmabuf_page_swap_free_extid
	bl	printk
	mov	w0, #-22
	b	.LBB25_10
.LBB25_18:
	adrp	x0, .L.str.17
	add	x0, x0, :lo12:.L.str.17
	adrp	x1, .L__func__.dmabuf_page_swap_free_extid
	add	x1, x1, :lo12:.L__func__.dmabuf_page_swap_free_extid
	mov	w2, w19
	mov	w3, w21
	mov	w4, w20
	mov	w5, w23
	bl	printk
	b	.LBB25_9
.Lfunc_end25:
	.size	dmabuf_page_swap_free_extid, .Lfunc_end25-dmabuf_page_swap_free_extid
                                        // -- End function
	.globl	dmabuf_release_lock             // -- Begin function dmabuf_release_lock
	.p2align	2
	.type	dmabuf_release_lock,@function
dmabuf_release_lock:                    // @dmabuf_release_lock
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	cbz	x0, .LBB26_6
// %bb.1:
	mov	x20, x0
	ldr	x0, [x0, #152]
	bl	buffer_rwsem_get
	cbz	x0, .LBB26_7
// %bb.2:
	mov	x19, x0
	ldr	x0, [x20, #152]
	bl	buffer_lock_get
	cbz	x0, .LBB26_9
// %bb.3:
	bl	mutex_unlock
.LBB26_4:
	mov	x0, x19
	bl	up_write
.LBB26_5:
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	hint	#31
	ret
.LBB26_6:
	adrp	x0, .L.str.18
	add	x0, x0, :lo12:.L.str.18
	b	.LBB26_8
.LBB26_7:
	adrp	x0, .L.str.19
	add	x0, x0, :lo12:.L.str.19
.LBB26_8:
	adrp	x1, .L__func__.dmabuf_release_lock
	add	x1, x1, :lo12:.L__func__.dmabuf_release_lock
	bl	printk
	b	.LBB26_5
.LBB26_9:
	adrp	x0, .L.str.20
	add	x0, x0, :lo12:.L.str.20
	adrp	x1, .L__func__.dmabuf_release_lock
	add	x1, x1, :lo12:.L__func__.dmabuf_release_lock
	bl	printk
	b	.LBB26_4
.Lfunc_end26:
	.size	dmabuf_release_lock, .Lfunc_end26-dmabuf_release_lock
                                        // -- End function
	.globl	dmabuf_page_swap_space_init     // -- Begin function dmabuf_page_swap_space_init
	.p2align	2
	.type	dmabuf_page_swap_space_init,@function
dmabuf_page_swap_space_init:            // @dmabuf_page_swap_space_init
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	x1, x0
	adrp	x8, alloc_free_ext_all_enable
	mov	w9, #1
	adrp	x10, mem_swap_debug_enable
	mov	w0, #1
	mov	x29, sp
	strb	w9, [x8, :lo12:alloc_free_ext_all_enable]
	strb	w9, [x10, :lo12:mem_swap_debug_enable]
	bl	mm_page_swap_space_init
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	hint	#31
	ret
.Lfunc_end27:
	.size	dmabuf_page_swap_space_init, .Lfunc_end27-dmabuf_page_swap_space_init
                                        // -- End function
	.section	.init.text,"ax",@progbits
	.p2align	2                               // -- Begin function dmabuf_swap_init
	.type	dmabuf_swap_init,@function
dmabuf_swap_init:                       // @dmabuf_swap_init
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-80]!           // 16-byte Folded Spill
	stp	x24, x23, [sp, #32]             // 16-byte Folded Spill
	mov	x23, xzr
	stp	x22, x21, [sp, #48]             // 16-byte Folded Spill
	adrp	x24, db_swap_space
	add	x24, x24, :lo12:db_swap_space
	stp	x20, x19, [sp, #64]             // 16-byte Folded Spill
	adrp	x19, .L.str.34
	add	x19, x19, :lo12:.L.str.34
	adrp	x20, dmabuf_swap_init.__key
	add	x20, x20, :lo12:dmabuf_swap_init.__key
	adrp	x21, .L.str.36
	add	x21, x21, :lo12:.L.str.36
	adrp	x22, dmabuf_swap_init.__key.35
	add	x22, x22, :lo12:dmabuf_swap_init.__key.35
	str	x25, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
.LBB28_1:                               // =>This Inner Loop Header: Depth=1
	add	x25, x24, x23
	mov	x1, x19
	add	x0, x25, #16
	mov	x2, x20
	str	xzr, [x25]
	str	wzr, [x25, #8]
	strb	wzr, [x25, #80]
	bl	__mutex_init
	add	x0, x25, #48
	mov	x1, x21
	mov	x2, x22
	bl	__mutex_init
	add	x23, x23, #88
	cmp	x23, #264
	b.ne	.LBB28_1
// %bb.2:
	adrp	x0, .L.str.37
	add	x0, x0, :lo12:.L.str.37
	adrp	x1, .L__func__.dmabuf_swap_init
	add	x1, x1, :lo12:.L__func__.dmabuf_swap_init
	bl	printk
	ldp	x20, x19, [sp, #64]             // 16-byte Folded Reload
	mov	w0, wzr
	ldp	x22, x21, [sp, #48]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #32]             // 16-byte Folded Reload
	ldr	x25, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #80             // 16-byte Folded Reload
	hint	#31
	ret
.Lfunc_end28:
	.size	dmabuf_swap_init, .Lfunc_end28-dmabuf_swap_init
                                        // -- End function
	.section	.pac_init_section,"ax",@progbits
	.p2align	2                               // -- Begin function __pauth_pac_globals
	.type	.L__pauth_pac_globals,@function
.L__pauth_pac_globals:                  // @__pauth_pac_globals
	.cfi_startproc
// %bb.0:
	adrp	x8, __initcall__kmod_dmabuf_swap__215_869_dmabuf_swap_init4
	mov	w10, #46976
	ldr	x9, [x8, :lo12:__initcall__kmod_dmabuf_swap__215_869_dmabuf_swap_init4]
	pacia	x9, x10
	str	x9, [x8, :lo12:__initcall__kmod_dmabuf_swap__215_869_dmabuf_swap_init4]
	ret
.Lfunc_end29:
	.size	.L__pauth_pac_globals, .Lfunc_end29-.L__pauth_pac_globals
	.cfi_endproc
                                        // -- End function
	.type	alloc_free_ext_all_enable,@object // @alloc_free_ext_all_enable
	.local	alloc_free_ext_all_enable
	.comm	alloc_free_ext_all_enable,1,4
	.type	dmabuf_resume_batch_enable,@object // @dmabuf_resume_batch_enable
	.local	dmabuf_resume_batch_enable
	.comm	dmabuf_resume_batch_enable,1,4
	.type	mem_swap_debug_enable,@object   // @mem_swap_debug_enable
	.local	mem_swap_debug_enable
	.comm	mem_swap_debug_enable,1,4
	.type	.L.str,@object                  // @.str
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str:
	.asciz	"\0013%s, size[0x%lx] toot large, max size[0x%lx]\n"
	.size	.L.str, 47

	.type	.L__func__.__mm_gpu_page_swap_space_init,@object // @__func__.__mm_gpu_page_swap_space_init
.L__func__.__mm_gpu_page_swap_space_init:
	.asciz	"__mm_gpu_page_swap_space_init"
	.size	.L__func__.__mm_gpu_page_swap_space_init, 30

	.type	.L__func__.dmabuf_page_swap_alloc_extid,@object // @__func__.dmabuf_page_swap_alloc_extid
.L__func__.dmabuf_page_swap_alloc_extid:
	.asciz	"dmabuf_page_swap_alloc_extid"
	.size	.L__func__.dmabuf_page_swap_alloc_extid, 29

	.type	.L.str.2,@object                // @.str.2
.L.str.2:
	.asciz	"\0013%s, dmabuf swap space not init\n"
	.size	.L.str.2, 34

	.type	.L.str.3,@object                // @.str.3
.L.str.3:
	.asciz	"\0013%s, dmabuf get extid table err\n"
	.size	.L.str.3, 34

	.type	.L.str.4,@object                // @.str.4
.L.str.4:
	.asciz	"\0013%s, dmabuf get extid num value 0\n"
	.size	.L.str.4, 36

	.type	.L.str.5,@object                // @.str.5
.L.str.5:
	.asciz	"%s extid_num=%d\n"
	.size	.L.str.5, 17

	.type	.L.str.6,@object                // @.str.6
.L.str.6:
	.asciz	"\0013%s, alloc extentid fail: %d/%d\n"
	.size	.L.str.6, 34

	.type	.L.str.7,@object                // @.str.7
.L.str.7:
	.asciz	"\0013%s, alloc extentid all in once failed\n"
	.size	.L.str.7, 41

	.type	.L.str.8,@object                // @.str.8
.L.str.8:
	.asciz	"\0016[DMA_SWAP]%s, alloc extid num=%d [%d - %d], ipc count: %d \n"
	.size	.L.str.8, 62

	.type	.L__func__.dmabuf_page_swap_out,@object // @__func__.dmabuf_page_swap_out
.L__func__.dmabuf_page_swap_out:
	.asciz	"dmabuf_page_swap_out"
	.size	.L__func__.dmabuf_page_swap_out, 21

	.type	.L.str.9,@object                // @.str.9
.L.str.9:
	.asciz	"%s page_num=%d"
	.size	.L.str.9, 15

	.type	.L.str.10,@object               // @.str.10
.L.str.10:
	.asciz	"\0013%s, dmabuf get sgtable err\n"
	.size	.L.str.10, 30

	.type	.L.str.11,@object               // @.str.11
.L.str.11:
	.asciz	"\0013%s, alloc page_array nums[%d] fail\n"
	.size	.L.str.11, 38

	.type	.L.str.12,@object               // @.str.12
.L.str.12:
	.asciz	"\0013%s, swap out fail\n"
	.size	.L.str.12, 21

	.type	.L__func__.dmabuf_page_swap_in,@object // @__func__.dmabuf_page_swap_in
.L__func__.dmabuf_page_swap_in:
	.asciz	"dmabuf_page_swap_in"
	.size	.L__func__.dmabuf_page_swap_in, 20

	.type	.L.str.13,@object               // @.str.13
.L.str.13:
	.asciz	"\0013%s, swap in fail\n"
	.size	.L.str.13, 20

	.type	.L.str.14,@object               // @.str.14
.L.str.14:
	.asciz	"\0013%s, invalid parameters\n"
	.size	.L.str.14, 26

	.type	.L__func__.dmabuf_page_swap_get_pa_array,@object // @__func__.dmabuf_page_swap_get_pa_array
.L__func__.dmabuf_page_swap_get_pa_array:
	.asciz	"dmabuf_page_swap_get_pa_array"
	.size	.L__func__.dmabuf_page_swap_get_pa_array, 30

	.type	.L.str.15,@object               // @.str.15
.L.str.15:
	.asciz	"\0013%s, exceed extid_num\n"
	.size	.L.str.15, 24

	.type	.L__func__.dmabuf_page_swap_get_para,@object // @__func__.dmabuf_page_swap_get_para
.L__func__.dmabuf_page_swap_get_para:
	.asciz	"dmabuf_page_swap_get_para"
	.size	.L__func__.dmabuf_page_swap_get_para, 26

	.type	.L__func__.dmabuf_page_swap_free_extid,@object // @__func__.dmabuf_page_swap_free_extid
.L__func__.dmabuf_page_swap_free_extid:
	.asciz	"dmabuf_page_swap_free_extid"
	.size	.L__func__.dmabuf_page_swap_free_extid, 28

	.type	.L.str.16,@object               // @.str.16
.L.str.16:
	.asciz	"%s extid_num=%d"
	.size	.L.str.16, 16

	.type	.L.str.17,@object               // @.str.17
.L.str.17:
	.asciz	"\0016[DMA_SWAP]%s, free extid num=%d [%d - %d], ipc count: %d \n"
	.size	.L.str.17, 61

	.type	.L.str.18,@object               // @.str.18
.L.str.18:
	.asciz	"\0013%s, dmabuf is null\n"
	.size	.L.str.18, 22

	.type	.L__func__.dmabuf_release_lock,@object // @__func__.dmabuf_release_lock
.L__func__.dmabuf_release_lock:
	.asciz	"dmabuf_release_lock"
	.size	.L__func__.dmabuf_release_lock, 20

	.type	.L.str.19,@object               // @.str.19
.L.str.19:
	.asciz	"\0013%s, buffer get rwsem fail\n"
	.size	.L.str.19, 29

	.type	.L.str.20,@object               // @.str.20
.L.str.20:
	.asciz	"\0013%s, buffer get lock fail\n"
	.size	.L.str.20, 28

	.type	__initcall__kmod_dmabuf_swap__215_869_dmabuf_swap_init4,@object // @__initcall__kmod_dmabuf_swap__215_869_dmabuf_swap_init4
	.section	.initcall4.init,"aw",@progbits
	.p2align	3
__initcall__kmod_dmabuf_swap__215_869_dmabuf_swap_init4:
	.xword	dmabuf_swap_init
	.size	__initcall__kmod_dmabuf_swap__215_869_dmabuf_swap_init4, 8

	.type	.L.str.21,@object               // @.str.21
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str.21:
	.asciz	"\0013%s, gpu swap space not init\n"
	.size	.L.str.21, 31

	.type	.L__func__.__mm_gpu_page_array_out,@object // @__func__.__mm_gpu_page_array_out
.L__func__.__mm_gpu_page_array_out:
	.asciz	"__mm_gpu_page_array_out"
	.size	.L__func__.__mm_gpu_page_array_out, 24

	.type	.L.str.22,@object               // @.str.22
.L.str.22:
	.asciz	"\0013%s, paras err\n"
	.size	.L.str.22, 17

	.type	.L.str.23,@object               // @.str.23
.L.str.23:
	.asciz	"\0013%s, num[%d] err, max page num[%d]\n"
	.size	.L.str.23, 37

	.type	.L.str.24,@object               // @.str.24
.L.str.24:
	.asciz	"\0016[GPU_SWAP]%s, alloc extid num=%d [%d - %d], ipc count: %d, batch: %d\n"
	.size	.L.str.24, 72

	.type	.L.str.25,@object               // @.str.25
.L.str.25:
	.asciz	"\0013%s, fail\n"
	.size	.L.str.25, 12

	.type	.L.str.26,@object               // @.str.26
.L.str.26:
	.asciz	"\0013%s, batch alloc extentid fail\n"
	.size	.L.str.26, 33

	.type	.L__func__.__mem_swap_alloc_extentid,@object // @__func__.__mem_swap_alloc_extentid
.L__func__.__mem_swap_alloc_extentid:
	.asciz	"__mem_swap_alloc_extentid"
	.size	.L__func__.__mem_swap_alloc_extentid, 26

	.type	.L.str.27,@object               // @.str.27
.L.str.27:
	.asciz	"\0013%s, alloc extentid fail\n"
	.size	.L.str.27, 27

	.type	.L__func__.__mm_gpu_page_array_in,@object // @__func__.__mm_gpu_page_array_in
.L__func__.__mm_gpu_page_array_in:
	.asciz	"__mm_gpu_page_array_in"
	.size	.L__func__.__mm_gpu_page_array_in, 23

	.type	.L.str.28,@object               // @.str.28
.L.str.28:
	.asciz	"\0016[GPU_SWAP]%s, free extid num=%d [%d - %d], ipc count: %d, batch: %d\n"
	.size	.L.str.28, 71

	.type	.L__func__.__mm_gpu_page_array_free_extid,@object // @__func__.__mm_gpu_page_array_free_extid
.L__func__.__mm_gpu_page_array_free_extid:
	.asciz	"__mm_gpu_page_array_free_extid"
	.size	.L__func__.__mm_gpu_page_array_free_extid, 31

	.type	.L__func__.mm_page_swap_space_init,@object // @__func__.mm_page_swap_space_init
.L__func__.mm_page_swap_space_init:
	.asciz	"mm_page_swap_space_init"
	.size	.L__func__.mm_page_swap_space_init, 24

	.type	db_swap_space,@object           // @db_swap_space
	.local	db_swap_space
	.comm	db_swap_space,264,8
	.type	.L.str.30,@object               // @.str.30
.L.str.30:
	.asciz	"\0013%s, swap[id = %d] already init\n"
	.size	.L.str.30, 34

	.type	.L.str.31,@object               // @.str.31
.L.str.31:
	.asciz	"\0013%s, swap[id = %d] not initialized\n"
	.size	.L.str.31, 37

	.type	.L.str.32,@object               // @.str.32
.L.str.32:
	.asciz	"\0013%s, swap_id[%d], total_size[0x%lx] init or deinit fail\n"
	.size	.L.str.32, 58

	.type	.L.str.33,@object               // @.str.33
.L.str.33:
	.asciz	"\0016%s, swap_id[%d], total_size[0x%lx], ext_size[0x%x] init\n"
	.size	.L.str.33, 59

	.type	dmabuf_swap_init.__key,@object  // @dmabuf_swap_init.__key
	.local	dmabuf_swap_init.__key
	.comm	dmabuf_swap_init.__key,1,1
	.type	.L.str.34,@object               // @.str.34
.L.str.34:
	.asciz	"&db_swap_space[i].lock"
	.size	.L.str.34, 23

	.type	dmabuf_swap_init.__key.35,@object // @dmabuf_swap_init.__key.35
	.local	dmabuf_swap_init.__key.35
	.comm	dmabuf_swap_init.__key.35,1,1
	.type	.L.str.36,@object               // @.str.36
.L.str.36:
	.asciz	"&db_swap_space[i].extid_lock"
	.size	.L.str.36, 29

	.type	.L.str.37,@object               // @.str.37
.L.str.37:
	.asciz	"\0013%s: init succ!\n"
	.size	.L.str.37, 18

	.type	.L__func__.dmabuf_swap_init,@object // @__func__.dmabuf_swap_init
.L__func__.dmabuf_swap_init:
	.asciz	"dmabuf_swap_init"
	.size	.L__func__.dmabuf_swap_init, 17

	.type	.Lg__usr1_hmos_for_chipset_src_increment_sourcecode_out_generic_generic_arm_64only_general_8425P_phone_standard_hongmeng_build_tmp_work_shared_sharedrepo_hm_ldk_nashvilleoh_git_platform_source_basicplatform_drivers_dma_buf_dmabuf_reclaim_dmabuf_swap__pauth_pac_globals,@object // @g__usr1_hmos_for_chipset_src_increment_sourcecode_out_generic_generic_arm_64only_general_8425P_phone_standard_hongmeng_build_tmp_work_shared_sharedrepo_hm_ldk_nashvilleoh_git_platform_source_basicplatform_drivers_dma_buf_dmabuf_reclaim_dmabuf_swap__pauth_pac_globals
	.section	.preinit_array,"awR",@preinit_array,unique,1
	.p2align	3
.Lg__usr1_hmos_for_chipset_src_increment_sourcecode_out_generic_generic_arm_64only_general_8425P_phone_standard_hongmeng_build_tmp_work_shared_sharedrepo_hm_ldk_nashvilleoh_git_platform_source_basicplatform_drivers_dma_buf_dmabuf_reclaim_dmabuf_swap__pauth_pac_globals:
	.xword	.L__pauth_pac_globals
	.size	.Lg__usr1_hmos_for_chipset_src_increment_sourcecode_out_generic_generic_arm_64only_general_8425P_phone_standard_hongmeng_build_tmp_work_shared_sharedrepo_hm_ldk_nashvilleoh_git_platform_source_basicplatform_drivers_dma_buf_dmabuf_reclaim_dmabuf_swap__pauth_pac_globals, 8

	.ident	"OHOS (BiSheng Mobile STD 203.2.0.B048) clang version 15.0.4 (llvm-project 911c6ef03e04)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym dmabuf_swap_init
	.addrsig_sym .L__pauth_pac_globals
	.addrsig_sym __initcall__kmod_dmabuf_swap__215_869_dmabuf_swap_init4
	.addrsig_sym db_swap_space
	.addrsig_sym dmabuf_swap_init.__key
	.addrsig_sym dmabuf_swap_init.__key.35

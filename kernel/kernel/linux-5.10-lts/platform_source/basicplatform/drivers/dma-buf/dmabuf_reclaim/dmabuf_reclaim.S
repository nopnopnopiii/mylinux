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
	.file	"dmabuf_reclaim.c"
	.globl	get_ino_from_dmabuf             // -- Begin function get_ino_from_dmabuf
	.p2align	2
	.type	get_ino_from_dmabuf,@function
get_ino_from_dmabuf:                    // @get_ino_from_dmabuf
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	x29, sp
	cbz	x0, .LBB0_4
// %bb.1:
	ldr	x8, [x0, #8]
	ldr	x8, [x8, #32]
	cbz	x8, .LBB0_5
// %bb.2:
	ldr	x0, [x8, #48]
.LBB0_3:
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	hint	#31
	ret
.LBB0_4:
	adrp	x0, .L.str.1
	add	x0, x0, :lo12:.L.str.1
	b	.LBB0_6
.LBB0_5:
	adrp	x0, .L.str.2
	add	x0, x0, :lo12:.L.str.2
.LBB0_6:
	adrp	x1, .L__func__.get_ino_from_dmabuf
	add	x1, x1, :lo12:.L__func__.get_ino_from_dmabuf
	bl	printk
	mov	x0, xzr
	b	.LBB0_3
.Lfunc_end0:
	.size	get_ino_from_dmabuf, .Lfunc_end0-get_ino_from_dmabuf
                                        // -- End function
	.globl	get_magic_from_dmabuf           // -- Begin function get_magic_from_dmabuf
	.p2align	2
	.type	get_magic_from_dmabuf,@function
get_magic_from_dmabuf:                  // @get_magic_from_dmabuf
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	str	x19, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	cbz	x0, .LBB1_6
// %bb.1:
	mov	x19, x0
	bl	is_dma_heap_dmabuf
	tbz	w0, #0, .LBB1_7
// %bb.2:
	ldr	x8, [x19, #152]
	cbz	x8, .LBB1_5
// %bb.3:
	ldr	x0, [x8]
.LBB1_4:
	ldr	x19, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	hint	#31
	ret
.LBB1_5:
	mov	x0, #-1
	b	.LBB1_4
.LBB1_6:
	adrp	x0, .L.str.3
	add	x0, x0, :lo12:.L.str.3
	b	.LBB1_8
.LBB1_7:
	adrp	x0, .L.str.4
	add	x0, x0, :lo12:.L.str.4
.LBB1_8:
	adrp	x1, .L__func__.get_magic_from_dmabuf
	add	x1, x1, :lo12:.L__func__.get_magic_from_dmabuf
	bl	printk
	mov	x0, #-1
	b	.LBB1_4
.Lfunc_end1:
	.size	get_magic_from_dmabuf, .Lfunc_end1-get_magic_from_dmabuf
                                        // -- End function
	.globl	dmabuf_register_gpu_callback    // -- Begin function dmabuf_register_gpu_callback
	.p2align	2
	.type	dmabuf_register_gpu_callback,@function
dmabuf_register_gpu_callback:           // @dmabuf_register_gpu_callback
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-48]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #32]             // 16-byte Folded Spill
	mov	w20, #-22
	cmp	w0, #1
	str	x21, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	b.hi	.LBB2_5
// %bb.1:
	cbz	x1, .LBB2_5
// %bb.2:
	mov	w21, w0
	adrp	x0, dmabuf_gpu_cb_mutex
	add	x0, x0, :lo12:dmabuf_gpu_cb_mutex
	mov	x19, x1
	bl	mutex_lock
	adrp	x8, dmabuf_gpu_cb
	add	x8, x8, :lo12:dmabuf_gpu_cb
	ldr	x9, [x8, w21, uxtw #3]
	cbnz	x9, .LBB2_6
// %bb.3:
	mov	w9, w21
	mov	w20, wzr
	str	x19, [x8, x9, lsl #3]
.LBB2_4:
	adrp	x0, dmabuf_gpu_cb_mutex
	add	x0, x0, :lo12:dmabuf_gpu_cb_mutex
	bl	mutex_unlock
.LBB2_5:
	mov	w0, w20
	ldr	x21, [sp, #16]                  // 8-byte Folded Reload
	ldp	x20, x19, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #48             // 16-byte Folded Reload
	hint	#31
	ret
.LBB2_6:
	adrp	x0, .L.str.5
	add	x0, x0, :lo12:.L.str.5
	adrp	x1, .L__func__.dmabuf_register_gpu_callback
	add	x1, x1, :lo12:.L__func__.dmabuf_register_gpu_callback
	bl	printk
	mov	w20, #-17
	b	.LBB2_4
.Lfunc_end2:
	.size	dmabuf_register_gpu_callback, .Lfunc_end2-dmabuf_register_gpu_callback
                                        // -- End function
	.globl	try_to_unmap_uva                // -- Begin function try_to_unmap_uva
	.p2align	2
	.type	try_to_unmap_uva,@function
try_to_unmap_uva:                       // @try_to_unmap_uva
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	ldr	x0, [x0, #152]
	stp	x24, x23, [sp, #16]             // 16-byte Folded Spill
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	bl	buffer_info_get
	cbz	x0, .LBB3_10
// %bb.1:
	add	x19, x0, #96
	mov	x20, x0
	mov	x0, x19
	bl	mutex_lock
	ldr	x22, [x20, #16]!
	cmp	x22, x20
	b.eq	.LBB3_7
// %bb.2:
	mov	w23, #2
	b	.LBB3_4
.LBB3_3:                                //   in Loop: Header=BB3_4 Depth=1
	mov	x22, x24
	cmp	x24, x20
	b.eq	.LBB3_7
.LBB3_4:                                // =>This Inner Loop Header: Depth=1
	ldr	w8, [x22, #40]
	ldr	x24, [x22]
	cmp	w8, #2
	b.eq	.LBB3_3
// %bb.5:                               //   in Loop: Header=BB3_4 Depth=1
	ldr	x0, [x22, #32]
	mov	x1, xzr
	bl	mm_dmabuf_page_runmap_user
	cbnz	w0, .LBB3_11
// %bb.6:                               //   in Loop: Header=BB3_4 Depth=1
	str	w23, [x22, #40]
	b	.LBB3_3
.LBB3_7:
	mov	w21, wzr
.LBB3_8:
	mov	x0, x19
	bl	mutex_unlock
.LBB3_9:
	mov	w0, w21
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	hint	#31
	ret
.LBB3_10:
	mov	w21, #-22
	b	.LBB3_9
.LBB3_11:
	ldr	x8, [x22, #32]
	mov	w21, w0
	add	x2, x22, #44
	adrp	x0, .L.str.6
	add	x0, x0, :lo12:.L.str.6
	adrp	x1, .L__func__.try_to_unmap_uva
	add	x1, x1, :lo12:.L__func__.try_to_unmap_uva
	mov	w5, w21
	ldp	x3, x4, [x8]
	bl	printk
	b	.LBB3_8
.Lfunc_end3:
	.size	try_to_unmap_uva, .Lfunc_end3-try_to_unmap_uva
                                        // -- End function
	.globl	try_to_map_uva                  // -- Begin function try_to_map_uva
	.p2align	2
	.type	try_to_map_uva,@function
try_to_map_uva:                         // @try_to_map_uva
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-80]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #64]             // 16-byte Folded Spill
	mov	x20, x0
	ldr	x0, [x0, #152]
	str	x25, [sp, #16]                  // 8-byte Folded Spill
	stp	x24, x23, [sp, #32]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x22, x21, [sp, #48]             // 16-byte Folded Spill
	bl	buffer_info_get
	cbz	x0, .LBB4_10
// %bb.1:
	add	x19, x0, #96
	mov	x21, x0
	mov	x0, x19
	bl	mutex_lock
	ldr	x23, [x21, #16]!
	cmp	x23, x21
	b.eq	.LBB4_7
// %bb.2:
	mov	w24, #1
	b	.LBB4_4
.LBB4_3:                                //   in Loop: Header=BB4_4 Depth=1
	mov	x23, x25
	cmp	x25, x21
	b.eq	.LBB4_7
.LBB4_4:                                // =>This Inner Loop Header: Depth=1
	ldr	w8, [x23, #40]
	ldr	x25, [x23]
	cmp	w8, #1
	b.eq	.LBB4_3
// %bb.5:                               //   in Loop: Header=BB4_4 Depth=1
	ldr	x1, [x23, #32]
	mov	x0, x20
	mov	x2, xzr
	bl	mm_dmabuf_page_rmap_user
	cbnz	w0, .LBB4_11
// %bb.6:                               //   in Loop: Header=BB4_4 Depth=1
	str	w24, [x23, #40]
	b	.LBB4_3
.LBB4_7:
	mov	w22, wzr
.LBB4_8:
	mov	x0, x19
	bl	mutex_unlock
.LBB4_9:
	mov	w0, w22
	ldr	x25, [sp, #16]                  // 8-byte Folded Reload
	ldp	x20, x19, [sp, #64]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #48]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #80             // 16-byte Folded Reload
	hint	#31
	ret
.LBB4_10:
	mov	w22, #-22
	b	.LBB4_9
.LBB4_11:
	ldr	x8, [x23, #32]
	mov	w22, w0
	add	x2, x23, #44
	adrp	x0, .L.str.6
	add	x0, x0, :lo12:.L.str.6
	adrp	x1, .L__func__.try_to_map_uva
	add	x1, x1, :lo12:.L__func__.try_to_map_uva
	mov	w5, w22
	ldp	x3, x4, [x8]
	bl	printk
	b	.LBB4_8
.Lfunc_end4:
	.size	try_to_map_uva, .Lfunc_end4-try_to_map_uva
                                        // -- End function
	.globl	try_to_unmap_kva                // -- Begin function try_to_unmap_kva
	.p2align	2
	.type	try_to_unmap_kva,@function
try_to_unmap_kva:                       // @try_to_unmap_kva
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	ldr	x0, [x0, #152]
	str	x23, [sp, #16]                  // 8-byte Folded Spill
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	bl	buffer_info_get
	cbz	x0, .LBB5_8
// %bb.1:
	add	x20, x0, #128
	mov	x19, x0
	mov	x0, x20
	bl	mutex_lock
	ldr	x21, [x19, #32]!
	cmp	x21, x19
	b.eq	.LBB5_6
// %bb.2:
	mov	w22, #2
	b	.LBB5_4
.LBB5_3:                                //   in Loop: Header=BB5_4 Depth=1
	mov	x21, x23
	cmp	x23, x19
	b.eq	.LBB5_6
.LBB5_4:                                // =>This Inner Loop Header: Depth=1
	ldr	w8, [x21, #40]
	ldr	x23, [x21]
	cmp	w8, #2
	b.eq	.LBB5_3
// %bb.5:                               //   in Loop: Header=BB5_4 Depth=1
	ldp	x0, x1, [x21, #16]
	bl	mm_dmabuf_page_runmap_kernel
	str	w22, [x21, #40]
	b	.LBB5_3
.LBB5_6:
	mov	x0, x20
	bl	mutex_unlock
	mov	w0, wzr
.LBB5_7:
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldr	x23, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	hint	#31
	ret
.LBB5_8:
	mov	w0, #-22
	b	.LBB5_7
.Lfunc_end5:
	.size	try_to_unmap_kva, .Lfunc_end5-try_to_unmap_kva
                                        // -- End function
	.globl	try_to_map_kva                  // -- Begin function try_to_map_kva
	.p2align	2
	.type	try_to_map_kva,@function
try_to_map_kva:                         // @try_to_map_kva
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-96]!           // 16-byte Folded Spill
	ldr	x8, [x0]
	stp	x20, x19, [sp, #80]             // 16-byte Folded Spill
	stp	x22, x21, [sp, #64]             // 16-byte Folded Spill
	mov	x21, x0
	stp	x28, x27, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	add	x20, x8, #4095
	stp	x26, x25, [sp, #32]             // 16-byte Folded Spill
	lsr	x8, x20, #9
	stp	x24, x23, [sp, #48]             // 16-byte Folded Spill
	and	x0, x8, #0x7fffffff8
	bl	vmalloc
	cbz	x0, .LBB6_14
// %bb.1:
	mov	x19, x0
	ldr	x0, [x21, #152]
	cbz	x0, .LBB6_11
// %bb.2:
	bl	buffer_sgtable_get
	cbz	x0, .LBB6_11
// %bb.3:
	ldr	w8, [x0, #8]
	lsr	x20, x20, #12
	cbnz	w8, .LBB6_15
.LBB6_4:
	ldr	x0, [x21, #152]
	bl	buffer_info_get
	cbz	x0, .LBB6_11
// %bb.5:
	add	x21, x0, #128
	mov	x23, x0
	mov	x0, x21
	bl	mutex_lock
	ldr	x25, [x23, #32]!
	cmp	x25, x23
	b.eq	.LBB6_28
// %bb.6:
	mov	x26, #12
	mov	w22, wzr
	movk	x26, #96, lsl #48
	mov	w27, #1
	b	.LBB6_8
.LBB6_7:                                //   in Loop: Header=BB6_8 Depth=1
	mov	x25, x28
	cmp	x28, x23
	b.eq	.LBB6_29
.LBB6_8:                                // =>This Inner Loop Header: Depth=1
	ldr	w8, [x25, #40]
	ldr	x28, [x25]
	cmp	w8, #1
	b.eq	.LBB6_7
// %bb.9:                               //   in Loop: Header=BB6_8 Depth=1
	ldr	x0, [x25, #32]
	ldr	x24, [x25, #16]
	and	x8, x0, #0xffffffffffffffef
	orr	x8, x8, x26
	cmp	x8, x0
	cinc	w22, w27, eq
	bl	__pgprot_to_posix_prot
	mov	x4, x0
	mov	x0, x24
	mov	x1, x19
	mov	w2, w20
	mov	w3, w22
	bl	do_vmap
	mov	w22, w0
	tbnz	w0, #31, .LBB6_29
// %bb.10:                              //   in Loop: Header=BB6_8 Depth=1
	str	w27, [x25, #40]
	b	.LBB6_7
.LBB6_11:
	mov	w22, #-22
.LBB6_12:
	mov	x0, x19
	bl	vfree
.LBB6_13:
	mov	w0, w22
	ldp	x20, x19, [sp, #80]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #64]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #48]             // 16-byte Folded Reload
	ldp	x26, x25, [sp, #32]             // 16-byte Folded Reload
	ldp	x28, x27, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #96             // 16-byte Folded Reload
	hint	#31
	ret
.LBB6_14:
	mov	w22, #-22
	b	.LBB6_13
.LBB6_15:
	mov	x22, x0
	mov	w25, wzr
	ldr	x23, [x0]
	mov	x27, x19
	adrp	x24, .L.str.34
	add	x24, x24, :lo12:.L.str.34
	b	.LBB6_18
.LBB6_16:                               //   in Loop: Header=BB6_18 Depth=1
	mov	x26, x27
.LBB6_17:                               //   in Loop: Header=BB6_18 Depth=1
	mov	x0, x23
	add	w25, w25, #1
	bl	sg_next
	ldr	w8, [x22, #8]
	mov	x23, x0
	mov	x27, x26
	cmp	w25, w8
	b.hs	.LBB6_4
.LBB6_18:                               // =>This Loop Header: Depth=1
                                        //     Child Loop BB6_25 Depth 2
                                        //     Child Loop BB6_23 Depth 2
	ldr	w28, [x23, #12]
	cmp	w25, w20
	ldr	x26, [x23]
	b.hs	.LBB6_27
.LBB6_19:                               //   in Loop: Header=BB6_18 Depth=1
	add	w8, w28, #4095
	cmp	w8, #1, lsl #12                 // =4096
	b.lo	.LBB6_16
// %bb.20:                              //   in Loop: Header=BB6_18 Depth=1
	lsr	w8, w8, #12
	cmp	w8, #1
	csinc	w9, w8, wzr, hi
	and	x8, x26, #0xfffffffffffffffc
	subs	w10, w9, #1
	b.ne	.LBB6_24
// %bb.21:                              //   in Loop: Header=BB6_18 Depth=1
	mov	x26, x27
.LBB6_22:                               //   in Loop: Header=BB6_18 Depth=1
	sub	w9, w9, w10
.LBB6_23:                               //   Parent Loop BB6_18 Depth=1
                                        // =>  This Inner Loop Header: Depth=2
	add	x10, x8, #64
	subs	w9, w9, #1
	str	x8, [x26], #8
	mov	x8, x10
	b.ne	.LBB6_23
	b	.LBB6_17
.LBB6_24:                               //   in Loop: Header=BB6_18 Depth=1
	add	x11, x10, #1
	mov	x12, x8
	and	x10, x11, #0x1fffffffe
	add	x13, x27, #8
	mov	x14, x10
	add	x8, x8, x10, lsl #6
	add	x26, x27, x10, lsl #3
.LBB6_25:                               //   Parent Loop BB6_18 Depth=1
                                        // =>  This Inner Loop Header: Depth=2
	add	x15, x12, #64
	subs	x14, x14, #2
	stp	x12, x15, [x13, #-8]
	add	x13, x13, #16
	add	x12, x12, #128
	b.ne	.LBB6_25
// %bb.26:                              //   in Loop: Header=BB6_18 Depth=1
	cmp	x11, x10
	b.eq	.LBB6_17
	b	.LBB6_22
.LBB6_27:                               //   in Loop: Header=BB6_18 Depth=1
	mov	x0, x24
	mov	w1, #269
	mov	w2, #9
	mov	x3, xzr
	bl	warn_slowpath_fmt
	b	.LBB6_19
.LBB6_28:
	mov	w22, wzr
.LBB6_29:
	mov	x0, x21
	bl	mutex_unlock
	b	.LBB6_12
.Lfunc_end6:
	.size	try_to_map_kva, .Lfunc_end6-try_to_map_kva
                                        // -- End function
	.globl	try_to_unmap_iova               // -- Begin function try_to_unmap_iova
	.p2align	2
	.type	try_to_unmap_iova,@function
try_to_unmap_iova:                      // @try_to_unmap_iova
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	ldr	x0, [x0, #152]
	stp	x24, x23, [sp, #16]             // 16-byte Folded Spill
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	bl	buffer_info_get
	cbz	x0, .LBB7_10
// %bb.1:
	add	x19, x0, #64
	mov	x20, x0
	mov	x0, x19
	bl	mutex_lock
	ldr	x22, [x20]
	cmp	x22, x20
	b.eq	.LBB7_7
// %bb.2:
	mov	w23, #2
	b	.LBB7_4
.LBB7_3:                                //   in Loop: Header=BB7_4 Depth=1
	mov	x22, x24
	cmp	x24, x20
	b.eq	.LBB7_7
.LBB7_4:                                // =>This Inner Loop Header: Depth=1
	ldr	w8, [x22, #44]
	ldr	x24, [x22]
	cmp	w8, #2
	b.eq	.LBB7_3
// %bb.5:                               //   in Loop: Header=BB7_4 Depth=1
	ldp	x0, x1, [x22, #16]
	ldr	x2, [x22, #32]
	bl	mm_iommu_unmap_dmabuf_page
	cbnz	w0, .LBB7_11
// %bb.6:                               //   in Loop: Header=BB7_4 Depth=1
	str	w23, [x22, #44]
	b	.LBB7_3
.LBB7_7:
	mov	w21, wzr
.LBB7_8:
	mov	x0, x19
	bl	mutex_unlock
.LBB7_9:
	mov	w0, w21
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	hint	#31
	ret
.LBB7_10:
	mov	w21, #-22
	b	.LBB7_9
.LBB7_11:
	mov	w21, w0
	b	.LBB7_8
.Lfunc_end7:
	.size	try_to_unmap_iova, .Lfunc_end7-try_to_unmap_iova
                                        // -- End function
	.globl	try_to_map_iova                 // -- Begin function try_to_map_iova
	.p2align	2
	.type	try_to_map_iova,@function
try_to_map_iova:                        // @try_to_map_iova
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-80]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #64]             // 16-byte Folded Spill
	mov	x20, x0
	ldr	x0, [x0, #152]
	str	x25, [sp, #16]                  // 8-byte Folded Spill
	stp	x24, x23, [sp, #32]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x22, x21, [sp, #48]             // 16-byte Folded Spill
	bl	buffer_info_get
	cbz	x0, .LBB8_10
// %bb.1:
	add	x19, x0, #64
	mov	x21, x0
	mov	x0, x19
	bl	mutex_lock
	ldr	x23, [x21]
	cmp	x23, x21
	b.eq	.LBB8_7
// %bb.2:
	mov	w24, #1
	b	.LBB8_4
.LBB8_3:                                //   in Loop: Header=BB8_4 Depth=1
	mov	x23, x25
	cmp	x25, x21
	b.eq	.LBB8_7
.LBB8_4:                                // =>This Inner Loop Header: Depth=1
	ldr	w8, [x23, #44]
	ldr	x25, [x23]
	cmp	w8, #1
	b.eq	.LBB8_3
// %bb.5:                               //   in Loop: Header=BB8_4 Depth=1
	ldp	x0, x2, [x23, #16]
	mov	x1, x20
	ldr	x3, [x23, #32]
	ldr	w4, [x23, #40]
	bl	mm_iommu_map_dmabuf_page
	cbnz	w0, .LBB8_11
// %bb.6:                               //   in Loop: Header=BB8_4 Depth=1
	str	w24, [x23, #44]
	b	.LBB8_3
.LBB8_7:
	mov	w22, wzr
.LBB8_8:
	mov	x0, x19
	bl	mutex_unlock
.LBB8_9:
	mov	w0, w22
	ldr	x25, [sp, #16]                  // 8-byte Folded Reload
	ldp	x20, x19, [sp, #64]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #48]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #80             // 16-byte Folded Reload
	hint	#31
	ret
.LBB8_10:
	mov	w22, #-22
	b	.LBB8_9
.LBB8_11:
	mov	w22, w0
	b	.LBB8_8
.Lfunc_end8:
	.size	try_to_map_iova, .Lfunc_end8-try_to_map_iova
                                        // -- End function
	.globl	try_to_unmap_gva                // -- Begin function try_to_unmap_gva
	.p2align	2
	.type	try_to_unmap_gva,@function
try_to_unmap_gva:                       // @try_to_unmap_gva
// %bb.0:
	adrp	x8, dmabuf_gpu_cb+8
	ldr	x8, [x8, :lo12:dmabuf_gpu_cb+8]
	cbz	x8, .LBB9_2
// %bb.1:
	hint	#27
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	w9, #25248
	mov	x29, sp
	blraa	x8, x9
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	hint	#31
	ret
.LBB9_2:
	mov	w0, wzr
	ret
.Lfunc_end9:
	.size	try_to_unmap_gva, .Lfunc_end9-try_to_unmap_gva
                                        // -- End function
	.globl	try_to_map_gva                  // -- Begin function try_to_map_gva
	.p2align	2
	.type	try_to_map_gva,@function
try_to_map_gva:                         // @try_to_map_gva
// %bb.0:
	adrp	x8, dmabuf_gpu_cb
	ldr	x8, [x8, :lo12:dmabuf_gpu_cb]
	cbz	x8, .LBB10_2
// %bb.1:
	hint	#27
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	w9, #25248
	mov	x29, sp
	blraa	x8, x9
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	hint	#31
	ret
.LBB10_2:
	mov	w0, wzr
	ret
.Lfunc_end10:
	.size	try_to_map_gva, .Lfunc_end10-try_to_map_gva
                                        // -- End function
	.globl	get_swap_data_consistency_check_level // -- Begin function get_swap_data_consistency_check_level
	.p2align	2
	.type	get_swap_data_consistency_check_level,@function
get_swap_data_consistency_check_level:  // @get_swap_data_consistency_check_level
// %bb.0:
	adrp	x8, swap_data_consistency_check_level
	ldr	w0, [x8, :lo12:swap_data_consistency_check_level]
	ret
.Lfunc_end11:
	.size	get_swap_data_consistency_check_level, .Lfunc_end11-get_swap_data_consistency_check_level
                                        // -- End function
	.globl	set_swap_data_consistency_check_level // -- Begin function set_swap_data_consistency_check_level
	.p2align	2
	.type	set_swap_data_consistency_check_level,@function
set_swap_data_consistency_check_level:  // @set_swap_data_consistency_check_level
// %bb.0:
	adrp	x8, swap_data_consistency_check_level
	str	w0, [x8, :lo12:swap_data_consistency_check_level]
	ret
.Lfunc_end12:
	.size	set_swap_data_consistency_check_level, .Lfunc_end12-set_swap_data_consistency_check_level
                                        // -- End function
	.globl	is_buffer_checksum_valid        // -- Begin function is_buffer_checksum_valid
	.p2align	2
	.type	is_buffer_checksum_valid,@function
is_buffer_checksum_valid:               // @is_buffer_checksum_valid
// %bb.0:
	cbz	x0, .LBB13_2
// %bb.1:
	ldrb	w8, [x0, #220]
	cmp	w8, #0
	cset	w0, ne
	ret
.LBB13_2:
	hint	#27
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	adrp	x0, .L.str.7
	add	x0, x0, :lo12:.L.str.7
	adrp	x1, .L__func__.is_buffer_checksum_valid
	add	x1, x1, :lo12:.L__func__.is_buffer_checksum_valid
	mov	x29, sp
	bl	printk
	mov	w0, wzr
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	hint	#31
	ret
.Lfunc_end13:
	.size	is_buffer_checksum_valid, .Lfunc_end13-is_buffer_checksum_valid
                                        // -- End function
	.globl	calculate_dmabuf_page_checksum  // -- Begin function calculate_dmabuf_page_checksum
	.p2align	2
	.type	calculate_dmabuf_page_checksum,@function
calculate_dmabuf_page_checksum:         // @calculate_dmabuf_page_checksum
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	ldr	x22, [x0, #152]
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	mov	x21, x0
	adrp	x0, .L.str.8
	add	x0, x0, :lo12:.L.str.8
	ldr	w20, [x22, #216]
	adrp	x1, .L__func__.calculate_dmabuf_page_checksum
	add	x1, x1, :lo12:.L__func__.calculate_dmabuf_page_checksum
	str	x23, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	strb	wzr, [x22, #220]
	mov	w2, w20
	bl	dmabuf_systrace_begin
	sbfiz	x0, x20, #2, #32
	mov	w1, #3520
	mov	w2, #-1
	sxtw	x19, w20
	bl	kvmalloc_node
	str	x0, [x22, #224]
	cbz	x0, .LBB14_9
// %bb.1:
	lsl	x0, x19, #3
	bl	vzalloc
	cbz	x0, .LBB14_10
// %bb.2:
	mov	x20, x0
	mov	x0, x21
	mov	x1, x20
	mov	w2, w19
	bl	buffer_sgtable_page_merge
	cbnz	w0, .LBB14_11
// %bb.3:
	adrp	x8, swap_data_consistency_check_level
	ldr	w2, [x8, :lo12:swap_data_consistency_check_level]
	sub	w8, w2, #1
	cmp	w8, #3
	b.hs	.LBB14_13
// %bb.4:
	adrp	x9, .Lswitch.table.verify_dmabuf_page_checksum
	add	x9, x9, :lo12:.Lswitch.table.verify_dmabuf_page_checksum
	ldr	w21, [x9, w8, sxtw #2]
	cmp	w19, #1
	b.lt	.LBB14_7
.LBB14_5:
	mov	x23, xzr
	and	x19, x19, #0xffffffff
.LBB14_6:                               // =>This Inner Loop Header: Depth=1
	ldr	x0, [x20, x23, lsl #3]
	mov	w1, #4096
	mov	w2, w21
	bl	calculate_checksum
	ldr	x8, [x22, #224]
	str	w0, [x8, x23, lsl #2]
	add	x23, x23, #1
	cmp	x19, x23
	b.ne	.LBB14_6
.LBB14_7:
	mov	x0, x20
	bl	vfree
	mov	w8, #1
	mov	w19, wzr
	strb	w8, [x22, #220]
.LBB14_8:
	bl	dmabuf_systrace_end
	mov	w0, w19
	ldr	x23, [sp, #16]                  // 8-byte Folded Reload
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	hint	#31
	ret
.LBB14_9:
	adrp	x0, .L.str.9
	add	x0, x0, :lo12:.L.str.9
	adrp	x1, .L__func__.calculate_dmabuf_page_checksum
	add	x1, x1, :lo12:.L__func__.calculate_dmabuf_page_checksum
	mov	w2, w19
	bl	printk
	mov	w19, #-12
	b	.LBB14_8
.LBB14_10:
	adrp	x0, .L.str.10
	add	x0, x0, :lo12:.L.str.10
	adrp	x1, .L__func__.calculate_dmabuf_page_checksum
	add	x1, x1, :lo12:.L__func__.calculate_dmabuf_page_checksum
	mov	w2, w19
	bl	printk
	mov	w19, #-12
	b	.LBB14_12
.LBB14_11:
	adrp	x0, .L.str.11
	add	x0, x0, :lo12:.L.str.11
	adrp	x1, .L__func__.calculate_dmabuf_page_checksum
	add	x1, x1, :lo12:.L__func__.calculate_dmabuf_page_checksum
	bl	printk
	mov	x0, x20
	bl	vfree
	mov	w19, #-22
.LBB14_12:
	ldr	x0, [x22, #224]
	bl	kvfree
	str	xzr, [x22, #224]
	b	.LBB14_8
.LBB14_13:
	adrp	x0, .L.str.35
	add	x0, x0, :lo12:.L.str.35
	adrp	x1, .L__func__.get_checksum_interval
	add	x1, x1, :lo12:.L__func__.get_checksum_interval
	bl	printk
	mov	w21, #1
	cmp	w19, #1
	b.ge	.LBB14_5
	b	.LBB14_7
.Lfunc_end14:
	.size	calculate_dmabuf_page_checksum, .Lfunc_end14-calculate_dmabuf_page_checksum
                                        // -- End function
	.globl	verify_dmabuf_page_checksum     // -- Begin function verify_dmabuf_page_checksum
	.p2align	2
	.type	verify_dmabuf_page_checksum,@function
verify_dmabuf_page_checksum:            // @verify_dmabuf_page_checksum
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-80]!           // 16-byte Folded Spill
	stp	x24, x23, [sp, #32]             // 16-byte Folded Spill
	ldr	x24, [x0, #152]
	stp	x20, x19, [sp, #64]             // 16-byte Folded Spill
	mov	x19, x1
	stp	x22, x21, [sp, #48]             // 16-byte Folded Spill
	mov	x22, x0
	ldr	w20, [x24, #216]
	adrp	x0, .L.str.12
	add	x0, x0, :lo12:.L.str.12
	adrp	x1, .L__func__.verify_dmabuf_page_checksum
	add	x1, x1, :lo12:.L__func__.verify_dmabuf_page_checksum
	mov	x2, x19
	mov	w3, w20
	stp	x26, x25, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	bl	dmabuf_systrace_begin
	ldr	x8, [x24, #224]
	cbz	x8, .LBB15_10
// %bb.1:
	sxtw	x21, w20
	lsl	x0, x21, #3
	bl	vzalloc
	cbz	x0, .LBB15_11
// %bb.2:
	mov	x20, x0
	mov	x0, x22
	mov	x1, x20
	mov	w2, w21
	bl	buffer_sgtable_page_merge
	cbnz	w0, .LBB15_12
// %bb.3:
	adrp	x8, swap_data_consistency_check_level
	ldr	w2, [x8, :lo12:swap_data_consistency_check_level]
	sub	w8, w2, #1
	cmp	w8, #3
	b.hs	.LBB15_13
// %bb.4:
	adrp	x9, .Lswitch.table.verify_dmabuf_page_checksum
	add	x9, x9, :lo12:.Lswitch.table.verify_dmabuf_page_checksum
	ldr	w23, [x9, w8, sxtw #2]
	cmp	w21, #1
	b.lt	.LBB15_14
.LBB15_5:
	mov	x25, xzr
	mov	w22, wzr
	and	x26, x21, #0xffffffff
.LBB15_6:                               // =>This Inner Loop Header: Depth=1
	ldr	x0, [x20, x25, lsl #3]
	mov	w1, #4096
	mov	w2, w23
	bl	calculate_checksum
	ldr	x8, [x24, #224]
	ldr	w8, [x8, x25, lsl #2]
	add	x25, x25, #1
	cmp	w0, w8
	cinc	w22, w22, ne
	cmp	x26, x25
	b.ne	.LBB15_6
// %bb.7:
	bl	get_mem_swap_debug_enable
	tbnz	w0, #0, .LBB15_15
.LBB15_8:
	mov	x0, x20
	bl	vfree
	ldr	x0, [x24, #224]
	bl	kvfree
	str	xzr, [x24, #224]
	strb	wzr, [x24, #220]
.LBB15_9:
	bl	dmabuf_systrace_end
	mov	w0, w22
	ldp	x20, x19, [sp, #64]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #48]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #32]             // 16-byte Folded Reload
	ldp	x26, x25, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #80             // 16-byte Folded Reload
	hint	#31
	ret
.LBB15_10:
	adrp	x0, .L.str.13
	add	x0, x0, :lo12:.L.str.13
	adrp	x1, .L__func__.verify_dmabuf_page_checksum
	add	x1, x1, :lo12:.L__func__.verify_dmabuf_page_checksum
	mov	x2, x19
	bl	printk
	mov	w22, #-22
	b	.LBB15_9
.LBB15_11:
	adrp	x0, .L.str.14
	add	x0, x0, :lo12:.L.str.14
	adrp	x1, .L__func__.verify_dmabuf_page_checksum
	add	x1, x1, :lo12:.L__func__.verify_dmabuf_page_checksum
	mov	w2, w21
	bl	printk
	mov	w22, #-12
	b	.LBB15_9
.LBB15_12:
	adrp	x0, .L.str.11
	add	x0, x0, :lo12:.L.str.11
	adrp	x1, .L__func__.verify_dmabuf_page_checksum
	add	x1, x1, :lo12:.L__func__.verify_dmabuf_page_checksum
	bl	printk
	mov	x0, x20
	bl	vfree
	mov	w22, #-22
	b	.LBB15_9
.LBB15_13:
	adrp	x0, .L.str.35
	add	x0, x0, :lo12:.L.str.35
	adrp	x1, .L__func__.get_checksum_interval
	add	x1, x1, :lo12:.L__func__.get_checksum_interval
	bl	printk
	mov	w23, #1
	cmp	w21, #1
	b.ge	.LBB15_5
.LBB15_14:
	mov	w22, wzr
	bl	get_mem_swap_debug_enable
	tbz	w0, #0, .LBB15_8
.LBB15_15:
	adrp	x0, .L.str.15
	add	x0, x0, :lo12:.L.str.15
	adrp	x1, .L__func__.verify_dmabuf_page_checksum
	add	x1, x1, :lo12:.L__func__.verify_dmabuf_page_checksum
	mov	x2, x19
	mov	w3, w21
	mov	w4, w22
	bl	printk
	b	.LBB15_8
.Lfunc_end15:
	.size	verify_dmabuf_page_checksum, .Lfunc_end15-verify_dmabuf_page_checksum
                                        // -- End function
	.globl	is_dmabuf_reclaim_enable        // -- Begin function is_dmabuf_reclaim_enable
	.p2align	2
	.type	is_dmabuf_reclaim_enable,@function
is_dmabuf_reclaim_enable:               // @is_dmabuf_reclaim_enable
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	adrp	x19, dmabuf_reclaim_enable_mutex
	add	x19, x19, :lo12:dmabuf_reclaim_enable_mutex
	mov	x29, sp
	mov	x0, x19
	bl	mutex_lock
	adrp	x8, dmabuf_reclaim_enable
	mov	x0, x19
	ldrb	w20, [x8, :lo12:dmabuf_reclaim_enable]
	bl	mutex_unlock
	mov	w0, w20
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	hint	#31
	ret
.Lfunc_end16:
	.size	is_dmabuf_reclaim_enable, .Lfunc_end16-is_dmabuf_reclaim_enable
                                        // -- End function
	.globl	dmabuf_reclaim                  // -- Begin function dmabuf_reclaim
	.p2align	2
	.type	dmabuf_reclaim,@function
dmabuf_reclaim:                         // @dmabuf_reclaim
// %bb.0:
	hint	#27
	sub	sp, sp, #112
	stp	x29, x30, [sp, #16]             // 16-byte Folded Spill
	add	x29, sp, #16
	stp	x28, x27, [sp, #32]             // 16-byte Folded Spill
	stp	x26, x25, [sp, #48]             // 16-byte Folded Spill
	stp	x24, x23, [sp, #64]             // 16-byte Folded Spill
	stp	x22, x21, [sp, #80]             // 16-byte Folded Spill
	stp	x20, x19, [sp, #96]             // 16-byte Folded Spill
	cbz	x0, .LBB17_20
// %bb.1:
	ldr	x8, [x0, #152]
	cbz	x8, .LBB17_20
// %bb.2:
	mov	x20, x0
	bl	is_dma_heap_dmabuf
	tbz	w0, #0, .LBB17_38
// %bb.3:
	mov	x0, x20
	bl	is_direct_reclaim_dmabuf
	tbz	w0, #0, .LBB17_39
// %bb.4:
	ldr	x0, [x20, #152]
	bl	buffer_extid_num_get
	cbz	w0, .LBB17_40
// %bb.5:
	mov	w22, w0
	ldr	x0, [x20, #152]
	bl	buffer_rwsem_get
	cbz	x0, .LBB17_41
// %bb.6:
	mov	x19, x0
	bl	down_write_killable
	cbnz	w0, .LBB17_42
// %bb.7:
	ldr	x0, [x20, #152]
	bl	buffer_lock_get
	cbz	x0, .LBB17_43
// %bb.8:
	mov	x21, x0
	bl	mutex_lock
	ldr	x0, [x20, #152]
	bl	buffer_reclaim_status_get
	tbz	w0, #0, .LBB17_13
.LBB17_9:
	mov	w23, wzr
.LBB17_10:
	mov	x0, x21
	bl	mutex_unlock
.LBB17_11:
	mov	x0, x19
	bl	up_write
.LBB17_12:
	mov	w0, w23
	ldp	x20, x19, [sp, #96]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #80]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #64]             // 16-byte Folded Reload
	ldp	x26, x25, [sp, #48]             // 16-byte Folded Reload
	ldp	x28, x27, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp, #16]             // 16-byte Folded Reload
	add	sp, sp, #112
	hint	#31
	ret
.LBB17_13:
	adrp	x24, :got:dev_suffix
	lsl	w22, w22, #12
	ldr	x24, [x24, :got_lo12:dev_suffix]
	ldr	x0, [x24]
	bl	strlen
	mov	x23, x0
	ldr	x0, [x20, #160]
	mov	x1, xzr
	bl	ww_mutex_lock
	add	x26, x20, #16
	ldr	x24, [x24]
	mov	x27, x26
.LBB17_14:                              // =>This Inner Loop Header: Depth=1
	ldr	x27, [x27]
	cmp	x27, x26
	b.eq	.LBB17_22
// %bb.15:                              //   in Loop: Header=BB17_14 Depth=1
	sub	x8, x27, #16
	ldr	x8, [x8, #8]
	ldr	x25, [x8, #80]
	cbz	x25, .LBB17_18
.LBB17_16:                              //   in Loop: Header=BB17_14 Depth=1
	mov	x0, x25
	bl	strlen
	cmp	x23, x0
	b.hi	.LBB17_19
// %bb.17:                              //   in Loop: Header=BB17_14 Depth=1
	sub	x8, x25, x23
	mov	x1, x24
	add	x0, x8, x0
	bl	strcmp
	cbz	w0, .LBB17_14
	b	.LBB17_19
.LBB17_18:                              //   in Loop: Header=BB17_14 Depth=1
	ldr	x25, [x8]
	cbnz	x25, .LBB17_16
.LBB17_19:
	ldr	x0, [x20, #160]
	bl	ww_mutex_unlock
	b	.LBB17_9
.LBB17_20:
	adrp	x0, .L.str.16
	add	x0, x0, :lo12:.L.str.16
.LBB17_21:
	adrp	x1, .L__func__.dmabuf_reclaim
	add	x1, x1, :lo12:.L__func__.dmabuf_reclaim
	bl	printk
	mov	w23, wzr
	b	.LBB17_12
.LBB17_22:
	ldr	x0, [x20, #160]
	bl	ww_mutex_unlock
	bl	get_dmabuf_diff_write_enable
	mov	w23, w0
	bl	get_mem_swap_debug_enable
	tbnz	w0, #0, .LBB17_71
// %bb.23:
	mov	x27, xzr
.LBB17_24:
	ldr	x8, [x20, #8]
	ldr	x8, [x8, #32]
	tbz	w23, #0, .LBB17_44
// %bb.25:
	cbz	x8, .LBB17_77
// %bb.26:
	ldr	x25, [x8, #48]
.LBB17_27:
	mov	x0, x20
	bl	is_dma_heap_dmabuf
	tbz	w0, #0, .LBB17_78
// %bb.28:
	ldr	x8, [x20, #152]
	cbz	x8, .LBB17_56
// %bb.29:
	ldr	x26, [x8]
.LBB17_30:
	adrp	x0, .L.str.31
	add	x0, x0, :lo12:.L.str.31
	adrp	x1, .L.str.24
	add	x1, x1, :lo12:.L.str.24
	mov	x2, x25
	bl	dmabuf_systrace_begin
	ldr	x0, [x20, #152]
	bl	buffer_extid_num_get
	cbz	w0, .LBB17_79
// %bb.31:
	mov	w8, w0
	mov	w28, w0
	lsl	x0, x8, #2
	mov	w1, #3264
	mov	w2, #-1
	bl	kvmalloc_node
	cbz	x0, .LBB17_84
// %bb.32:
	mov	x24, x0
	mov	x0, x20
	bl	try_to_unmap_dmabuf_page
	cbnz	w0, .LBB17_86
// %bb.33:
	ldr	x0, [x20, #152]
	bl	dma_heap_direct_flush_buffer_cache
	mov	x0, x20
	mov	x1, x24
	mov	w2, w28
	bl	calculate_diff_checksum
	cbnz	w0, .LBB17_90
// %bb.34:
	mov	x0, x26
	stur	w22, [x29, #-4]                 // 4-byte Folded Spill
	mov	x22, x27
	bl	get_diff_checksum_info
	cbz	x0, .LBB17_57
// %bb.35:
	mov	w1, w28
	mov	x2, x24
	mov	x27, x0
	bl	update_diff_checksum
	tbz	w0, #0, .LBB17_62
// %bb.36:
	adrp	x0, .L.str.50
	add	x0, x0, :lo12:.L.str.50
	adrp	x1, .L__func__.__dmabuf_diff_reclaim_changed_buffer
	add	x1, x1, :lo12:.L__func__.__dmabuf_diff_reclaim_changed_buffer
	mov	x2, x25
	mov	w3, w28
	bl	dmabuf_systrace_begin
	mov	x0, x20
	bl	dmabuf_page_swap_free_extid
	mov	x0, x20
	mov	x1, x25
	bl	__dmabuf_diff_reclaim_post
	cbz	w0, .LBB17_64
// %bb.37:
	mov	w23, w0
	adrp	x0, .L.str.52
	add	x0, x0, :lo12:.L.str.52
	adrp	x1, .L__func__.__dmabuf_diff_reclaim_changed_buffer
	add	x1, x1, :lo12:.L__func__.__dmabuf_diff_reclaim_changed_buffer
	mov	x2, x25
	bl	printk
	mov	x0, x26
	bl	get_diff_checksum_info
	bl	remove_diff_checksum
	b	.LBB17_95
.LBB17_38:
	adrp	x0, .L.str.17
	add	x0, x0, :lo12:.L.str.17
	b	.LBB17_21
.LBB17_39:
	adrp	x0, .L.str.18
	add	x0, x0, :lo12:.L.str.18
	b	.LBB17_21
.LBB17_40:
	adrp	x0, .L.str.19
	add	x0, x0, :lo12:.L.str.19
	b	.LBB17_21
.LBB17_41:
	adrp	x0, .L.str.20
	add	x0, x0, :lo12:.L.str.20
	b	.LBB17_21
.LBB17_42:
	mov	w2, w0
	adrp	x0, .L.str.21
	add	x0, x0, :lo12:.L.str.21
	adrp	x1, .L__func__.dmabuf_reclaim
	add	x1, x1, :lo12:.L__func__.dmabuf_reclaim
	bl	printk
	mov	w23, wzr
	b	.LBB17_12
.LBB17_43:
	adrp	x0, .L.str.22
	add	x0, x0, :lo12:.L.str.22
	adrp	x1, .L__func__.dmabuf_reclaim
	add	x1, x1, :lo12:.L__func__.dmabuf_reclaim
	bl	printk
	mov	w23, wzr
	b	.LBB17_11
.LBB17_44:
	cbz	x8, .LBB17_80
// %bb.45:
	ldr	x24, [x8, #48]
.LBB17_46:
	adrp	x0, .L.str.31
	add	x0, x0, :lo12:.L.str.31
	adrp	x1, .L.str.25
	add	x1, x1, :lo12:.L.str.25
	mov	x2, x24
	bl	dmabuf_systrace_begin
	bl	get_dmabuf_diff_write_enable
	tbz	w0, #0, .LBB17_49
// %bb.47:
	adrp	x0, .L.str.58
	add	x0, x0, :lo12:.L.str.58
	bl	dmabuf_systrace_begin
	mov	x0, x20
	bl	dmabuf_page_swap_alloc_extid
	mov	w23, w0
	cmn	w0, #28
	b.eq	.LBB17_69
.LBB17_48:
	bl	dmabuf_systrace_end
	b	.LBB17_50
.LBB17_49:
	mov	x0, x20
	bl	dmabuf_page_swap_alloc_extid
	mov	w23, w0
.LBB17_50:
	cbnz	w23, .LBB17_81
// %bb.51:
	mov	x0, x20
	bl	try_to_unmap_dmabuf_page
	cbnz	w0, .LBB17_85
// %bb.52:
	ldr	x0, [x20, #152]
	bl	dma_heap_direct_flush_buffer_cache
	adrp	x8, swap_data_consistency_check_level
	ldr	w8, [x8, :lo12:swap_data_consistency_check_level]
	cbnz	w8, .LBB17_60
.LBB17_53:
	mov	x0, x20
	bl	dmabuf_page_swap_out
	cbnz	w0, .LBB17_87
// %bb.54:
	ldr	x0, [x20, #152]
	bl	buffer_free_sgtable
	mov	w23, w0
	cbz	w0, .LBB17_66
// %bb.55:
	adrp	x0, .L.str.63
	add	x0, x0, :lo12:.L.str.63
	b	.LBB17_88
.LBB17_56:
	mov	x26, #-1
	b	.LBB17_30
.LBB17_57:
	adrp	x0, .L.str.50
	add	x0, x0, :lo12:.L.str.50
	adrp	x1, .L__func__.__dmabuf_diff_reclaim_new_buffer
	add	x1, x1, :lo12:.L__func__.__dmabuf_diff_reclaim_new_buffer
	mov	x2, x25
	mov	w3, w28
	bl	dmabuf_systrace_begin
	mov	x0, x25
	mov	x1, x26
	mov	w2, w28
	mov	x3, x24
	bl	add_diff_checksum
	cbnz	w0, .LBB17_92
// %bb.58:
	mov	x0, x26
	mov	x27, x22
	bl	get_diff_checksum_info
	mov	x26, x0
	mov	x0, x20
	mov	x1, x25
	bl	__dmabuf_diff_reclaim_post
	ldur	w22, [x29, #-4]                 // 4-byte Folded Reload
	mov	w23, w0
	cbnz	w0, .LBB17_93
// %bb.59:
	str	wzr, [x26, #16]
	bl	dmabuf_systrace_end
	b	.LBB17_65
.LBB17_60:
	mov	x0, x20
	bl	calculate_dmabuf_page_checksum
	cbz	w0, .LBB17_53
// %bb.61:
	mov	w3, w0
	adrp	x0, .L.str.56
	add	x0, x0, :lo12:.L.str.56
	adrp	x1, .L.str.25
	add	x1, x1, :lo12:.L.str.25
	mov	x2, x24
	bl	printk
	b	.LBB17_53
.LBB17_62:
	adrp	x0, .L.str.59
	add	x0, x0, :lo12:.L.str.59
	adrp	x1, .L__func__.__dmabuf_reclaim_without_io
	add	x1, x1, :lo12:.L__func__.__dmabuf_reclaim_without_io
	mov	x2, x25
	bl	dmabuf_systrace_begin
	adrp	x8, swap_data_consistency_check_level
	ldr	w8, [x8, :lo12:swap_data_consistency_check_level]
	cbnz	w8, .LBB17_75
.LBB17_63:
	ldr	x0, [x20, #152]
	bl	buffer_free_sgtable
	cbnz	w0, .LBB17_94
.LBB17_64:
	bl	dmabuf_systrace_end
	str	wzr, [x27, #16]
	mov	x27, x22
	ldur	w22, [x29, #-4]                 // 4-byte Folded Reload
	mov	w23, wzr
.LBB17_65:
	mov	x0, x24
	bl	kvfree
.LBB17_66:
	bl	dmabuf_systrace_end
	cbnz	w23, .LBB17_73
// %bb.67:
	bl	get_mem_swap_debug_enable
	tbnz	w0, #0, .LBB17_74
.LBB17_68:
	ldr	x0, [x20, #152]
	mov	w1, #1
	bl	buffer_reclaim_status_set
	b	.LBB17_9
.LBB17_69:
	mov	w0, #8192
	bl	free_in_mem_diff_checksum
	mov	x0, x20
	bl	dmabuf_page_swap_alloc_extid
	mov	w23, w0
	cmn	w0, #28
	b.ne	.LBB17_48
// %bb.70:
	mov	w0, #8192
	bl	free_in_mem_diff_checksum
	b	.LBB17_48
.LBB17_71:
	bl	ktime_get
	mov	x8, #63439
	lsr	x9, x0, #3
	movk	x8, #58195, lsl #16
	ldr	x10, [x20, #8]
	movk	x8, #39845, lsl #32
	lsr	w22, w22, #10
	movk	x8, #8388, lsl #48
	umulh	x9, x9, x8
	ldr	x8, [x10, #32]
	lsr	x27, x9, #4
	cbnz	x8, .LBB17_82
// %bb.72:
	adrp	x0, .L.str.2
	add	x0, x0, :lo12:.L.str.2
	adrp	x1, .L__func__.get_ino_from_dmabuf
	add	x1, x1, :lo12:.L__func__.get_ino_from_dmabuf
	bl	printk
	mov	x2, xzr
	b	.LBB17_83
.LBB17_73:
	adrp	x0, .L.str.26
	add	x0, x0, :lo12:.L.str.26
	adrp	x1, .L__func__.dmabuf_reclaim
	add	x1, x1, :lo12:.L__func__.dmabuf_reclaim
	mov	w2, w23
	bl	printk
	b	.LBB17_10
.LBB17_74:
	bl	ktime_get
	mov	x8, #63439
	lsr	x9, x0, #3
	movk	x8, #58195, lsl #16
	adrp	x0, .L.str.27
	add	x0, x0, :lo12:.L.str.27
	movk	x8, #39845, lsl #32
	movk	x8, #8388, lsl #48
	adrp	x1, .L__func__.dmabuf_reclaim
	add	x1, x1, :lo12:.L__func__.dmabuf_reclaim
	mov	w2, w22
	umulh	x8, x9, x8
	lsr	x8, x8, #4
	sub	x3, x8, x27
	bl	printk
	b	.LBB17_68
.LBB17_75:
	mov	x0, x20
	bl	calculate_dmabuf_page_checksum
	cbz	w0, .LBB17_63
// %bb.76:
	mov	w3, w0
	adrp	x0, .L.str.56
	add	x0, x0, :lo12:.L.str.56
	adrp	x1, .L__func__.__dmabuf_reclaim_without_io
	add	x1, x1, :lo12:.L__func__.__dmabuf_reclaim_without_io
	mov	x2, x25
	bl	printk
	b	.LBB17_63
.LBB17_77:
	adrp	x0, .L.str.2
	add	x0, x0, :lo12:.L.str.2
	adrp	x1, .L__func__.get_ino_from_dmabuf
	add	x1, x1, :lo12:.L__func__.get_ino_from_dmabuf
	bl	printk
	mov	x25, xzr
	b	.LBB17_27
.LBB17_78:
	adrp	x0, .L.str.4
	add	x0, x0, :lo12:.L.str.4
	adrp	x1, .L__func__.get_magic_from_dmabuf
	add	x1, x1, :lo12:.L__func__.get_magic_from_dmabuf
	bl	printk
	mov	x26, #-1
	b	.LBB17_30
.LBB17_79:
	adrp	x0, .L.str.36
	add	x0, x0, :lo12:.L.str.36
	adrp	x1, .L.str.24
	add	x1, x1, :lo12:.L.str.24
	mov	x2, x25
	bl	printk
	mov	w23, #-22
	b	.LBB17_66
.LBB17_80:
	adrp	x0, .L.str.2
	add	x0, x0, :lo12:.L.str.2
	adrp	x1, .L__func__.get_ino_from_dmabuf
	add	x1, x1, :lo12:.L__func__.get_ino_from_dmabuf
	bl	printk
	mov	x24, xzr
	b	.LBB17_46
.LBB17_81:
	adrp	x0, .L.str.61
	add	x0, x0, :lo12:.L.str.61
	adrp	x1, .L.str.25
	add	x1, x1, :lo12:.L.str.25
	mov	w2, w23
	bl	printk
	b	.LBB17_66
.LBB17_82:
	ldr	x2, [x8, #48]
.LBB17_83:
	adrp	x8, .L.str.25
	add	x8, x8, :lo12:.L.str.25
	adrp	x9, .L.str.24
	add	x9, x9, :lo12:.L.str.24
	tst	w23, #0x1
	adrp	x0, .L.str.23
	add	x0, x0, :lo12:.L.str.23
	csel	x4, x9, x8, ne
	adrp	x1, .L__func__.dmabuf_reclaim
	add	x1, x1, :lo12:.L__func__.dmabuf_reclaim
	mov	w3, w22
	bl	printk
	b	.LBB17_24
.LBB17_84:
	adrp	x0, .L.str.37
	add	x0, x0, :lo12:.L.str.37
	adrp	x1, .L.str.24
	add	x1, x1, :lo12:.L.str.24
	bl	printk
	mov	w23, #-12
	b	.LBB17_66
.LBB17_85:
	mov	w23, w0
	adrp	x0, .L.str.38
	add	x0, x0, :lo12:.L.str.38
	adrp	x1, .L.str.25
	add	x1, x1, :lo12:.L.str.25
	bl	printk
	b	.LBB17_89
.LBB17_86:
	mov	w23, w0
	adrp	x0, .L.str.38
	add	x0, x0, :lo12:.L.str.38
	adrp	x1, .L.str.24
	add	x1, x1, :lo12:.L.str.24
	bl	printk
	b	.LBB17_65
.LBB17_87:
	mov	w23, w0
	adrp	x0, .L.str.62
	add	x0, x0, :lo12:.L.str.62
.LBB17_88:
	adrp	x1, .L.str.25
	add	x1, x1, :lo12:.L.str.25
	bl	printk
	mov	x0, x20
	bl	try_to_map_dmabuf_page
.LBB17_89:
	mov	x0, x20
	bl	dmabuf_page_swap_free_extid
	b	.LBB17_66
.LBB17_90:
	mov	w23, w0
	adrp	x0, .L.str.39
	add	x0, x0, :lo12:.L.str.39
	adrp	x1, .L.str.24
	add	x1, x1, :lo12:.L.str.24
	bl	printk
.LBB17_91:
	mov	x0, x20
	bl	try_to_map_dmabuf_page
	b	.LBB17_65
.LBB17_92:
	mov	w23, w0
	adrp	x0, .L.str.51
	add	x0, x0, :lo12:.L.str.51
	adrp	x1, .L__func__.__dmabuf_diff_reclaim_new_buffer
	add	x1, x1, :lo12:.L__func__.__dmabuf_diff_reclaim_new_buffer
	mov	x2, x25
	mov	x27, x22
	bl	printk
	ldur	w22, [x29, #-4]                 // 4-byte Folded Reload
	bl	dmabuf_systrace_end
	b	.LBB17_91
.LBB17_93:
	adrp	x0, .L.str.52
	add	x0, x0, :lo12:.L.str.52
	adrp	x1, .L__func__.__dmabuf_diff_reclaim_new_buffer
	add	x1, x1, :lo12:.L__func__.__dmabuf_diff_reclaim_new_buffer
	mov	x2, x25
	bl	printk
	mov	x0, x26
	bl	remove_diff_checksum
	bl	dmabuf_systrace_end
	b	.LBB17_91
.LBB17_94:
	mov	w23, w0
	adrp	x0, .L.str.60
	add	x0, x0, :lo12:.L.str.60
	adrp	x1, .L__func__.__dmabuf_reclaim_without_io
	add	x1, x1, :lo12:.L__func__.__dmabuf_reclaim_without_io
	bl	printk
.LBB17_95:
	bl	dmabuf_systrace_end
	mov	x27, x22
	ldur	w22, [x29, #-4]                 // 4-byte Folded Reload
	b	.LBB17_91
.Lfunc_end17:
	.size	dmabuf_reclaim, .Lfunc_end17-dmabuf_reclaim
                                        // -- End function
	.globl	mm_dmabuf_assign_reclaim        // -- Begin function mm_dmabuf_assign_reclaim
	.p2align	2
	.type	mm_dmabuf_assign_reclaim,@function
mm_dmabuf_assign_reclaim:               // @mm_dmabuf_assign_reclaim
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	mov	x19, x0
	bl	get_dma_buf_from_ino
	cbz	x0, .LBB18_3
// %bb.1:
	mov	x20, x0
	bl	dmabuf_reclaim
	mov	w19, w0
	mov	x0, x20
	bl	dma_buf_put
.LBB18_2:
	mov	w0, w19
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	hint	#31
	ret
.LBB18_3:
	adrp	x0, .L.str.28
	add	x0, x0, :lo12:.L.str.28
	adrp	x1, .L__func__.mm_dmabuf_assign_reclaim
	add	x1, x1, :lo12:.L__func__.mm_dmabuf_assign_reclaim
	mov	x2, x19
	bl	printk
	mov	w19, wzr
	b	.LBB18_2
.Lfunc_end18:
	.size	mm_dmabuf_assign_reclaim, .Lfunc_end18-mm_dmabuf_assign_reclaim
                                        // -- End function
	.globl	dmabuf_resume                   // -- Begin function dmabuf_resume
	.p2align	2
	.type	dmabuf_resume,@function
dmabuf_resume:                          // @dmabuf_resume
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-80]!           // 16-byte Folded Spill
	stp	x26, x25, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x24, x23, [sp, #32]             // 16-byte Folded Spill
	stp	x22, x21, [sp, #48]             // 16-byte Folded Spill
	stp	x20, x19, [sp, #64]             // 16-byte Folded Spill
	cbz	x0, .LBB19_39
// %bb.1:
	ldr	x8, [x0, #152]
	cbz	x8, .LBB19_39
// %bb.2:
	mov	x22, x0
	mov	x21, x1
	bl	is_dma_heap_dmabuf
	tbz	w0, #0, .LBB19_41
// %bb.3:
	mov	x0, x22
	bl	is_direct_reclaim_dmabuf
	tbz	w0, #0, .LBB19_43
// %bb.4:
	ldr	x0, [x22, #152]
	bl	buffer_rwsem_get
	cbz	x0, .LBB19_45
// %bb.5:
	mov	x19, x0
	bl	down_write_killable
	cbnz	w0, .LBB19_46
// %bb.6:
	ldr	x0, [x22, #152]
	bl	buffer_lock_get
	cbz	x0, .LBB19_47
// %bb.7:
	mov	x20, x0
	bl	mutex_lock
	ldr	x0, [x22, #152]
	bl	buffer_reclaim_status_get
	tbz	w0, #0, .LBB19_23
// %bb.8:
	ldr	x8, [x22, #8]
	ldr	x8, [x8, #32]
	cbz	x8, .LBB19_48
// %bb.9:
	ldr	x25, [x8, #48]
.LBB19_10:
	adrp	x0, .L.str.31
	add	x0, x0, :lo12:.L.str.31
	adrp	x1, .L__func__.__dmabuf_resume
	add	x1, x1, :lo12:.L__func__.__dmabuf_resume
	mov	x2, x25
	ldr	w23, [x22]
	bl	dmabuf_systrace_begin
	bl	get_mem_swap_debug_enable
	tbnz	w0, #0, .LBB19_49
// %bb.11:
	mov	x26, xzr
.LBB19_12:
	ldr	x0, [x22, #152]
	bl	buffer_alloc_sgtable
	cbnz	w0, .LBB19_50
// %bb.13:
	mov	x0, x22
	bl	dmabuf_page_swap_in
	cbnz	w0, .LBB19_51
// %bb.14:
	adrp	x8, swap_data_consistency_check_level
	ldr	w8, [x8, :lo12:swap_data_consistency_check_level]
	cbnz	w8, .LBB19_25
.LBB19_15:
	ldr	x0, [x22, #152]
	bl	dma_heap_direct_flush_buffer_cache
	mov	x0, x22
	bl	try_to_map_dmabuf_page
	cbnz	w0, .LBB19_52
// %bb.16:
	bl	get_dmabuf_diff_write_enable
	tbz	w0, #0, .LBB19_29
// %bb.17:
	mov	x0, x22
	bl	is_dma_heap_dmabuf
	tbz	w0, #0, .LBB19_57
// %bb.18:
	ldr	x8, [x22, #152]
	cbz	x8, .LBB19_44
// %bb.19:
	ldr	x0, [x8]
.LBB19_20:
	bl	get_diff_checksum_info
	cbz	x0, .LBB19_42
// %bb.21:
	mov	w8, #1
	mov	w24, wzr
	str	w8, [x0, #16]
	bl	get_mem_swap_debug_enable
	tbz	w0, #0, .LBB19_31
.LBB19_22:
	bl	ktime_get
	mov	x8, #63439
	lsr	x9, x0, #3
	movk	x8, #58195, lsl #16
	lsr	w2, w23, #10
	movk	x8, #39845, lsl #32
	adrp	x0, .L.str.70
	add	x0, x0, :lo12:.L.str.70
	movk	x8, #8388, lsl #48
	adrp	x1, .L__func__.__dmabuf_resume
	add	x1, x1, :lo12:.L__func__.__dmabuf_resume
	umulh	x8, x9, x8
	lsr	x8, x8, #4
	sub	x3, x8, x26
	bl	printk
	bl	dmabuf_systrace_end
	cbz	w24, .LBB19_32
	b	.LBB19_55
.LBB19_23:
	cbz	x21, .LBB19_35
.LBB19_24:
	mov	w8, #1
	mov	w24, wzr
	str	w8, [x21]
	b	.LBB19_36
.LBB19_25:
	ldr	x8, [x22, #152]
	cbz	x8, .LBB19_56
// %bb.26:
	ldrb	w8, [x8, #220]
	cbz	w8, .LBB19_15
// %bb.27:
	mov	x0, x22
	mov	x1, x25
	bl	verify_dmabuf_page_checksum
	cbz	w0, .LBB19_15
// %bb.28:
	adrp	x0, .L.str.67
	add	x0, x0, :lo12:.L.str.67
	adrp	x1, .L__func__.__dmabuf_resume
	add	x1, x1, :lo12:.L__func__.__dmabuf_resume
	mov	x2, x25
	bl	printk
	adrp	x0, .L.str.34
	add	x0, x0, :lo12:.L.str.34
	mov	w1, #1140
	mov	w2, #9
	mov	x3, xzr
	bl	warn_slowpath_fmt
	b	.LBB19_15
.LBB19_29:
	mov	x0, x22
	bl	dmabuf_page_swap_free_extid
	mov	w24, w0
	cbnz	w0, .LBB19_58
// %bb.30:
	bl	get_mem_swap_debug_enable
	tbnz	w0, #0, .LBB19_22
.LBB19_31:
	bl	dmabuf_systrace_end
	cbnz	w24, .LBB19_55
.LBB19_32:
	cbz	x21, .LBB19_35
// %bb.33:
	ldr	x0, [x22, #152]
	bl	buffer_reclaim_status_get
	tbz	w0, #0, .LBB19_24
// %bb.34:
	mov	w24, wzr
	str	wzr, [x21]
	b	.LBB19_36
.LBB19_35:
	mov	w24, wzr
.LBB19_36:
	mov	x0, x20
	bl	mutex_unlock
.LBB19_37:
	mov	x0, x19
	bl	up_write
.LBB19_38:
	mov	w0, w24
	ldp	x20, x19, [sp, #64]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #48]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #32]             // 16-byte Folded Reload
	ldp	x26, x25, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #80             // 16-byte Folded Reload
	hint	#31
	ret
.LBB19_39:
	adrp	x0, .L.str.16
	add	x0, x0, :lo12:.L.str.16
.LBB19_40:
	adrp	x1, .L__func__.dmabuf_resume
	add	x1, x1, :lo12:.L__func__.dmabuf_resume
	bl	printk
	mov	w24, wzr
	b	.LBB19_38
.LBB19_41:
	adrp	x0, .L.str.17
	add	x0, x0, :lo12:.L.str.17
	b	.LBB19_40
.LBB19_42:
	mov	w24, wzr
	bl	get_mem_swap_debug_enable
	tbz	w0, #0, .LBB19_31
	b	.LBB19_22
.LBB19_43:
	adrp	x0, .L.str.18
	add	x0, x0, :lo12:.L.str.18
	b	.LBB19_40
.LBB19_44:
	mov	x0, #-1
	b	.LBB19_20
.LBB19_45:
	adrp	x0, .L.str.20
	add	x0, x0, :lo12:.L.str.20
	b	.LBB19_40
.LBB19_46:
	mov	w2, w0
	adrp	x0, .L.str.21
	add	x0, x0, :lo12:.L.str.21
	adrp	x1, .L__func__.dmabuf_resume
	add	x1, x1, :lo12:.L__func__.dmabuf_resume
	bl	printk
	mov	w24, wzr
	b	.LBB19_38
.LBB19_47:
	adrp	x0, .L.str.22
	add	x0, x0, :lo12:.L.str.22
	adrp	x1, .L__func__.dmabuf_resume
	add	x1, x1, :lo12:.L__func__.dmabuf_resume
	bl	printk
	mov	w24, wzr
	b	.LBB19_37
.LBB19_48:
	adrp	x0, .L.str.2
	add	x0, x0, :lo12:.L.str.2
	adrp	x1, .L__func__.get_ino_from_dmabuf
	add	x1, x1, :lo12:.L__func__.get_ino_from_dmabuf
	bl	printk
	mov	x25, xzr
	b	.LBB19_10
.LBB19_49:
	bl	ktime_get
	mov	x8, #63439
	lsr	x9, x0, #3
	movk	x8, #58195, lsl #16
	adrp	x0, .L.str.64
	add	x0, x0, :lo12:.L.str.64
	movk	x8, #39845, lsl #32
	movk	x8, #8388, lsl #48
	adrp	x1, .L__func__.__dmabuf_resume
	add	x1, x1, :lo12:.L__func__.__dmabuf_resume
	mov	x2, x25
	mov	w3, w23
	umulh	x8, x9, x8
	lsr	x26, x8, #4
	bl	printk
	b	.LBB19_12
.LBB19_50:
	adrp	x0, .L.str.65
	add	x0, x0, :lo12:.L.str.65
	adrp	x1, .L__func__.__dmabuf_resume
	add	x1, x1, :lo12:.L__func__.__dmabuf_resume
	bl	printk
	mov	w24, #-22
	b	.LBB19_54
.LBB19_51:
	mov	w24, w0
	adrp	x0, .L.str.66
	add	x0, x0, :lo12:.L.str.66
	b	.LBB19_53
.LBB19_52:
	mov	w24, w0
	adrp	x0, .L.str.68
	add	x0, x0, :lo12:.L.str.68
.LBB19_53:
	adrp	x1, .L__func__.__dmabuf_resume
	add	x1, x1, :lo12:.L__func__.__dmabuf_resume
	bl	printk
	ldr	x0, [x22, #152]
	bl	buffer_free_sgtable
.LBB19_54:
	bl	dmabuf_systrace_end
.LBB19_55:
	adrp	x0, .L.str.29
	add	x0, x0, :lo12:.L.str.29
	adrp	x1, .L__func__.dmabuf_resume
	add	x1, x1, :lo12:.L__func__.dmabuf_resume
	mov	w2, w24
	bl	printk
	b	.LBB19_36
.LBB19_56:
	adrp	x0, .L.str.7
	add	x0, x0, :lo12:.L.str.7
	adrp	x1, .L__func__.is_buffer_checksum_valid
	add	x1, x1, :lo12:.L__func__.is_buffer_checksum_valid
	bl	printk
	b	.LBB19_15
.LBB19_57:
	adrp	x0, .L.str.4
	add	x0, x0, :lo12:.L.str.4
	adrp	x1, .L__func__.get_magic_from_dmabuf
	add	x1, x1, :lo12:.L__func__.get_magic_from_dmabuf
	bl	printk
	mov	x0, #-1
	b	.LBB19_20
.LBB19_58:
	adrp	x0, .L.str.69
	add	x0, x0, :lo12:.L.str.69
	adrp	x1, .L__func__.__dmabuf_resume
	add	x1, x1, :lo12:.L__func__.__dmabuf_resume
	bl	printk
	bl	get_mem_swap_debug_enable
	tbz	w0, #0, .LBB19_31
	b	.LBB19_22
.Lfunc_end19:
	.size	dmabuf_resume, .Lfunc_end19-dmabuf_resume
                                        // -- End function
	.globl	dmabuf_resume_get_para          // -- Begin function dmabuf_resume_get_para
	.p2align	2
	.type	dmabuf_resume_get_para,@function
dmabuf_resume_get_para:                 // @dmabuf_resume_get_para
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	mov	x22, x1
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	mov	x20, x0
	ldr	w1, [x1]
	adrp	x0, .L.str.30
	add	x0, x0, :lo12:.L.str.30
	stp	x24, x23, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	mov	x21, x2
	bl	dmabuf_systrace_begin
	cbz	x20, .LBB20_16
// %bb.1:
	ldr	x8, [x20, #152]
	cbz	x8, .LBB20_16
// %bb.2:
	mov	x0, x20
	bl	is_dma_heap_dmabuf
	tbz	w0, #0, .LBB20_18
// %bb.3:
	mov	x0, x20
	bl	is_direct_reclaim_dmabuf
	tbz	w0, #0, .LBB20_19
// %bb.4:
	ldr	x0, [x20, #152]
	bl	buffer_rwsem_get
	cbz	x0, .LBB20_20
// %bb.5:
	mov	x19, x0
	bl	down_write_trylock
	cbnz	w0, .LBB20_8
.LBB20_6:
	mov	w21, #-22
.LBB20_7:
	bl	dmabuf_systrace_end
	mov	w0, w21
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	hint	#31
	ret
.LBB20_8:
	ldr	x0, [x20, #152]
	bl	buffer_lock_get
	cbz	x0, .LBB20_21
// %bb.9:
	mov	x23, x0
	bl	mutex_lock
	ldr	x0, [x20, #152]
	bl	buffer_reclaim_status_get
	tbz	w0, #0, .LBB20_13
// %bb.10:
	ldr	w1, [x22]
	adrp	x0, .L.str.71
	add	x0, x0, :lo12:.L.str.71
	bl	dmabuf_systrace_begin
	ldr	x0, [x20, #152]
	bl	buffer_alloc_sgtable
	mov	w24, w0
	bl	dmabuf_systrace_end
	cbnz	w24, .LBB20_22
// %bb.11:
	mov	x0, x20
	mov	x1, x22
	mov	x2, x21
	bl	dmabuf_page_swap_get_para
	mov	w21, w0
	cbz	w0, .LBB20_7
// %bb.12:
	adrp	x0, .L.str.72
	add	x0, x0, :lo12:.L.str.72
	adrp	x1, .L__func__.__dmabuf_resume_get_para
	add	x1, x1, :lo12:.L__func__.__dmabuf_resume_get_para
	bl	printk
	ldr	x0, [x20, #152]
	bl	buffer_free_sgtable
	b	.LBB20_23
.LBB20_13:
	mov	w21, #-22
.LBB20_14:
	mov	x0, x23
	bl	mutex_unlock
.LBB20_15:
	mov	x0, x19
	bl	up_write
	b	.LBB20_7
.LBB20_16:
	adrp	x0, .L.str.16
	add	x0, x0, :lo12:.L.str.16
.LBB20_17:
	adrp	x1, .L__func__.dmabuf_resume_get_para
	add	x1, x1, :lo12:.L__func__.dmabuf_resume_get_para
	bl	printk
	b	.LBB20_6
.LBB20_18:
	adrp	x0, .L.str.17
	add	x0, x0, :lo12:.L.str.17
	b	.LBB20_17
.LBB20_19:
	adrp	x0, .L.str.18
	add	x0, x0, :lo12:.L.str.18
	b	.LBB20_17
.LBB20_20:
	adrp	x0, .L.str.20
	add	x0, x0, :lo12:.L.str.20
	b	.LBB20_17
.LBB20_21:
	adrp	x0, .L.str.22
	add	x0, x0, :lo12:.L.str.22
	adrp	x1, .L__func__.dmabuf_resume_get_para
	add	x1, x1, :lo12:.L__func__.dmabuf_resume_get_para
	bl	printk
	mov	w21, #-22
	b	.LBB20_15
.LBB20_22:
	adrp	x0, .L.str.65
	add	x0, x0, :lo12:.L.str.65
	adrp	x1, .L__func__.__dmabuf_resume_get_para
	add	x1, x1, :lo12:.L__func__.__dmabuf_resume_get_para
	bl	printk
	mov	w21, #-22
.LBB20_23:
	adrp	x0, .L.str.29
	add	x0, x0, :lo12:.L.str.29
	adrp	x1, .L__func__.dmabuf_resume_get_para
	add	x1, x1, :lo12:.L__func__.dmabuf_resume_get_para
	mov	w2, w21
	bl	printk
	b	.LBB20_14
.Lfunc_end20:
	.size	dmabuf_resume_get_para, .Lfunc_end20-dmabuf_resume_get_para
                                        // -- End function
	.globl	mm_dmabuf_assign_resume         // -- Begin function mm_dmabuf_assign_resume
	.p2align	2
	.type	mm_dmabuf_assign_resume,@function
mm_dmabuf_assign_resume:                // @mm_dmabuf_assign_resume
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-48]!           // 16-byte Folded Spill
	str	x21, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	stp	x20, x19, [sp, #32]             // 16-byte Folded Spill
	mov	x20, x1
	mov	x19, x0
	bl	get_dma_buf_from_ino
	cbz	x0, .LBB21_3
// %bb.1:
	mov	x1, x20
	mov	x21, x0
	bl	dmabuf_resume
	mov	w19, w0
	mov	x0, x21
	bl	dma_buf_put
.LBB21_2:
	mov	w0, w19
	ldr	x21, [sp, #16]                  // 8-byte Folded Reload
	ldp	x20, x19, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #48             // 16-byte Folded Reload
	hint	#31
	ret
.LBB21_3:
	adrp	x0, .L.str.28
	add	x0, x0, :lo12:.L.str.28
	adrp	x1, .L__func__.mm_dmabuf_assign_resume
	add	x1, x1, :lo12:.L__func__.mm_dmabuf_assign_resume
	mov	x2, x19
	bl	printk
	mov	w19, wzr
	b	.LBB21_2
.Lfunc_end21:
	.size	mm_dmabuf_assign_resume, .Lfunc_end21-mm_dmabuf_assign_resume
                                        // -- End function
	.globl	dmabuf_resume_post_io           // -- Begin function dmabuf_resume_post_io
	.p2align	2
	.type	dmabuf_resume_post_io,@function
dmabuf_resume_post_io:                  // @dmabuf_resume_post_io
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-48]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #32]             // 16-byte Folded Spill
	mov	x20, x1
	str	x21, [sp, #16]                  // 8-byte Folded Spill
	mov	w21, w2
	mov	x19, x0
	adrp	x0, .L.str.31
	add	x0, x0, :lo12:.L.str.31
	adrp	x1, .L__func__.dmabuf_resume_post_io
	add	x1, x1, :lo12:.L__func__.dmabuf_resume_post_io
	mov	x2, x20
	mov	x29, sp
	bl	dmabuf_systrace_begin
	mov	x0, x19
	bl	is_direct_reclaim_dmabuf
	tbz	w0, #0, .LBB22_14
// %bb.1:
	ldr	x0, [x19, #152]
	bl	buffer_reclaim_status_get
	tbz	w0, #0, .LBB22_14
// %bb.2:
	cbnz	w21, .LBB22_15
// %bb.3:
	adrp	x8, swap_data_consistency_check_level
	ldr	w8, [x8, :lo12:swap_data_consistency_check_level]
	cbnz	w8, .LBB22_8
.LBB22_4:
	ldr	x0, [x19, #152]
	bl	dma_heap_direct_flush_buffer_cache
	mov	x0, x19
	bl	try_to_map_dmabuf_page
	cbnz	w0, .LBB22_16
// %bb.5:
	bl	get_dmabuf_diff_write_enable
	tbz	w0, #0, .LBB22_12
// %bb.6:
	mov	w21, wzr
.LBB22_7:
	mov	x0, x19
	bl	dmabuf_release_lock
	mov	x0, x19
	bl	dma_buf_put
	bl	dmabuf_systrace_end
	ldp	x20, x19, [sp, #32]             // 16-byte Folded Reload
	mov	w0, w21
	ldr	x21, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #48             // 16-byte Folded Reload
	hint	#31
	ret
.LBB22_8:
	ldr	x8, [x19, #152]
	cbz	x8, .LBB22_19
// %bb.9:
	ldrb	w8, [x8, #220]
	cbz	w8, .LBB22_4
// %bb.10:
	mov	x0, x19
	mov	x1, x20
	bl	verify_dmabuf_page_checksum
	cbz	w0, .LBB22_4
// %bb.11:
	adrp	x0, .L.str.67
	add	x0, x0, :lo12:.L.str.67
	adrp	x1, .L__func__.__dmabuf_resume_post_io
	add	x1, x1, :lo12:.L__func__.__dmabuf_resume_post_io
	mov	x2, x20
	bl	printk
	adrp	x0, .L.str.34
	add	x0, x0, :lo12:.L.str.34
	mov	w1, #1228
	mov	w2, #9
	mov	x3, xzr
	bl	warn_slowpath_fmt
	b	.LBB22_4
.LBB22_12:
	mov	x0, x19
	bl	dmabuf_page_swap_free_extid
	mov	w21, w0
	cbz	w0, .LBB22_7
// %bb.13:
	adrp	x0, .L.str.69
	add	x0, x0, :lo12:.L.str.69
	adrp	x1, .L__func__.__dmabuf_resume_post_io
	add	x1, x1, :lo12:.L__func__.__dmabuf_resume_post_io
	bl	printk
	b	.LBB22_18
.LBB22_14:
	mov	w21, #-22
	b	.LBB22_18
.LBB22_15:
	adrp	x0, .L.str.73
	add	x0, x0, :lo12:.L.str.73
	adrp	x1, .L__func__.__dmabuf_resume_post_io
	add	x1, x1, :lo12:.L__func__.__dmabuf_resume_post_io
	mov	x2, x20
	bl	printk
	mov	w21, #-22
	b	.LBB22_17
.LBB22_16:
	mov	w21, w0
	adrp	x0, .L.str.68
	add	x0, x0, :lo12:.L.str.68
	adrp	x1, .L__func__.__dmabuf_resume_post_io
	add	x1, x1, :lo12:.L__func__.__dmabuf_resume_post_io
	bl	printk
.LBB22_17:
	ldr	x0, [x19, #152]
	bl	buffer_free_sgtable
.LBB22_18:
	adrp	x0, .L.str.32
	add	x0, x0, :lo12:.L.str.32
	adrp	x1, .L__func__.dmabuf_resume_post_io
	add	x1, x1, :lo12:.L__func__.dmabuf_resume_post_io
	mov	x2, x20
	bl	printk
	b	.LBB22_7
.LBB22_19:
	adrp	x0, .L.str.7
	add	x0, x0, :lo12:.L.str.7
	adrp	x1, .L__func__.is_buffer_checksum_valid
	add	x1, x1, :lo12:.L__func__.is_buffer_checksum_valid
	bl	printk
	b	.LBB22_4
.Lfunc_end22:
	.size	dmabuf_resume_post_io, .Lfunc_end22-dmabuf_resume_post_io
                                        // -- End function
	.globl	mm_dmabuf_init_swap_space       // -- Begin function mm_dmabuf_init_swap_space
	.p2align	2
	.type	mm_dmabuf_init_swap_space,@function
mm_dmabuf_init_swap_space:              // @mm_dmabuf_init_swap_space
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	mov	x19, x0
	adrp	x0, dmabuf_reclaim_enable_mutex
	add	x0, x0, :lo12:dmabuf_reclaim_enable_mutex
	mov	x29, sp
	bl	mutex_lock
	adrp	x20, dmabuf_reclaim_enable
	ldrb	w8, [x20, :lo12:dmabuf_reclaim_enable]
	tbz	w8, #0, .LBB23_3
// %bb.1:
	mov	w19, wzr
.LBB23_2:
	adrp	x0, dmabuf_reclaim_enable_mutex
	add	x0, x0, :lo12:dmabuf_reclaim_enable_mutex
	bl	mutex_unlock
	mov	w0, w19
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	hint	#31
	ret
.LBB23_3:
	mov	x0, x19
	bl	dmabuf_page_swap_space_init
	mov	w19, w0
	cbnz	w0, .LBB23_5
// %bb.4:
	mov	w8, #1
	strb	w8, [x20, :lo12:dmabuf_reclaim_enable]
	b	.LBB23_2
.LBB23_5:
	adrp	x0, .L.str.33
	add	x0, x0, :lo12:.L.str.33
	adrp	x1, .L__func__.mm_dmabuf_init_swap_space
	add	x1, x1, :lo12:.L__func__.mm_dmabuf_init_swap_space
	bl	printk
	b	.LBB23_2
.Lfunc_end23:
	.size	mm_dmabuf_init_swap_space, .Lfunc_end23-mm_dmabuf_init_swap_space
                                        // -- End function
	.section	.init.text,"ax",@progbits
	.p2align	2                               // -- Begin function dmabuf_reclaim_init
	.type	dmabuf_reclaim_init,@function
dmabuf_reclaim_init:                    // @dmabuf_reclaim_init
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	mov	w0, #1
	str	x19, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	mov	w19, #1
	bl	set_dmabuf_diff_write_enable
	bl	init_dmabuf_diff_write_stat
	adrp	x0, .L.str.74
	add	x0, x0, :lo12:.L.str.74
	adrp	x1, .L__func__.dmabuf_reclaim_init
	add	x1, x1, :lo12:.L__func__.dmabuf_reclaim_init
	bl	printk
	adrp	x0, dmabuf_reclaim_enable_mutex
	add	x0, x0, :lo12:dmabuf_reclaim_enable_mutex
	bl	mutex_lock
	mov	w0, #1
	bl	set_dmabuf_resume_batch_enable
	adrp	x8, dmabuf_reclaim_enable
	adrp	x9, swap_data_consistency_check_level
	mov	w0, #1
	strb	wzr, [x8, :lo12:dmabuf_reclaim_enable]
	str	w19, [x9, :lo12:swap_data_consistency_check_level]
	bl	set_mem_swap_debug_enable
	adrp	x0, .L.str.78
	add	x0, x0, :lo12:.L.str.78
	adrp	x3, enable_fops
	add	x3, x3, :lo12:enable_fops
	mov	w1, #436
	mov	x2, xzr
	mov	x4, xzr
	bl	proc_create_data
	cbnz	x0, .LBB24_4
.LBB24_1:
	adrp	x0, .L.str.79
	add	x0, x0, :lo12:.L.str.79
.LBB24_2:
	bl	printk
	adrp	x19, .L__func__.dmabuf_reclaim_init
	add	x19, x19, :lo12:.L__func__.dmabuf_reclaim_init
	adrp	x0, .L.str.75
	add	x0, x0, :lo12:.L.str.75
	mov	x1, x19
	bl	printk
	adrp	x0, .L.str.77
	add	x0, x0, :lo12:.L.str.77
	mov	x1, x19
	bl	printk
	adrp	x0, dmabuf_reclaim_enable_mutex
	add	x0, x0, :lo12:dmabuf_reclaim_enable_mutex
	bl	mutex_unlock
	mov	w0, #-14
.LBB24_3:
	ldr	x19, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	hint	#31
	ret
.LBB24_4:
	adrp	x0, .L.str.80
	add	x0, x0, :lo12:.L.str.80
	adrp	x3, swapout_fops
	add	x3, x3, :lo12:swapout_fops
	mov	w1, #436
	mov	x2, xzr
	mov	x4, xzr
	bl	proc_create_data
	cbz	x0, .LBB24_1
// %bb.5:
	adrp	x0, .L.str.81
	add	x0, x0, :lo12:.L.str.81
	adrp	x3, swapin_fops
	add	x3, x3, :lo12:swapin_fops
	mov	w1, #436
	mov	x2, xzr
	mov	x4, xzr
	bl	proc_create_data
	cbnz	x0, .LBB24_7
// %bb.6:
	adrp	x0, .L.str.82
	add	x0, x0, :lo12:.L.str.82
	b	.LBB24_2
.LBB24_7:
	adrp	x0, dmabuf_reclaim_enable_mutex
	add	x0, x0, :lo12:dmabuf_reclaim_enable_mutex
	bl	mutex_unlock
	adrp	x0, .L.str.76
	add	x0, x0, :lo12:.L.str.76
	adrp	x1, .L__func__.dmabuf_reclaim_init
	add	x1, x1, :lo12:.L__func__.dmabuf_reclaim_init
	bl	printk
	mov	w0, wzr
	b	.LBB24_3
.Lfunc_end24:
	.size	dmabuf_reclaim_init, .Lfunc_end24-dmabuf_reclaim_init
                                        // -- End function
	.text
	.p2align	2                               // -- Begin function try_to_unmap_dmabuf_page
	.type	try_to_unmap_dmabuf_page,@function
try_to_unmap_dmabuf_page:               // @try_to_unmap_dmabuf_page
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-80]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #64]             // 16-byte Folded Spill
	mov	x19, x0
	adrp	x0, .L.str.40
	add	x0, x0, :lo12:.L.str.40
	adrp	x1, .L__func__.try_to_unmap_dmabuf_page
	add	x1, x1, :lo12:.L__func__.try_to_unmap_dmabuf_page
	str	x25, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	stp	x24, x23, [sp, #32]             // 16-byte Folded Spill
	stp	x22, x21, [sp, #48]             // 16-byte Folded Spill
	bl	dmabuf_systrace_begin
	mov	x0, x19
	bl	try_to_unmap_uva
	cbnz	w0, .LBB25_21
// %bb.1:
	ldr	x0, [x19, #152]
	bl	buffer_info_get
	cbz	x0, .LBB25_23
// %bb.2:
	add	x21, x0, #128
	mov	x20, x0
	mov	x0, x21
	bl	mutex_lock
	ldr	x22, [x20, #32]!
	cmp	x22, x20
	b.eq	.LBB25_7
// %bb.3:
	mov	w23, #2
	b	.LBB25_5
.LBB25_4:                               //   in Loop: Header=BB25_5 Depth=1
	mov	x22, x24
	cmp	x24, x20
	b.eq	.LBB25_7
.LBB25_5:                               // =>This Inner Loop Header: Depth=1
	ldr	w8, [x22, #40]
	ldr	x24, [x22]
	cmp	w8, #2
	b.eq	.LBB25_4
// %bb.6:                               //   in Loop: Header=BB25_5 Depth=1
	ldp	x0, x1, [x22, #16]
	bl	mm_dmabuf_page_runmap_kernel
	str	w23, [x22, #40]
	b	.LBB25_4
.LBB25_7:
	mov	x0, x21
	bl	mutex_unlock
	ldr	x0, [x19, #152]
	bl	buffer_info_get
	cbz	x0, .LBB25_24
// %bb.8:
	add	x21, x0, #64
	mov	x22, x0
	mov	x0, x21
	bl	mutex_lock
	ldr	x23, [x22]
	cmp	x23, x22
	b.eq	.LBB25_15
// %bb.9:
	mov	w24, #2
	b	.LBB25_12
.LBB25_10:                              //   in Loop: Header=BB25_12 Depth=1
	str	w24, [x23, #44]
.LBB25_11:                              //   in Loop: Header=BB25_12 Depth=1
	mov	x23, x25
	cmp	x25, x22
	b.eq	.LBB25_15
.LBB25_12:                              // =>This Inner Loop Header: Depth=1
	ldr	w8, [x23, #44]
	ldr	x25, [x23]
	cmp	w8, #2
	b.eq	.LBB25_11
// %bb.13:                              //   in Loop: Header=BB25_12 Depth=1
	ldp	x0, x1, [x23, #16]
	ldr	x2, [x23, #32]
	bl	mm_iommu_unmap_dmabuf_page
	cbz	w0, .LBB25_10
// %bb.14:
	mov	w20, w0
	mov	x0, x21
	bl	mutex_unlock
	b	.LBB25_25
.LBB25_15:
	mov	x0, x21
	bl	mutex_unlock
	ldr	x0, [x19, #152]
	bl	buffer_attach_num_get
	cbz	w0, .LBB25_19
// %bb.16:
	adrp	x8, dmabuf_gpu_cb+8
	mov	w21, w0
	ldr	x8, [x8, :lo12:dmabuf_gpu_cb+8]
	cbz	x8, .LBB25_18
// %bb.17:
	mov	w9, #25248
	mov	x0, x19
	blraa	x8, x9
	cbnz	w0, .LBB25_41
.LBB25_18:
	ldr	x0, [x19, #152]
	bl	buffer_attach_num_get
	cbnz	w0, .LBB25_38
.LBB25_19:
	mov	w20, wzr
.LBB25_20:
	bl	dmabuf_systrace_end
	mov	w0, w20
	ldr	x25, [sp, #16]                  // 8-byte Folded Reload
	ldp	x20, x19, [sp, #64]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #48]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #80             // 16-byte Folded Reload
	hint	#31
	ret
.LBB25_21:
	mov	w20, w0
	adrp	x0, .L.str.41
	add	x0, x0, :lo12:.L.str.41
.LBB25_22:
	adrp	x1, .L__func__.try_to_unmap_dmabuf_page
	add	x1, x1, :lo12:.L__func__.try_to_unmap_dmabuf_page
	bl	printk
	b	.LBB25_36
.LBB25_23:
	adrp	x0, .L.str.42
	add	x0, x0, :lo12:.L.str.42
	adrp	x1, .L__func__.try_to_unmap_dmabuf_page
	add	x1, x1, :lo12:.L__func__.try_to_unmap_dmabuf_page
	bl	printk
	mov	w20, #-22
	b	.LBB25_35
.LBB25_24:
	mov	w20, #-22
.LBB25_25:
	adrp	x0, .L.str.43
	add	x0, x0, :lo12:.L.str.43
.LBB25_26:
	adrp	x1, .L__func__.try_to_unmap_dmabuf_page
	add	x1, x1, :lo12:.L__func__.try_to_unmap_dmabuf_page
	bl	printk
.LBB25_27:
	ldr	x0, [x19, #152]
	bl	buffer_info_get
	cbz	x0, .LBB25_45
// %bb.28:
	add	x21, x0, #64
	mov	x22, x0
	mov	x0, x21
	bl	mutex_lock
	ldr	x23, [x22]
	cmp	x23, x22
	b.eq	.LBB25_34
// %bb.29:
	mov	w24, #1
	b	.LBB25_31
.LBB25_30:                              //   in Loop: Header=BB25_31 Depth=1
	mov	x23, x25
	cmp	x25, x22
	b.eq	.LBB25_34
.LBB25_31:                              // =>This Inner Loop Header: Depth=1
	ldr	w8, [x23, #44]
	ldr	x25, [x23]
	cmp	w8, #1
	b.eq	.LBB25_30
// %bb.32:                              //   in Loop: Header=BB25_31 Depth=1
	ldp	x0, x2, [x23, #16]
	mov	x1, x19
	ldr	x3, [x23, #32]
	ldr	w4, [x23, #40]
	bl	mm_iommu_map_dmabuf_page
	cbnz	w0, .LBB25_44
// %bb.33:                              //   in Loop: Header=BB25_31 Depth=1
	str	w24, [x23, #44]
	b	.LBB25_30
.LBB25_34:
	mov	x0, x21
	bl	mutex_unlock
.LBB25_35:
	mov	x0, x19
	bl	try_to_map_kva
	cbnz	w0, .LBB25_42
.LBB25_36:
	mov	x0, x19
	bl	try_to_map_uva
	cbz	w0, .LBB25_20
// %bb.37:
	adrp	x0, .L.str.49
	add	x0, x0, :lo12:.L.str.49
	adrp	x1, .L__func__.try_to_unmap_dmabuf_page
	add	x1, x1, :lo12:.L__func__.try_to_unmap_dmabuf_page
	bl	printk
	b	.LBB25_20
.LBB25_38:
	mov	w3, w0
	adrp	x0, .L.str.45
	add	x0, x0, :lo12:.L.str.45
	adrp	x1, .L__func__.try_to_unmap_dmabuf_page
	add	x1, x1, :lo12:.L__func__.try_to_unmap_dmabuf_page
	mov	w2, w21
	bl	printk
	adrp	x8, dmabuf_gpu_cb
	ldr	x8, [x8, :lo12:dmabuf_gpu_cb]
	cbz	x8, .LBB25_43
// %bb.39:
	mov	w9, #25248
	mov	x0, x19
	blraa	x8, x9
	mov	w20, #-14
	cbz	w0, .LBB25_27
// %bb.40:
	adrp	x0, .L.str.46
	add	x0, x0, :lo12:.L.str.46
	b	.LBB25_26
.LBB25_41:
	mov	w20, w0
	adrp	x0, .L.str.44
	add	x0, x0, :lo12:.L.str.44
	b	.LBB25_26
.LBB25_42:
	adrp	x0, .L.str.48
	add	x0, x0, :lo12:.L.str.48
	b	.LBB25_22
.LBB25_43:
	mov	w20, #-14
	b	.LBB25_27
.LBB25_44:
	mov	x0, x21
	bl	mutex_unlock
.LBB25_45:
	adrp	x0, .L.str.47
	add	x0, x0, :lo12:.L.str.47
	adrp	x1, .L__func__.try_to_unmap_dmabuf_page
	add	x1, x1, :lo12:.L__func__.try_to_unmap_dmabuf_page
	bl	printk
	b	.LBB25_35
.Lfunc_end25:
	.size	try_to_unmap_dmabuf_page, .Lfunc_end25-try_to_unmap_dmabuf_page
                                        // -- End function
	.p2align	2                               // -- Begin function try_to_map_dmabuf_page
	.type	try_to_map_dmabuf_page,@function
try_to_map_dmabuf_page:                 // @try_to_map_dmabuf_page
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-80]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #64]             // 16-byte Folded Spill
	mov	x19, x0
	adrp	x0, .L.str.40
	add	x0, x0, :lo12:.L.str.40
	adrp	x1, .L__func__.try_to_map_dmabuf_page
	add	x1, x1, :lo12:.L__func__.try_to_map_dmabuf_page
	stp	x26, x25, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x24, x23, [sp, #32]             // 16-byte Folded Spill
	stp	x22, x21, [sp, #48]             // 16-byte Folded Spill
	bl	dmabuf_systrace_begin
	mov	x0, x19
	bl	try_to_map_uva
	cbnz	w0, .LBB26_16
// %bb.1:
	mov	x0, x19
	bl	try_to_map_kva
	cbnz	w0, .LBB26_17
// %bb.2:
	ldr	x0, [x19, #152]
	bl	buffer_reclaim_status_get
	mov	w20, w0
	tbnz	w0, #0, .LBB26_15
.LBB26_3:
	ldr	x0, [x19, #152]
	bl	buffer_info_get
	cbz	x0, .LBB26_18
// %bb.4:
	add	x22, x0, #64
	mov	x23, x0
	mov	x0, x22
	bl	mutex_lock
	ldr	x24, [x23]
	cmp	x24, x23
	b.eq	.LBB26_11
// %bb.5:
	mov	w25, #1
	b	.LBB26_8
.LBB26_6:                               //   in Loop: Header=BB26_8 Depth=1
	str	w25, [x24, #44]
.LBB26_7:                               //   in Loop: Header=BB26_8 Depth=1
	mov	x24, x26
	cmp	x26, x23
	b.eq	.LBB26_11
.LBB26_8:                               // =>This Inner Loop Header: Depth=1
	ldr	w8, [x24, #44]
	ldr	x26, [x24]
	cmp	w8, #1
	b.eq	.LBB26_7
// %bb.9:                               //   in Loop: Header=BB26_8 Depth=1
	ldp	x0, x2, [x24, #16]
	mov	x1, x19
	ldr	x3, [x24, #32]
	ldr	w4, [x24, #40]
	bl	mm_iommu_map_dmabuf_page
	cbz	w0, .LBB26_6
// %bb.10:
	mov	w21, w0
	mov	x0, x22
	bl	mutex_unlock
	b	.LBB26_19
.LBB26_11:
	mov	x0, x22
	bl	mutex_unlock
	adrp	x8, dmabuf_gpu_cb
	ldr	x8, [x8, :lo12:dmabuf_gpu_cb]
	cbz	x8, .LBB26_14
// %bb.12:
	mov	w9, #25248
	mov	x0, x19
	blraa	x8, x9
	mov	w21, w0
	cbnz	w0, .LBB26_38
.LBB26_13:
	bl	dmabuf_systrace_end
	mov	w0, w21
	ldp	x20, x19, [sp, #64]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #48]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #32]             // 16-byte Folded Reload
	ldp	x26, x25, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #80             // 16-byte Folded Reload
	hint	#31
	ret
.LBB26_14:
	mov	w21, wzr
	b	.LBB26_13
.LBB26_15:
	ldr	x0, [x19, #152]
	mov	w1, wzr
	bl	buffer_reclaim_status_set
	b	.LBB26_3
.LBB26_16:
	mov	w21, w0
	adrp	x0, .L.str.49
	add	x0, x0, :lo12:.L.str.49
	adrp	x1, .L__func__.try_to_map_dmabuf_page
	add	x1, x1, :lo12:.L__func__.try_to_map_dmabuf_page
	bl	printk
	mov	w20, wzr
	b	.LBB26_35
.LBB26_17:
	mov	w21, w0
	adrp	x0, .L.str.48
	add	x0, x0, :lo12:.L.str.48
	adrp	x1, .L__func__.try_to_map_dmabuf_page
	add	x1, x1, :lo12:.L__func__.try_to_map_dmabuf_page
	bl	printk
	mov	w20, wzr
	b	.LBB26_28
.LBB26_18:
	mov	w21, #-22
.LBB26_19:
	adrp	x0, .L.str.49
	add	x0, x0, :lo12:.L.str.49
.LBB26_20:
	adrp	x1, .L__func__.try_to_map_dmabuf_page
	add	x1, x1, :lo12:.L__func__.try_to_map_dmabuf_page
	bl	printk
	ldr	x0, [x19, #152]
	bl	buffer_info_get
	cbz	x0, .LBB26_42
// %bb.21:
	add	x22, x0, #64
	mov	x23, x0
	mov	x0, x22
	bl	mutex_lock
	ldr	x24, [x23]
	cmp	x24, x23
	b.eq	.LBB26_27
// %bb.22:
	mov	w25, #2
	b	.LBB26_24
.LBB26_23:                              //   in Loop: Header=BB26_24 Depth=1
	mov	x24, x26
	cmp	x26, x23
	b.eq	.LBB26_27
.LBB26_24:                              // =>This Inner Loop Header: Depth=1
	ldr	w8, [x24, #44]
	ldr	x26, [x24]
	cmp	w8, #2
	b.eq	.LBB26_23
// %bb.25:                              //   in Loop: Header=BB26_24 Depth=1
	ldp	x0, x1, [x24, #16]
	ldr	x2, [x24, #32]
	bl	mm_iommu_unmap_dmabuf_page
	cbnz	w0, .LBB26_41
// %bb.26:                              //   in Loop: Header=BB26_24 Depth=1
	str	w25, [x24, #44]
	b	.LBB26_23
.LBB26_27:
	mov	x0, x22
	bl	mutex_unlock
.LBB26_28:
	ldr	x0, [x19, #152]
	bl	buffer_info_get
	cbz	x0, .LBB26_40
// %bb.29:
	add	x23, x0, #128
	mov	x22, x0
	mov	x0, x23
	bl	mutex_lock
	ldr	x24, [x22, #32]!
	cmp	x24, x22
	b.eq	.LBB26_34
// %bb.30:
	mov	w25, #2
	b	.LBB26_32
.LBB26_31:                              //   in Loop: Header=BB26_32 Depth=1
	mov	x24, x26
	cmp	x26, x22
	b.eq	.LBB26_34
.LBB26_32:                              // =>This Inner Loop Header: Depth=1
	ldr	w8, [x24, #40]
	ldr	x26, [x24]
	cmp	w8, #2
	b.eq	.LBB26_31
// %bb.33:                              //   in Loop: Header=BB26_32 Depth=1
	ldp	x0, x1, [x24, #16]
	bl	mm_dmabuf_page_runmap_kernel
	str	w25, [x24, #40]
	b	.LBB26_31
.LBB26_34:
	mov	x0, x23
	bl	mutex_unlock
.LBB26_35:
	mov	x0, x19
	bl	try_to_unmap_uva
	cbnz	w0, .LBB26_39
// %bb.36:
	tbz	w20, #0, .LBB26_13
.LBB26_37:
	ldr	x0, [x19, #152]
	mov	w1, #1
	bl	buffer_reclaim_status_set
	b	.LBB26_13
.LBB26_38:
	adrp	x0, .L.str.46
	add	x0, x0, :lo12:.L.str.46
	b	.LBB26_20
.LBB26_39:
	adrp	x0, .L.str.41
	add	x0, x0, :lo12:.L.str.41
	adrp	x1, .L__func__.try_to_map_dmabuf_page
	add	x1, x1, :lo12:.L__func__.try_to_map_dmabuf_page
	bl	printk
	tbz	w20, #0, .LBB26_13
	b	.LBB26_37
.LBB26_40:
	adrp	x0, .L.str.42
	add	x0, x0, :lo12:.L.str.42
	adrp	x1, .L__func__.try_to_map_dmabuf_page
	add	x1, x1, :lo12:.L__func__.try_to_map_dmabuf_page
	bl	printk
	b	.LBB26_35
.LBB26_41:
	mov	x0, x22
	bl	mutex_unlock
.LBB26_42:
	adrp	x0, .L.str.43
	add	x0, x0, :lo12:.L.str.43
	adrp	x1, .L__func__.try_to_map_dmabuf_page
	add	x1, x1, :lo12:.L__func__.try_to_map_dmabuf_page
	bl	printk
	b	.LBB26_28
.Lfunc_end26:
	.size	try_to_map_dmabuf_page, .Lfunc_end26-try_to_map_dmabuf_page
                                        // -- End function
	.p2align	2                               // -- Begin function __dmabuf_diff_reclaim_post
	.type	__dmabuf_diff_reclaim_post,@function
__dmabuf_diff_reclaim_post:             // @__dmabuf_diff_reclaim_post
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-48]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #32]             // 16-byte Folded Spill
	mov	x20, x1
	mov	x19, x0
	adrp	x0, .L.str.53
	add	x0, x0, :lo12:.L.str.53
	adrp	x1, .L__func__.__dmabuf_diff_reclaim_post
	add	x1, x1, :lo12:.L__func__.__dmabuf_diff_reclaim_post
	mov	x2, x20
	str	x21, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	bl	dmabuf_systrace_begin
	adrp	x0, .L.str.58
	add	x0, x0, :lo12:.L.str.58
	bl	dmabuf_systrace_begin
	mov	x0, x19
	bl	dmabuf_page_swap_alloc_extid
	cmn	w0, #28
	b.ne	.LBB27_9
// %bb.1:
	mov	w0, #8192
	bl	free_in_mem_diff_checksum
	mov	x0, x19
	bl	dmabuf_page_swap_alloc_extid
	mov	w21, w0
	cmn	w0, #28
	b.eq	.LBB27_10
// %bb.2:
	bl	dmabuf_systrace_end
	cbnz	w21, .LBB27_11
.LBB27_3:
	mov	x0, x19
	bl	dmabuf_page_swap_out
	cbnz	w0, .LBB27_12
// %bb.4:
	adrp	x8, swap_data_consistency_check_level
	ldr	w8, [x8, :lo12:swap_data_consistency_check_level]
	cbnz	w8, .LBB27_7
.LBB27_5:
	ldr	x0, [x19, #152]
	bl	buffer_free_sgtable
	mov	w21, w0
	cbnz	w0, .LBB27_13
.LBB27_6:
	bl	dmabuf_systrace_end
	ldp	x20, x19, [sp, #32]             // 16-byte Folded Reload
	mov	w0, w21
	ldr	x21, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #48             // 16-byte Folded Reload
	hint	#31
	ret
.LBB27_7:
	mov	x0, x19
	bl	calculate_dmabuf_page_checksum
	cbz	w0, .LBB27_5
// %bb.8:
	mov	w3, w0
	adrp	x0, .L.str.56
	add	x0, x0, :lo12:.L.str.56
	adrp	x1, .L__func__.__dmabuf_diff_reclaim_post
	add	x1, x1, :lo12:.L__func__.__dmabuf_diff_reclaim_post
	mov	x2, x20
	bl	printk
	b	.LBB27_5
.LBB27_9:
	mov	w21, w0
	bl	dmabuf_systrace_end
	cbz	w21, .LBB27_3
	b	.LBB27_11
.LBB27_10:
	mov	w0, #8192
	bl	free_in_mem_diff_checksum
	bl	dmabuf_systrace_end
.LBB27_11:
	adrp	x0, .L.str.54
	add	x0, x0, :lo12:.L.str.54
	adrp	x1, .L__func__.__dmabuf_diff_reclaim_post
	add	x1, x1, :lo12:.L__func__.__dmabuf_diff_reclaim_post
	mov	w2, w21
	bl	printk
	b	.LBB27_6
.LBB27_12:
	mov	w21, w0
	adrp	x0, .L.str.55
	add	x0, x0, :lo12:.L.str.55
	adrp	x1, .L__func__.__dmabuf_diff_reclaim_post
	add	x1, x1, :lo12:.L__func__.__dmabuf_diff_reclaim_post
	bl	printk
	b	.LBB27_14
.LBB27_13:
	adrp	x0, .L.str.57
	add	x0, x0, :lo12:.L.str.57
	adrp	x1, .L__func__.__dmabuf_diff_reclaim_post
	add	x1, x1, :lo12:.L__func__.__dmabuf_diff_reclaim_post
	mov	x2, x20
	bl	printk
.LBB27_14:
	mov	x0, x19
	bl	dmabuf_page_swap_free_extid
	b	.LBB27_6
.Lfunc_end27:
	.size	__dmabuf_diff_reclaim_post, .Lfunc_end27-__dmabuf_diff_reclaim_post
                                        // -- End function
	.p2align	2                               // -- Begin function dmabuf_reclaim_enable_open
	.type	dmabuf_reclaim_enable_open,@function
dmabuf_reclaim_enable_open:             // @dmabuf_reclaim_enable_open
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	w8, #41692
	mov	x0, x1
	adrp	x1, dmabuf_reclaim_enable_show
	add	x1, x1, :lo12:dmabuf_reclaim_enable_show
	mov	x2, xzr
	mov	x29, sp
	pacia	x1, x8
	bl	single_open
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	hint	#31
	ret
.Lfunc_end28:
	.size	dmabuf_reclaim_enable_open, .Lfunc_end28-dmabuf_reclaim_enable_open
                                        // -- End function
	.p2align	2                               // -- Begin function dmabuf_reclaim_enable_write
	.type	dmabuf_reclaim_enable_write,@function
dmabuf_reclaim_enable_write:            // @dmabuf_reclaim_enable_write
// %bb.0:
	hint	#27
	sub	sp, sp, #64
	stp	x29, x30, [sp, #16]             // 16-byte Folded Spill
	add	x29, sp, #16
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	mov	x19, x2
	mov	x20, x1
	mov	w8, #-1
	mov	x0, sp
	mov	w1, #16
	mov	w2, wzr
	mov	w3, #16
	str	x21, [sp, #32]                  // 8-byte Folded Spill
	mov	x21, sp
	stp	xzr, xzr, [sp]
	str	w8, [x29, #28]
	bl	memset_s
	cmp	x19, #15
	mov	w8, #15
	csel	x19, x19, x8, lo
	mov	x0, sp
	mov	x1, x20
	mov	x2, x19
	bl	__arch_copy_from_user
	cbnz	x0, .LBB29_14
// %bb.1:
	adrp	x1, .L.str.84
	add	x1, x1, :lo12:.L.str.84
	mov	x0, sp
	add	x2, x29, #28
	bl	sscanf_s
	cmp	w0, #1
	b.ne	.LBB29_6
// %bb.2:
	ldr	w1, [x29, #28]
	adrp	x0, .L.str.86
	add	x0, x0, :lo12:.L.str.86
	bl	printk
	ldr	w1, [x29, #28]
	cbz	w1, .LBB29_9
// %bb.3:
	cmp	w1, #1
	b.ne	.LBB29_10
// %bb.4:
	adrp	x0, dmabuf_reclaim_enable_mutex
	add	x0, x0, :lo12:dmabuf_reclaim_enable_mutex
	bl	mutex_lock
	adrp	x21, dmabuf_reclaim_enable
	ldrb	w8, [x21, :lo12:dmabuf_reclaim_enable]
	tbz	w8, #0, .LBB29_11
.LBB29_5:
	adrp	x0, dmabuf_reclaim_enable_mutex
	add	x0, x0, :lo12:dmabuf_reclaim_enable_mutex
	bl	mutex_unlock
	b	.LBB29_8
.LBB29_6:
	adrp	x0, .L.str.85
	add	x0, x0, :lo12:.L.str.85
	bl	printk
.LBB29_7:
	mov	x19, #-14
.LBB29_8:
	mov	x0, x19
	ldr	x21, [sp, #32]                  // 8-byte Folded Reload
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x29, x30, [sp, #16]             // 16-byte Folded Reload
	add	sp, sp, #64
	hint	#31
	ret
.LBB29_9:
	adrp	x20, dmabuf_reclaim_enable_mutex
	add	x20, x20, :lo12:dmabuf_reclaim_enable_mutex
	mov	x0, x20
	bl	mutex_lock
	adrp	x8, dmabuf_reclaim_enable
	mov	x0, x20
	strb	wzr, [x8, :lo12:dmabuf_reclaim_enable]
	bl	mutex_unlock
	b	.LBB29_8
.LBB29_10:
	adrp	x0, .L.str.88
	add	x0, x0, :lo12:.L.str.88
	bl	printk
	b	.LBB29_8
.LBB29_11:
	mov	w0, #1073741824
	bl	dmabuf_page_swap_space_init
	cbnz	w0, .LBB29_13
// %bb.12:
	adrp	x0, .L.str.87
	add	x0, x0, :lo12:.L.str.87
	bl	printk
	mov	w8, #1
	strb	w8, [x21, :lo12:dmabuf_reclaim_enable]
	b	.LBB29_5
.LBB29_13:
	mov	w20, w0
	adrp	x0, dmabuf_reclaim_enable_mutex
	add	x0, x0, :lo12:dmabuf_reclaim_enable_mutex
	bl	mutex_unlock
	adrp	x0, .L.str.89
	add	x0, x0, :lo12:.L.str.89
	bl	printk
	sxtw	x19, w20
	b	.LBB29_8
.LBB29_14:
	sub	x8, x19, x0
	mov	x2, x0
	add	x0, x21, x8
	mov	w1, wzr
	bl	memset
	b	.LBB29_7
.Lfunc_end29:
	.size	dmabuf_reclaim_enable_write, .Lfunc_end29-dmabuf_reclaim_enable_write
                                        // -- End function
	.p2align	2                               // -- Begin function dmabuf_reclaim_enable_show
	.type	dmabuf_reclaim_enable_show,@function
dmabuf_reclaim_enable_show:             // @dmabuf_reclaim_enable_show
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	adrp	x8, dmabuf_reclaim_enable
	adrp	x1, .L.str.83
	add	x1, x1, :lo12:.L.str.83
	mov	x29, sp
	ldrb	w2, [x8, :lo12:dmabuf_reclaim_enable]
	bl	seq_printf
	mov	w0, wzr
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	hint	#31
	ret
.Lfunc_end30:
	.size	dmabuf_reclaim_enable_show, .Lfunc_end30-dmabuf_reclaim_enable_show
                                        // -- End function
	.p2align	2                               // -- Begin function dmabuf_swapout_open
	.type	dmabuf_swapout_open,@function
dmabuf_swapout_open:                    // @dmabuf_swapout_open
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	w8, #41692
	mov	x0, x1
	adrp	x1, dmabuf_swapout_show
	add	x1, x1, :lo12:dmabuf_swapout_show
	mov	x2, xzr
	mov	x29, sp
	pacia	x1, x8
	bl	single_open
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	hint	#31
	ret
.Lfunc_end31:
	.size	dmabuf_swapout_open, .Lfunc_end31-dmabuf_swapout_open
                                        // -- End function
	.p2align	2                               // -- Begin function dmabuf_swapout_write
	.type	dmabuf_swapout_write,@function
dmabuf_swapout_write:                   // @dmabuf_swapout_write
// %bb.0:
	hint	#27
	sub	sp, sp, #64
	stp	x29, x30, [sp, #16]             // 16-byte Folded Spill
	add	x29, sp, #16
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	mov	x19, x2
	mov	x20, x1
	mov	x0, sp
	mov	w1, #16
	mov	w2, wzr
	mov	w3, #16
	str	x21, [sp, #32]                  // 8-byte Folded Spill
	stp	xzr, xzr, [sp]
	mov	x21, sp
	str	xzr, [x29, #24]
	bl	memset_s
	cmp	x19, #15
	mov	w8, #15
	csel	x19, x19, x8, lo
	mov	x0, sp
	mov	x1, x20
	mov	x2, x19
	bl	__arch_copy_from_user
	cbnz	x0, .LBB32_8
// %bb.1:
	adrp	x1, .L.str.92
	add	x1, x1, :lo12:.L.str.92
	mov	x0, sp
	add	x2, x29, #24
	bl	sscanf_s
	cmp	w0, #1
	b.ne	.LBB32_5
// %bb.2:
	ldr	x20, [x29, #24]
	mov	x0, x20
	bl	get_dma_buf_from_ino
	cbz	x0, .LBB32_6
// %bb.3:
	mov	x21, x0
	bl	dmabuf_reclaim
	mov	w20, w0
	mov	x0, x21
	bl	dma_buf_put
	cbnz	w20, .LBB32_7
.LBB32_4:
	mov	x0, x19
	ldr	x21, [sp, #32]                  // 8-byte Folded Reload
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x29, x30, [sp, #16]             // 16-byte Folded Reload
	add	sp, sp, #64
	hint	#31
	ret
.LBB32_5:
	adrp	x0, .L.str.85
	add	x0, x0, :lo12:.L.str.85
	bl	printk
	mov	x19, #-14
	b	.LBB32_4
.LBB32_6:
	adrp	x0, .L.str.28
	add	x0, x0, :lo12:.L.str.28
	adrp	x1, .L__func__.mm_dmabuf_assign_reclaim
	add	x1, x1, :lo12:.L__func__.mm_dmabuf_assign_reclaim
	mov	x2, x20
	bl	printk
	b	.LBB32_4
.LBB32_7:
	ldr	x1, [x29, #24]
	adrp	x0, .L.str.93
	add	x0, x0, :lo12:.L.str.93
	bl	printk
	sxtw	x19, w20
	b	.LBB32_4
.LBB32_8:
	sub	x8, x19, x0
	mov	x2, x0
	add	x0, x21, x8
	mov	w1, wzr
	bl	memset
	mov	x19, #-14
	b	.LBB32_4
.Lfunc_end32:
	.size	dmabuf_swapout_write, .Lfunc_end32-dmabuf_swapout_write
                                        // -- End function
	.p2align	2                               // -- Begin function dmabuf_swapout_show
	.type	dmabuf_swapout_show,@function
dmabuf_swapout_show:                    // @dmabuf_swapout_show
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	adrp	x1, .L.str.91
	add	x1, x1, :lo12:.L.str.91
	mov	x29, sp
	bl	seq_printf
	mov	w0, wzr
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	hint	#31
	ret
.Lfunc_end33:
	.size	dmabuf_swapout_show, .Lfunc_end33-dmabuf_swapout_show
                                        // -- End function
	.p2align	2                               // -- Begin function dmabuf_swapin_open
	.type	dmabuf_swapin_open,@function
dmabuf_swapin_open:                     // @dmabuf_swapin_open
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	w8, #41692
	mov	x0, x1
	adrp	x1, dmabuf_swapin_show
	add	x1, x1, :lo12:dmabuf_swapin_show
	mov	x2, xzr
	mov	x29, sp
	pacia	x1, x8
	bl	single_open
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	hint	#31
	ret
.Lfunc_end34:
	.size	dmabuf_swapin_open, .Lfunc_end34-dmabuf_swapin_open
                                        // -- End function
	.p2align	2                               // -- Begin function dmabuf_swapin_write
	.type	dmabuf_swapin_write,@function
dmabuf_swapin_write:                    // @dmabuf_swapin_write
// %bb.0:
	hint	#27
	sub	sp, sp, #64
	stp	x29, x30, [sp, #16]             // 16-byte Folded Spill
	add	x29, sp, #16
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	mov	x19, x2
	mov	x20, x1
	mov	x0, sp
	mov	w1, #16
	mov	w2, wzr
	mov	w3, #16
	str	x21, [sp, #32]                  // 8-byte Folded Spill
	stp	xzr, xzr, [sp]
	mov	x21, sp
	str	xzr, [x29, #24]
	bl	memset_s
	cmp	x19, #15
	mov	w8, #15
	csel	x19, x19, x8, lo
	mov	x0, sp
	mov	x1, x20
	mov	x2, x19
	bl	__arch_copy_from_user
	cbnz	x0, .LBB35_8
// %bb.1:
	adrp	x1, .L.str.92
	add	x1, x1, :lo12:.L.str.92
	mov	x0, sp
	add	x2, x29, #24
	bl	sscanf_s
	cmp	w0, #1
	b.ne	.LBB35_5
// %bb.2:
	ldr	x20, [x29, #24]
	mov	x0, x20
	bl	get_dma_buf_from_ino
	cbz	x0, .LBB35_6
// %bb.3:
	mov	x1, xzr
	mov	x21, x0
	bl	dmabuf_resume
	mov	w20, w0
	mov	x0, x21
	bl	dma_buf_put
	cbnz	w20, .LBB35_7
.LBB35_4:
	mov	x0, x19
	ldr	x21, [sp, #32]                  // 8-byte Folded Reload
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x29, x30, [sp, #16]             // 16-byte Folded Reload
	add	sp, sp, #64
	hint	#31
	ret
.LBB35_5:
	adrp	x0, .L.str.85
	add	x0, x0, :lo12:.L.str.85
	bl	printk
	mov	x19, #-14
	b	.LBB35_4
.LBB35_6:
	adrp	x0, .L.str.28
	add	x0, x0, :lo12:.L.str.28
	adrp	x1, .L__func__.mm_dmabuf_assign_resume
	add	x1, x1, :lo12:.L__func__.mm_dmabuf_assign_resume
	mov	x2, x20
	bl	printk
	b	.LBB35_4
.LBB35_7:
	ldr	x1, [x29, #24]
	adrp	x0, .L.str.95
	add	x0, x0, :lo12:.L.str.95
	bl	printk
	sxtw	x19, w20
	b	.LBB35_4
.LBB35_8:
	sub	x8, x19, x0
	mov	x2, x0
	add	x0, x21, x8
	mov	w1, wzr
	bl	memset
	mov	x19, #-14
	b	.LBB35_4
.Lfunc_end35:
	.size	dmabuf_swapin_write, .Lfunc_end35-dmabuf_swapin_write
                                        // -- End function
	.p2align	2                               // -- Begin function dmabuf_swapin_show
	.type	dmabuf_swapin_show,@function
dmabuf_swapin_show:                     // @dmabuf_swapin_show
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	adrp	x1, .L.str.94
	add	x1, x1, :lo12:.L.str.94
	mov	x29, sp
	bl	seq_printf
	mov	w0, wzr
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	hint	#31
	ret
.Lfunc_end36:
	.size	dmabuf_swapin_show, .Lfunc_end36-dmabuf_swapin_show
                                        // -- End function
	.section	.pac_init_section,"ax",@progbits
	.p2align	2                               // -- Begin function __pauth_pac_globals
	.type	.L__pauth_pac_globals,@function
.L__pauth_pac_globals:                  // @__pauth_pac_globals
	.cfi_startproc
// %bb.0:
	adrp	x10, enable_fops+8
	add	x10, x10, :lo12:enable_fops+8
	adrp	x9, __initcall__kmod_dmabuf_reclaim__320_1687_dmabuf_reclaim_init4
	mov	w8, #39754
	mov	w13, #4975
	mov	w15, #46976
	ldp	x11, x12, [x10]
	ldr	x14, [x9, :lo12:__initcall__kmod_dmabuf_reclaim__320_1687_dmabuf_reclaim_init4]
	pacia	x11, x8
	pacia	x12, x13
	pacia	x14, x15
	stp	x11, x12, [x10]
	mov	w12, #60587
	str	x14, [x9, :lo12:__initcall__kmod_dmabuf_reclaim__320_1687_dmabuf_reclaim_init4]
	adrp	x15, swapout_fops+8
	add	x15, x15, :lo12:swapout_fops+8
	ldr	x14, [x10, #40]
	ldp	x11, x9, [x10, #24]
	pacia	x14, x8
	str	x14, [x10, #40]
	adrp	x14, swapin_fops+8
	add	x14, x14, :lo12:swapin_fops+8
	pacia	x11, x13
	pacia	x9, x12
	stp	x11, x9, [x10, #24]
	ldp	x9, x11, [x15]
	ldr	x16, [x14, #40]
	pacia	x9, x8
	pacia	x11, x13
	pacia	x16, x8
	stp	x9, x11, [x15]
	ldr	x11, [x15, #40]
	ldp	x10, x9, [x15, #24]
	str	x16, [x14, #40]
	pacia	x11, x8
	str	x11, [x15, #40]
	pacia	x10, x13
	pacia	x9, x12
	stp	x10, x9, [x15, #24]
	ldp	x9, x10, [x14]
	ldp	x11, x15, [x14, #24]
	pacia	x9, x8
	pacia	x10, x13
	pacia	x11, x13
	stp	x9, x10, [x14]
	pacia	x15, x12
	stp	x11, x15, [x14, #24]
	ret
.Lfunc_end37:
	.size	.L__pauth_pac_globals, .Lfunc_end37-.L__pauth_pac_globals
	.cfi_endproc
                                        // -- End function
	.type	.L.str,@object                  // @.str
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str:
	.asciz	"hvgr"
	.size	.L.str, 5

	.type	dev_suffix,@object              // @dev_suffix
	.data
	.globl	dev_suffix
	.p2align	3
dev_suffix:
	.xword	.L.str
	.size	dev_suffix, 8

	.type	.L.str.1,@object                // @.str.1
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str.1:
	.asciz	"\0013%s: dmabuf null\n"
	.size	.L.str.1, 19

	.type	.L__func__.get_ino_from_dmabuf,@object // @__func__.get_ino_from_dmabuf
.L__func__.get_ino_from_dmabuf:
	.asciz	"get_ino_from_dmabuf"
	.size	.L__func__.get_ino_from_dmabuf, 20

	.type	.L.str.2,@object                // @.str.2
.L.str.2:
	.asciz	"\0013%s: inode null\n"
	.size	.L.str.2, 18

	.type	.L.str.3,@object                // @.str.3
.L.str.3:
	.asciz	"\0013%s: dmabuf is null\n"
	.size	.L.str.3, 22

	.type	.L__func__.get_magic_from_dmabuf,@object // @__func__.get_magic_from_dmabuf
.L__func__.get_magic_from_dmabuf:
	.asciz	"get_magic_from_dmabuf"
	.size	.L__func__.get_magic_from_dmabuf, 22

	.type	.L.str.4,@object                // @.str.4
.L.str.4:
	.asciz	"\0013%s: not dma heap buffer\n"
	.size	.L.str.4, 27

	.type	dmabuf_gpu_cb_mutex,@object     // @dmabuf_gpu_cb_mutex
	.data
	.p2align	3
dmabuf_gpu_cb_mutex:
	.zero	8
	.zero	4
	.zero	4
	.xword	dmabuf_gpu_cb_mutex+16
	.xword	dmabuf_gpu_cb_mutex+16
	.size	dmabuf_gpu_cb_mutex, 32

	.type	dmabuf_gpu_cb,@object           // @dmabuf_gpu_cb
	.local	dmabuf_gpu_cb
	.comm	dmabuf_gpu_cb,16,8
	.type	.L.str.5,@object                // @.str.5
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str.5:
	.asciz	"\0013%s, had register callback func already\n"
	.size	.L.str.5, 42

	.type	.L__func__.dmabuf_register_gpu_callback,@object // @__func__.dmabuf_register_gpu_callback
.L__func__.dmabuf_register_gpu_callback:
	.asciz	"dmabuf_register_gpu_callback"
	.size	.L__func__.dmabuf_register_gpu_callback, 29

	.type	.L.str.6,@object                // @.str.6
.L.str.6:
	.asciz	"\0013%s: task_name:%s, start-0x%lx, end-0x%lx, ret-%d\n"
	.size	.L.str.6, 52

	.type	.L__func__.try_to_unmap_uva,@object // @__func__.try_to_unmap_uva
.L__func__.try_to_unmap_uva:
	.asciz	"try_to_unmap_uva"
	.size	.L__func__.try_to_unmap_uva, 17

	.type	.L__func__.try_to_map_uva,@object // @__func__.try_to_map_uva
.L__func__.try_to_map_uva:
	.asciz	"try_to_map_uva"
	.size	.L__func__.try_to_map_uva, 15

	.type	swap_data_consistency_check_level,@object // @swap_data_consistency_check_level
	.local	swap_data_consistency_check_level
	.comm	swap_data_consistency_check_level,4,4
	.type	.L.str.7,@object                // @.str.7
.L.str.7:
	.asciz	"\0013%s, buffer is NULL\n"
	.size	.L.str.7, 22

	.type	.L__func__.is_buffer_checksum_valid,@object // @__func__.is_buffer_checksum_valid
.L__func__.is_buffer_checksum_valid:
	.asciz	"is_buffer_checksum_valid"
	.size	.L__func__.is_buffer_checksum_valid, 25

	.type	.L.str.8,@object                // @.str.8
.L.str.8:
	.asciz	"%s: page_num=%d"
	.size	.L.str.8, 16

	.type	.L__func__.calculate_dmabuf_page_checksum,@object // @__func__.calculate_dmabuf_page_checksum
.L__func__.calculate_dmabuf_page_checksum:
	.asciz	"calculate_dmabuf_page_checksum"
	.size	.L__func__.calculate_dmabuf_page_checksum, 31

	.type	.L.str.9,@object                // @.str.9
.L.str.9:
	.asciz	"\0013%s: alloc buffer checksum_table[%d] failed\n"
	.size	.L.str.9, 46

	.type	.L.str.10,@object               // @.str.10
.L.str.10:
	.asciz	"\0013%s, alloc page array faile, page_num[%d]\n"
	.size	.L.str.10, 44

	.type	.L.str.11,@object               // @.str.11
.L.str.11:
	.asciz	"\0013%s, get buffer page array failed\n"
	.size	.L.str.11, 36

	.type	.L.str.12,@object               // @.str.12
.L.str.12:
	.asciz	"%s: ino[%lu] page_num=%d"
	.size	.L.str.12, 25

	.type	.L__func__.verify_dmabuf_page_checksum,@object // @__func__.verify_dmabuf_page_checksum
.L__func__.verify_dmabuf_page_checksum:
	.asciz	"verify_dmabuf_page_checksum"
	.size	.L__func__.verify_dmabuf_page_checksum, 28

	.type	.L.str.13,@object               // @.str.13
.L.str.13:
	.asciz	"\0013%s, buffer[%lu] checksum_table is NULL\n"
	.size	.L.str.13, 42

	.type	.L.str.14,@object               // @.str.14
.L.str.14:
	.asciz	"\0013%s, alloc page array failed, page_num[%d]\n"
	.size	.L.str.14, 45

	.type	.L.str.15,@object               // @.str.15
.L.str.15:
	.asciz	"\0016[DMA_SWAP]%s: buffer[%lu] data consistency check, page_num=%d, total_diff=%d\n"
	.size	.L.str.15, 80

	.type	dmabuf_reclaim_enable_mutex,@object // @dmabuf_reclaim_enable_mutex
	.data
	.p2align	3
dmabuf_reclaim_enable_mutex:
	.zero	8
	.zero	4
	.zero	4
	.xword	dmabuf_reclaim_enable_mutex+16
	.xword	dmabuf_reclaim_enable_mutex+16
	.size	dmabuf_reclaim_enable_mutex, 32

	.type	dmabuf_reclaim_enable,@object   // @dmabuf_reclaim_enable
	.local	dmabuf_reclaim_enable
	.comm	dmabuf_reclaim_enable,1,1
	.type	.L.str.16,@object               // @.str.16
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str.16:
	.asciz	"\0013%s, dmabuf or dmabuf->priv is NULL\n"
	.size	.L.str.16, 38

	.type	.L__func__.dmabuf_reclaim,@object // @__func__.dmabuf_reclaim
.L__func__.dmabuf_reclaim:
	.asciz	"dmabuf_reclaim"
	.size	.L__func__.dmabuf_reclaim, 15

	.type	.L.str.17,@object               // @.str.17
.L.str.17:
	.asciz	"\0013%s, is not dma_heap dmabuf\n"
	.size	.L.str.17, 30

	.type	.L.str.18,@object               // @.str.18
.L.str.18:
	.asciz	"\0013%s, dmabuf not support direct reclaim\n"
	.size	.L.str.18, 41

	.type	.L.str.19,@object               // @.str.19
.L.str.19:
	.asciz	"\0013%s, dmabuf get extid num value 0\n"
	.size	.L.str.19, 36

	.type	.L.str.20,@object               // @.str.20
.L.str.20:
	.asciz	"\0013%s, buffer get rwsem fail\n"
	.size	.L.str.20, 29

	.type	.L.str.21,@object               // @.str.21
.L.str.21:
	.asciz	"\0013%s, buffer down-ret-%d, exit\n"
	.size	.L.str.21, 32

	.type	.L.str.22,@object               // @.str.22
.L.str.22:
	.asciz	"\0013%s, buffer get lock fail\n"
	.size	.L.str.22, 28

	.type	.L.str.23,@object               // @.str.23
.L.str.23:
	.asciz	"\0016[DMA_SWAP]%s: Buffer[%lu] size[%llu] start swap-out with %s\n"
	.size	.L.str.23, 63

	.type	.L.str.24,@object               // @.str.24
.L.str.24:
	.asciz	"__dmabuf_diff_reclaim"
	.size	.L.str.24, 22

	.type	.L.str.25,@object               // @.str.25
.L.str.25:
	.asciz	"__dmabuf_reclaim"
	.size	.L.str.25, 17

	.type	.L.str.26,@object               // @.str.26
.L.str.26:
	.asciz	"\0013%s, __dmabuf_reclaim failed, ret[%d]\n"
	.size	.L.str.26, 40

	.type	.L.str.27,@object               // @.str.27
.L.str.27:
	.asciz	"\0016[DMA_SWAP]%s: Buffer-Out: size[%llu]KB, duration[%llu]us \n"
	.size	.L.str.27, 61

	.type	.L.str.28,@object               // @.str.28
.L.str.28:
	.asciz	"\0013%s, dmabuf get by ino_num[%lu] fail\n"
	.size	.L.str.28, 39

	.type	.L__func__.mm_dmabuf_assign_reclaim,@object // @__func__.mm_dmabuf_assign_reclaim
.L__func__.mm_dmabuf_assign_reclaim:
	.asciz	"mm_dmabuf_assign_reclaim"
	.size	.L__func__.mm_dmabuf_assign_reclaim, 25

	.type	.L__func__.dmabuf_resume,@object // @__func__.dmabuf_resume
.L__func__.dmabuf_resume:
	.asciz	"dmabuf_resume"
	.size	.L__func__.dmabuf_resume, 14

	.type	.L.str.29,@object               // @.str.29
.L.str.29:
	.asciz	"\0013%s, fail, ret[%d]\n"
	.size	.L.str.29, 21

	.type	.L.str.30,@object               // @.str.30
.L.str.30:
	.asciz	"dmabuf_resume_get_para, count=%d, ino=%d"
	.size	.L.str.30, 41

	.type	.L__func__.dmabuf_resume_get_para,@object // @__func__.dmabuf_resume_get_para
.L__func__.dmabuf_resume_get_para:
	.asciz	"dmabuf_resume_get_para"
	.size	.L__func__.dmabuf_resume_get_para, 23

	.type	.L__func__.mm_dmabuf_assign_resume,@object // @__func__.mm_dmabuf_assign_resume
.L__func__.mm_dmabuf_assign_resume:
	.asciz	"mm_dmabuf_assign_resume"
	.size	.L__func__.mm_dmabuf_assign_resume, 24

	.type	.L.str.31,@object               // @.str.31
.L.str.31:
	.asciz	"%s ino[%lu]"
	.size	.L.str.31, 12

	.type	.L__func__.dmabuf_resume_post_io,@object // @__func__.dmabuf_resume_post_io
.L__func__.dmabuf_resume_post_io:
	.asciz	"dmabuf_resume_post_io"
	.size	.L__func__.dmabuf_resume_post_io, 22

	.type	.L.str.32,@object               // @.str.32
.L.str.32:
	.asciz	"\0013%s, dmabuf resume post io fail ino_num[%lu]\n"
	.size	.L.str.32, 47

	.type	.L.str.33,@object               // @.str.33
.L.str.33:
	.asciz	"\0013%s: dmabuf page swap space init failed!\n"
	.size	.L.str.33, 43

	.type	.L__func__.mm_dmabuf_init_swap_space,@object // @__func__.mm_dmabuf_init_swap_space
.L__func__.mm_dmabuf_init_swap_space:
	.asciz	"mm_dmabuf_init_swap_space"
	.size	.L__func__.mm_dmabuf_init_swap_space, 26

	.type	__initcall__kmod_dmabuf_reclaim__320_1687_dmabuf_reclaim_init4,@object // @__initcall__kmod_dmabuf_reclaim__320_1687_dmabuf_reclaim_init4
	.section	.initcall4.init,"aw",@progbits
	.p2align	3
__initcall__kmod_dmabuf_reclaim__320_1687_dmabuf_reclaim_init4:
	.xword	dmabuf_reclaim_init
	.size	__initcall__kmod_dmabuf_reclaim__320_1687_dmabuf_reclaim_init4, 8

	.type	.L.str.34,@object               // @.str.34
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str.34:
	.asciz	"ldk"
	.size	.L.str.34, 4

	.type	.L.str.35,@object               // @.str.35
.L.str.35:
	.asciz	"\0013%s, input invalid consistency_level:%d\n"
	.size	.L.str.35, 42

	.type	.L__func__.get_checksum_interval,@object // @__func__.get_checksum_interval
.L__func__.get_checksum_interval:
	.asciz	"get_checksum_interval"
	.size	.L__func__.get_checksum_interval, 22

	.type	.L.str.36,@object               // @.str.36
.L.str.36:
	.asciz	"\0013%s, buffer[%lu] extid num value = 0\n"
	.size	.L.str.36, 39

	.type	.L.str.37,@object               // @.str.37
.L.str.37:
	.asciz	"\0013%s: malloc diff_checksum_table failed\n"
	.size	.L.str.37, 41

	.type	.L.str.38,@object               // @.str.38
.L.str.38:
	.asciz	"\0013%s: try_to_unmap_dmabuf_page fail\n"
	.size	.L.str.38, 37

	.type	.L.str.39,@object               // @.str.39
.L.str.39:
	.asciz	"\0013%s: calculate diff_checksum_table failed\n"
	.size	.L.str.39, 44

	.type	.L.str.40,@object               // @.str.40
.L.str.40:
	.asciz	"%s"
	.size	.L.str.40, 3

	.type	.L__func__.try_to_unmap_dmabuf_page,@object // @__func__.try_to_unmap_dmabuf_page
.L__func__.try_to_unmap_dmabuf_page:
	.asciz	"try_to_unmap_dmabuf_page"
	.size	.L__func__.try_to_unmap_dmabuf_page, 25

	.type	.L.str.41,@object               // @.str.41
.L.str.41:
	.asciz	"\0013%s: try_to_unmap_uva fail\n"
	.size	.L.str.41, 29

	.type	.L.str.42,@object               // @.str.42
.L.str.42:
	.asciz	"\0013%s: try_to_unmap_kva fail\n"
	.size	.L.str.42, 29

	.type	.L.str.43,@object               // @.str.43
.L.str.43:
	.asciz	"\0013%s: try_to_unmap_iova fail\n"
	.size	.L.str.43, 30

	.type	.L.str.44,@object               // @.str.44
.L.str.44:
	.asciz	"\0013%s: try_to_unmap_gva fail\n"
	.size	.L.str.44, 29

	.type	.L.str.45,@object               // @.str.45
.L.str.45:
	.asciz	"\0013%s: attach num is invalid, before unmap attach num is %d, after unmap attach num is %d\n"
	.size	.L.str.45, 90

	.type	.L.str.46,@object               // @.str.46
.L.str.46:
	.asciz	"\0013%s: try_to_map_gva fail\n"
	.size	.L.str.46, 27

	.type	.L.str.47,@object               // @.str.47
.L.str.47:
	.asciz	"\0013%s: try_to_map_iova fail\n"
	.size	.L.str.47, 28

	.type	.L.str.48,@object               // @.str.48
.L.str.48:
	.asciz	"\0013%s: try_to_map_kva fail\n"
	.size	.L.str.48, 27

	.type	.L.str.49,@object               // @.str.49
.L.str.49:
	.asciz	"\0013%s: try_to_map_uva fail\n"
	.size	.L.str.49, 27

	.type	.L.str.50,@object               // @.str.50
.L.str.50:
	.asciz	"%s: ino[%lu] page_num[%lu]"
	.size	.L.str.50, 27

	.type	.L__func__.__dmabuf_diff_reclaim_new_buffer,@object // @__func__.__dmabuf_diff_reclaim_new_buffer
.L__func__.__dmabuf_diff_reclaim_new_buffer:
	.asciz	"__dmabuf_diff_reclaim_new_buffer"
	.size	.L__func__.__dmabuf_diff_reclaim_new_buffer, 33

	.type	.L.str.51,@object               // @.str.51
.L.str.51:
	.asciz	"\0013%s, buffer[%lu] add dmabuf checksum fail\n"
	.size	.L.str.51, 44

	.type	.L.str.52,@object               // @.str.52
.L.str.52:
	.asciz	"\0013%s, buffer[%lu] __dmabuf_diff_reclaim_post fail\n"
	.size	.L.str.52, 51

	.type	.L.str.53,@object               // @.str.53
.L.str.53:
	.asciz	"%s, buffer[%lu]"
	.size	.L.str.53, 16

	.type	.L__func__.__dmabuf_diff_reclaim_post,@object // @__func__.__dmabuf_diff_reclaim_post
.L__func__.__dmabuf_diff_reclaim_post:
	.asciz	"__dmabuf_diff_reclaim_post"
	.size	.L__func__.__dmabuf_diff_reclaim_post, 27

	.type	.L.str.54,@object               // @.str.54
.L.str.54:
	.asciz	"\0013%s, __dmabuf_try_alloc_extid fail, err=%d\n"
	.size	.L.str.54, 45

	.type	.L.str.55,@object               // @.str.55
.L.str.55:
	.asciz	"\0013%s, dmabuf_page_swap_out fail\n"
	.size	.L.str.55, 33

	.type	.L.str.56,@object               // @.str.56
.L.str.56:
	.asciz	"\0013[DMA_SWAP]%s, buffer[%lu] calculate checksum for consistency check failed, err=%d\n"
	.size	.L.str.56, 85

	.type	.L.str.57,@object               // @.str.57
.L.str.57:
	.asciz	"\0013%s, buffer[%lu] free sgtable fail\n"
	.size	.L.str.57, 37

	.type	.L.str.58,@object               // @.str.58
.L.str.58:
	.asciz	"__dmabuf_try_alloc_extid"
	.size	.L.str.58, 25

	.type	.L__func__.__dmabuf_diff_reclaim_changed_buffer,@object // @__func__.__dmabuf_diff_reclaim_changed_buffer
.L__func__.__dmabuf_diff_reclaim_changed_buffer:
	.asciz	"__dmabuf_diff_reclaim_changed_buffer"
	.size	.L__func__.__dmabuf_diff_reclaim_changed_buffer, 37

	.type	.L.str.59,@object               // @.str.59
.L.str.59:
	.asciz	"%s: ino[%lu]"
	.size	.L.str.59, 13

	.type	.L__func__.__dmabuf_reclaim_without_io,@object // @__func__.__dmabuf_reclaim_without_io
.L__func__.__dmabuf_reclaim_without_io:
	.asciz	"__dmabuf_reclaim_without_io"
	.size	.L__func__.__dmabuf_reclaim_without_io, 28

	.type	.L.str.60,@object               // @.str.60
.L.str.60:
	.asciz	"\0013%s, dmabuf free sgtable failed\n"
	.size	.L.str.60, 34

	.type	.L__func__.try_to_map_dmabuf_page,@object // @__func__.try_to_map_dmabuf_page
.L__func__.try_to_map_dmabuf_page:
	.asciz	"try_to_map_dmabuf_page"
	.size	.L__func__.try_to_map_dmabuf_page, 23

	.type	.L.str.61,@object               // @.str.61
.L.str.61:
	.asciz	"\0013%s, alloc dmabuf extentid fail, err=%d\n"
	.size	.L.str.61, 42

	.type	.L.str.62,@object               // @.str.62
.L.str.62:
	.asciz	"\0013%s, dmabuf page swap out fail\n"
	.size	.L.str.62, 33

	.type	.L.str.63,@object               // @.str.63
.L.str.63:
	.asciz	"\0013%s, dmabuf free sgtable fail\n"
	.size	.L.str.63, 32

	.type	.L__func__.__dmabuf_resume,@object // @__func__.__dmabuf_resume
.L__func__.__dmabuf_resume:
	.asciz	"__dmabuf_resume"
	.size	.L__func__.__dmabuf_resume, 16

	.type	.L.str.64,@object               // @.str.64
.L.str.64:
	.asciz	"\0016[DMA_SWAP]%s, buffer[%lu] size[%u] start swap-in\n"
	.size	.L.str.64, 52

	.type	.L.str.65,@object               // @.str.65
.L.str.65:
	.asciz	"\0013%s, dmabuf realloc sgtable fail\n"
	.size	.L.str.65, 35

	.type	.L.str.66,@object               // @.str.66
.L.str.66:
	.asciz	"\0013%s, dmabuf page swap in fail\n"
	.size	.L.str.66, 32

	.type	.L.str.67,@object               // @.str.67
.L.str.67:
	.asciz	"\0013[DMA_SWAP]%s, buffer[%lu] data consistency check failed\n"
	.size	.L.str.67, 59

	.type	.L.str.68,@object               // @.str.68
.L.str.68:
	.asciz	"\0013%s, try_to_map_dmabuf_page fail\n"
	.size	.L.str.68, 35

	.type	.L.str.69,@object               // @.str.69
.L.str.69:
	.asciz	"\0013%s, free extid fail\n"
	.size	.L.str.69, 23

	.type	.L.str.70,@object               // @.str.70
.L.str.70:
	.asciz	"\0016[DMA_SWAP]%s: Buffer-In: size[%u]KB, duration[%lld]us\n"
	.size	.L.str.70, 57

	.type	.L.str.71,@object               // @.str.71
.L.str.71:
	.asciz	"buffer_alloc_sgtable, count=%d"
	.size	.L.str.71, 31

	.type	.L__func__.__dmabuf_resume_get_para,@object // @__func__.__dmabuf_resume_get_para
.L__func__.__dmabuf_resume_get_para:
	.asciz	"__dmabuf_resume_get_para"
	.size	.L__func__.__dmabuf_resume_get_para, 25

	.type	.L.str.72,@object               // @.str.72
.L.str.72:
	.asciz	"\0013%s, dmabuf page swap get para fail\n"
	.size	.L.str.72, 38

	.type	.L.str.73,@object               // @.str.73
.L.str.73:
	.asciz	"\0013%s, io fail, post-processing skip[%lu]\n"
	.size	.L.str.73, 42

	.type	.L__func__.__dmabuf_resume_post_io,@object // @__func__.__dmabuf_resume_post_io
.L__func__.__dmabuf_resume_post_io:
	.asciz	"__dmabuf_resume_post_io"
	.size	.L__func__.__dmabuf_resume_post_io, 24

	.type	.L.str.74,@object               // @.str.74
.L.str.74:
	.asciz	"\0016[DMA_SWAP]%s: hardware crc32 supported\n"
	.size	.L.str.74, 42

	.type	.L__func__.dmabuf_reclaim_init,@object // @__func__.dmabuf_reclaim_init
.L__func__.dmabuf_reclaim_init:
	.asciz	"dmabuf_reclaim_init"
	.size	.L__func__.dmabuf_reclaim_init, 20

	.type	.L.str.75,@object               // @.str.75
.L.str.75:
	.asciz	"\0013%s, create file node fail\n"
	.size	.L.str.75, 29

	.type	.L.str.76,@object               // @.str.76
.L.str.76:
	.asciz	"\0013%s: init succ!\n"
	.size	.L.str.76, 18

	.type	.L.str.77,@object               // @.str.77
.L.str.77:
	.asciz	"\0013%s: init fail!\n"
	.size	.L.str.77, 18

	.type	.L.str.78,@object               // @.str.78
.L.str.78:
	.asciz	"ldk_reclaim_process_dmabuf_enable"
	.size	.L.str.78, 34

	.type	enable_fops,@object             // @enable_fops
	.data
	.p2align	3
enable_fops:
	.word	0                               // 0x0
	.zero	4
	.xword	dmabuf_reclaim_enable_open
	.xword	seq_read
	.xword	0
	.xword	dmabuf_reclaim_enable_write
	.xword	seq_lseek
	.xword	single_release
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.size	enable_fops, 96

	.type	.L.str.79,@object               // @.str.79
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str.79:
	.asciz	"\0013Failed to create swapout_process_dmabuf\n"
	.size	.L.str.79, 43

	.type	.L.str.80,@object               // @.str.80
.L.str.80:
	.asciz	"ldk_swapout_process_dmabuf"
	.size	.L.str.80, 27

	.type	swapout_fops,@object            // @swapout_fops
	.data
	.p2align	3
swapout_fops:
	.word	0                               // 0x0
	.zero	4
	.xword	dmabuf_swapout_open
	.xword	seq_read
	.xword	0
	.xword	dmabuf_swapout_write
	.xword	seq_lseek
	.xword	single_release
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.size	swapout_fops, 96

	.type	.L.str.81,@object               // @.str.81
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str.81:
	.asciz	"ldk_swapin_process_dmabuf"
	.size	.L.str.81, 26

	.type	swapin_fops,@object             // @swapin_fops
	.data
	.p2align	3
swapin_fops:
	.word	0                               // 0x0
	.zero	4
	.xword	dmabuf_swapin_open
	.xword	seq_read
	.xword	0
	.xword	dmabuf_swapin_write
	.xword	seq_lseek
	.xword	single_release
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.size	swapin_fops, 96

	.type	.L.str.82,@object               // @.str.82
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str.82:
	.asciz	"\0013Failed to create swapin_process_dmabuf\n"
	.size	.L.str.82, 42

	.type	.L.str.83,@object               // @.str.83
.L.str.83:
	.asciz	"dmabuf_reclaim_enable = %d\n"
	.size	.L.str.83, 28

	.type	.L.str.84,@object               // @.str.84
.L.str.84:
	.asciz	"%d"
	.size	.L.str.84, 3

	.type	.L.str.85,@object               // @.str.85
.L.str.85:
	.asciz	"\0013Input parameters are invalid\n"
	.size	.L.str.85, 32

	.type	.L.str.86,@object               // @.str.86
.L.str.86:
	.asciz	"\0016dmabuf_reclaim_enable_write: enable=%d\n"
	.size	.L.str.86, 42

	.type	.L.str.87,@object               // @.str.87
.L.str.87:
	.asciz	"\0013dmabuf_page_swap_space_init success\n"
	.size	.L.str.87, 39

	.type	.L.str.88,@object               // @.str.88
.L.str.88:
	.asciz	"\0013dmabuf_reclaim_enable_write: invalid input = %d\n"
	.size	.L.str.88, 51

	.type	.L.str.89,@object               // @.str.89
.L.str.89:
	.asciz	"\0013reclaim_dmabuf_enable_write: dmabuf_page_swap_space_init fail\n"
	.size	.L.str.89, 65

	.type	.L.str.91,@object               // @.str.91
.L.str.91:
	.asciz	"dmabuf_swapout\n"
	.size	.L.str.91, 16

	.type	.L.str.92,@object               // @.str.92
.L.str.92:
	.asciz	"%lu"
	.size	.L.str.92, 4

	.type	.L.str.93,@object               // @.str.93
.L.str.93:
	.asciz	"\0013dmabuf_swapout_write: ino=%lu fail\n"
	.size	.L.str.93, 38

	.type	.L.str.94,@object               // @.str.94
.L.str.94:
	.asciz	"dmabuf_swapin\n"
	.size	.L.str.94, 15

	.type	.L.str.95,@object               // @.str.95
.L.str.95:
	.asciz	"\0013dmabuf_swapin_write: ino=%lu fail\n"
	.size	.L.str.95, 37

	.type	.Lswitch.table.verify_dmabuf_page_checksum,@object // @switch.table.verify_dmabuf_page_checksum
	.section	.rodata,"a",@progbits
	.p2align	2
.Lswitch.table.verify_dmabuf_page_checksum:
	.word	64                              // 0x40
	.word	8                               // 0x8
	.word	1                               // 0x1
	.size	.Lswitch.table.verify_dmabuf_page_checksum, 12

	.type	.Lg__usr1_hmos_for_chipset_src_increment_sourcecode_out_generic_generic_arm_64only_general_8425P_phone_standard_hongmeng_build_tmp_work_shared_sharedrepo_hm_ldk_nashvilleoh_git_platform_source_basicplatform_drivers_dma_buf_dmabuf_reclaim_dmabuf_reclaim__pauth_pac_globals,@object // @g__usr1_hmos_for_chipset_src_increment_sourcecode_out_generic_generic_arm_64only_general_8425P_phone_standard_hongmeng_build_tmp_work_shared_sharedrepo_hm_ldk_nashvilleoh_git_platform_source_basicplatform_drivers_dma_buf_dmabuf_reclaim_dmabuf_reclaim__pauth_pac_globals
	.section	.preinit_array,"awR",@preinit_array,unique,1
	.p2align	3
.Lg__usr1_hmos_for_chipset_src_increment_sourcecode_out_generic_generic_arm_64only_general_8425P_phone_standard_hongmeng_build_tmp_work_shared_sharedrepo_hm_ldk_nashvilleoh_git_platform_source_basicplatform_drivers_dma_buf_dmabuf_reclaim_dmabuf_reclaim__pauth_pac_globals:
	.xword	.L__pauth_pac_globals
	.size	.Lg__usr1_hmos_for_chipset_src_increment_sourcecode_out_generic_generic_arm_64only_general_8425P_phone_standard_hongmeng_build_tmp_work_shared_sharedrepo_hm_ldk_nashvilleoh_git_platform_source_basicplatform_drivers_dma_buf_dmabuf_reclaim_dmabuf_reclaim__pauth_pac_globals, 8

	.ident	"OHOS (BiSheng Mobile STD 203.2.0.B048) clang version 15.0.4 (llvm-project 911c6ef03e04)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym dmabuf_reclaim_init
	.addrsig_sym dmabuf_reclaim_enable_open
	.addrsig_sym seq_read
	.addrsig_sym dmabuf_reclaim_enable_write
	.addrsig_sym seq_lseek
	.addrsig_sym single_release
	.addrsig_sym dmabuf_reclaim_enable_show
	.addrsig_sym dmabuf_swapout_open
	.addrsig_sym dmabuf_swapout_write
	.addrsig_sym dmabuf_swapout_show
	.addrsig_sym dmabuf_swapin_open
	.addrsig_sym dmabuf_swapin_write
	.addrsig_sym dmabuf_swapin_show
	.addrsig_sym .L__pauth_pac_globals
	.addrsig_sym dmabuf_gpu_cb_mutex
	.addrsig_sym dmabuf_reclaim_enable_mutex
	.addrsig_sym __initcall__kmod_dmabuf_reclaim__320_1687_dmabuf_reclaim_init4
	.addrsig_sym enable_fops
	.addrsig_sym swapout_fops
	.addrsig_sym swapin_fops

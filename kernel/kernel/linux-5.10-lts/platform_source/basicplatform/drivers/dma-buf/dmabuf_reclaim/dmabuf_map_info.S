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
	.file	"dmabuf_map_info.c"
	.globl	alloc_buffer_map_info           // -- Begin function alloc_buffer_map_info
	.p2align	2
	.type	alloc_buffer_map_info,@function
alloc_buffer_map_info:                  // @alloc_buffer_map_info
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-48]!           // 16-byte Folded Spill
	adrp	x8, :got:kmalloc_caches
	stp	x22, x21, [sp, #16]             // 16-byte Folded Spill
	stp	x20, x19, [sp, #32]             // 16-byte Folded Spill
	mov	x19, x0
	mov	w1, #3264
	mov	w2, #192
	ldr	x8, [x8, :got_lo12:kmalloc_caches]
	mov	x29, sp
	ldr	x0, [x8, #16]
	bl	kmem_cache_alloc_trace
	cbz	x0, .LBB0_3
// %bb.1:
	adrp	x21, .L.str.15
	add	x21, x21, :lo12:.L.str.15
	adrp	x22, __init_va_info.__key
	add	x22, x22, :lo12:__init_va_info.__key
	mov	x20, x0
	add	x0, x0, #64
	mov	x1, x21
	mov	x2, x22
	str	x20, [x20]
	str	x20, [x20, #8]
	bl	__mutex_init
	add	x8, x20, #16
	add	x0, x20, #96
	mov	x1, x21
	mov	x2, x22
	str	x8, [x20, #16]
	str	x8, [x20, #24]
	bl	__mutex_init
	add	x8, x20, #32
	add	x0, x20, #128
	mov	x1, x21
	mov	x2, x22
	str	x8, [x20, #32]
	str	x8, [x20, #40]
	bl	__mutex_init
	add	x8, x20, #48
	add	x0, x20, #160
	mov	x1, x21
	mov	x2, x22
	str	x8, [x20, #48]
	str	x8, [x20, #56]
	bl	__mutex_init
	mov	x0, x19
	mov	x1, x20
	bl	buffer_info_set
	mov	w0, wzr
.LBB0_2:
	ldp	x20, x19, [sp, #32]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #48             // 16-byte Folded Reload
	hint	#31
	ret
.LBB0_3:
	adrp	x0, .L.str
	add	x0, x0, :lo12:.L.str
	adrp	x1, .L__func__.alloc_buffer_map_info
	add	x1, x1, :lo12:.L__func__.alloc_buffer_map_info
	bl	printk
	mov	w0, #-12
	b	.LBB0_2
.Lfunc_end0:
	.size	alloc_buffer_map_info, .Lfunc_end0-alloc_buffer_map_info
                                        // -- End function
	.globl	free_buffer_map_info            // -- Begin function free_buffer_map_info
	.p2align	2
	.type	free_buffer_map_info,@function
free_buffer_map_info:                   // @free_buffer_map_info
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	stp	x24, x23, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	bl	buffer_info_get
	cbz	x0, .LBB1_6
// %bb.1:
	add	x20, x0, #128
	mov	x19, x0
	mov	x0, x20
	mov	x22, #256
	movk	x22, #57005, lsl #48
	bl	mutex_lock
	mov	x23, x19
	ldr	x21, [x23, #32]!
	cmp	x21, x23
	b.ne	.LBB1_8
.LBB1_2:
	mov	x0, x20
	bl	mutex_unlock
	add	x20, x19, #96
	mov	x0, x20
	bl	mutex_lock
	mov	x23, x19
	ldr	x21, [x23, #16]!
	cmp	x21, x23
	b.ne	.LBB1_11
.LBB1_3:
	mov	x0, x20
	bl	mutex_unlock
	add	x20, x19, #64
	mov	x0, x20
	bl	mutex_lock
	ldr	x21, [x19]
	cmp	x21, x19
	b.ne	.LBB1_14
.LBB1_4:
	mov	x0, x20
	bl	mutex_unlock
	add	x20, x19, #160
	mov	x0, x20
	bl	mutex_lock
	mov	x23, x19
	ldr	x21, [x23, #48]!
	cmp	x21, x23
	b.ne	.LBB1_17
.LBB1_5:
	mov	x0, x20
	bl	mutex_unlock
	mov	x0, x19
	bl	kfree
.LBB1_6:
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	hint	#31
	ret
.LBB1_7:                                //   in Loop: Header=BB1_8 Depth=1
	add	x8, x22, #34
	mov	x0, x21
	stp	x22, x8, [x21]
	bl	kfree
	mov	x21, x24
	cmp	x24, x23
	b.eq	.LBB1_2
.LBB1_8:                                // =>This Inner Loop Header: Depth=1
	mov	x0, x21
	ldr	x24, [x21]
	bl	__list_del_entry_valid
	tbz	w0, #0, .LBB1_7
// %bb.9:                               //   in Loop: Header=BB1_8 Depth=1
	ldp	x9, x8, [x21]
	str	x8, [x9, #8]
	str	x9, [x8]
	b	.LBB1_7
.LBB1_10:                               //   in Loop: Header=BB1_11 Depth=1
	add	x8, x22, #34
	mov	x0, x21
	stp	x22, x8, [x21]
	bl	kfree
	mov	x21, x24
	cmp	x24, x23
	b.eq	.LBB1_3
.LBB1_11:                               // =>This Inner Loop Header: Depth=1
	mov	x0, x21
	ldr	x24, [x21]
	bl	__list_del_entry_valid
	tbz	w0, #0, .LBB1_10
// %bb.12:                              //   in Loop: Header=BB1_11 Depth=1
	ldp	x9, x8, [x21]
	str	x8, [x9, #8]
	str	x9, [x8]
	b	.LBB1_10
.LBB1_13:                               //   in Loop: Header=BB1_14 Depth=1
	add	x8, x22, #34
	mov	x0, x21
	stp	x22, x8, [x21]
	bl	kfree
	mov	x21, x23
	cmp	x23, x19
	b.eq	.LBB1_4
.LBB1_14:                               // =>This Inner Loop Header: Depth=1
	mov	x0, x21
	ldr	x23, [x21]
	bl	__list_del_entry_valid
	tbz	w0, #0, .LBB1_13
// %bb.15:                              //   in Loop: Header=BB1_14 Depth=1
	ldp	x9, x8, [x21]
	str	x8, [x9, #8]
	str	x9, [x8]
	b	.LBB1_13
.LBB1_16:                               //   in Loop: Header=BB1_17 Depth=1
	add	x8, x22, #34
	mov	x0, x21
	stp	x22, x8, [x21]
	bl	kfree
	mov	x21, x24
	cmp	x24, x23
	b.eq	.LBB1_5
.LBB1_17:                               // =>This Inner Loop Header: Depth=1
	mov	x0, x21
	ldr	x24, [x21]
	bl	__list_del_entry_valid
	tbz	w0, #0, .LBB1_16
// %bb.18:                              //   in Loop: Header=BB1_17 Depth=1
	ldp	x9, x8, [x21]
	str	x8, [x9, #8]
	str	x9, [x8]
	b	.LBB1_16
.Lfunc_end1:
	.size	free_buffer_map_info, .Lfunc_end1-free_buffer_map_info
                                        // -- End function
	.globl	record_buffer_uva_info          // -- Begin function record_buffer_uva_info
	.p2align	2
	.type	record_buffer_uva_info,@function
record_buffer_uva_info:                 // @record_buffer_uva_info
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	str	x23, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	mov	x22, x2
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	mov	x19, x1
	mov	x20, x0
	bl	is_direct_reclaim_buffer
	tbnz	w0, #0, .LBB2_3
.LBB2_1:
	mov	w0, wzr
.LBB2_2:
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldr	x23, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	hint	#31
	ret
.LBB2_3:
	mov	x0, x20
	bl	buffer_info_get
	cbz	x0, .LBB2_15
// %bb.4:
	adrp	x8, :got:kmalloc_caches
	mov	x20, x0
	mov	w1, #3520
	mov	w2, #64
	ldr	x8, [x8, :got_lo12:kmalloc_caches]
	ldr	x0, [x8, #48]
	bl	kmem_cache_alloc_trace
	cbz	x0, .LBB2_16
// %bb.5:
	adrp	x8, :got:liblinux_thread_offset
	adrp	x11, :got:liblinux_thread_key
	mov	w10, #1
	//APP
	mrs	x12, TPIDR_EL0

	//NO_APP
	mov	x21, x0
	mov	w1, #16
	ldr	x8, [x8, :got_lo12:liblinux_thread_offset]
	mov	w3, #16
	ldr	x9, [x19]
	ldr	x11, [x11, :got_lo12:liblinux_thread_key]
	str	x19, [x0, #32]
	ldr	w8, [x8]
	str	w10, [x0, #40]
	stp	x9, x22, [x0, #16]
	add	x0, x0, #44
	ldr	w9, [x11]
	sub	x8, x12, x8
	ldr	x8, [x8]
	ldr	x8, [x8, x9, lsl #3]
	add	x2, x8, #1760
	bl	strncpy_s
	cbnz	w0, .LBB2_17
.LBB2_6:
	add	x22, x20, #96
	mov	x0, x22
	bl	mutex_lock
	mov	x23, x20
	ldr	x8, [x23, #16]!
	cmp	x8, x23
	b.ne	.LBB2_11
.LBB2_7:
	ldr	x19, [x20, #24]
	mov	x0, x21
	mov	x2, x23
	mov	x1, x19
	bl	__list_add_valid
	tbz	w0, #0, .LBB2_9
// %bb.8:
	str	x21, [x20, #24]
	stp	x23, x19, [x21]
	str	x21, [x19]
.LBB2_9:
	mov	x0, x22
	bl	mutex_unlock
	b	.LBB2_1
.LBB2_10:                               //   in Loop: Header=BB2_11 Depth=1
	mov	x8, x9
	cmp	x9, x23
	b.eq	.LBB2_7
.LBB2_11:                               // =>This Inner Loop Header: Depth=1
	ldr	x10, [x8, #32]
	ldr	x9, [x8]
	cmp	x10, x19
	b.ne	.LBB2_10
// %bb.12:                              //   in Loop: Header=BB2_11 Depth=1
	ldr	x10, [x8, #16]
	ldr	x11, [x19]
	cmp	x10, x11
	b.ne	.LBB2_10
// %bb.13:
	cbz	x8, .LBB2_7
// %bb.14:
	mov	x0, x22
	bl	mutex_unlock
	mov	x0, x21
	bl	kfree
	ldr	x2, [x19]
	adrp	x0, .L.str.3
	add	x0, x0, :lo12:.L.str.3
	adrp	x1, .L__func__.record_buffer_uva_info
	add	x1, x1, :lo12:.L__func__.record_buffer_uva_info
	bl	printk
	mov	w0, #-1
	b	.LBB2_2
.LBB2_15:
	mov	w0, #-22
	b	.LBB2_2
.LBB2_16:
	adrp	x0, .L.str.1
	add	x0, x0, :lo12:.L.str.1
	adrp	x1, .L__func__.record_buffer_uva_info
	add	x1, x1, :lo12:.L__func__.record_buffer_uva_info
	bl	printk
	mov	w0, #-12
	b	.LBB2_2
.LBB2_17:
	adrp	x0, .L.str.2
	add	x0, x0, :lo12:.L.str.2
	adrp	x1, .L__func__.record_buffer_uva_info
	add	x1, x1, :lo12:.L__func__.record_buffer_uva_info
	bl	printk
	b	.LBB2_6
.Lfunc_end2:
	.size	record_buffer_uva_info, .Lfunc_end2-record_buffer_uva_info
                                        // -- End function
	.globl	delete_buffer_uva_info          // -- Begin function delete_buffer_uva_info
	.p2align	2
	.type	delete_buffer_uva_info,@function
delete_buffer_uva_info:                 // @delete_buffer_uva_info
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-80]!           // 16-byte Folded Spill
	str	x25, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	stp	x24, x23, [sp, #32]             // 16-byte Folded Spill
	stp	x22, x21, [sp, #48]             // 16-byte Folded Spill
	mov	x21, x30
	stp	x20, x19, [sp, #64]             // 16-byte Folded Spill
	mov	x19, x1
	mov	x20, x0
	bl	is_direct_reclaim_buffer
	tbnz	w0, #0, .LBB3_2
.LBB3_1:
	ldp	x20, x19, [sp, #64]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #48]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #32]             // 16-byte Folded Reload
	ldr	x25, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #80             // 16-byte Folded Reload
	hint	#31
	ret
.LBB3_2:
	mov	x0, x20
	bl	buffer_info_get
	cbz	x0, .LBB3_1
// %bb.3:
	add	x20, x0, #96
	mov	x22, x0
	mov	x0, x20
	bl	mutex_lock
	ldr	x23, [x22, #16]!
	cmp	x23, x22
	b.ne	.LBB3_5
	b	.LBB3_11
.LBB3_4:                                //   in Loop: Header=BB3_5 Depth=1
	mov	x23, x8
	cmp	x8, x22
	b.eq	.LBB3_11
.LBB3_5:                                // =>This Inner Loop Header: Depth=1
	ldr	x9, [x23, #32]
	ldr	x8, [x23]
	cmp	x9, x19
	b.ne	.LBB3_4
// %bb.6:                               //   in Loop: Header=BB3_5 Depth=1
	ldr	x9, [x23, #16]
	ldr	x10, [x19]
	cmp	x9, x10
	b.ne	.LBB3_4
// %bb.7:
	cbz	x23, .LBB3_11
// %bb.8:
	mov	x0, x23
	bl	__list_del_entry_valid
	tbz	w0, #0, .LBB3_10
// %bb.9:
	ldp	x9, x8, [x23]
	str	x8, [x9, #8]
	str	x9, [x8]
.LBB3_10:
	mov	x8, #256
	mov	w9, #34
	movk	x8, #57005, lsl #48
	mov	x0, x23
	orr	x9, x8, x9
	stp	x8, x9, [x23]
	bl	kfree
	mov	x0, x20
	bl	mutex_unlock
	b	.LBB3_1
.LBB3_11:
	mov	x0, x20
	bl	mutex_unlock
	mov	x0, x20
	bl	mutex_lock
	ldr	x8, [x22]
	cmp	x8, x22
	b.eq	.LBB3_14
// %bb.12:
	adrp	x23, .L.str.16
	add	x23, x23, :lo12:.L.str.16
	adrp	x24, .L__func__.__dump_uva_info
	add	x24, x24, :lo12:.L__func__.__dump_uva_info
.LBB3_13:                               // =>This Inner Loop Header: Depth=1
	ldp	x6, x2, [x8, #24]
	mov	x0, x23
	mov	x1, x24
	ldr	x5, [x8, #16]
	ldr	x25, [x8]
	ldp	x3, x4, [x2]
	bl	printk
	mov	x8, x25
	cmp	x25, x22
	b.ne	.LBB3_13
.LBB3_14:
	mov	x0, x20
	bl	mutex_unlock
	mov	x30, x21
	adrp	x0, .L.str.4
	add	x0, x0, :lo12:.L.str.4
	adrp	x1, .L__func__.delete_buffer_uva_info
	add	x1, x1, :lo12:.L__func__.delete_buffer_uva_info
	mov	x3, x19
	hint	#7
	ldr	x4, [x19]
	mov	x2, x30
	bl	printk
	b	.LBB3_1
.Lfunc_end3:
	.size	delete_buffer_uva_info, .Lfunc_end3-delete_buffer_uva_info
                                        // -- End function
	.globl	record_buffer_kva_info          // -- Begin function record_buffer_kva_info
	.p2align	2
	.type	record_buffer_kva_info,@function
record_buffer_kva_info:                 // @record_buffer_kva_info
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	stp	x24, x23, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	mov	x23, x3
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	mov	x22, x2
	mov	x19, x1
	mov	x20, x0
	bl	is_direct_reclaim_buffer
	tbnz	w0, #0, .LBB4_3
.LBB4_1:
	mov	w0, wzr
.LBB4_2:
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	hint	#31
	ret
.LBB4_3:
	mov	x0, x20
	bl	buffer_info_get
	cbz	x0, .LBB4_12
// %bb.4:
	adrp	x8, :got:kmalloc_caches
	mov	x21, x0
	mov	w1, #3520
	mov	w2, #48
	ldr	x8, [x8, :got_lo12:kmalloc_caches]
	ldr	x0, [x8, #48]
	bl	kmem_cache_alloc_trace
	cbz	x0, .LBB4_13
// %bb.5:
	mov	w8, #1
	stp	x19, x22, [x0, #16]
	add	x22, x21, #128
	mov	x20, x0
	str	x23, [x0, #32]
	add	x24, x21, #32
	str	w8, [x0, #40]
	mov	x0, x22
	bl	mutex_lock
	mov	x8, x24
.LBB4_6:                                // =>This Inner Loop Header: Depth=1
	ldr	x8, [x8]
	cmp	x8, x24
	b.eq	.LBB4_9
// %bb.7:                               //   in Loop: Header=BB4_6 Depth=1
	ldr	x9, [x8, #16]
	cmp	x9, x19
	b.ne	.LBB4_6
// %bb.8:
	cbnz	x8, .LBB4_14
.LBB4_9:
	ldr	x19, [x21, #40]
	mov	x0, x20
	mov	x2, x24
	mov	x1, x19
	bl	__list_add_valid
	tbz	w0, #0, .LBB4_11
// %bb.10:
	str	x20, [x21, #40]
	stp	x24, x19, [x20]
	str	x20, [x19]
.LBB4_11:
	mov	x0, x22
	bl	mutex_unlock
	b	.LBB4_1
.LBB4_12:
	mov	w0, #-22
	b	.LBB4_2
.LBB4_13:
	adrp	x0, .L.str.1
	add	x0, x0, :lo12:.L.str.1
	adrp	x1, .L__func__.record_buffer_kva_info
	add	x1, x1, :lo12:.L__func__.record_buffer_kva_info
	bl	printk
	mov	w0, #-12
	b	.LBB4_2
.LBB4_14:
	mov	x0, x22
	bl	mutex_unlock
	adrp	x0, .L.str.5
	add	x0, x0, :lo12:.L.str.5
	adrp	x1, .L__func__.record_buffer_kva_info
	add	x1, x1, :lo12:.L__func__.record_buffer_kva_info
	mov	x2, x19
	bl	printk
	mov	x0, x20
	bl	kfree
	mov	w0, #-1
	b	.LBB4_2
.Lfunc_end4:
	.size	record_buffer_kva_info, .Lfunc_end4-record_buffer_kva_info
                                        // -- End function
	.globl	delete_buffer_kva_info          // -- Begin function delete_buffer_kva_info
	.p2align	2
	.type	delete_buffer_kva_info,@function
delete_buffer_kva_info:                 // @delete_buffer_kva_info
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-80]!           // 16-byte Folded Spill
	str	x25, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	stp	x24, x23, [sp, #32]             // 16-byte Folded Spill
	stp	x22, x21, [sp, #48]             // 16-byte Folded Spill
	mov	x21, x30
	stp	x20, x19, [sp, #64]             // 16-byte Folded Spill
	mov	x19, x1
	mov	x20, x0
	bl	is_direct_reclaim_buffer
	tbnz	w0, #0, .LBB5_2
.LBB5_1:
	ldp	x20, x19, [sp, #64]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #48]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #32]             // 16-byte Folded Reload
	ldr	x25, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #80             // 16-byte Folded Reload
	hint	#31
	ret
.LBB5_2:
	mov	x0, x20
	bl	buffer_info_get
	cbz	x0, .LBB5_1
// %bb.3:
	add	x20, x0, #128
	add	x24, x0, #32
	mov	x0, x20
	bl	mutex_lock
	mov	x22, x24
.LBB5_4:                                // =>This Inner Loop Header: Depth=1
	ldr	x22, [x22]
	cmp	x22, x24
	b.eq	.LBB5_10
// %bb.5:                               //   in Loop: Header=BB5_4 Depth=1
	ldr	x8, [x22, #16]
	cmp	x8, x19
	b.ne	.LBB5_4
// %bb.6:
	cbz	x22, .LBB5_10
// %bb.7:
	mov	x0, x22
	bl	__list_del_entry_valid
	tbz	w0, #0, .LBB5_9
// %bb.8:
	ldp	x9, x8, [x22]
	str	x8, [x9, #8]
	str	x9, [x8]
.LBB5_9:
	mov	x8, #256
	mov	w9, #34
	movk	x8, #57005, lsl #48
	mov	x0, x22
	orr	x9, x8, x9
	stp	x8, x9, [x22]
	bl	kfree
	mov	x0, x20
	bl	mutex_unlock
	b	.LBB5_1
.LBB5_10:
	mov	x0, x20
	bl	mutex_unlock
	mov	x0, x20
	bl	mutex_lock
	ldr	x8, [x24]
	cmp	x8, x24
	b.eq	.LBB5_13
// %bb.11:
	adrp	x22, .L.str.17
	add	x22, x22, :lo12:.L.str.17
	adrp	x23, .L__func__.__dump_kva_info
	add	x23, x23, :lo12:.L__func__.__dump_kva_info
.LBB5_12:                               // =>This Inner Loop Header: Depth=1
	ldp	x2, x3, [x8, #16]
	mov	x0, x22
	mov	x1, x23
	ldr	x4, [x8, #32]
	ldr	x25, [x8]
	bl	printk
	mov	x8, x25
	cmp	x25, x24
	b.ne	.LBB5_12
.LBB5_13:
	mov	x0, x20
	bl	mutex_unlock
	mov	x30, x21
	adrp	x0, .L.str.6
	add	x0, x0, :lo12:.L.str.6
	adrp	x1, .L__func__.delete_buffer_kva_info
	add	x1, x1, :lo12:.L__func__.delete_buffer_kva_info
	mov	x3, x19
	hint	#7
	mov	x2, x30
	bl	printk
	b	.LBB5_1
.Lfunc_end5:
	.size	delete_buffer_kva_info, .Lfunc_end5-delete_buffer_kva_info
                                        // -- End function
	.globl	record_buffer_iova_info         // -- Begin function record_buffer_iova_info
	.p2align	2
	.type	record_buffer_iova_info,@function
record_buffer_iova_info:                // @record_buffer_iova_info
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	stp	x24, x23, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	mov	w24, w4
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	mov	x19, x3
	mov	x20, x2
	mov	x21, x1
	mov	x22, x0
	bl	is_direct_reclaim_buffer
	tbnz	w0, #0, .LBB6_3
.LBB6_1:
	mov	w0, wzr
.LBB6_2:
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	hint	#31
	ret
.LBB6_3:
	mov	x0, x22
	bl	buffer_info_get
	cbz	x0, .LBB6_16
// %bb.4:
	adrp	x8, :got:kmalloc_caches
	mov	x22, x0
	mov	w1, #3520
	mov	w2, #48
	ldr	x8, [x8, :got_lo12:kmalloc_caches]
	ldr	x0, [x8, #48]
	bl	kmem_cache_alloc_trace
	cbz	x0, .LBB6_17
// %bb.5:
	orr	w8, w24, #0x3
	mov	w9, #1
	add	x24, x22, #64
	mov	x23, x0
	stp	x21, x20, [x0, #16]
	str	x19, [x0, #32]
	stp	w8, w9, [x0, #40]
	mov	x0, x24
	bl	mutex_lock
	ldr	x8, [x22]
	cmp	x8, x22
	b.ne	.LBB6_10
.LBB6_6:
	ldr	x19, [x22, #8]
	mov	x0, x23
	mov	x2, x22
	mov	x1, x19
	bl	__list_add_valid
	tbz	w0, #0, .LBB6_8
// %bb.7:
	str	x23, [x22, #8]
	stp	x22, x19, [x23]
	str	x23, [x19]
.LBB6_8:
	mov	x0, x24
	bl	mutex_unlock
	b	.LBB6_1
.LBB6_9:                                //   in Loop: Header=BB6_10 Depth=1
	mov	x8, x9
	cmp	x9, x22
	b.eq	.LBB6_6
.LBB6_10:                               // =>This Inner Loop Header: Depth=1
	ldr	x10, [x8, #16]
	ldr	x9, [x8]
	cmp	x10, x21
	b.ne	.LBB6_9
// %bb.11:                              //   in Loop: Header=BB6_10 Depth=1
	ldr	x10, [x8, #24]
	cmp	x10, x20
	b.ne	.LBB6_9
// %bb.12:
	cbz	x8, .LBB6_6
// %bb.13:
	mov	x0, x24
	bl	mutex_unlock
	mov	x0, x23
	bl	kfree
	ldr	x2, [x21, #80]
	cbnz	x2, .LBB6_15
// %bb.14:
	ldr	x2, [x21]
.LBB6_15:
	adrp	x0, .L.str.7
	add	x0, x0, :lo12:.L.str.7
	adrp	x1, .L__func__.record_buffer_iova_info
	add	x1, x1, :lo12:.L__func__.record_buffer_iova_info
	mov	x3, x20
	mov	x4, x19
	bl	printk
	mov	w0, #-1
	b	.LBB6_2
.LBB6_16:
	mov	w0, #-22
	b	.LBB6_2
.LBB6_17:
	adrp	x0, .L.str.1
	add	x0, x0, :lo12:.L.str.1
	adrp	x1, .L__func__.record_buffer_iova_info
	add	x1, x1, :lo12:.L__func__.record_buffer_iova_info
	bl	printk
	mov	w0, #-12
	b	.LBB6_2
.Lfunc_end6:
	.size	record_buffer_iova_info, .Lfunc_end6-record_buffer_iova_info
                                        // -- End function
	.globl	delete_buffer_iova_info         // -- Begin function delete_buffer_iova_info
	.p2align	2
	.type	delete_buffer_iova_info,@function
delete_buffer_iova_info:                // @delete_buffer_iova_info
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-80]!           // 16-byte Folded Spill
	stp	x26, x25, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x24, x23, [sp, #32]             // 16-byte Folded Spill
	mov	w23, w3
	stp	x22, x21, [sp, #48]             // 16-byte Folded Spill
	mov	x21, x0
	stp	x20, x19, [sp, #64]             // 16-byte Folded Spill
	mov	x19, x2
	mov	x20, x1
	bl	is_direct_reclaim_buffer
	tbnz	w0, #0, .LBB7_2
.LBB7_1:
	ldp	x20, x19, [sp, #64]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #48]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #32]             // 16-byte Folded Reload
	ldp	x26, x25, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #80             // 16-byte Folded Reload
	hint	#31
	ret
.LBB7_2:
	mov	x0, x21
	bl	buffer_info_get
	cbz	x0, .LBB7_1
// %bb.3:
	add	x21, x0, #64
	mov	x22, x0
	mov	x0, x21
	bl	mutex_lock
	ldr	x24, [x22]
	cmp	x24, x22
	b.eq	.LBB7_12
// %bb.4:
	mov	x25, #256
	movk	x25, #57005, lsl #48
	b	.LBB7_7
.LBB7_5:                                //   in Loop: Header=BB7_7 Depth=1
	add	x8, x25, #34
	mov	x0, x24
	stp	x25, x8, [x24]
	bl	kfree
.LBB7_6:                                //   in Loop: Header=BB7_7 Depth=1
	mov	x24, x26
	cmp	x26, x22
	b.eq	.LBB7_12
.LBB7_7:                                // =>This Inner Loop Header: Depth=1
	ldr	x26, [x24]
	tbnz	w23, #0, .LBB7_10
// %bb.8:                               //   in Loop: Header=BB7_7 Depth=1
	ldr	x8, [x24, #16]
	cmp	x8, x20
	b.ne	.LBB7_6
// %bb.9:                               //   in Loop: Header=BB7_7 Depth=1
	ldr	x8, [x24, #24]
	cmp	x8, x19
	b.ne	.LBB7_6
	b	.LBB7_17
.LBB7_10:                               //   in Loop: Header=BB7_7 Depth=1
	mov	x0, x24
	bl	__list_del_entry_valid
	tbz	w0, #0, .LBB7_5
// %bb.11:                              //   in Loop: Header=BB7_7 Depth=1
	ldp	x9, x8, [x24]
	str	x8, [x9, #8]
	str	x9, [x8]
	b	.LBB7_5
.LBB7_12:
	mov	x0, x21
	bl	mutex_unlock
	tbnz	w23, #0, .LBB7_1
.LBB7_13:
	mov	x0, x21
	bl	mutex_lock
	ldr	x8, [x22]
	cmp	x8, x22
	b.ne	.LBB7_21
.LBB7_14:
	mov	x0, x21
	bl	mutex_unlock
	cbnz	x20, .LBB7_25
// %bb.15:
	adrp	x2, .L.str.9
	add	x2, x2, :lo12:.L.str.9
.LBB7_16:
	adrp	x0, .L.str.8
	add	x0, x0, :lo12:.L.str.8
	adrp	x1, .L__func__.delete_buffer_iova_info
	add	x1, x1, :lo12:.L__func__.delete_buffer_iova_info
	mov	x3, x19
	bl	printk
	b	.LBB7_1
.LBB7_17:
	cbz	x24, .LBB7_27
// %bb.18:
	mov	x0, x24
	bl	__list_del_entry_valid
	tbz	w0, #0, .LBB7_20
// %bb.19:
	ldp	x9, x8, [x24]
	str	x8, [x9, #8]
	str	x9, [x8]
.LBB7_20:
	add	x8, x25, #34
	mov	x0, x24
	stp	x25, x8, [x24]
	bl	kfree
	mov	x0, x21
	bl	mutex_unlock
	b	.LBB7_1
.LBB7_21:
	adrp	x23, .L.str.18
	add	x23, x23, :lo12:.L.str.18
	adrp	x24, .L__func__.__dump_iova_info
	add	x24, x24, :lo12:.L__func__.__dump_iova_info
	b	.LBB7_23
.LBB7_22:                               //   in Loop: Header=BB7_23 Depth=1
	ldp	x3, x4, [x8, #24]
	mov	x0, x23
	mov	x1, x24
	ldr	w5, [x8, #40]
	ldr	x25, [x8]
	bl	printk
	mov	x8, x25
	cmp	x25, x22
	b.eq	.LBB7_14
.LBB7_23:                               // =>This Inner Loop Header: Depth=1
	ldr	x9, [x8, #16]
	ldr	x2, [x9, #80]
	cbnz	x2, .LBB7_22
// %bb.24:                              //   in Loop: Header=BB7_23 Depth=1
	ldr	x2, [x9]
	b	.LBB7_22
.LBB7_25:
	ldr	x2, [x20, #80]
	cbnz	x2, .LBB7_16
// %bb.26:
	ldr	x2, [x20]
	b	.LBB7_16
.LBB7_27:
	mov	x0, x21
	bl	mutex_unlock
	b	.LBB7_13
.Lfunc_end7:
	.size	delete_buffer_iova_info, .Lfunc_end7-delete_buffer_iova_info
                                        // -- End function
	.globl	record_buffer_gva_info          // -- Begin function record_buffer_gva_info
	.p2align	2
	.type	record_buffer_gva_info,@function
record_buffer_gva_info:                 // @record_buffer_gva_info
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	stp	x24, x23, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	mov	x21, x0
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	mov	x19, x2
	mov	x20, x1
	bl	is_direct_reclaim_buffer
	tbnz	w0, #0, .LBB8_3
.LBB8_1:
	mov	w0, wzr
.LBB8_2:
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	hint	#31
	ret
.LBB8_3:
	mov	x0, x21
	bl	buffer_info_get
	cbz	x0, .LBB8_12
// %bb.4:
	adrp	x8, :got:kmalloc_caches
	mov	x21, x0
	mov	w1, #3520
	mov	w2, #32
	ldr	x8, [x8, :got_lo12:kmalloc_caches]
	ldr	x0, [x8, #48]
	bl	kmem_cache_alloc_trace
	cbz	x0, .LBB8_13
// %bb.5:
	add	x23, x21, #160
	mov	x22, x0
	stp	x20, x19, [x0, #16]
	mov	x0, x23
	add	x24, x21, #48
	bl	mutex_lock
	mov	x8, x24
.LBB8_6:                                // =>This Inner Loop Header: Depth=1
	ldr	x8, [x8]
	cmp	x8, x24
	b.eq	.LBB8_9
// %bb.7:                               //   in Loop: Header=BB8_6 Depth=1
	ldr	x9, [x8, #16]
	cmp	x9, x20
	b.ne	.LBB8_6
// %bb.8:
	cbnz	x8, .LBB8_14
.LBB8_9:
	ldr	x19, [x21, #56]
	mov	x0, x22
	mov	x2, x24
	mov	x1, x19
	bl	__list_add_valid
	tbz	w0, #0, .LBB8_11
// %bb.10:
	str	x22, [x21, #56]
	stp	x24, x19, [x22]
	str	x22, [x19]
.LBB8_11:
	mov	x0, x23
	bl	mutex_unlock
	b	.LBB8_1
.LBB8_12:
	mov	w0, #-22
	b	.LBB8_2
.LBB8_13:
	adrp	x0, .L.str.1
	add	x0, x0, :lo12:.L.str.1
	adrp	x1, .L__func__.record_buffer_gva_info
	add	x1, x1, :lo12:.L__func__.record_buffer_gva_info
	bl	printk
	mov	w0, #-12
	b	.LBB8_2
.LBB8_14:
	mov	x0, x23
	bl	mutex_unlock
	mov	x0, x22
	bl	kfree
	adrp	x0, .L.str.10
	add	x0, x0, :lo12:.L.str.10
	adrp	x1, .L__func__.record_buffer_gva_info
	add	x1, x1, :lo12:.L__func__.record_buffer_gva_info
	mov	x2, x20
	mov	x3, x19
	bl	printk
	mov	w0, #-1
	b	.LBB8_2
.Lfunc_end8:
	.size	record_buffer_gva_info, .Lfunc_end8-record_buffer_gva_info
                                        // -- End function
	.globl	delete_buffer_gva_info          // -- Begin function delete_buffer_gva_info
	.p2align	2
	.type	delete_buffer_gva_info,@function
delete_buffer_gva_info:                 // @delete_buffer_gva_info
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	stp	x24, x23, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	mov	x19, x1
	mov	x20, x0
	bl	is_direct_reclaim_buffer
	tbnz	w0, #0, .LBB9_2
.LBB9_1:
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	hint	#31
	ret
.LBB9_2:
	mov	x0, x20
	bl	buffer_info_get
	cbz	x0, .LBB9_1
// %bb.3:
	add	x20, x0, #160
	add	x23, x0, #48
	mov	x0, x20
	bl	mutex_lock
	mov	x21, x23
.LBB9_4:                                // =>This Inner Loop Header: Depth=1
	ldr	x21, [x21]
	cmp	x21, x23
	b.eq	.LBB9_10
// %bb.5:                               //   in Loop: Header=BB9_4 Depth=1
	ldr	x8, [x21, #16]
	cmp	x8, x19
	b.ne	.LBB9_4
// %bb.6:
	cbz	x21, .LBB9_10
// %bb.7:
	mov	x0, x21
	bl	__list_del_entry_valid
	tbz	w0, #0, .LBB9_9
// %bb.8:
	ldp	x9, x8, [x21]
	str	x8, [x9, #8]
	str	x9, [x8]
.LBB9_9:
	mov	x8, #256
	mov	w9, #34
	movk	x8, #57005, lsl #48
	mov	x0, x21
	orr	x9, x8, x9
	stp	x8, x9, [x21]
	bl	kfree
	mov	x0, x20
	bl	mutex_unlock
	b	.LBB9_1
.LBB9_10:
	mov	x0, x20
	bl	mutex_unlock
	mov	x0, x20
	bl	mutex_lock
	ldr	x8, [x23]
	cmp	x8, x23
	b.eq	.LBB9_13
// %bb.11:
	adrp	x21, .L.str.19
	add	x21, x21, :lo12:.L.str.19
	adrp	x22, .L__func__.__dump_gva_info
	add	x22, x22, :lo12:.L__func__.__dump_gva_info
.LBB9_12:                               // =>This Inner Loop Header: Depth=1
	ldp	x2, x3, [x8, #16]
	mov	x0, x21
	mov	x1, x22
	ldr	x24, [x8]
	bl	printk
	mov	x8, x24
	cmp	x24, x23
	b.ne	.LBB9_12
.LBB9_13:
	mov	x0, x20
	bl	mutex_unlock
	adrp	x0, .L.str.11
	add	x0, x0, :lo12:.L.str.11
	adrp	x1, .L__func__.delete_buffer_gva_info
	add	x1, x1, :lo12:.L__func__.delete_buffer_gva_info
	mov	x2, x19
	bl	printk
	b	.LBB9_1
.Lfunc_end9:
	.size	delete_buffer_gva_info, .Lfunc_end9-delete_buffer_gva_info
                                        // -- End function
	.globl	__dump_buffer_map_info          // -- Begin function __dump_buffer_map_info
	.p2align	2
	.type	__dump_buffer_map_info,@function
__dump_buffer_map_info:                 // @__dump_buffer_map_info
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	stp	x24, x23, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	bl	buffer_info_get
	cbz	x0, .LBB10_16
// %bb.1:
	add	x20, x0, #96
	mov	x19, x0
	mov	x0, x20
	bl	mutex_lock
	mov	x23, x19
	ldr	x8, [x23, #16]!
	cmp	x8, x23
	b.eq	.LBB10_4
// %bb.2:
	adrp	x21, .L.str.16
	add	x21, x21, :lo12:.L.str.16
	adrp	x22, .L__func__.__dump_uva_info
	add	x22, x22, :lo12:.L__func__.__dump_uva_info
.LBB10_3:                               // =>This Inner Loop Header: Depth=1
	ldp	x6, x2, [x8, #24]
	mov	x0, x21
	mov	x1, x22
	ldr	x5, [x8, #16]
	ldr	x24, [x8]
	ldp	x3, x4, [x2]
	bl	printk
	mov	x8, x24
	cmp	x24, x23
	b.ne	.LBB10_3
.LBB10_4:
	mov	x0, x20
	bl	mutex_unlock
	add	x20, x19, #128
	mov	x0, x20
	bl	mutex_lock
	mov	x23, x19
	ldr	x8, [x23, #32]!
	cmp	x8, x23
	b.eq	.LBB10_7
// %bb.5:
	adrp	x21, .L.str.17
	add	x21, x21, :lo12:.L.str.17
	adrp	x22, .L__func__.__dump_kva_info
	add	x22, x22, :lo12:.L__func__.__dump_kva_info
.LBB10_6:                               // =>This Inner Loop Header: Depth=1
	ldp	x2, x3, [x8, #16]
	mov	x0, x21
	mov	x1, x22
	ldr	x4, [x8, #32]
	ldr	x24, [x8]
	bl	printk
	mov	x8, x24
	cmp	x24, x23
	b.ne	.LBB10_6
.LBB10_7:
	mov	x0, x20
	bl	mutex_unlock
	add	x20, x19, #64
	mov	x0, x20
	bl	mutex_lock
	ldr	x8, [x19]
	cmp	x8, x19
	b.eq	.LBB10_12
// %bb.8:
	adrp	x21, .L.str.18
	add	x21, x21, :lo12:.L.str.18
	adrp	x22, .L__func__.__dump_iova_info
	add	x22, x22, :lo12:.L__func__.__dump_iova_info
.LBB10_9:                               // =>This Inner Loop Header: Depth=1
	ldr	x9, [x8, #16]
	ldr	x2, [x9, #80]
	cbnz	x2, .LBB10_11
// %bb.10:                              //   in Loop: Header=BB10_9 Depth=1
	ldr	x2, [x9]
.LBB10_11:                              //   in Loop: Header=BB10_9 Depth=1
	ldp	x3, x4, [x8, #24]
	mov	x0, x21
	mov	x1, x22
	ldr	w5, [x8, #40]
	ldr	x23, [x8]
	bl	printk
	mov	x8, x23
	cmp	x23, x19
	b.ne	.LBB10_9
.LBB10_12:
	mov	x0, x20
	bl	mutex_unlock
	add	x20, x19, #160
	mov	x0, x20
	bl	mutex_lock
	ldr	x8, [x19, #48]!
	cmp	x8, x19
	b.eq	.LBB10_15
// %bb.13:
	adrp	x21, .L.str.19
	add	x21, x21, :lo12:.L.str.19
	adrp	x22, .L__func__.__dump_gva_info
	add	x22, x22, :lo12:.L__func__.__dump_gva_info
.LBB10_14:                              // =>This Inner Loop Header: Depth=1
	ldp	x2, x3, [x8, #16]
	mov	x0, x21
	mov	x1, x22
	ldr	x23, [x8]
	bl	printk
	mov	x8, x23
	cmp	x23, x19
	b.ne	.LBB10_14
.LBB10_15:
	mov	x0, x20
	bl	mutex_unlock
.LBB10_16:
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	hint	#31
	ret
.Lfunc_end10:
	.size	__dump_buffer_map_info, .Lfunc_end10-__dump_buffer_map_info
                                        // -- End function
	.type	.L.str,@object                  // @.str
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str:
	.asciz	"\0013%s buffer map info alloc failed\n"
	.size	.L.str, 35

	.type	.L__func__.alloc_buffer_map_info,@object // @__func__.alloc_buffer_map_info
.L__func__.alloc_buffer_map_info:
	.asciz	"alloc_buffer_map_info"
	.size	.L__func__.alloc_buffer_map_info, 22

	.type	.L.str.1,@object                // @.str.1
.L.str.1:
	.asciz	"\0013%s alloc failed\n"
	.size	.L.str.1, 19

	.type	.L__func__.record_buffer_uva_info,@object // @__func__.record_buffer_uva_info
.L__func__.record_buffer_uva_info:
	.asciz	"record_buffer_uva_info"
	.size	.L__func__.record_buffer_uva_info, 23

	.type	.L.str.2,@object                // @.str.2
.L.str.2:
	.asciz	"\0013%s: strncpy_s fail!\n"
	.size	.L.str.2, 23

	.type	.L.str.3,@object                // @.str.3
.L.str.3:
	.asciz	"\0013%s vm_start-0x%llx has already in info_list\n"
	.size	.L.str.3, 47

	.type	.L.str.4,@object                // @.str.4
.L.str.4:
	.asciz	"\0013%s caller-%pS vma-0x%pK vm_start-0x%llx has not find in info_list\n"
	.size	.L.str.4, 69

	.type	.L__func__.delete_buffer_uva_info,@object // @__func__.delete_buffer_uva_info
.L__func__.delete_buffer_uva_info:
	.asciz	"delete_buffer_uva_info"
	.size	.L__func__.delete_buffer_uva_info, 23

	.type	.L__func__.record_buffer_kva_info,@object // @__func__.record_buffer_kva_info
.L__func__.record_buffer_kva_info:
	.asciz	"record_buffer_kva_info"
	.size	.L__func__.record_buffer_kva_info, 23

	.type	.L.str.5,@object                // @.str.5
.L.str.5:
	.asciz	"\0013%s kva[0x%lx] already exist\n"
	.size	.L.str.5, 31

	.type	.L.str.6,@object                // @.str.6
.L.str.6:
	.asciz	"\0016%s caller-%pS kva[0x%lx] has not find in info_list\n"
	.size	.L.str.6, 54

	.type	.L__func__.delete_buffer_kva_info,@object // @__func__.delete_buffer_kva_info
.L__func__.delete_buffer_kva_info:
	.asciz	"delete_buffer_kva_info"
	.size	.L__func__.delete_buffer_kva_info, 23

	.type	.L__func__.record_buffer_iova_info,@object // @__func__.record_buffer_iova_info
.L__func__.record_buffer_iova_info:
	.asciz	"record_buffer_iova_info"
	.size	.L__func__.record_buffer_iova_info, 24

	.type	.L.str.7,@object                // @.str.7
.L.str.7:
	.asciz	"\0013%s dev-%s iova-0x%lx len-0x%lx has already exist\n"
	.size	.L.str.7, 52

	.type	.L.str.8,@object                // @.str.8
.L.str.8:
	.asciz	"\0013%s dev-%s iova-%lx has not find in info_list\n"
	.size	.L.str.8, 48

	.type	.L__func__.delete_buffer_iova_info,@object // @__func__.delete_buffer_iova_info
.L__func__.delete_buffer_iova_info:
	.asciz	"delete_buffer_iova_info"
	.size	.L__func__.delete_buffer_iova_info, 24

	.type	.L.str.9,@object                // @.str.9
.L.str.9:
	.asciz	"delete_all"
	.size	.L.str.9, 11

	.type	.L__func__.record_buffer_gva_info,@object // @__func__.record_buffer_gva_info
.L__func__.record_buffer_gva_info:
	.asciz	"record_buffer_gva_info"
	.size	.L__func__.record_buffer_gva_info, 23

	.type	.L.str.10,@object               // @.str.10
.L.str.10:
	.asciz	"\0013%s gva-0x%lx len-0x%lx has already exist\n"
	.size	.L.str.10, 44

	.type	.L.str.11,@object               // @.str.11
.L.str.11:
	.asciz	"\0013%s gva-%lx has not find in info_list\n"
	.size	.L.str.11, 40

	.type	.L__func__.delete_buffer_gva_info,@object // @__func__.delete_buffer_gva_info
.L__func__.delete_buffer_gva_info:
	.asciz	"delete_buffer_gva_info"
	.size	.L__func__.delete_buffer_gva_info, 23

	.type	__init_va_info.__key,@object    // @__init_va_info.__key
	.local	__init_va_info.__key
	.comm	__init_va_info.__key,1,1
	.type	.L.str.15,@object               // @.str.15
.L.str.15:
	.asciz	"list_mutex"
	.size	.L.str.15, 11

	.type	.L.str.16,@object               // @.str.16
.L.str.16:
	.asciz	"\0013%s vma[0x%pK] vma_start[0x%llx] vma_end[0x%llx] addr[0x%llx] len[0x%llx]\n"
	.size	.L.str.16, 76

	.type	.L__func__.__dump_uva_info,@object // @__func__.__dump_uva_info
.L__func__.__dump_uva_info:
	.asciz	"__dump_uva_info"
	.size	.L__func__.__dump_uva_info, 16

	.type	.L.str.17,@object               // @.str.17
.L.str.17:
	.asciz	"\0013%s kva base[0x%lx] len[0x%lx] prot[0x%lx]\n"
	.size	.L.str.17, 45

	.type	.L__func__.__dump_kva_info,@object // @__func__.__dump_kva_info
.L__func__.__dump_kva_info:
	.asciz	"__dump_kva_info"
	.size	.L__func__.__dump_kva_info, 16

	.type	.L.str.18,@object               // @.str.18
.L.str.18:
	.asciz	"\0013%s dev[%s] iova[0x%llx] len[0x%llx] prot[0x%x]\n"
	.size	.L.str.18, 50

	.type	.L__func__.__dump_iova_info,@object // @__func__.__dump_iova_info
.L__func__.__dump_iova_info:
	.asciz	"__dump_iova_info"
	.size	.L__func__.__dump_iova_info, 17

	.type	.L.str.19,@object               // @.str.19
.L.str.19:
	.asciz	"\0013%s gva[0x%lx], len[0x%lx]\n"
	.size	.L.str.19, 29

	.type	.L__func__.__dump_gva_info,@object // @__func__.__dump_gva_info
.L__func__.__dump_gva_info:
	.asciz	"__dump_gva_info"
	.size	.L__func__.__dump_gva_info, 16

	.ident	"OHOS (BiSheng Mobile STD 203.2.0.B048) clang version 15.0.4 (llvm-project 911c6ef03e04)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym __init_va_info.__key

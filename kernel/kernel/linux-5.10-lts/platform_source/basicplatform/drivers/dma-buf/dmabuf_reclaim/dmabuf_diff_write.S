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
	.file	"dmabuf_diff_write.c"
	.globl	calculate_checksum              // -- Begin function calculate_checksum
	.p2align	2
	.type	calculate_checksum,@function
calculate_checksum:                     // @calculate_checksum
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	mov	w20, w1
	mov	x19, x0
	sub	w8, w2, #1
	cmp	w8, w1, lsr #2
	mov	x29, sp
	b.hs	.LBB0_9
.LBB0_1:
	lsl	w10, w2, #2
	cmp	w10, w20
	udiv	w11, w20, w10
	msub	w8, w11, w10, w20
	b.ls	.LBB0_3
// %bb.2:
	mov	w9, #-1
	b	.LBB0_5
.LBB0_3:
	cmp	w11, #1
	mov	w12, wzr
	csinc	w13, w11, wzr, hi
	mov	w9, #-1
.LBB0_4:                                // =>This Inner Loop Header: Depth=1
	ldr	w14, [x19, w12, uxtw #2]
	add	w12, w12, w2
	subs	x13, x13, #1
	crc32cw	w9, w9, w14
	b.ne	.LBB0_4
.LBB0_5:
	cbz	w8, .LBB0_8
// %bb.6:
	mul	w10, w11, w10
	mov	x12, xzr
	add	x10, x19, x10
.LBB0_7:                                // =>This Inner Loop Header: Depth=1
	ldrb	w11, [x10, x12]
	add	x12, x12, #1
	subs	x8, x8, #1
	crc32cb	w9, w9, w11
	b.ne	.LBB0_7
.LBB0_8:
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	mvn	w0, w9
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	hint	#31
	ret
.LBB0_9:
	adrp	x0, .L.str
	add	x0, x0, :lo12:.L.str
	adrp	x1, .L__func__.calculate_checksum
	add	x1, x1, :lo12:.L__func__.calculate_checksum
	bl	printk
	mov	w2, #8
	b	.LBB0_1
.Lfunc_end0:
	.size	calculate_checksum, .Lfunc_end0-calculate_checksum
                                        // -- End function
	.globl	set_dmabuf_diff_write_enable    // -- Begin function set_dmabuf_diff_write_enable
	.p2align	2
	.type	set_dmabuf_diff_write_enable,@function
set_dmabuf_diff_write_enable:           // @set_dmabuf_diff_write_enable
// %bb.0:
	adrp	x8, g_dmabuf_diff_write_enable
	strb	w0, [x8, :lo12:g_dmabuf_diff_write_enable]
	ret
.Lfunc_end1:
	.size	set_dmabuf_diff_write_enable, .Lfunc_end1-set_dmabuf_diff_write_enable
                                        // -- End function
	.globl	get_dmabuf_diff_write_enable    // -- Begin function get_dmabuf_diff_write_enable
	.p2align	2
	.type	get_dmabuf_diff_write_enable,@function
get_dmabuf_diff_write_enable:           // @get_dmabuf_diff_write_enable
// %bb.0:
	adrp	x8, g_dmabuf_diff_write_enable
	ldrb	w0, [x8, :lo12:g_dmabuf_diff_write_enable]
	ret
.Lfunc_end2:
	.size	get_dmabuf_diff_write_enable, .Lfunc_end2-get_dmabuf_diff_write_enable
                                        // -- End function
	.globl	init_dmabuf_diff_write_stat     // -- Begin function init_dmabuf_diff_write_stat
	.p2align	2
	.type	init_dmabuf_diff_write_stat,@function
init_dmabuf_diff_write_stat:            // @init_dmabuf_diff_write_stat
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	adrp	x8, :got:kmalloc_caches
	mov	w1, #3520
	mov	w2, #48
	mov	x29, sp
	ldr	x8, [x8, :got_lo12:kmalloc_caches]
	ldr	x0, [x8, #48]
	bl	kmem_cache_alloc_trace
	adrp	x8, g_dmabuf_diff_write_stat
	str	x0, [x8, :lo12:g_dmabuf_diff_write_stat]
	cbz	x0, .LBB3_3
// %bb.1:
	str	xzr, [x0]
	str	xzr, [x0, #8]
	str	xzr, [x0, #16]
	str	xzr, [x0, #24]
	str	xzr, [x0, #32]
	str	xzr, [x0, #40]
.LBB3_2:
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	hint	#31
	ret
.LBB3_3:
	adrp	x0, .L.str.1
	add	x0, x0, :lo12:.L.str.1
	adrp	x1, .L__func__.init_dmabuf_diff_write_stat
	add	x1, x1, :lo12:.L__func__.init_dmabuf_diff_write_stat
	bl	printk
	adrp	x8, g_dmabuf_diff_write_enable
	strb	wzr, [x8, :lo12:g_dmabuf_diff_write_enable]
	b	.LBB3_2
.Lfunc_end3:
	.size	init_dmabuf_diff_write_stat, .Lfunc_end3-init_dmabuf_diff_write_stat
                                        // -- End function
	.globl	get_dmabuf_diff_write_stat      // -- Begin function get_dmabuf_diff_write_stat
	.p2align	2
	.type	get_dmabuf_diff_write_stat,@function
get_dmabuf_diff_write_stat:             // @get_dmabuf_diff_write_stat
// %bb.0:
	adrp	x8, g_dmabuf_diff_write_stat
	ldr	x0, [x8, :lo12:g_dmabuf_diff_write_stat]
	ret
.Lfunc_end4:
	.size	get_dmabuf_diff_write_stat, .Lfunc_end4-get_dmabuf_diff_write_stat
                                        // -- End function
	.globl	get_record_buffer_count         // -- Begin function get_record_buffer_count
	.p2align	2
	.type	get_record_buffer_count,@function
get_record_buffer_count:                // @get_record_buffer_count
// %bb.0:
	adrp	x8, dmabuf_cs_total_num
	ldr	x0, [x8, :lo12:dmabuf_cs_total_num]
	ret
.Lfunc_end5:
	.size	get_record_buffer_count, .Lfunc_end5-get_record_buffer_count
                                        // -- End function
	.globl	get_diff_checksum_info          // -- Begin function get_diff_checksum_info
	.p2align	2
	.type	get_diff_checksum_info,@function
get_diff_checksum_info:                 // @get_diff_checksum_info
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	mov	x19, x0
	and	x20, x0, #0xff
	adrp	x0, .L.str.2
	add	x0, x0, :lo12:.L.str.2
	adrp	x1, .L__func__.get_diff_checksum_info
	add	x1, x1, :lo12:.L__func__.get_diff_checksum_info
	mov	x2, x19
	mov	x29, sp
	bl	dmabuf_systrace_begin
	adrp	x0, dmabuf_cs_table_mutex
	add	x0, x0, :lo12:dmabuf_cs_table_mutex
	bl	mutex_lock
	adrp	x8, dmabuf_cs_table
	add	x8, x8, :lo12:dmabuf_cs_table
	ldr	x8, [x8, x20, lsl #3]
	cbz	x8, .LBB6_4
.LBB6_1:                                // =>This Inner Loop Header: Depth=1
	mov	x20, xzr
	sub	x8, x8, #32
	cbz	x8, .LBB6_6
// %bb.2:                               //   in Loop: Header=BB6_1 Depth=1
	ldr	x9, [x8]
	cmp	x9, x19
	b.eq	.LBB6_5
// %bb.3:                               //   in Loop: Header=BB6_1 Depth=1
	ldr	x8, [x8, #32]
	cbnz	x8, .LBB6_1
.LBB6_4:
	mov	x20, xzr
	b	.LBB6_6
.LBB6_5:
	mov	x20, x8
.LBB6_6:
	adrp	x0, dmabuf_cs_table_mutex
	add	x0, x0, :lo12:dmabuf_cs_table_mutex
	bl	mutex_unlock
	bl	dmabuf_systrace_end
	mov	x0, x20
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	hint	#31
	ret
.Lfunc_end6:
	.size	get_diff_checksum_info, .Lfunc_end6-get_diff_checksum_info
                                        // -- End function
	.globl	buffer_sgtable_page_merge       // -- Begin function buffer_sgtable_page_merge
	.p2align	2
	.type	buffer_sgtable_page_merge,@function
buffer_sgtable_page_merge:              // @buffer_sgtable_page_merge
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-96]!           // 16-byte Folded Spill
	ldr	x0, [x0, #152]
	str	x27, [sp, #16]                  // 8-byte Folded Spill
	stp	x26, x25, [sp, #32]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x24, x23, [sp, #48]             // 16-byte Folded Spill
	stp	x22, x21, [sp, #64]             // 16-byte Folded Spill
	stp	x20, x19, [sp, #80]             // 16-byte Folded Spill
	mov	w19, w2
	mov	x20, x1
	bl	buffer_sgtable_get
	cbz	x0, .LBB7_15
// %bb.1:
	ldr	w8, [x0, #8]
	cbnz	w8, .LBB7_6
// %bb.2:
	mov	x21, xzr
.LBB7_3:
	cmp	x21, w19, uxtw
	b.ne	.LBB7_16
// %bb.4:
	mov	w0, wzr
.LBB7_5:
	ldp	x20, x19, [sp, #80]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #64]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #48]             // 16-byte Folded Reload
	ldp	x26, x25, [sp, #32]             // 16-byte Folded Reload
	ldr	x27, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #96             // 16-byte Folded Reload
	hint	#31
	ret
.LBB7_6:
	adrp	x24, :got:kmap_offset
	adrp	x25, :got:memstart_addr
	mov	x26, #264432546480128
	mov	x22, x0
	mov	x21, xzr
	mov	w27, wzr
	mov	w23, wzr
	ldr	x24, [x24, :got_lo12:kmap_offset]
	ldr	x25, [x25, :got_lo12:memstart_addr]
	movk	x26, #65535, lsl #48
	ldr	x0, [x0]
	b	.LBB7_8
.LBB7_7:                                //   in Loop: Header=BB7_8 Depth=1
	add	x21, x21, x8
	add	w23, w23, #1
	bl	sg_next
	ldr	w8, [x22, #8]
	cmp	w23, w8
	b.hs	.LBB7_3
.LBB7_8:                                // =>This Loop Header: Depth=1
                                        //     Child Loop BB7_10 Depth 2
	ldr	w9, [x0, #12]
	lsr	x8, x9, #12
	cmp	w9, #1, lsl #12                 // =4096
	b.lo	.LBB7_7
// %bb.9:                               //   in Loop: Header=BB7_8 Depth=1
	ldr	x9, [x25]
	cmp	w8, #1
	ldr	x10, [x24]
	mov	w2, w27
	ldr	x11, [x0]
	lsr	x9, x9, #6
	and	x9, x9, #0x3ffffffffffffc0
	sub	x9, x9, x10
	ldr	w10, [x0, #8]
	and	x11, x11, #0x3fffffffffffffc
	add	x9, x11, x9
	add	x10, x10, x9, lsl #6
	csinc	w9, w8, wzr, hi
	cmp	w27, w19
	add	x10, x10, x26
	csel	w11, w27, w19, lo
.LBB7_10:                               //   Parent Loop BB7_8 Depth=1
                                        // =>  This Inner Loop Header: Depth=2
	cmp	w19, w11
	b.eq	.LBB7_13
// %bb.11:                              //   in Loop: Header=BB7_10 Depth=2
	ldr	x12, [x25]
	add	w11, w11, #1
	ldr	x13, [x24]
	subs	w9, w9, #1
	sub	x12, x13, x12
	add	x12, x10, x12
	add	x10, x10, #1, lsl #12           // =4096
	str	x12, [x20, x2, lsl #3]
	add	x2, x2, #1
	b.ne	.LBB7_10
// %bb.12:                              //   in Loop: Header=BB7_8 Depth=1
	mov	w27, w2
	b	.LBB7_7
.LBB7_13:
	adrp	x0, .L.str.4
	add	x0, x0, :lo12:.L.str.4
	adrp	x1, .L__func__.buffer_sgtable_page_merge
	add	x1, x1, :lo12:.L__func__.buffer_sgtable_page_merge
	mov	w3, w19
                                        // kill: def $w2 killed $w2 killed $x2
	bl	printk
.LBB7_14:
	mov	w0, #-22
	b	.LBB7_5
.LBB7_15:
	adrp	x0, .L.str.3
	add	x0, x0, :lo12:.L.str.3
	adrp	x1, .L__func__.buffer_sgtable_page_merge
	add	x1, x1, :lo12:.L__func__.buffer_sgtable_page_merge
	bl	printk
	b	.LBB7_14
.LBB7_16:
	adrp	x0, .L.str.5
	add	x0, x0, :lo12:.L.str.5
	adrp	x1, .L__func__.buffer_sgtable_page_merge
	add	x1, x1, :lo12:.L__func__.buffer_sgtable_page_merge
	mov	x2, x21
	mov	w3, w19
	bl	printk
	b	.LBB7_14
.Lfunc_end7:
	.size	buffer_sgtable_page_merge, .Lfunc_end7-buffer_sgtable_page_merge
                                        // -- End function
	.globl	calculate_diff_checksum         // -- Begin function calculate_diff_checksum
	.p2align	2
	.type	calculate_diff_checksum,@function
calculate_diff_checksum:                // @calculate_diff_checksum
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	mov	x19, x1
	mov	x20, x0
	adrp	x0, .L.str.6
	add	x0, x0, :lo12:.L.str.6
	adrp	x1, .L__func__.calculate_diff_checksum
	add	x1, x1, :lo12:.L__func__.calculate_diff_checksum
	str	x23, [sp, #16]                  // 8-byte Folded Spill
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	mov	x29, sp
	mov	w22, w2
	bl	dmabuf_systrace_begin
	mov	w23, w22
	lsl	x0, x23, #3
	bl	vzalloc
	cbz	x0, .LBB8_9
// %bb.1:
	mov	x21, x0
	mov	x0, x20
	mov	x1, x21
	mov	w2, w22
	bl	buffer_sgtable_page_merge
	mov	w20, w0
	cbnz	w0, .LBB8_10
// %bb.2:
	cbz	w22, .LBB8_7
// %bb.3:
	mov	x8, xzr
.LBB8_4:                                // =>This Loop Header: Depth=1
                                        //     Child Loop BB8_5 Depth 2
	ldr	x11, [x21, x8, lsl #3]
	mov	x9, xzr
	mov	w10, #-1
.LBB8_5:                                //   Parent Loop BB8_4 Depth=1
                                        // =>  This Inner Loop Header: Depth=2
	ldr	w12, [x11, x9]
	add	x9, x9, #4
	cmp	x9, #1, lsl #12                 // =4096
	crc32cw	w10, w10, w12
	b.ne	.LBB8_5
// %bb.6:                               //   in Loop: Header=BB8_4 Depth=1
	mvn	w9, w10
	str	w9, [x19, x8, lsl #2]
	add	x8, x8, #1
	cmp	x8, x23
	b.ne	.LBB8_4
.LBB8_7:
	mov	x0, x21
	bl	vfree
	bl	dmabuf_systrace_end
.LBB8_8:
	mov	w0, w20
	ldr	x23, [sp, #16]                  // 8-byte Folded Reload
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	hint	#31
	ret
.LBB8_9:
	adrp	x0, .L.str.7
	add	x0, x0, :lo12:.L.str.7
	adrp	x1, .L__func__.calculate_diff_checksum
	add	x1, x1, :lo12:.L__func__.calculate_diff_checksum
	mov	w2, w22
	bl	printk
	mov	w20, #-12
	b	.LBB8_8
.LBB8_10:
	adrp	x0, .L.str.8
	add	x0, x0, :lo12:.L.str.8
	adrp	x1, .L__func__.calculate_diff_checksum
	add	x1, x1, :lo12:.L__func__.calculate_diff_checksum
	bl	printk
	b	.LBB8_7
.Lfunc_end8:
	.size	calculate_diff_checksum, .Lfunc_end8-calculate_diff_checksum
                                        // -- End function
	.globl	add_diff_checksum               // -- Begin function add_diff_checksum
	.p2align	2
	.type	add_diff_checksum,@function
add_diff_checksum:                      // @add_diff_checksum
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-80]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #64]             // 16-byte Folded Spill
	mov	x19, x1
	mov	x20, x0
	stp	x24, x23, [sp, #32]             // 16-byte Folded Spill
	stp	x22, x21, [sp, #48]             // 16-byte Folded Spill
	mov	x23, x3
	mov	w21, w2
	adrp	x0, .L.str.9
	add	x0, x0, :lo12:.L.str.9
	adrp	x1, .L__func__.add_diff_checksum
	add	x1, x1, :lo12:.L__func__.add_diff_checksum
	mov	x2, x20
	mov	x3, x19
	stp	x26, x25, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	bl	dmabuf_systrace_begin
	adrp	x25, dmabuf_cs_total_num
	ldr	x8, [x25, :lo12:dmabuf_cs_total_num]
	cmp	x8, #2, lsl #12                 // =8192
	b.ge	.LBB9_12
// %bb.1:
	adrp	x8, :got:kmalloc_caches
	mov	w1, #3264
	mov	w2, #48
	ldr	x8, [x8, :got_lo12:kmalloc_caches]
	ldr	x0, [x8, #48]
	bl	kmem_cache_alloc_trace
	cbz	x0, .LBB9_13
// %bb.2:
	mov	w8, w21
	mov	x22, x0
	lsl	x24, x8, #2
	stp	x19, x20, [x0]
	str	w21, [x0, #20]
	mov	x0, x24
	mov	w1, #3264
	mov	w2, #-1
	bl	kvmalloc_node
	str	x0, [x22, #24]
	cbz	x0, .LBB9_14
// %bb.3:
	mov	x26, x19
	cbz	w21, .LBB9_7
// %bb.4:
	mov	x8, xzr
.LBB9_5:                                // =>This Inner Loop Header: Depth=1
	ldr	w9, [x23, x8]
	ldr	x10, [x22, #24]
	str	w9, [x10, x8]
	add	x8, x8, #4
	cmp	x24, x8
	b.ne	.LBB9_5
// %bb.6:
	ldrb	w26, [x22]
.LBB9_7:
	adrp	x0, dmabuf_cs_table_mutex
	add	x0, x0, :lo12:dmabuf_cs_table_mutex
	bl	mutex_lock
	adrp	x8, dmabuf_cs_table
	add	x8, x8, :lo12:dmabuf_cs_table
	add	x8, x8, w26, uxtb #3
	mov	x9, x22
	ldr	x10, [x8]
	str	x10, [x9, #32]!
	cbz	x10, .LBB9_9
// %bb.8:
	str	x9, [x10, #8]
.LBB9_9:
	str	x9, [x8]
	adrp	x9, g_dmabuf_diff_write_stat
	str	x8, [x22, #40]
	adrp	x8, dmabuf_cs_total_num
	add	x8, x8, :lo12:dmabuf_cs_total_num
	//APP
	// atomic64_add
	prfm	pstl1strm, [x8]
.Ltmp0:
	ldxr	x10, [x8]
	add	x10, x10, #1
	stxr	w11, x10, [x8]
	cbnz	w11, .Ltmp0
	//NO_APP
	ldr	x8, [x9, :lo12:g_dmabuf_diff_write_stat]
	//APP
	// atomic64_add
	prfm	pstl1strm, [x8]
.Ltmp1:
	ldxr	x10, [x8]
	add	x10, x10, #1
	stxr	w11, x10, [x8]
	cbnz	w11, .Ltmp1
	//NO_APP
	ldr	x8, [x9, :lo12:g_dmabuf_diff_write_stat]
	adrp	x0, dmabuf_cs_table_mutex
	add	x0, x0, :lo12:dmabuf_cs_table_mutex
	add	x8, x8, #8
	//APP
	// atomic64_add
	prfm	pstl1strm, [x8]
.Ltmp2:
	ldxr	x10, [x8]
	add	x10, x10, #1
	stxr	w11, x10, [x8]
	cbnz	w11, .Ltmp2
	//NO_APP
	ldr	x8, [x9, :lo12:g_dmabuf_diff_write_stat]
	sxtw	x9, w21
	add	x8, x8, #32
	//APP
	// atomic64_add
	prfm	pstl1strm, [x8]
.Ltmp3:
	ldxr	x10, [x8]
	add	x10, x10, x9
	stxr	w11, x10, [x8]
	cbnz	w11, .Ltmp3
	//NO_APP
	bl	mutex_unlock
	bl	get_mem_swap_debug_enable
	tbnz	w0, #0, .LBB9_15
.LBB9_10:
	mov	w19, wzr
.LBB9_11:
	bl	dmabuf_systrace_end
	mov	w0, w19
	ldp	x20, x19, [sp, #64]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #48]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #32]             // 16-byte Folded Reload
	ldp	x26, x25, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #80             // 16-byte Folded Reload
	hint	#31
	ret
.LBB9_12:
	ldr	x2, [x25, :lo12:dmabuf_cs_total_num]
	adrp	x0, .L.str.10
	add	x0, x0, :lo12:.L.str.10
	adrp	x1, .L__func__.add_diff_checksum
	add	x1, x1, :lo12:.L__func__.add_diff_checksum
	bl	printk
	mov	w19, #-2
	b	.LBB9_11
.LBB9_13:
	adrp	x0, .L.str.11
	add	x0, x0, :lo12:.L.str.11
	adrp	x1, .L__func__.add_diff_checksum
	add	x1, x1, :lo12:.L__func__.add_diff_checksum
	bl	printk
	mov	w19, #-12
	b	.LBB9_11
.LBB9_14:
	adrp	x0, .L.str.12
	add	x0, x0, :lo12:.L.str.12
	adrp	x1, .L__func__.add_diff_checksum
	add	x1, x1, :lo12:.L__func__.add_diff_checksum
	bl	printk
	mov	x0, x22
	bl	kfree
	mov	w19, #-12
	b	.LBB9_11
.LBB9_15:
	ldr	x4, [x25, :lo12:dmabuf_cs_total_num]
	adrp	x0, .L.str.13
	add	x0, x0, :lo12:.L.str.13
	adrp	x1, .L__func__.add_diff_checksum
	add	x1, x1, :lo12:.L__func__.add_diff_checksum
	mov	x2, x20
	mov	x3, x19
	bl	printk
	b	.LBB9_10
.Lfunc_end9:
	.size	add_diff_checksum, .Lfunc_end9-add_diff_checksum
                                        // -- End function
	.globl	remove_diff_checksum            // -- Begin function remove_diff_checksum
	.p2align	2
	.type	remove_diff_checksum,@function
remove_diff_checksum:                   // @remove_diff_checksum
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	str	x19, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	cbz	x0, .LBB10_6
// %bb.1:
	mov	x19, x0
	bl	get_mem_swap_debug_enable
	tbnz	w0, #0, .LBB10_7
.LBB10_2:
	adrp	x0, dmabuf_cs_table_mutex
	add	x0, x0, :lo12:dmabuf_cs_table_mutex
	bl	mutex_lock
	ldp	x8, x9, [x19, #32]
	str	x8, [x9]
	cbz	x8, .LBB10_4
// %bb.3:
	str	x9, [x8, #8]
.LBB10_4:
	mov	x8, #256
	mov	w9, #34
	movk	x8, #57005, lsl #48
	mov	w10, #1
	orr	x9, x8, x9
	adrp	x0, dmabuf_cs_table_mutex
	add	x0, x0, :lo12:dmabuf_cs_table_mutex
	stp	x8, x9, [x19, #32]
	adrp	x8, dmabuf_cs_total_num
	add	x8, x8, :lo12:dmabuf_cs_total_num
	//APP
	// atomic64_sub
	prfm	pstl1strm, [x8]
.Ltmp4:
	ldxr	x9, [x8]
	sub	x9, x9, x10
	stxr	w11, x9, [x8]
	cbnz	w11, .Ltmp4
	//NO_APP
	bl	mutex_unlock
	ldr	x0, [x19, #24]
	bl	kvfree
	mov	x0, x19
	str	xzr, [x19, #24]
	bl	kfree
.LBB10_5:
	ldr	x19, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	hint	#31
	ret
.LBB10_6:
	adrp	x0, .L.str.14
	add	x0, x0, :lo12:.L.str.14
	adrp	x1, .L__func__.remove_diff_checksum
	add	x1, x1, :lo12:.L__func__.remove_diff_checksum
	bl	printk
	b	.LBB10_5
.LBB10_7:
	adrp	x8, dmabuf_cs_total_num
	adrp	x0, .L.str.15
	add	x0, x0, :lo12:.L.str.15
	adrp	x1, .L__func__.remove_diff_checksum
	add	x1, x1, :lo12:.L__func__.remove_diff_checksum
	ldp	x3, x2, [x19]
	ldr	x8, [x8, :lo12:dmabuf_cs_total_num]
	sub	x4, x8, #1
	bl	printk
	b	.LBB10_2
.Lfunc_end10:
	.size	remove_diff_checksum, .Lfunc_end10-remove_diff_checksum
                                        // -- End function
	.globl	update_diff_checksum            // -- Begin function update_diff_checksum
	.p2align	2
	.type	update_diff_checksum,@function
update_diff_checksum:                   // @update_diff_checksum
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	mov	w20, w1
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	mov	x21, x2
	mov	x19, x0
	ldr	x2, [x0, #8]
	adrp	x0, .L.str.16
	add	x0, x0, :lo12:.L.str.16
	adrp	x1, .L__func__.update_diff_checksum
	add	x1, x1, :lo12:.L__func__.update_diff_checksum
	mov	w3, w20
	str	x23, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	bl	dmabuf_systrace_begin
	ldr	w8, [x19, #20]
	cmp	w8, w20
	b.ne	.LBB11_14
// %bb.1:
	mov	w8, w20
	cbnz	w20, .LBB11_9
// %bb.2:
	mov	x9, xzr
.LBB11_3:
	cmp	x9, x8
	cset	w22, ne
.LBB11_4:
	adrp	x0, dmabuf_cs_table_mutex
	add	x0, x0, :lo12:dmabuf_cs_table_mutex
	bl	mutex_lock
	adrp	x8, g_dmabuf_diff_write_stat
	ldr	x9, [x8, :lo12:g_dmabuf_diff_write_stat]
	//APP
	// atomic64_add
	prfm	pstl1strm, [x9]
.Ltmp5:
	ldxr	x10, [x9]
	add	x10, x10, #1
	stxr	w11, x10, [x9]
	cbnz	w11, .Ltmp5
	//NO_APP
	ldr	x10, [x8, :lo12:g_dmabuf_diff_write_stat]
	sxtw	x9, w20
	add	x10, x10, #32
	//APP
	// atomic64_add
	prfm	pstl1strm, [x10]
.Ltmp6:
	ldxr	x11, [x10]
	add	x11, x11, x9
	stxr	w12, x11, [x10]
	cbnz	w12, .Ltmp6
	//NO_APP
	ldr	x10, [x8, :lo12:g_dmabuf_diff_write_stat]
	cbz	w22, .LBB11_6
// %bb.5:
	add	x8, x10, #24
	//APP
	// atomic64_add
	prfm	pstl1strm, [x8]
.Ltmp7:
	ldxr	x9, [x8]
	add	x9, x9, #1
	stxr	w10, x9, [x8]
	cbnz	w10, .Ltmp7
	//NO_APP
	b	.LBB11_7
.LBB11_6:
	add	x10, x10, #16
	//APP
	// atomic64_add
	prfm	pstl1strm, [x10]
.Ltmp8:
	ldxr	x11, [x10]
	add	x11, x11, #1
	stxr	w12, x11, [x10]
	cbnz	w12, .Ltmp8
	//NO_APP
	ldr	x8, [x8, :lo12:g_dmabuf_diff_write_stat]
	add	x8, x8, #40
	//APP
	// atomic64_add
	prfm	pstl1strm, [x8]
.Ltmp9:
	ldxr	x10, [x8]
	add	x10, x10, x9
	stxr	w11, x10, [x8]
	cbnz	w11, .Ltmp9
	//NO_APP
.LBB11_7:
	adrp	x0, dmabuf_cs_table_mutex
	add	x0, x0, :lo12:dmabuf_cs_table_mutex
	bl	mutex_unlock
	bl	get_mem_swap_debug_enable
	tbnz	w0, #0, .LBB11_17
.LBB11_8:
	bl	dmabuf_systrace_end
	mov	w0, w22
	ldr	x23, [sp, #16]                  // 8-byte Folded Reload
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	hint	#31
	ret
.LBB11_9:
	mov	x10, xzr
	mov	x9, xzr
	lsl	x11, x8, #2
	b	.LBB11_12
.LBB11_10:                              //   in Loop: Header=BB11_12 Depth=1
	str	w13, [x12, x10]
.LBB11_11:                              //   in Loop: Header=BB11_12 Depth=1
	add	x10, x10, #4
	cmp	x11, x10
	b.eq	.LBB11_3
.LBB11_12:                              // =>This Inner Loop Header: Depth=1
	ldr	x12, [x19, #24]
	ldr	w13, [x21, x10]
	ldr	w14, [x12, x10]
	cmp	w13, w14
	b.ne	.LBB11_10
// %bb.13:                              //   in Loop: Header=BB11_12 Depth=1
	add	x9, x9, #1
	b	.LBB11_11
.LBB11_14:
	ldr	x0, [x19, #24]
	bl	kvfree
	ldr	x2, [x19, #8]
	adrp	x0, .L.str.17
	add	x0, x0, :lo12:.L.str.17
	adrp	x1, .L__func__.update_diff_checksum
	add	x1, x1, :lo12:.L__func__.update_diff_checksum
	mov	w3, w20
	mov	w4, w20
	str	w20, [x19, #20]
	bl	printk
	mov	w8, w20
	mov	w1, #36032
	lsl	x23, x8, #2
	mov	w2, #-1
	mov	x0, x23
	bl	kvmalloc_node
	str	x0, [x19, #24]
	cbz	x0, .LBB11_20
// %bb.15:
	cbnz	w20, .LBB11_18
// %bb.16:
	mov	w22, #1
	b	.LBB11_4
.LBB11_17:
	ldp	x3, x2, [x19]
	adrp	x0, .L.str.19
	add	x0, x0, :lo12:.L.str.19
	adrp	x1, .L__func__.update_diff_checksum
	add	x1, x1, :lo12:.L__func__.update_diff_checksum
	mov	w4, w22
	bl	printk
	b	.LBB11_8
.LBB11_18:
	mov	x8, xzr
	mov	w22, #1
.LBB11_19:                              // =>This Inner Loop Header: Depth=1
	ldr	w9, [x21, x8]
	ldr	x10, [x19, #24]
	str	w9, [x10, x8]
	add	x8, x8, #4
	cmp	x23, x8
	b.ne	.LBB11_19
	b	.LBB11_4
.LBB11_20:
	ldr	x2, [x19, #8]
	adrp	x0, .L.str.18
	add	x0, x0, :lo12:.L.str.18
	adrp	x1, .L__func__.update_diff_checksum
	add	x1, x1, :lo12:.L__func__.update_diff_checksum
	bl	printk
	mov	x0, x19
	bl	remove_diff_checksum
	mov	w22, wzr
	b	.LBB11_8
.Lfunc_end11:
	.size	update_diff_checksum, .Lfunc_end11-update_diff_checksum
                                        // -- End function
	.globl	free_in_mem_diff_checksum       // -- Begin function free_in_mem_diff_checksum
	.p2align	2
	.type	free_in_mem_diff_checksum,@function
free_in_mem_diff_checksum:              // @free_in_mem_diff_checksum
// %bb.0:
	hint	#27
	stp	x29, x30, [sp, #-96]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #80]             // 16-byte Folded Spill
	mov	w19, w0
	adrp	x0, .L.str.20
	add	x0, x0, :lo12:.L.str.20
	adrp	x1, .L__func__.free_in_mem_diff_checksum
	add	x1, x1, :lo12:.L__func__.free_in_mem_diff_checksum
	mov	w2, w19
	stp	x28, x27, [sp, #16]             // 16-byte Folded Spill
	stp	x26, x25, [sp, #32]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x24, x23, [sp, #48]             // 16-byte Folded Spill
	stp	x22, x21, [sp, #64]             // 16-byte Folded Spill
	bl	dmabuf_systrace_begin
	adrp	x0, dmabuf_cs_table_mutex
	add	x0, x0, :lo12:dmabuf_cs_table_mutex
	bl	mutex_lock
	mov	x25, xzr
	mov	w20, wzr
	mov	w22, wzr
	b	.LBB12_2
.LBB12_1:                               //   in Loop: Header=BB12_2 Depth=1
	add	x25, x25, #1
	cmp	x25, #256
	b.eq	.LBB12_24
.LBB12_2:                               // =>This Loop Header: Depth=1
                                        //     Child Loop BB12_3 Depth 2
	adrp	x8, dmabuf_cs_table
	add	x8, x8, :lo12:dmabuf_cs_table
	ldr	x8, [x8, x25, lsl #3]
	sub	x21, x8, #32
	cmp	x8, #0
	ccmp	x21, #0, #4, ne
	b.eq	.LBB12_1
.LBB12_3:                               //   Parent Loop BB12_2 Depth=1
                                        // =>  This Inner Loop Header: Depth=2
	mov	x24, x21
	ldr	x23, [x24, #32]!
	ldur	x28, [x24, #-24]
	mov	x0, x28
	bl	get_dma_buf_from_ino
	cbz	x0, .LBB12_14
// %bb.4:                               //   in Loop: Header=BB12_3 Depth=2
	mov	x27, x0
	ldr	x0, [x0, #152]
	bl	buffer_lock_get
	cbz	x0, .LBB12_15
// %bb.5:                               //   in Loop: Header=BB12_3 Depth=2
	mov	x26, x0
	bl	mutex_trylock
	cbz	w0, .LBB12_16
// %bb.6:                               //   in Loop: Header=BB12_3 Depth=2
	ldr	w8, [x21, #16]
	cmp	w8, #1
	b.ne	.LBB12_19
// %bb.7:                               //   in Loop: Header=BB12_3 Depth=2
	mov	x0, x27
	bl	dmabuf_page_swap_free_extid
	cbnz	w0, .LBB12_18
// %bb.8:                               //   in Loop: Header=BB12_3 Depth=2
	mov	x0, x26
	bl	mutex_unlock
	mov	x0, x27
	bl	dma_buf_put
	bl	get_mem_swap_debug_enable
	tbnz	w0, #0, .LBB12_23
.LBB12_9:                               //   in Loop: Header=BB12_3 Depth=2
	ldr	x9, [x21, #40]
	ldr	w8, [x21, #20]
	cbz	x9, .LBB12_13
// %bb.10:                              //   in Loop: Header=BB12_3 Depth=2
	ldr	x10, [x24]
	str	x10, [x9]
	cbz	x10, .LBB12_12
// %bb.11:                              //   in Loop: Header=BB12_3 Depth=2
	str	x9, [x10, #8]
.LBB12_12:                              //   in Loop: Header=BB12_3 Depth=2
	stp	xzr, xzr, [x24]
.LBB12_13:                              //   in Loop: Header=BB12_3 Depth=2
	add	w20, w8, w20
	mov	w10, #1
	adrp	x11, dmabuf_cs_total_num
	add	x11, x11, :lo12:dmabuf_cs_total_num
	//APP
	// atomic64_sub
	prfm	pstl1strm, [x11]
.Ltmp10:
	ldxr	x8, [x11]
	sub	x8, x8, x10
	stxr	w9, x8, [x11]
	cbnz	w9, .Ltmp10
	//NO_APP
	add	w22, w22, #1
	ldr	x0, [x21, #24]
	bl	kvfree
	mov	x0, x21
	str	xzr, [x21, #24]
	bl	kfree
	cmp	w20, w19
	b.lo	.LBB12_21
	b	.LBB12_1
.LBB12_14:                              //   in Loop: Header=BB12_3 Depth=2
	adrp	x0, .L.str.26
	add	x0, x0, :lo12:.L.str.26
	adrp	x1, .L__func__.__free_victim_dmabuf_extid
	add	x1, x1, :lo12:.L__func__.__free_victim_dmabuf_extid
	mov	x2, x28
	bl	printk
	b	.LBB12_21
.LBB12_15:                              //   in Loop: Header=BB12_3 Depth=2
	adrp	x0, .L.str.27
	add	x0, x0, :lo12:.L.str.27
	b	.LBB12_17
.LBB12_16:                              //   in Loop: Header=BB12_3 Depth=2
	adrp	x0, .L.str.28
	add	x0, x0, :lo12:.L.str.28
.LBB12_17:                              //   in Loop: Header=BB12_3 Depth=2
	adrp	x1, .L__func__.__free_victim_dmabuf_extid
	add	x1, x1, :lo12:.L__func__.__free_victim_dmabuf_extid
	mov	x2, x28
	bl	printk
	b	.LBB12_20
.LBB12_18:                              //   in Loop: Header=BB12_3 Depth=2
	adrp	x0, .L.str.29
	add	x0, x0, :lo12:.L.str.29
	adrp	x1, .L__func__.__free_victim_dmabuf_extid
	add	x1, x1, :lo12:.L__func__.__free_victim_dmabuf_extid
	mov	x2, x28
	bl	printk
.LBB12_19:                              //   in Loop: Header=BB12_3 Depth=2
	mov	x0, x26
	bl	mutex_unlock
.LBB12_20:                              //   in Loop: Header=BB12_3 Depth=2
	mov	x0, x27
	bl	dma_buf_put
.LBB12_21:                              //   in Loop: Header=BB12_3 Depth=2
	cbz	x23, .LBB12_1
// %bb.22:                              //   in Loop: Header=BB12_3 Depth=2
	sub	x21, x23, #32
	cbnz	x21, .LBB12_3
	b	.LBB12_1
.LBB12_23:                              //   in Loop: Header=BB12_3 Depth=2
	adrp	x8, dmabuf_cs_total_num
	adrp	x0, .L.str.21
	add	x0, x0, :lo12:.L.str.21
	adrp	x1, .L__func__.free_in_mem_diff_checksum
	add	x1, x1, :lo12:.L__func__.free_in_mem_diff_checksum
	ldp	x3, x2, [x21]
	ldr	x8, [x8, :lo12:dmabuf_cs_total_num]
	sub	x4, x8, #1
	bl	printk
	b	.LBB12_9
.LBB12_24:
	adrp	x0, dmabuf_cs_table_mutex
	add	x0, x0, :lo12:dmabuf_cs_table_mutex
	bl	mutex_unlock
	adrp	x0, .L.str.22
	add	x0, x0, :lo12:.L.str.22
	adrp	x1, .L__func__.free_in_mem_diff_checksum
	add	x1, x1, :lo12:.L__func__.free_in_mem_diff_checksum
	mov	w2, w22
	mov	w3, w20
	bl	printk
	bl	dmabuf_systrace_end
	ldp	x20, x19, [sp, #80]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #64]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #48]             // 16-byte Folded Reload
	ldp	x26, x25, [sp, #32]             // 16-byte Folded Reload
	ldp	x28, x27, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #96             // 16-byte Folded Reload
	hint	#31
	ret
.Lfunc_end12:
	.size	free_in_mem_diff_checksum, .Lfunc_end12-free_in_mem_diff_checksum
                                        // -- End function
	.type	.L.str,@object                  // @.str
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str:
	.asciz	"\0013%s, invalid interval:%u, reset to interval to mid\n"
	.size	.L.str, 53

	.type	.L__func__.calculate_checksum,@object // @__func__.calculate_checksum
.L__func__.calculate_checksum:
	.asciz	"calculate_checksum"
	.size	.L__func__.calculate_checksum, 19

	.type	g_dmabuf_diff_write_enable,@object // @g_dmabuf_diff_write_enable
	.local	g_dmabuf_diff_write_enable
	.comm	g_dmabuf_diff_write_enable,1,4
	.type	g_dmabuf_diff_write_stat,@object // @g_dmabuf_diff_write_stat
	.local	g_dmabuf_diff_write_stat
	.comm	g_dmabuf_diff_write_stat,8,8
	.type	.L.str.1,@object                // @.str.1
.L.str.1:
	.asciz	"\0013[DMA_SWAP]%s: dmabuf diff_reclaim stats init fail, disable diff_reclaim\n"
	.size	.L.str.1, 75

	.type	.L__func__.init_dmabuf_diff_write_stat,@object // @__func__.init_dmabuf_diff_write_stat
.L__func__.init_dmabuf_diff_write_stat:
	.asciz	"init_dmabuf_diff_write_stat"
	.size	.L__func__.init_dmabuf_diff_write_stat, 28

	.type	dmabuf_cs_total_num,@object     // @dmabuf_cs_total_num
	.local	dmabuf_cs_total_num
	.comm	dmabuf_cs_total_num,8,8
	.type	.L.str.2,@object                // @.str.2
.L.str.2:
	.asciz	"%s: magic[%llu]"
	.size	.L.str.2, 16

	.type	.L__func__.get_diff_checksum_info,@object // @__func__.get_diff_checksum_info
.L__func__.get_diff_checksum_info:
	.asciz	"get_diff_checksum_info"
	.size	.L__func__.get_diff_checksum_info, 23

	.type	dmabuf_cs_table_mutex,@object   // @dmabuf_cs_table_mutex
	.data
	.p2align	3
dmabuf_cs_table_mutex:
	.zero	8
	.zero	4
	.zero	4
	.xword	dmabuf_cs_table_mutex+16
	.xword	dmabuf_cs_table_mutex+16
	.size	dmabuf_cs_table_mutex, 32

	.type	dmabuf_cs_table,@object         // @dmabuf_cs_table
	.local	dmabuf_cs_table
	.comm	dmabuf_cs_table,2048,8
	.type	.L.str.3,@object                // @.str.3
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str.3:
	.asciz	"\0013%s, dmabuf get sgtable err\n"
	.size	.L.str.3, 30

	.type	.L__func__.buffer_sgtable_page_merge,@object // @__func__.buffer_sgtable_page_merge
.L__func__.buffer_sgtable_page_merge:
	.asciz	"buffer_sgtable_page_merge"
	.size	.L__func__.buffer_sgtable_page_merge, 26

	.type	.L.str.4,@object                // @.str.4
.L.str.4:
	.asciz	"\0013%s, sgtable page count[%u] > extid_num[%u]\n"
	.size	.L.str.4, 46

	.type	.L.str.5,@object                // @.str.5
.L.str.5:
	.asciz	"\0013%s: sgtable page count[%lu] != extid_num[%u]\n"
	.size	.L.str.5, 48

	.type	.L.str.6,@object                // @.str.6
.L.str.6:
	.asciz	"%s: page_num[%lu]"
	.size	.L.str.6, 18

	.type	.L__func__.calculate_diff_checksum,@object // @__func__.calculate_diff_checksum
.L__func__.calculate_diff_checksum:
	.asciz	"calculate_diff_checksum"
	.size	.L__func__.calculate_diff_checksum, 24

	.type	.L.str.7,@object                // @.str.7
.L.str.7:
	.asciz	"\0013%s, alloc page_array nums[%u] fail\n"
	.size	.L.str.7, 38

	.type	.L.str.8,@object                // @.str.8
.L.str.8:
	.asciz	"\0013%s: get buffer va_array failed \n"
	.size	.L.str.8, 35

	.type	.L.str.9,@object                // @.str.9
.L.str.9:
	.asciz	"%s: ino[%lu] magic[%llu]\n"
	.size	.L.str.9, 26

	.type	.L__func__.add_diff_checksum,@object // @__func__.add_diff_checksum
.L__func__.add_diff_checksum:
	.asciz	"add_diff_checksum"
	.size	.L__func__.add_diff_checksum, 18

	.type	.L.str.10,@object               // @.str.10
.L.str.10:
	.asciz	"\0013%s: buffer checksum count arrived max: %lld\n"
	.size	.L.str.10, 47

	.type	.L.str.11,@object               // @.str.11
.L.str.11:
	.asciz	"\0013%s: malloc dmabuf checksum info failed\n"
	.size	.L.str.11, 42

	.type	.L.str.12,@object               // @.str.12
.L.str.12:
	.asciz	"\0013%s: malloc checksum_table failed\n"
	.size	.L.str.12, 36

	.type	.L.str.13,@object               // @.str.13
.L.str.13:
	.asciz	"\0016[DMA_SWAP]%s: add buffer[%lu] magic[%llu] diff_checksum, total_record=%lld\n"
	.size	.L.str.13, 78

	.type	.L.str.14,@object               // @.str.14
.L.str.14:
	.asciz	"\0013%s: remove null node\n"
	.size	.L.str.14, 24

	.type	.L__func__.remove_diff_checksum,@object // @__func__.remove_diff_checksum
.L__func__.remove_diff_checksum:
	.asciz	"remove_diff_checksum"
	.size	.L__func__.remove_diff_checksum, 21

	.type	.L.str.15,@object               // @.str.15
.L.str.15:
	.asciz	"\0016[DMA_SWAP]%s: remove buffer[%lu] magic[%llu], diff_checksum, total_record=%lld\n"
	.size	.L.str.15, 82

	.type	.L.str.16,@object               // @.str.16
.L.str.16:
	.asciz	"%s: ino[%lu] page_num[%lu]"
	.size	.L.str.16, 27

	.type	.L__func__.update_diff_checksum,@object // @__func__.update_diff_checksum
.L__func__.update_diff_checksum:
	.asciz	"update_diff_checksum"
	.size	.L__func__.update_diff_checksum, 21

	.type	.L.str.17,@object               // @.str.17
.L.str.17:
	.asciz	"\0014[DMA_SWAP]%s: buffer[%lu] page_num changed,from %lu to %lu, remalloc \t\t\tchecksum table with __GFP_NOFAIL!\n"
	.size	.L.str.17, 109

	.type	.L.str.18,@object               // @.str.18
.L.str.18:
	.asciz	"\0013[DMA_SWAP]%s: buffer[%lu] remalloc checksum table failed\n"
	.size	.L.str.18, 60

	.type	.L.str.19,@object               // @.str.19
.L.str.19:
	.asciz	"\0016[DMA_SWAP]%s: update buffer[%lu] magic[%llu] diff_checksum, changed=%d\n"
	.size	.L.str.19, 74

	.type	.L.str.20,@object               // @.str.20
.L.str.20:
	.asciz	"%s, target[%u]"
	.size	.L.str.20, 15

	.type	.L__func__.free_in_mem_diff_checksum,@object // @__func__.free_in_mem_diff_checksum
.L__func__.free_in_mem_diff_checksum:
	.asciz	"free_in_mem_diff_checksum"
	.size	.L__func__.free_in_mem_diff_checksum, 26

	.type	.L.str.21,@object               // @.str.21
.L.str.21:
	.asciz	"\0016[DMA_SWAP]%s: free buffer[%lu] magic[%llu] diff_checksum,total_record=%lld\n"
	.size	.L.str.21, 78

	.type	.L.str.22,@object               // @.str.22
.L.str.22:
	.asciz	"\0016[DMA_SWAP]%s, free %u buffers with %u extents\n"
	.size	.L.str.22, 49

	.type	.L.str.26,@object               // @.str.26
.L.str.26:
	.asciz	"\0013%s, get buffer[%lu] is null\n"
	.size	.L.str.26, 31

	.type	.L__func__.__free_victim_dmabuf_extid,@object // @__func__.__free_victim_dmabuf_extid
.L__func__.__free_victim_dmabuf_extid:
	.asciz	"__free_victim_dmabuf_extid"
	.size	.L__func__.__free_victim_dmabuf_extid, 27

	.type	.L.str.27,@object               // @.str.27
.L.str.27:
	.asciz	"\0013%s, get buffer[%lu] lock fail\n"
	.size	.L.str.27, 33

	.type	.L.str.28,@object               // @.str.28
.L.str.28:
	.asciz	"\0013%s, buffer[%lu] trylock fail\n"
	.size	.L.str.28, 32

	.type	.L.str.29,@object               // @.str.29
.L.str.29:
	.asciz	"\0013%s, buffer[%lu] free extid failed\n"
	.size	.L.str.29, 37

	.ident	"OHOS (BiSheng Mobile STD 203.2.0.B048) clang version 15.0.4 (llvm-project 911c6ef03e04)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym dmabuf_cs_total_num
	.addrsig_sym dmabuf_cs_table_mutex
	.addrsig_sym dmabuf_cs_table

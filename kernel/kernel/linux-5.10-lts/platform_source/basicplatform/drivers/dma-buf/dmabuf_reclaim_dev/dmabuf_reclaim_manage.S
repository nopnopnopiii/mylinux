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
	.file	"dmabuf_reclaim_manage.c"
	.globl	add_pid_info                    // -- Begin function add_pid_info
	.p2align	2
	.type	add_pid_info,@function
add_pid_info:                           // @add_pid_info
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	mov	w19, w0
	negs	w8, w0
	and	w9, w0, #0xff
	adrp	x0, table_lock
	add	x0, x0, :lo12:table_lock
	and	w8, w8, #0xff
	mov	x29, sp
	csneg	w20, w9, w8, mi
	bl	mutex_lock
	adrp	x8, reclaimed_pid_table
	add	x8, x8, :lo12:reclaimed_pid_table
	add	x20, x8, w20, sxtw #3
	ldr	x9, [x20]
	sub	x8, x9, #32
	cmp	x9, #0
	ccmp	x8, #0, #4, ne
	b.eq	.LBB0_4
.LBB0_1:                                // =>This Inner Loop Header: Depth=1
	ldr	w9, [x8]
	cmp	w9, w19
	b.eq	.LBB0_9
// %bb.2:                               //   in Loop: Header=BB0_1 Depth=1
	ldr	x8, [x8, #32]
	cbz	x8, .LBB0_4
// %bb.3:                               //   in Loop: Header=BB0_1 Depth=1
	sub	x8, x8, #32
	cbnz	x8, .LBB0_1
.LBB0_4:
	adrp	x8, :got:kmalloc_caches
	mov	w1, #3264
	mov	w2, #48
	ldr	x8, [x8, :got_lo12:kmalloc_caches]
	ldr	x0, [x8, #48]
	bl	kmem_cache_alloc_trace
	cbz	x0, .LBB0_10
// %bb.5:
	mov	w8, #2
	add	x9, x0, #8
	stp	w19, w8, [x0]
	mov	x8, x0
	str	x9, [x0, #8]
	str	x9, [x0, #16]
	ldr	x9, [x20]
	str	xzr, [x0, #24]
	str	x9, [x8, #32]!
	cbz	x9, .LBB0_7
// %bb.6:
	str	x8, [x9, #8]
.LBB0_7:
	mov	w19, wzr
	str	x8, [x20]
	str	x20, [x0, #40]
.LBB0_8:
	adrp	x0, table_lock
	add	x0, x0, :lo12:table_lock
	bl	mutex_unlock
	mov	w0, w19
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.LBB0_9:
	mov	w19, wzr
	b	.LBB0_8
.LBB0_10:
	adrp	x0, .L.str
	add	x0, x0, :lo12:.L.str
	adrp	x1, .L__func__.add_pid_info
	add	x1, x1, :lo12:.L__func__.add_pid_info
	bl	printk
	mov	w19, #-12
	b	.LBB0_8
.Lfunc_end0:
	.size	add_pid_info, .Lfunc_end0-add_pid_info
                                        // -- End function
	.globl	free_reclaimed_list             // -- Begin function free_reclaimed_list
	.p2align	2
	.type	free_reclaimed_list,@function
free_reclaimed_list:                    // @free_reclaimed_list
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	ldr	x21, [x0]
	str	x23, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	cmp	x21, x0
	b.eq	.LBB1_5
// %bb.1:
	mov	x22, #256
	mov	x19, x0
	sub	x20, x21, #8
	movk	x22, #57005, lsl #48
	b	.LBB1_3
.LBB1_2:                                //   in Loop: Header=BB1_3 Depth=1
	add	x8, x22, #34
	mov	x0, x20
	str	x22, [x21]
	str	x8, [x20, #16]
	bl	kfree
	sub	x20, x23, #8
	mov	x21, x23
	cmp	x23, x19
	b.eq	.LBB1_5
.LBB1_3:                                // =>This Inner Loop Header: Depth=1
	mov	x0, x21
	ldr	x23, [x20, #8]
	bl	__list_del_entry_valid
	tbz	w0, #0, .LBB1_2
// %bb.4:                               //   in Loop: Header=BB1_3 Depth=1
	ldr	x8, [x20, #16]
	ldr	x9, [x21]
	str	x8, [x9, #8]
	str	x9, [x8]
	b	.LBB1_2
.LBB1_5:
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldr	x23, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	retab
.Lfunc_end1:
	.size	free_reclaimed_list, .Lfunc_end1-free_reclaimed_list
                                        // -- End function
	.globl	get_reclaimed_list_len          // -- Begin function get_reclaimed_list_len
	.p2align	2
	.type	get_reclaimed_list_len,@function
get_reclaimed_list_len:                 // @get_reclaimed_list_len
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	str	x19, [sp, #16]                  // 8-byte Folded Spill
	mov	w19, w0
	adrp	x0, table_lock
	add	x0, x0, :lo12:table_lock
	mov	x29, sp
	bl	mutex_lock
	negs	w8, w19
	and	w9, w19, #0xff
	and	w8, w8, #0xff
	csneg	w8, w9, w8, mi
	adrp	x9, reclaimed_pid_table
	add	x9, x9, :lo12:reclaimed_pid_table
	ldr	x9, [x9, w8, sxtw #3]
	sub	x8, x9, #32
	cmp	x9, #0
	ccmp	x8, #0, #4, ne
	b.eq	.LBB2_4
.LBB2_1:                                // =>This Inner Loop Header: Depth=1
	ldr	w9, [x8]
	cmp	w9, w19
	b.eq	.LBB2_5
// %bb.2:                               //   in Loop: Header=BB2_1 Depth=1
	ldr	x8, [x8, #32]
	cbz	x8, .LBB2_4
// %bb.3:                               //   in Loop: Header=BB2_1 Depth=1
	sub	x8, x8, #32
	cbnz	x8, .LBB2_1
.LBB2_4:
	adrp	x0, .L.str.1
	add	x0, x0, :lo12:.L.str.1
	adrp	x1, .L__func__.get_reclaimed_list_len
	add	x1, x1, :lo12:.L__func__.get_reclaimed_list_len
	bl	printk
	mov	w19, #1024
	b	.LBB2_6
.LBB2_5:
	ldr	x19, [x8, #24]
.LBB2_6:
	adrp	x0, table_lock
	add	x0, x0, :lo12:table_lock
	bl	mutex_unlock
	mov	x0, x19
	ldr	x19, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.Lfunc_end2:
	.size	get_reclaimed_list_len, .Lfunc_end2-get_reclaimed_list_len
                                        // -- End function
	.globl	insert_ino_to_reclaimed         // -- Begin function insert_ino_to_reclaimed
	.p2align	2
	.type	insert_ino_to_reclaimed,@function
insert_ino_to_reclaimed:                // @insert_ino_to_reclaimed
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	mov	w20, w0
	adrp	x0, table_lock
	add	x0, x0, :lo12:table_lock
	str	x23, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	mov	x19, x1
	bl	mutex_lock
	negs	w8, w20
	and	w9, w20, #0xff
	and	w8, w8, #0xff
	csneg	w8, w9, w8, mi
	adrp	x9, reclaimed_pid_table
	add	x9, x9, :lo12:reclaimed_pid_table
	ldr	x8, [x9, w8, sxtw #3]
	sub	x23, x8, #32
	cmp	x8, #0
	ccmp	x23, #0, #4, ne
	b.eq	.LBB3_4
.LBB3_1:                                // =>This Inner Loop Header: Depth=1
	ldr	w8, [x23]
	cmp	w8, w20
	b.eq	.LBB3_6
// %bb.2:                               //   in Loop: Header=BB3_1 Depth=1
	ldr	x8, [x23, #32]
	cbz	x8, .LBB3_4
// %bb.3:                               //   in Loop: Header=BB3_1 Depth=1
	sub	x23, x8, #32
	cbnz	x23, .LBB3_1
.LBB3_4:
	adrp	x0, .L.str.2
	add	x0, x0, :lo12:.L.str.2
.LBB3_5:
	adrp	x1, .L__func__.insert_ino_to_reclaimed
	add	x1, x1, :lo12:.L__func__.insert_ino_to_reclaimed
	bl	printk
	mov	w19, wzr
	b	.LBB3_11
.LBB3_6:
	ldr	w8, [x23, #4]
	cmp	w8, #3
	b.ne	.LBB3_12
// %bb.7:
	adrp	x8, :got:kmalloc_caches
	mov	w1, #3264
	mov	w2, #24
	ldr	x8, [x8, :got_lo12:kmalloc_caches]
	ldr	x0, [x8, #48]
	bl	kmem_cache_alloc_trace
	cbz	x0, .LBB3_13
// %bb.8:
	mov	x21, x0
	mov	x22, x23
	mov	x20, x0
	str	x19, [x21], #8
	ldr	x19, [x22, #8]!
	mov	x0, x21
	mov	x1, x22
	mov	x2, x19
	bl	__list_add_valid
	tbz	w0, #0, .LBB3_10
// %bb.9:
	str	x21, [x19, #8]
	stp	x19, x22, [x20, #8]
	str	x21, [x22]
.LBB3_10:
	ldr	x8, [x23, #24]
	mov	w19, #1
	add	x8, x8, #1
	str	x8, [x23, #24]
.LBB3_11:
	adrp	x0, table_lock
	add	x0, x0, :lo12:table_lock
	bl	mutex_unlock
	mov	w0, w19
	ldr	x23, [sp, #16]                  // 8-byte Folded Reload
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	retab
.LBB3_12:
	adrp	x0, .L.str.3
	add	x0, x0, :lo12:.L.str.3
	b	.LBB3_5
.LBB3_13:
	adrp	x0, .L.str.4
	add	x0, x0, :lo12:.L.str.4
	b	.LBB3_5
.Lfunc_end3:
	.size	insert_ino_to_reclaimed, .Lfunc_end3-insert_ino_to_reclaimed
                                        // -- End function
	.globl	get_reclaimed_list              // -- Begin function get_reclaimed_list
	.p2align	2
	.type	get_reclaimed_list,@function
get_reclaimed_list:                     // @get_reclaimed_list
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	mov	w20, w0
	adrp	x0, table_lock
	add	x0, x0, :lo12:table_lock
	mov	x29, sp
	mov	x19, x1
	bl	mutex_lock
	negs	w8, w20
	and	w9, w20, #0xff
	and	w8, w8, #0xff
	csneg	w8, w9, w8, mi
	adrp	x9, reclaimed_pid_table
	add	x9, x9, :lo12:reclaimed_pid_table
	ldr	x9, [x9, w8, sxtw #3]
	sub	x8, x9, #32
	cmp	x9, #0
	ccmp	x8, #0, #4, ne
	b.eq	.LBB4_4
.LBB4_1:                                // =>This Inner Loop Header: Depth=1
	ldr	w9, [x8]
	cmp	w9, w20
	b.eq	.LBB4_5
// %bb.2:                               //   in Loop: Header=BB4_1 Depth=1
	ldr	x8, [x8, #32]
	cbz	x8, .LBB4_4
// %bb.3:                               //   in Loop: Header=BB4_1 Depth=1
	sub	x8, x8, #32
	cbnz	x8, .LBB4_1
.LBB4_4:
	adrp	x0, .L.str.5
	add	x0, x0, :lo12:.L.str.5
	adrp	x1, .L__func__.get_reclaimed_list
	add	x1, x1, :lo12:.L__func__.get_reclaimed_list
	bl	printk
	mov	w19, wzr
	b	.LBB4_8
.LBB4_5:
	mov	x9, x8
	ldr	x10, [x9, #8]!
	cmp	x10, x9
	b.eq	.LBB4_7
// %bb.6:
	ldr	x11, [x19]
	ldr	x12, [x9, #8]
	str	x19, [x10, #8]
	str	x10, [x19]
	str	x11, [x12]
	str	x12, [x11, #8]
	str	x9, [x9]
	str	x9, [x9, #8]
.LBB4_7:
	mov	w19, #1
	str	xzr, [x8, #24]
.LBB4_8:
	adrp	x0, table_lock
	add	x0, x0, :lo12:table_lock
	bl	mutex_unlock
	mov	w0, w19
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.Lfunc_end4:
	.size	get_reclaimed_list, .Lfunc_end4-get_reclaimed_list
                                        // -- End function
	.globl	set_reclaimed_pid_info_state    // -- Begin function set_reclaimed_pid_info_state
	.p2align	2
	.type	set_reclaimed_pid_info_state,@function
set_reclaimed_pid_info_state:           // @set_reclaimed_pid_info_state
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	mov	w20, w0
	adrp	x0, table_lock
	add	x0, x0, :lo12:table_lock
	mov	x29, sp
	mov	w19, w1
	bl	mutex_lock
	negs	w8, w20
	and	w9, w20, #0xff
	and	w8, w8, #0xff
	csneg	w8, w9, w8, mi
	adrp	x9, reclaimed_pid_table
	add	x9, x9, :lo12:reclaimed_pid_table
	ldr	x9, [x9, w8, sxtw #3]
	sub	x8, x9, #32
	cmp	x9, #0
	ccmp	x8, #0, #4, ne
	b.ne	.LBB5_2
.LBB5_1:
	adrp	x0, table_lock
	add	x0, x0, :lo12:table_lock
	bl	mutex_unlock
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.LBB5_2:                                // =>This Inner Loop Header: Depth=1
	ldr	w9, [x8]
	cmp	w9, w20
	b.eq	.LBB5_5
// %bb.3:                               //   in Loop: Header=BB5_2 Depth=1
	ldr	x8, [x8, #32]
	cbz	x8, .LBB5_1
// %bb.4:                               //   in Loop: Header=BB5_2 Depth=1
	sub	x8, x8, #32
	cbnz	x8, .LBB5_2
	b	.LBB5_1
.LBB5_5:
	str	w19, [x8, #4]
	b	.LBB5_1
.Lfunc_end5:
	.size	set_reclaimed_pid_info_state, .Lfunc_end5-set_reclaimed_pid_info_state
                                        // -- End function
	.globl	get_reclaimed_pid_info_state    // -- Begin function get_reclaimed_pid_info_state
	.p2align	2
	.type	get_reclaimed_pid_info_state,@function
get_reclaimed_pid_info_state:           // @get_reclaimed_pid_info_state
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	mov	w19, w0
	adrp	x0, table_lock
	add	x0, x0, :lo12:table_lock
	mov	x29, sp
	bl	mutex_lock
	negs	w8, w19
	and	w9, w19, #0xff
	and	w8, w8, #0xff
	mov	w20, wzr
	csneg	w8, w9, w8, mi
	adrp	x9, reclaimed_pid_table
	add	x9, x9, :lo12:reclaimed_pid_table
	ldr	x9, [x9, w8, sxtw #3]
	sub	x8, x9, #32
	cmp	x9, #0
	ccmp	x8, #0, #4, ne
	b.ne	.LBB6_2
.LBB6_1:
	adrp	x0, table_lock
	add	x0, x0, :lo12:table_lock
	bl	mutex_unlock
	mov	w0, w20
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.LBB6_2:                                // =>This Inner Loop Header: Depth=1
	ldr	w9, [x8]
	cmp	w9, w19
	b.eq	.LBB6_5
// %bb.3:                               //   in Loop: Header=BB6_2 Depth=1
	ldr	x8, [x8, #32]
	cbz	x8, .LBB6_6
// %bb.4:                               //   in Loop: Header=BB6_2 Depth=1
	mov	w20, wzr
	sub	x8, x8, #32
	cbnz	x8, .LBB6_2
	b	.LBB6_1
.LBB6_5:
	ldr	w20, [x8, #4]
	b	.LBB6_1
.LBB6_6:
	mov	w20, wzr
	b	.LBB6_1
.Lfunc_end6:
	.size	get_reclaimed_pid_info_state, .Lfunc_end6-get_reclaimed_pid_info_state
                                        // -- End function
	.globl	set_pid_reclaim_state           // -- Begin function set_pid_reclaim_state
	.p2align	2
	.type	set_pid_reclaim_state,@function
set_pid_reclaim_state:                  // @set_pid_reclaim_state
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	mov	w19, w0
	adrp	x0, table_lock
	add	x0, x0, :lo12:table_lock
	mov	x29, sp
	bl	mutex_lock
	negs	w8, w19
	and	w9, w19, #0xff
	and	w8, w8, #0xff
	mov	w20, wzr
	csneg	w8, w9, w8, mi
	adrp	x9, reclaimed_pid_table
	add	x9, x9, :lo12:reclaimed_pid_table
	ldr	x9, [x9, w8, sxtw #3]
	sub	x8, x9, #32
	cmp	x9, #0
	ccmp	x8, #0, #4, ne
	b.ne	.LBB7_2
.LBB7_1:
	adrp	x0, table_lock
	add	x0, x0, :lo12:table_lock
	bl	mutex_unlock
	mov	w0, w20
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.LBB7_2:                                // =>This Inner Loop Header: Depth=1
	ldr	w9, [x8]
	cmp	w9, w19
	b.eq	.LBB7_5
// %bb.3:                               //   in Loop: Header=BB7_2 Depth=1
	ldr	x8, [x8, #32]
	cbz	x8, .LBB7_6
// %bb.4:                               //   in Loop: Header=BB7_2 Depth=1
	mov	w20, wzr
	sub	x8, x8, #32
	cbnz	x8, .LBB7_2
	b	.LBB7_1
.LBB7_5:
	ldr	w9, [x8, #4]
	cmp	w9, #1
	b.ne	.LBB7_7
.LBB7_6:
	mov	w20, wzr
	b	.LBB7_1
.LBB7_7:
	mov	w9, #3
	mov	w20, #1
	str	w9, [x8, #4]
	b	.LBB7_1
.Lfunc_end7:
	.size	set_pid_reclaim_state, .Lfunc_end7-set_pid_reclaim_state
                                        // -- End function
	.globl	wait_resuming                   // -- Begin function wait_resuming
	.p2align	2
	.type	wait_resuming,@function
wait_resuming:                          // @wait_resuming
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	mov	w19, w0
	adrp	x0, table_lock
	add	x0, x0, :lo12:table_lock
	mov	x29, sp
	bl	mutex_lock
	negs	w8, w19
	and	w9, w19, #0xff
	and	w8, w8, #0xff
	mov	w20, wzr
	csneg	w8, w9, w8, mi
	adrp	x9, reclaimed_pid_table
	add	x9, x9, :lo12:reclaimed_pid_table
	ldr	x9, [x9, w8, sxtw #3]
	sub	x8, x9, #32
	cmp	x9, #0
	ccmp	x8, #0, #4, ne
	b.ne	.LBB8_2
.LBB8_1:
	adrp	x0, table_lock
	add	x0, x0, :lo12:table_lock
	bl	mutex_unlock
	mov	w0, w20
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.LBB8_2:                                // =>This Inner Loop Header: Depth=1
	ldr	w9, [x8]
	cmp	w9, w19
	b.eq	.LBB8_5
// %bb.3:                               //   in Loop: Header=BB8_2 Depth=1
	ldr	x8, [x8, #32]
	cbz	x8, .LBB8_7
// %bb.4:                               //   in Loop: Header=BB8_2 Depth=1
	mov	w20, wzr
	sub	x8, x8, #32
	cbnz	x8, .LBB8_2
	b	.LBB8_1
.LBB8_5:
	ldr	w9, [x8, #4]
	mov	w20, #1
	cmp	w9, #1
	b.eq	.LBB8_1
// %bb.6:
	str	w20, [x8, #4]
.LBB8_7:
	mov	w20, wzr
	b	.LBB8_1
.Lfunc_end8:
	.size	wait_resuming, .Lfunc_end8-wait_resuming
                                        // -- End function
	.globl	free_reclaimed_pid_info         // -- Begin function free_reclaimed_pid_info
	.p2align	2
	.type	free_reclaimed_pid_info,@function
free_reclaimed_pid_info:                // @free_reclaimed_pid_info
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	mov	w20, w0
	adrp	x0, table_lock
	add	x0, x0, :lo12:table_lock
	stp	x24, x23, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	bl	mutex_lock
	negs	w8, w20
	and	w9, w20, #0xff
	and	w8, w8, #0xff
	csneg	w8, w9, w8, mi
	adrp	x9, reclaimed_pid_table
	add	x9, x9, :lo12:reclaimed_pid_table
	ldr	x8, [x9, w8, sxtw #3]
	sub	x19, x8, #32
	cmp	x8, #0
	ccmp	x19, #0, #4, ne
	b.eq	.LBB9_4
.LBB9_1:                                // =>This Inner Loop Header: Depth=1
	ldr	w9, [x19]
	ldr	x8, [x19, #32]
	cmp	w9, w20
	b.eq	.LBB9_6
// %bb.2:                               //   in Loop: Header=BB9_1 Depth=1
	cbz	x8, .LBB9_4
// %bb.3:                               //   in Loop: Header=BB9_1 Depth=1
	sub	x19, x8, #32
	cbnz	x19, .LBB9_1
.LBB9_4:
	adrp	x0, table_lock
	add	x0, x0, :lo12:table_lock
	bl	mutex_unlock
	mov	w0, #-2
.LBB9_5:
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	retab
.LBB9_6:
	ldr	x9, [x19, #40]
	str	x8, [x9]
	cbz	x8, .LBB9_8
// %bb.7:
	str	x9, [x8, #8]
.LBB9_8:
	mov	x22, #256
	mov	w8, #34
	movk	x22, #57005, lsl #48
	adrp	x0, table_lock
	add	x0, x0, :lo12:table_lock
	orr	x8, x22, x8
	stp	x22, x8, [x19, #32]
	bl	mutex_unlock
	mov	x23, x19
	ldr	x21, [x23, #8]!
	sub	x20, x21, #8
	cmp	x20, x19
	b.ne	.LBB9_11
.LBB9_9:
	mov	x0, x19
	bl	kfree
	mov	w0, wzr
	b	.LBB9_5
.LBB9_10:                               //   in Loop: Header=BB9_11 Depth=1
	add	x8, x22, #34
	mov	x0, x20
	str	x22, [x21]
	str	x8, [x20, #16]
	bl	kfree
	sub	x20, x24, #8
	mov	x21, x24
	cmp	x24, x23
	b.eq	.LBB9_9
.LBB9_11:                               // =>This Inner Loop Header: Depth=1
	mov	x0, x21
	ldr	x24, [x20, #8]
	bl	__list_del_entry_valid
	tbz	w0, #0, .LBB9_10
// %bb.12:                              //   in Loop: Header=BB9_11 Depth=1
	ldr	x8, [x20, #16]
	ldr	x9, [x21]
	str	x8, [x9, #8]
	str	x9, [x8]
	b	.LBB9_10
.Lfunc_end9:
	.size	free_reclaimed_pid_info, .Lfunc_end9-free_reclaimed_pid_info
                                        // -- End function
	.type	table_lock,@object              // @table_lock
	.data
	.p2align	3
table_lock:
	.zero	8
	.zero	4
	.zero	4
	.xword	table_lock+16
	.xword	table_lock+16
	.size	table_lock, 32

	.type	.L.str,@object                  // @.str
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str:
	.asciz	"\0013%s: malloc failed"
	.size	.L.str, 20

	.type	.L__func__.add_pid_info,@object // @__func__.add_pid_info
.L__func__.add_pid_info:
	.asciz	"add_pid_info"
	.size	.L__func__.add_pid_info, 13

	.type	reclaimed_pid_table,@object     // @reclaimed_pid_table
	.local	reclaimed_pid_table
	.comm	reclaimed_pid_table,2048,8
	.type	.L.str.1,@object                // @.str.1
.L.str.1:
	.asciz	"\0013%s: get info failed\n"
	.size	.L.str.1, 23

	.type	.L__func__.get_reclaimed_list_len,@object // @__func__.get_reclaimed_list_len
.L__func__.get_reclaimed_list_len:
	.asciz	"get_reclaimed_list_len"
	.size	.L__func__.get_reclaimed_list_len, 23

	.type	.L.str.2,@object                // @.str.2
.L.str.2:
	.asciz	"\0013%s: get state_machine failed\n"
	.size	.L.str.2, 32

	.type	.L__func__.insert_ino_to_reclaimed,@object // @__func__.insert_ino_to_reclaimed
.L__func__.insert_ino_to_reclaimed:
	.asciz	"insert_ino_to_reclaimed"
	.size	.L__func__.insert_ino_to_reclaimed, 24

	.type	.L.str.3,@object                // @.str.3
.L.str.3:
	.asciz	"\0013%s: pid state not reclaim\n"
	.size	.L.str.3, 29

	.type	.L.str.4,@object                // @.str.4
.L.str.4:
	.asciz	"\0013%s, malloc reclaimed dmabuf info failed\n"
	.size	.L.str.4, 43

	.type	.L.str.5,@object                // @.str.5
.L.str.5:
	.asciz	"\0013%s: get node failed\n"
	.size	.L.str.5, 23

	.type	.L__func__.get_reclaimed_list,@object // @__func__.get_reclaimed_list
.L__func__.get_reclaimed_list:
	.asciz	"get_reclaimed_list"
	.size	.L__func__.get_reclaimed_list, 19

	.ident	"OHOS (BiSheng Mobile STD 203.2.0.B048) clang version 15.0.4 (llvm-project 911c6ef03e04)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym table_lock
	.addrsig_sym reclaimed_pid_table

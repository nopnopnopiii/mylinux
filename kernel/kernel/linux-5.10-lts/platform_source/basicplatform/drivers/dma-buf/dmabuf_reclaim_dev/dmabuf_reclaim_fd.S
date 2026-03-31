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
	.file	"dmabuf_reclaim_fd.c"
	.globl	mm_dmabuf_reclaim_ino           // -- Begin function mm_dmabuf_reclaim_ino
	.p2align	2
	.type	mm_dmabuf_reclaim_ino,@function
mm_dmabuf_reclaim_ino:                  // @mm_dmabuf_reclaim_ino
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-48]!           // 16-byte Folded Spill
	str	x21, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	stp	x20, x19, [sp, #32]             // 16-byte Folded Spill
	mov	x19, x1
	mov	w20, w0
	bl	add_pid_info
	cbnz	w0, .LBB0_8
// %bb.1:
	mov	w0, w20
	bl	set_pid_reclaim_state
	tbnz	w0, #0, .LBB0_4
.LBB0_2:
	mov	w21, wzr
.LBB0_3:
	ldp	x20, x19, [sp, #32]             // 16-byte Folded Reload
	mov	w0, w21
	ldr	x21, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #48             // 16-byte Folded Reload
	retab
.LBB0_4:
	mov	w0, w20
	bl	get_reclaimed_list_len
	cmp	x0, #1024
	b.hs	.LBB0_9
// %bb.5:
	mov	x0, x19
	bl	mm_dmabuf_assign_reclaim
	cbnz	w0, .LBB0_10
// %bb.6:
	mov	w0, w20
	mov	x1, x19
	bl	insert_ino_to_reclaimed
	tbnz	w0, #0, .LBB0_2
// %bb.7:
	mov	x0, x19
	mov	x1, xzr
	bl	mm_dmabuf_assign_resume
	mov	w21, w0
	b	.LBB0_3
.LBB0_8:
	mov	w21, w0
	adrp	x0, .L.str
	add	x0, x0, :lo12:.L.str
	adrp	x1, .L__func__.mm_dmabuf_reclaim_ino
	add	x1, x1, :lo12:.L__func__.mm_dmabuf_reclaim_ino
	mov	w2, w20
	bl	printk
	b	.LBB0_3
.LBB0_9:
	mov	x2, x0
	adrp	x0, .L.str.1
	add	x0, x0, :lo12:.L.str.1
	adrp	x1, .L__func__.mm_dmabuf_reclaim_ino
	add	x1, x1, :lo12:.L__func__.mm_dmabuf_reclaim_ino
	mov	w3, #1024
	bl	printk
	b	.LBB0_2
.LBB0_10:
	mov	w21, w0
	adrp	x0, .L.str.2
	add	x0, x0, :lo12:.L.str.2
	adrp	x1, .L__func__.mm_dmabuf_reclaim_ino
	add	x1, x1, :lo12:.L__func__.mm_dmabuf_reclaim_ino
	bl	printk
	b	.LBB0_3
.Lfunc_end0:
	.size	mm_dmabuf_reclaim_ino, .Lfunc_end0-mm_dmabuf_reclaim_ino
                                        // -- End function
	.globl	mm_dmabuf_resume_pid            // -- Begin function mm_dmabuf_resume_pid
	.p2align	2
	.type	mm_dmabuf_resume_pid,@function
mm_dmabuf_resume_pid:                   // @mm_dmabuf_resume_pid
// %bb.0:
	pacib	x30, sp
	sub	sp, sp, #160
	stp	x20, x19, [sp, #144]            // 16-byte Folded Spill
	mov	w19, w0
	adrp	x0, .L.str.3
	add	x0, x0, :lo12:.L.str.3
	adrp	x1, .L__func__.mm_dmabuf_resume_pid
	add	x1, x1, :lo12:.L__func__.mm_dmabuf_resume_pid
	mov	w2, w19
	stp	x29, x30, [sp, #64]             // 16-byte Folded Spill
	stp	x28, x27, [sp, #80]             // 16-byte Folded Spill
	add	x29, sp, #64
	stp	x26, x25, [sp, #96]             // 16-byte Folded Spill
	stp	x24, x23, [sp, #112]            // 16-byte Folded Spill
	stp	x22, x21, [sp, #128]            // 16-byte Folded Spill
	bl	dmabuf_systrace_begin
	bl	get_mem_swap_debug_enable
	tbnz	w0, #0, .LBB1_5
// %bb.1:
	mov	x26, xzr
.LBB1_2:
	sub	x8, x29, #16
	mov	w0, w19
	stur	x8, [x29, #-16]
	stur	x8, [x29, #-8]
	bl	get_reclaimed_pid_info_state
	tst	w0, #0xfffffffd
	b.ne	.LBB1_6
.LBB1_3:
	mov	w20, wzr
.LBB1_4:
	bl	dmabuf_systrace_end
	mov	w0, w20
	ldp	x20, x19, [sp, #144]            // 16-byte Folded Reload
	ldp	x22, x21, [sp, #128]            // 16-byte Folded Reload
	ldp	x24, x23, [sp, #112]            // 16-byte Folded Reload
	ldp	x26, x25, [sp, #96]             // 16-byte Folded Reload
	ldp	x28, x27, [sp, #80]             // 16-byte Folded Reload
	ldp	x29, x30, [sp, #64]             // 16-byte Folded Reload
	add	sp, sp, #160
	retab
.LBB1_5:
	bl	ktime_get
	mov	x8, #63439
	lsr	x9, x0, #3
	movk	x8, #58195, lsl #16
	movk	x8, #39845, lsl #32
	movk	x8, #8388, lsl #48
	umulh	x8, x9, x8
	lsr	x26, x8, #4
	b	.LBB1_2
.LBB1_6:
	mov	w0, w19
	bl	wait_resuming
	tbz	w0, #0, .LBB1_14
// %bb.7:
	mov	w0, w19
	bl	get_reclaimed_pid_info_state
	cmp	w0, #1
	b.ne	.LBB1_3
// %bb.8:
	add	x0, sp, #8
	mov	w1, wzr
	stp	xzr, xzr, [sp, #32]
	stp	xzr, xzr, [sp, #16]
	str	xzr, [sp, #8]
	bl	init_wait_entry
	adrp	x0, resume_wait_queue
	add	x0, x0, :lo12:resume_wait_queue
	add	x1, sp, #8
	mov	w2, #1
	bl	prepare_to_wait_event
	mov	x21, x0
	mov	w0, w19
	bl	get_reclaimed_pid_info_state
	cmp	w0, #1
	b.ne	.LBB1_13
// %bb.9:
	mov	w0, #100
	adrp	x20, resume_wait_queue
	add	x20, x20, :lo12:resume_wait_queue
.LBB1_10:                               // =>This Inner Loop Header: Depth=1
	cbnz	x21, .LBB1_3
// %bb.11:                              //   in Loop: Header=BB1_10 Depth=1
	bl	schedule_timeout
	mov	x22, x0
	add	x1, sp, #8
	mov	x0, x20
	mov	w2, #1
	bl	prepare_to_wait_event
	mov	x21, x0
	mov	w0, w19
	bl	get_reclaimed_pid_info_state
	cmp	x22, #0
	mov	w8, w0
	ccmp	w0, #1, #4, eq
	csinc	x0, x22, xzr, eq
	cmp	w8, #1
	b.ne	.LBB1_13
// %bb.12:                              //   in Loop: Header=BB1_10 Depth=1
	cbnz	x0, .LBB1_10
.LBB1_13:
	adrp	x0, resume_wait_queue
	add	x0, x0, :lo12:resume_wait_queue
	add	x1, sp, #8
	bl	finish_wait
	b	.LBB1_3
.LBB1_14:
	sub	x1, x29, #16
	mov	w0, w19
	sub	x20, x29, #16
	bl	get_reclaimed_list
	tbz	w0, #0, .LBB1_23
// %bb.15:
	ldur	x8, [x29, #-16]
	cmp	x8, x20
	b.eq	.LBB1_24
// %bb.16:
	mov	w20, wzr
	mov	x27, xzr
	sub	x8, x8, #8
	sub	x28, x29, #16
	adrp	x22, .L__func__.mm_dmabuf_resume_pid
	add	x22, x22, :lo12:.L__func__.mm_dmabuf_resume_pid
	adrp	x23, .L.str.5
	add	x23, x23, :lo12:.L.str.5
.LBB1_17:                               // =>This Inner Loop Header: Depth=1
	ldp	x24, x21, [x8]
	mov	x1, xzr
	mov	x0, x24
	bl	mm_dmabuf_assign_resume
	tbnz	w0, #31, .LBB1_22
.LBB1_18:                               //   in Loop: Header=BB1_17 Depth=1
	mov	x0, x24
	bl	get_dma_buf_from_ino
	cbz	x0, .LBB1_21
// %bb.19:                              //   in Loop: Header=BB1_17 Depth=1
	ldr	x8, [x0]
	add	x27, x8, x27
	bl	dma_buf_put
.LBB1_20:                               //   in Loop: Header=BB1_17 Depth=1
	sub	x8, x21, #8
	cmp	x21, x28
	b.ne	.LBB1_17
	b	.LBB1_25
.LBB1_21:                               //   in Loop: Header=BB1_17 Depth=1
	mov	x0, x23
	mov	x1, x22
	mov	x2, x24
	bl	printk
	b	.LBB1_20
.LBB1_22:                               //   in Loop: Header=BB1_17 Depth=1
	mov	w25, w0
	adrp	x0, .L.str.4
	add	x0, x0, :lo12:.L.str.4
	mov	x1, x22
	mov	w2, w19
	bl	printk
	mov	w20, w25
	b	.LBB1_18
.LBB1_23:
	mov	x27, xzr
	mov	w20, wzr
	b	.LBB1_26
.LBB1_24:
	mov	x27, xzr
	mov	w20, wzr
.LBB1_25:
	sub	x0, x29, #16
	bl	free_reclaimed_list
.LBB1_26:
	mov	w0, w19
	mov	w1, #2
	bl	set_reclaimed_pid_info_state
	adrp	x0, resume_wait_queue
	add	x0, x0, :lo12:resume_wait_queue
	mov	w1, #1
	mov	w2, #1
	mov	x3, xzr
	bl	__wake_up
	bl	get_mem_swap_debug_enable
	tbz	w0, #0, .LBB1_4
// %bb.27:
	bl	ktime_get
	mov	x8, #63439
	lsr	x9, x0, #3
	movk	x8, #58195, lsl #16
	lsr	x3, x27, #10
	movk	x8, #39845, lsl #32
	adrp	x0, .L.str.6
	add	x0, x0, :lo12:.L.str.6
	movk	x8, #8388, lsl #48
	adrp	x1, .L__func__.mm_dmabuf_resume_pid
	add	x1, x1, :lo12:.L__func__.mm_dmabuf_resume_pid
	umulh	x8, x9, x8
	mov	w2, w19
	lsr	x8, x8, #4
	sub	x4, x8, x26
	bl	printk
	b	.LBB1_4
.Lfunc_end1:
	.size	mm_dmabuf_resume_pid, .Lfunc_end1-mm_dmabuf_resume_pid
                                        // -- End function
	.globl	mm_dmabuf_resume_pid_batch      // -- Begin function mm_dmabuf_resume_pid_batch
	.p2align	2
	.type	mm_dmabuf_resume_pid_batch,@function
mm_dmabuf_resume_pid_batch:             // @mm_dmabuf_resume_pid_batch
// %bb.0:
	pacib	x30, sp
	sub	sp, sp, #176
	stp	x20, x19, [sp, #160]            // 16-byte Folded Spill
	mov	w19, w0
	adrp	x0, .L.str.7
	add	x0, x0, :lo12:.L.str.7
	adrp	x1, .L__func__.mm_dmabuf_resume_pid_batch
	add	x1, x1, :lo12:.L__func__.mm_dmabuf_resume_pid_batch
	mov	w2, w19
	stp	x29, x30, [sp, #80]             // 16-byte Folded Spill
	stp	x28, x27, [sp, #96]             // 16-byte Folded Spill
	add	x29, sp, #80
	stp	x26, x25, [sp, #112]            // 16-byte Folded Spill
	stp	x24, x23, [sp, #128]            // 16-byte Folded Spill
	stp	x22, x21, [sp, #144]            // 16-byte Folded Spill
	bl	dmabuf_systrace_begin
	bl	ktime_get
	sub	x8, x29, #16
	mov	x20, x0
	mov	w0, w19
	stur	x8, [x29, #-16]
	stur	x8, [x29, #-8]
	bl	get_reclaimed_pid_info_state
	tst	w0, #0xfffffffd
	b.ne	.LBB2_3
.LBB2_1:
	mov	w21, wzr
.LBB2_2:
	bl	dmabuf_systrace_end
	mov	w0, w21
	ldp	x20, x19, [sp, #160]            // 16-byte Folded Reload
	ldp	x22, x21, [sp, #144]            // 16-byte Folded Reload
	ldp	x24, x23, [sp, #128]            // 16-byte Folded Reload
	ldp	x26, x25, [sp, #112]            // 16-byte Folded Reload
	ldp	x28, x27, [sp, #96]             // 16-byte Folded Reload
	ldp	x29, x30, [sp, #80]             // 16-byte Folded Reload
	add	sp, sp, #176
	retab
.LBB2_3:
	mov	w0, w19
	bl	wait_resuming
	tbz	w0, #0, .LBB2_11
// %bb.4:
	mov	w0, w19
	bl	get_reclaimed_pid_info_state
	cmp	w0, #1
	b.ne	.LBB2_1
// %bb.5:
	add	x0, sp, #24
	mov	w1, wzr
	stp	xzr, xzr, [sp, #48]
	stp	xzr, xzr, [sp, #32]
	str	xzr, [sp, #24]
	bl	init_wait_entry
	adrp	x0, resume_wait_queue
	add	x0, x0, :lo12:resume_wait_queue
	add	x1, sp, #24
	mov	w2, #1
	bl	prepare_to_wait_event
	mov	x21, x0
	mov	w0, w19
	bl	get_reclaimed_pid_info_state
	cmp	w0, #1
	b.ne	.LBB2_10
// %bb.6:
	mov	w0, #100
	adrp	x20, resume_wait_queue
	add	x20, x20, :lo12:resume_wait_queue
.LBB2_7:                                // =>This Inner Loop Header: Depth=1
	cbnz	x21, .LBB2_1
// %bb.8:                               //   in Loop: Header=BB2_7 Depth=1
	bl	schedule_timeout
	mov	x22, x0
	add	x1, sp, #24
	mov	x0, x20
	mov	w2, #1
	bl	prepare_to_wait_event
	mov	x21, x0
	mov	w0, w19
	bl	get_reclaimed_pid_info_state
	cmp	x22, #0
	mov	w8, w0
	ccmp	w0, #1, #4, eq
	csinc	x0, x22, xzr, eq
	cmp	w8, #1
	b.ne	.LBB2_10
// %bb.9:                               //   in Loop: Header=BB2_7 Depth=1
	cbnz	x0, .LBB2_7
.LBB2_10:
	adrp	x0, resume_wait_queue
	add	x0, x0, :lo12:resume_wait_queue
	add	x1, sp, #24
	bl	finish_wait
	b	.LBB2_1
.LBB2_11:
	sub	x1, x29, #16
	mov	w0, w19
	bl	get_reclaimed_list
	tbnz	w0, #0, .LBB2_16
// %bb.12:
	mov	x25, xzr
	mov	w21, wzr
.LBB2_13:
	mov	w0, w19
	mov	w1, #2
	bl	set_reclaimed_pid_info_state
	adrp	x0, resume_wait_queue
	add	x0, x0, :lo12:resume_wait_queue
	mov	w1, #1
	mov	w2, #1
	mov	x3, xzr
	bl	__wake_up
	bl	ktime_get
	mov	x22, x0
	bl	get_mem_swap_debug_enable
	tbz	w0, #0, .LBB2_2
// %bb.14:
	cmp	x25, #1024
	b.lo	.LBB2_2
// %bb.15:
	mov	x9, #63439
	mov	x11, #63439
	movk	x9, #58195, lsl #16
	movk	x11, #58195, lsl #16
	movk	x9, #39845, lsl #32
	movk	x11, #39845, lsl #32
	lsr	x8, x20, #3
	movk	x9, #8388, lsl #48
	lsr	x10, x22, #3
	movk	x11, #8388, lsl #48
	umulh	x8, x8, x9
	lsr	x3, x25, #10
	umulh	x9, x10, x11
	adrp	x0, .L.str.6
	add	x0, x0, :lo12:.L.str.6
	lsr	x8, x8, #4
	lsr	x9, x9, #4
	adrp	x1, .L__func__.mm_dmabuf_resume_pid_batch
	add	x1, x1, :lo12:.L__func__.mm_dmabuf_resume_pid_batch
	sub	x4, x9, x8
	mov	w2, w19
	bl	printk
	b	.LBB2_2
.LBB2_16:
	bl	get_mem_swap_debug_enable
	tbnz	w0, #0, .LBB2_63
.LBB2_17:
	ldur	x8, [x29, #-16]
	sub	x23, x29, #16
	cmp	x8, x23
	b.eq	.LBB2_58
// %bb.18:
	adrp	x26, :got:kmalloc_caches
	str	wzr, [sp, #20]                  // 4-byte Folded Spill
	str	wzr, [sp, #4]                   // 4-byte Folded Spill
	mov	x25, xzr
	mov	x22, xzr
	mov	w21, wzr
	mov	w24, wzr
	sub	x27, x8, #8
	ldr	x26, [x26, :got_lo12:kmalloc_caches]
.LBB2_19:                               // =>This Loop Header: Depth=1
                                        //     Child Loop BB2_20 Depth 2
                                        //       Child Loop BB2_24 Depth 3
	mov	w8, #1
	str	x25, [sp, #8]                   // 8-byte Folded Spill
.LBB2_20:                               //   Parent Loop BB2_19 Depth=1
                                        // =>  This Loop Header: Depth=2
                                        //       Child Loop BB2_24 Depth 3
	ldr	x25, [x27, #8]
	tbz	w8, #0, .LBB2_26
// %bb.21:                              //   in Loop: Header=BB2_20 Depth=2
	ldr	x0, [x26, #48]
	mov	w1, #3520
	mov	w2, #64
	bl	kmem_cache_alloc_trace
	cbz	x0, .LBB2_66
// %bb.22:                              //   in Loop: Header=BB2_20 Depth=2
	mov	x22, x0
	ldr	x0, [x26, #96]
	mov	w1, #3520
	mov	w2, #2560
	bl	kmem_cache_alloc_trace
	cbz	x0, .LBB2_67
// %bb.23:                              //   in Loop: Header=BB2_20 Depth=2
	mov	x8, xzr
.LBB2_24:                               //   Parent Loop BB2_19 Depth=1
                                        //     Parent Loop BB2_20 Depth=2
                                        // =>    This Inner Loop Header: Depth=3
	add	x9, x0, x8
	add	x8, x8, #40
	cmp	x8, #2560
	str	xzr, [x9, #8]
	stp	xzr, xzr, [x9, #24]
	b.ne	.LBB2_24
// %bb.25:                              //   in Loop: Header=BB2_20 Depth=2
	ldr	w8, [sp, #20]                   // 4-byte Folded Reload
	stur	xzr, [x22, #4]
	str	xzr, [x22, #16]
	stp	x0, xzr, [x22, #32]
	str	w8, [x22]
	stp	xzr, xzr, [x22, #48]
.LBB2_26:                               //   in Loop: Header=BB2_20 Depth=2
	ldr	x27, [x27]
	add	w24, w24, #1
	mov	x0, x27
	bl	get_dma_buf_from_ino
	cbz	x0, .LBB2_30
// %bb.27:                              //   in Loop: Header=BB2_20 Depth=2
	mov	x1, x22
	mov	x2, x27
	mov	x28, x0
	bl	dmabuf_resume_get_para
	cbz	w0, .LBB2_31
// %bb.28:                              //   in Loop: Header=BB2_20 Depth=2
	mov	w27, w0
	mov	x0, x28
	bl	dma_buf_put
	tbz	w27, #31, .LBB2_32
.LBB2_29:                               //   in Loop: Header=BB2_20 Depth=2
	mov	w8, wzr
	sub	x27, x25, #8
	cmp	x25, x23
	b.ne	.LBB2_20
	b	.LBB2_47
.LBB2_30:                               //   in Loop: Header=BB2_20 Depth=2
	adrp	x0, .L.str.37
	add	x0, x0, :lo12:.L.str.37
	adrp	x1, .L__func__.get_dmabuf_and_parameters
	add	x1, x1, :lo12:.L__func__.get_dmabuf_and_parameters
	mov	x2, x27
	bl	printk
	b	.LBB2_29
.LBB2_31:                               //   in Loop: Header=BB2_20 Depth=2
	ldr	x8, [x28]
	ldr	x9, [x22, #16]
	ldr	x10, [sp, #8]                   // 8-byte Folded Reload
	add	x9, x9, x8
	add	x10, x8, x10
	str	x9, [x22, #16]
	str	x10, [sp, #8]                   // 8-byte Folded Spill
	b	.LBB2_33
.LBB2_32:                               //   in Loop: Header=BB2_20 Depth=2
	ldr	x9, [x22, #16]
.LBB2_33:                               //   in Loop: Header=BB2_20 Depth=2
	lsr	x8, x9, #23
	cmp	x8, #4
	b.hi	.LBB2_36
// %bb.34:                              //   in Loop: Header=BB2_20 Depth=2
	ldr	w8, [x22, #4]
	cmp	w8, #64
	b.eq	.LBB2_36
// %bb.35:                              //   in Loop: Header=BB2_20 Depth=2
	mov	w8, wzr
	sub	x27, x25, #8
	cmp	x25, x23
	b.ne	.LBB2_20
	b	.LBB2_48
.LBB2_36:                               //   in Loop: Header=BB2_19 Depth=1
	mov	x0, x22
	bl	do_batch_resume_sync
	tbnz	w0, #31, .LBB2_76
// %bb.37:                              //   in Loop: Header=BB2_19 Depth=1
	ldr	w27, [x22, #4]
	mov	w21, w0
	cbz	x22, .LBB2_46
// %bb.38:                              //   in Loop: Header=BB2_19 Depth=1
	ldr	x0, [x22, #32]
	cbz	x0, .LBB2_40
// %bb.39:                              //   in Loop: Header=BB2_19 Depth=1
	bl	kfree
	str	xzr, [x22, #32]
.LBB2_40:                               //   in Loop: Header=BB2_19 Depth=1
	ldr	x0, [x22, #40]
	cbz	x0, .LBB2_42
// %bb.41:                              //   in Loop: Header=BB2_19 Depth=1
	bl	vfree
	str	xzr, [x22, #40]
.LBB2_42:                               //   in Loop: Header=BB2_19 Depth=1
	ldr	x0, [x22, #48]
	cbz	x0, .LBB2_44
// %bb.43:                              //   in Loop: Header=BB2_19 Depth=1
	bl	vfree
	str	xzr, [x22, #48]
.LBB2_44:                               //   in Loop: Header=BB2_19 Depth=1
	mov	x0, x22
	bl	kfree
.LBB2_45:                               //   in Loop: Header=BB2_19 Depth=1
	ldr	w8, [sp, #4]                    // 4-byte Folded Reload
	cmp	x25, x23
	add	w8, w27, w8
	sub	x27, x25, #8
	ldr	x25, [sp, #8]                   // 8-byte Folded Reload
	str	w8, [sp, #4]                    // 4-byte Folded Spill
	ldr	w8, [sp, #20]                   // 4-byte Folded Reload
	add	w8, w8, #1
	str	w8, [sp, #20]                   // 4-byte Folded Spill
	b.ne	.LBB2_19
	b	.LBB2_59
.LBB2_46:                               //   in Loop: Header=BB2_19 Depth=1
	adrp	x0, .L.str.51
	add	x0, x0, :lo12:.L.str.51
	bl	printk
	b	.LBB2_45
.LBB2_47:
	ldr	x9, [x22, #16]
.LBB2_48:
	cbnz	x9, .LBB2_61
.LBB2_49:
	ldr	x25, [sp, #8]                   // 8-byte Folded Reload
.LBB2_50:
	cbz	x22, .LBB2_64
// %bb.51:
	ldr	x0, [x22, #32]
	cbz	x0, .LBB2_53
// %bb.52:
	bl	kfree
	str	xzr, [x22, #32]
.LBB2_53:
	ldr	x0, [x22, #40]
	cbz	x0, .LBB2_55
// %bb.54:
	bl	vfree
	str	xzr, [x22, #40]
.LBB2_55:
	ldr	x0, [x22, #48]
	cbz	x0, .LBB2_57
// %bb.56:
	bl	vfree
	str	xzr, [x22, #48]
.LBB2_57:
	mov	x0, x22
	bl	kfree
	bl	get_mem_swap_debug_enable
	tbz	w0, #0, .LBB2_60
	b	.LBB2_65
.LBB2_58:
	mov	x25, xzr
	str	wzr, [sp, #4]                   // 4-byte Folded Spill
	mov	w24, wzr
	mov	w21, wzr
.LBB2_59:
	bl	get_mem_swap_debug_enable
	tbnz	w0, #0, .LBB2_65
.LBB2_60:
	sub	x0, x29, #16
	bl	free_reclaimed_list
	b	.LBB2_13
.LBB2_61:
	mov	x0, x22
	bl	do_batch_resume_sync
	ldr	x25, [sp, #8]                   // 8-byte Folded Reload
	mov	w21, w0
	tbnz	w0, #31, .LBB2_75
// %bb.62:
	ldr	w8, [x22, #4]
	ldr	w9, [sp, #4]                    // 4-byte Folded Reload
	add	w9, w8, w9
	str	w9, [sp, #4]                    // 4-byte Folded Spill
	b	.LBB2_50
.LBB2_63:
	adrp	x0, .L.str.8
	add	x0, x0, :lo12:.L.str.8
	adrp	x1, .L__func__.mm_dmabuf_resume_pid_batch
	add	x1, x1, :lo12:.L__func__.mm_dmabuf_resume_pid_batch
	mov	w2, w19
	bl	printk
	b	.LBB2_17
.LBB2_64:
	adrp	x0, .L.str.51
	add	x0, x0, :lo12:.L.str.51
	bl	printk
	bl	get_mem_swap_debug_enable
	tbz	w0, #0, .LBB2_60
.LBB2_65:
	adrp	x0, .L.str.31
	add	x0, x0, :lo12:.L.str.31
	adrp	x1, .L__func__.dmabuf_resume_batch_swap_in
	add	x1, x1, :lo12:.L__func__.dmabuf_resume_batch_swap_in
	mov	w2, w24
	ldr	w3, [sp, #4]                    // 4-byte Folded Reload
	bl	printk
	b	.LBB2_60
.LBB2_66:
	adrp	x0, .L.str.28
	add	x0, x0, :lo12:.L.str.28
	bl	printk
	ldr	x25, [sp, #8]                   // 8-byte Folded Reload
	b	.LBB2_74
.LBB2_67:
	adrp	x0, .L.str.36
	add	x0, x0, :lo12:.L.str.36
	adrp	x1, .L__func__.alloc_aggregate_dmabuf_para
	add	x1, x1, :lo12:.L__func__.alloc_aggregate_dmabuf_para
	bl	printk
	ldr	x0, [x22, #32]
	cbz	x0, .LBB2_69
// %bb.68:
	bl	kfree
	str	xzr, [x22, #32]
.LBB2_69:
	ldr	x0, [x22, #40]
	ldr	x25, [sp, #8]                   // 8-byte Folded Reload
	cbz	x0, .LBB2_71
// %bb.70:
	bl	vfree
	str	xzr, [x22, #40]
.LBB2_71:
	ldr	x0, [x22, #48]
	cbz	x0, .LBB2_73
// %bb.72:
	bl	vfree
	str	xzr, [x22, #48]
.LBB2_73:
	mov	x0, x22
	bl	kfree
	adrp	x0, .L.str.32
	add	x0, x0, :lo12:.L.str.32
	ldr	w1, [sp, #20]                   // 4-byte Folded Reload
	bl	printk
.LBB2_74:
	adrp	x0, .L.str.28
	add	x0, x0, :lo12:.L.str.28
	bl	printk
	mov	w21, #-12
	b	.LBB2_60
.LBB2_75:
	ldr	w1, [x22]
	adrp	x0, .L.str.30
	add	x0, x0, :lo12:.L.str.30
	bl	printk
	b	.LBB2_50
.LBB2_76:
	mov	w21, w0
	ldr	w1, [x22]
	adrp	x0, .L.str.29
	add	x0, x0, :lo12:.L.str.29
	bl	printk
	b	.LBB2_49
.Lfunc_end2:
	.size	mm_dmabuf_resume_pid_batch, .Lfunc_end2-mm_dmabuf_resume_pid_batch
                                        // -- End function
	.globl	mm_dmabuf_clear_pid             // -- Begin function mm_dmabuf_clear_pid
	.p2align	2
	.type	mm_dmabuf_clear_pid,@function
mm_dmabuf_clear_pid:                    // @mm_dmabuf_clear_pid
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	x29, sp
	bl	free_reclaimed_pid_info
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	retab
.Lfunc_end3:
	.size	mm_dmabuf_clear_pid, .Lfunc_end3-mm_dmabuf_clear_pid
                                        // -- End function
	.globl	gpu_dmabuf_resume_fd            // -- Begin function gpu_dmabuf_resume_fd
	.p2align	2
	.type	gpu_dmabuf_resume_fd,@function
gpu_dmabuf_resume_fd:                   // @gpu_dmabuf_resume_fd
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	mov	w19, w0
	bl	is_dmabuf_reclaim_enable
	tbnz	w0, #0, .LBB4_3
// %bb.1:
	mov	w20, wzr
.LBB4_2:
	mov	w0, w20
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.LBB4_3:
	mov	w0, w19
	bl	dma_buf_get
	mov	w20, #-14
	cbz	x0, .LBB4_2
// %bb.4:
	cmn	x0, #1, lsl #12                 // =4096
	b.hi	.LBB4_2
// %bb.5:
	mov	x19, x0
	bl	is_dma_heap_dmabuf
	tbnz	w0, #0, .LBB4_8
.LBB4_6:
	mov	w20, wzr
.LBB4_7:
	mov	x0, x19
	bl	dma_buf_put
	b	.LBB4_2
.LBB4_8:
	ldr	x0, [x19, #152]
	bl	buffer_reclaim_status_get_lock
	tbz	w0, #0, .LBB4_6
// %bb.9:
	mov	x0, x19
	mov	x1, xzr
	bl	dmabuf_resume
	mov	w20, w0
	b	.LBB4_7
.Lfunc_end4:
	.size	gpu_dmabuf_resume_fd, .Lfunc_end4-gpu_dmabuf_resume_fd
                                        // -- End function
	.globl	gpu_pf_dmabuf_resume_inos       // -- Begin function gpu_pf_dmabuf_resume_inos
	.p2align	2
	.type	gpu_pf_dmabuf_resume_inos,@function
gpu_pf_dmabuf_resume_inos:              // @gpu_pf_dmabuf_resume_inos
// %bb.0:
	pacib	x30, sp
	sub	sp, sp, #112
	stp	x20, x19, [sp, #96]             // 16-byte Folded Spill
	mov	x19, x0
	adrp	x0, .L.str.9
	add	x0, x0, :lo12:.L.str.9
	stp	x29, x30, [sp, #16]             // 16-byte Folded Spill
	add	x29, sp, #16
	stp	x28, x27, [sp, #32]             // 16-byte Folded Spill
	stp	x26, x25, [sp, #48]             // 16-byte Folded Spill
	stp	x24, x23, [sp, #64]             // 16-byte Folded Spill
	stp	x22, x21, [sp, #80]             // 16-byte Folded Spill
	mov	w21, w1
	bl	printk
	bl	is_dmabuf_reclaim_enable
	tbz	w0, #0, .LBB5_14
// %bb.1:
	mov	w20, wzr
	cbnz	w21, .LBB5_3
.LBB5_2:
	mov	w0, w20
	ldp	x20, x19, [sp, #96]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #80]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #64]             // 16-byte Folded Reload
	ldp	x26, x25, [sp, #48]             // 16-byte Folded Reload
	ldp	x28, x27, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp, #16]             // 16-byte Folded Reload
	add	sp, sp, #112
	retab
.LBB5_3:
	mov	w28, w21
	adrp	x21, .L.str.11
	add	x21, x21, :lo12:.L.str.11
	adrp	x22, .L__func__.gpu_pf_dmabuf_resume_inos
	add	x22, x22, :lo12:.L__func__.gpu_pf_dmabuf_resume_inos
	adrp	x23, .L.str.13
	add	x23, x23, :lo12:.L.str.13
	adrp	x24, .L.str.14
	add	x24, x24, :lo12:.L.str.14
	adrp	x25, .L.str.15
	add	x25, x25, :lo12:.L.str.15
	adrp	x26, .L.str.12
	add	x26, x26, :lo12:.L.str.12
.LBB5_4:                                // =>This Inner Loop Header: Depth=1
	ldr	x0, [x19]
	bl	get_dma_buf_from_ino
	cbnz	x0, .LBB5_6
// %bb.5:                               //   in Loop: Header=BB5_4 Depth=1
	ldr	x2, [x19]
	mov	x0, x21
	mov	x1, x22
	bl	printk
	add	w20, w20, #1
	b	.LBB5_12
.LBB5_6:                                //   in Loop: Header=BB5_4 Depth=1
	sub	x1, x29, #4
	mov	x27, x0
	stur	wzr, [x29, #-4]
	bl	dmabuf_resume
	cbnz	w0, .LBB5_9
// %bb.7:                               //   in Loop: Header=BB5_4 Depth=1
	ldur	w9, [x29, #-4]
	ldr	x8, [x19]
	cbnz	w9, .LBB5_13
// %bb.8:                               //   in Loop: Header=BB5_4 Depth=1
	mov	x0, x23
	mov	x1, x22
	mov	x2, x8
	b	.LBB5_10
.LBB5_9:                                //   in Loop: Header=BB5_4 Depth=1
	ldr	x2, [x19]
	mov	x0, x26
	mov	x1, x22
.LBB5_10:                               //   in Loop: Header=BB5_4 Depth=1
	bl	printk
	add	w20, w20, #1
.LBB5_11:                               //   in Loop: Header=BB5_4 Depth=1
	ldr	x1, [x19]
	mov	x0, x25
	mov	x2, x27
	bl	send_page_fault_event
	mov	x0, x27
	bl	dma_buf_put
.LBB5_12:                               //   in Loop: Header=BB5_4 Depth=1
	add	x19, x19, #8
	subs	x28, x28, #1
	b.ne	.LBB5_4
	b	.LBB5_2
.LBB5_13:                               //   in Loop: Header=BB5_4 Depth=1
	ldr	x2, [x27]
	mov	x0, x24
	mov	x1, x8
	bl	printk
	b	.LBB5_11
.LBB5_14:
	adrp	x0, .L.str.10
	add	x0, x0, :lo12:.L.str.10
	adrp	x1, .L__func__.gpu_pf_dmabuf_resume_inos
	add	x1, x1, :lo12:.L__func__.gpu_pf_dmabuf_resume_inos
	bl	printk
	mov	w20, #-1
	b	.LBB5_2
.Lfunc_end5:
	.size	gpu_pf_dmabuf_resume_inos, .Lfunc_end5-gpu_pf_dmabuf_resume_inos
                                        // -- End function
	.p2align	2                               // -- Begin function send_page_fault_event
	.type	send_page_fault_event,@function
send_page_fault_event:                  // @send_page_fault_event
// %bb.0:
	pacib	x30, sp
	sub	sp, sp, #128
	stp	x24, x23, [sp, #80]             // 16-byte Folded Spill
	mov	x24, x2
	stp	x22, x21, [sp, #96]             // 16-byte Folded Spill
	mov	x23, x1
	stp	x20, x19, [sp, #112]            // 16-byte Folded Spill
	mov	x22, x0
	ldr	x21, [x2, #112]
	adrp	x0, .L.str.52
	add	x0, x0, :lo12:.L.str.52
	ldr	x20, [x2, #216]
	adrp	x1, .L.str.53
	add	x1, x1, :lo12:.L.str.53
	mov	w2, #4
	stp	x29, x30, [sp, #64]             // 16-byte Folded Spill
	add	x29, sp, #64
	str	wzr, [sp, #48]
	stp	xzr, xzr, [sp, #32]
	str	wzr, [sp, #24]
	stp	xzr, xzr, [sp, #8]
	bl	hisysevent_create
	stur	x0, [x29, #-8]
	cbz	x0, .LBB6_6
// %bb.1:
	mov	x19, x0
	ldr	x4, [x24]
	adrp	x3, .L.str.55
	add	x3, x3, :lo12:.L.str.55
	add	x0, sp, #32
	mov	w1, #20
	mov	w2, #19
	bl	snprintf_s
	tbnz	w0, #31, .LBB6_7
.LBB6_2:
	adrp	x3, .L.str.55
	add	x3, x3, :lo12:.L.str.55
	add	x0, sp, #8
	mov	w1, #20
	mov	w2, #19
	mov	x4, x23
	bl	snprintf_s
	tbnz	w0, #31, .LBB6_8
.LBB6_3:
	adrp	x1, .L.str.58
	add	x1, x1, :lo12:.L.str.58
	mov	x0, x19
	mov	x2, x22
	bl	hisysevent_put_string
	adrp	x1, .L.str.59
	add	x1, x1, :lo12:.L.str.59
	add	x2, sp, #8
	mov	x0, x19
	bl	hisysevent_put_string
	adrp	x1, .L.str.60
	add	x1, x1, :lo12:.L.str.60
	mov	x0, x19
	mov	x2, x21
	bl	hisysevent_put_string
	adrp	x1, .L.str.61
	add	x1, x1, :lo12:.L.str.61
	mov	x0, x19
	mov	x2, x20
	bl	hisysevent_put_string
	adrp	x1, .L.str.62
	add	x1, x1, :lo12:.L.str.62
	add	x2, sp, #32
	mov	x0, x19
	bl	hisysevent_put_string
	mov	x0, x19
	bl	hisysevent_write
	cbnz	w0, .LBB6_9
.LBB6_4:
	sub	x0, x29, #8
	bl	hisysevent_destroy
.LBB6_5:
	ldp	x20, x19, [sp, #112]            // 16-byte Folded Reload
	ldp	x22, x21, [sp, #96]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #80]             // 16-byte Folded Reload
	ldp	x29, x30, [sp, #64]             // 16-byte Folded Reload
	add	sp, sp, #128
	retab
.LBB6_6:
	adrp	x0, .L.str.54
	add	x0, x0, :lo12:.L.str.54
	bl	printk
	b	.LBB6_5
.LBB6_7:
	adrp	x0, .L.str.56
	add	x0, x0, :lo12:.L.str.56
	adrp	x1, .L__func__.send_page_fault_event
	add	x1, x1, :lo12:.L__func__.send_page_fault_event
	bl	printk
	add	x0, sp, #32
	mov	w1, #20
	mov	w2, wzr
	mov	w3, #20
	bl	memset_s
	b	.LBB6_2
.LBB6_8:
	adrp	x0, .L.str.57
	add	x0, x0, :lo12:.L.str.57
	adrp	x1, .L__func__.send_page_fault_event
	add	x1, x1, :lo12:.L__func__.send_page_fault_event
	bl	printk
	add	x0, sp, #8
	mov	w1, #20
	mov	w2, wzr
	mov	w3, #20
	bl	memset_s
	b	.LBB6_3
.LBB6_9:
	adrp	x0, .L.str.63
	add	x0, x0, :lo12:.L.str.63
	bl	printk
	b	.LBB6_4
.Lfunc_end6:
	.size	send_page_fault_event, .Lfunc_end6-send_page_fault_event
                                        // -- End function
	.globl	cpu_pf_dmabuf_resume_ino        // -- Begin function cpu_pf_dmabuf_resume_ino
	.p2align	2
	.type	cpu_pf_dmabuf_resume_ino,@function
cpu_pf_dmabuf_resume_ino:               // @cpu_pf_dmabuf_resume_ino
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-48]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #32]             // 16-byte Folded Spill
	mov	x29, sp
	mov	x19, x0
	adrp	x0, .L.str.16
	add	x0, x0, :lo12:.L.str.16
	str	x21, [sp, #16]                  // 8-byte Folded Spill
	str	wzr, [x29, #28]
	bl	printk
	bl	is_dmabuf_reclaim_enable
	tbz	w0, #0, .LBB7_3
// %bb.1:
	mov	x0, x19
	bl	get_dma_buf_from_ino
	cbnz	x0, .LBB7_6
// %bb.2:
	adrp	x0, .L.str.11
	add	x0, x0, :lo12:.L.str.11
	adrp	x1, .L__func__.cpu_pf_dmabuf_resume_ino
	add	x1, x1, :lo12:.L__func__.cpu_pf_dmabuf_resume_ino
	mov	x2, x19
	bl	printk
	b	.LBB7_4
.LBB7_3:
	adrp	x0, .L.str.10
	add	x0, x0, :lo12:.L.str.10
	adrp	x1, .L__func__.cpu_pf_dmabuf_resume_ino
	add	x1, x1, :lo12:.L__func__.cpu_pf_dmabuf_resume_ino
	bl	printk
.LBB7_4:
	mov	w20, #-1
.LBB7_5:
	mov	w0, w20
	ldr	x21, [sp, #16]                  // 8-byte Folded Reload
	ldp	x20, x19, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #48             // 16-byte Folded Reload
	retab
.LBB7_6:
	add	x1, x29, #28
	mov	x21, x0
	bl	dmabuf_resume
	cbnz	w0, .LBB7_9
// %bb.7:
	ldr	w8, [x29, #28]
	cbnz	w8, .LBB7_12
// %bb.8:
	mov	w20, w0
	adrp	x0, .L.str.18
	add	x0, x0, :lo12:.L.str.18
	b	.LBB7_10
.LBB7_9:
	mov	w20, w0
	adrp	x0, .L.str.17
	add	x0, x0, :lo12:.L.str.17
.LBB7_10:
	adrp	x1, .L__func__.cpu_pf_dmabuf_resume_ino
	add	x1, x1, :lo12:.L__func__.cpu_pf_dmabuf_resume_ino
	mov	x2, x19
.LBB7_11:
	bl	printk
	adrp	x0, .L.str.20
	add	x0, x0, :lo12:.L.str.20
	mov	x1, x19
	mov	x2, x21
	bl	send_page_fault_event
	mov	x0, x21
	bl	dma_buf_put
	b	.LBB7_5
.LBB7_12:
	mov	w20, w0
	ldr	x2, [x21]
	adrp	x0, .L.str.19
	add	x0, x0, :lo12:.L.str.19
	mov	x1, x19
	b	.LBB7_11
.Lfunc_end7:
	.size	cpu_pf_dmabuf_resume_ino, .Lfunc_end7-cpu_pf_dmabuf_resume_ino
                                        // -- End function
	.globl	mm_dmabuf_free_ext              // -- Begin function mm_dmabuf_free_ext
	.p2align	2
	.type	mm_dmabuf_free_ext,@function
mm_dmabuf_free_ext:                     // @mm_dmabuf_free_ext
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	mov	x19, x0
	bl	is_dmabuf_reclaim_enable
	tbz	w0, #0, .LBB8_4
// %bb.1:
	cbz	x19, .LBB8_13
// %bb.2:
	ldr	x8, [x19, #152]
	cbz	x8, .LBB8_13
// %bb.3:
	mov	x0, x19
	bl	is_dma_heap_dmabuf
	tbnz	w0, #0, .LBB8_6
.LBB8_4:
	mov	w19, wzr
.LBB8_5:
	mov	w0, w19
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.LBB8_6:
	ldr	x0, [x19, #152]
	bl	buffer_lock_get
	cbz	x0, .LBB8_15
// %bb.7:
	mov	x20, x0
	bl	mutex_lock
	ldr	x0, [x19, #152]
	bl	buffer_reclaim_status_get
	tbz	w0, #0, .LBB8_12
// %bb.8:
	mov	x0, x19
	bl	get_magic_from_dmabuf
	bl	get_diff_checksum_info
	cbz	x0, .LBB8_10
// %bb.9:
	bl	remove_diff_checksum
.LBB8_10:
	mov	x0, x19
	bl	dmabuf_page_swap_free_extid
	mov	w19, w0
	cbnz	w0, .LBB8_16
.LBB8_11:
	mov	x0, x20
	bl	mutex_unlock
	b	.LBB8_5
.LBB8_12:
	mov	x0, x20
	bl	mutex_unlock
	b	.LBB8_4
.LBB8_13:
	adrp	x0, .L.str.21
	add	x0, x0, :lo12:.L.str.21
.LBB8_14:
	adrp	x1, .L__func__.mm_dmabuf_free_ext
	add	x1, x1, :lo12:.L__func__.mm_dmabuf_free_ext
	bl	printk
	mov	w19, #-14
	b	.LBB8_5
.LBB8_15:
	adrp	x0, .L.str.22
	add	x0, x0, :lo12:.L.str.22
	b	.LBB8_14
.LBB8_16:
	adrp	x0, .L.str.23
	add	x0, x0, :lo12:.L.str.23
	adrp	x1, .L__func__.mm_dmabuf_free_ext
	add	x1, x1, :lo12:.L__func__.mm_dmabuf_free_ext
	mov	w2, w19
	bl	printk
	b	.LBB8_11
.Lfunc_end8:
	.size	mm_dmabuf_free_ext, .Lfunc_end8-mm_dmabuf_free_ext
                                        // -- End function
	.globl	mm_dmabuf_reclaim_fd            // -- Begin function mm_dmabuf_reclaim_fd
	.p2align	2
	.type	mm_dmabuf_reclaim_fd,@function
mm_dmabuf_reclaim_fd:                   // @mm_dmabuf_reclaim_fd
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-48]!           // 16-byte Folded Spill
	str	x21, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	stp	x20, x19, [sp, #32]             // 16-byte Folded Spill
	mov	w21, w1
	mov	w19, w0
	bl	liblinux_ext_pidfd_fget
	cbz	x0, .LBB9_5
// %bb.1:
	mov	x20, x0
	bl	is_dma_buf_file
	cbz	w0, .LBB9_6
// %bb.2:
	mov	x0, x20
	bl	file_to_dma_buf
	cbz	x0, .LBB9_8
// %bb.3:
	bl	dmabuf_reclaim
	mov	w19, w0
	mov	x0, x20
	bl	fput
.LBB9_4:
	mov	w0, w19
	ldr	x21, [sp, #16]                  // 8-byte Folded Reload
	ldp	x20, x19, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #48             // 16-byte Folded Reload
	retab
.LBB9_5:
	adrp	x0, .L.str.24
	add	x0, x0, :lo12:.L.str.24
	b	.LBB9_7
.LBB9_6:
	adrp	x0, .L.str.25
	add	x0, x0, :lo12:.L.str.25
.LBB9_7:
	adrp	x1, .L__func__.mm_dmabuf_reclaim_fd
	add	x1, x1, :lo12:.L__func__.mm_dmabuf_reclaim_fd
	mov	w2, w19
	mov	w3, w21
	bl	printk
	mov	w19, #-14
	b	.LBB9_4
.LBB9_8:
	adrp	x0, .L.str.26
	add	x0, x0, :lo12:.L.str.26
	adrp	x1, .L__func__.mm_dmabuf_reclaim_fd
	add	x1, x1, :lo12:.L__func__.mm_dmabuf_reclaim_fd
	mov	w2, w19
	bl	printk
	mov	x0, x20
	bl	fput
	mov	w19, #-14
	b	.LBB9_4
.Lfunc_end9:
	.size	mm_dmabuf_reclaim_fd, .Lfunc_end9-mm_dmabuf_reclaim_fd
                                        // -- End function
	.globl	mm_dmabuf_resume_fd             // -- Begin function mm_dmabuf_resume_fd
	.p2align	2
	.type	mm_dmabuf_resume_fd,@function
mm_dmabuf_resume_fd:                    // @mm_dmabuf_resume_fd
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-48]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #32]             // 16-byte Folded Spill
	mov	w20, w1
	mov	w19, w0
	adrp	x0, .L.str.27
	add	x0, x0, :lo12:.L.str.27
	adrp	x1, .L__func__.mm_dmabuf_resume_fd
	add	x1, x1, :lo12:.L__func__.mm_dmabuf_resume_fd
	mov	w2, w19
	mov	w3, w20
	str	x21, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	bl	dmabuf_systrace_begin
	mov	w0, w19
	mov	w1, w20
	bl	liblinux_ext_pidfd_fget
	cbz	x0, .LBB10_6
// %bb.1:
	mov	x21, x0
	bl	is_dma_buf_file
	cbz	w0, .LBB10_7
// %bb.2:
	mov	x0, x21
	bl	file_to_dma_buf
	cbz	x0, .LBB10_8
// %bb.3:
	mov	x1, xzr
	bl	dmabuf_resume
	mov	w19, w0
	mov	x0, x21
	bl	fput
.LBB10_4:
	bl	dmabuf_systrace_end
.LBB10_5:
	mov	w0, w19
	ldr	x21, [sp, #16]                  // 8-byte Folded Reload
	ldp	x20, x19, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #48             // 16-byte Folded Reload
	retab
.LBB10_6:
	adrp	x0, .L.str.24
	add	x0, x0, :lo12:.L.str.24
	adrp	x1, .L__func__.mm_dmabuf_resume_fd
	add	x1, x1, :lo12:.L__func__.mm_dmabuf_resume_fd
	mov	w2, w19
	mov	w3, w20
	bl	printk
	mov	w19, #-14
	b	.LBB10_4
.LBB10_7:
	adrp	x0, .L.str.25
	add	x0, x0, :lo12:.L.str.25
	adrp	x1, .L__func__.mm_dmabuf_resume_fd
	add	x1, x1, :lo12:.L__func__.mm_dmabuf_resume_fd
	mov	w2, w19
	mov	w3, w20
	bl	printk
	mov	w19, #-14
	b	.LBB10_5
.LBB10_8:
	adrp	x0, .L.str.26
	add	x0, x0, :lo12:.L.str.26
	adrp	x1, .L__func__.mm_dmabuf_resume_fd
	add	x1, x1, :lo12:.L__func__.mm_dmabuf_resume_fd
	mov	w2, w19
	bl	printk
	mov	x0, x21
	bl	fput
	mov	w19, #-14
	b	.LBB10_4
.Lfunc_end10:
	.size	mm_dmabuf_resume_fd, .Lfunc_end10-mm_dmabuf_resume_fd
                                        // -- End function
	.p2align	2                               // -- Begin function do_batch_resume_sync
	.type	do_batch_resume_sync,@function
do_batch_resume_sync:                   // @do_batch_resume_sync
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-96]!           // 16-byte Folded Spill
	stp	x28, x27, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x26, x25, [sp, #32]             // 16-byte Folded Spill
	stp	x24, x23, [sp, #48]             // 16-byte Folded Spill
	stp	x22, x21, [sp, #64]             // 16-byte Folded Spill
	stp	x20, x19, [sp, #80]             // 16-byte Folded Spill
	cbz	x0, .LBB11_32
// %bb.1:
	mov	x19, x0
	ldr	w2, [x0]
	ldr	x3, [x0, #16]
	adrp	x0, .L.str.39
	add	x0, x0, :lo12:.L.str.39
	adrp	x1, .L__func__.do_batch_resume_sync
	add	x1, x1, :lo12:.L__func__.do_batch_resume_sync
	bl	dmabuf_systrace_begin
	bl	get_mem_swap_debug_enable
	tbnz	w0, #0, .LBB11_33
.LBB11_2:
	ldr	w1, [x19]
	adrp	x0, .L.str.43
	add	x0, x0, :lo12:.L.str.43
	ldr	x2, [x19, #16]
	bl	dmabuf_systrace_begin
	ldrsw	x8, [x19, #8]
	cbz	w8, .LBB11_34
// %bb.3:
	lsl	x0, x8, #2
	bl	vzalloc
	cbz	x0, .LBB11_42
// %bb.4:
	ldrsw	x8, [x19, #8]
	mov	x20, x0
	lsl	x0, x8, #3
	bl	vzalloc
	cbz	x0, .LBB11_43
// %bb.5:
	ldr	w11, [x19, #4]
	mov	x1, x0
	cmp	w11, #1
	b.lt	.LBB11_12
// %bb.6:
	mov	x8, xzr
	mov	w9, wzr
	mov	w10, #40
	b	.LBB11_8
.LBB11_7:                               //   in Loop: Header=BB11_8 Depth=1
	add	x8, x8, #1
	cmp	x8, w11, sxtw
	b.ge	.LBB11_12
.LBB11_8:                               // =>This Loop Header: Depth=1
                                        //     Child Loop BB11_10 Depth 2
	ldr	x12, [x19, #32]
	nop
	madd	x13, x8, x10, x12
	ldr	w12, [x13, #16]
	cmp	w12, #1
	b.lt	.LBB11_7
// %bb.9:                               //   in Loop: Header=BB11_8 Depth=1
	ldp	x11, x13, [x13, #24]
.LBB11_10:                              //   Parent Loop BB11_8 Depth=1
                                        // =>  This Inner Loop Header: Depth=2
	ldr	w14, [x11], #4
	subs	x12, x12, #1
	str	w14, [x20, w9, sxtw #2]
	ldr	x14, [x13], #8
	str	x14, [x1, w9, sxtw #3]
	add	w9, w9, #1
	b.ne	.LBB11_10
// %bb.11:                              //   in Loop: Header=BB11_8 Depth=1
	ldr	w11, [x19, #4]
	b	.LBB11_7
.LBB11_12:
	ldr	w3, [x19, #8]
	mov	w0, #1
	mov	x2, x20
	mov	w4, #1
	stp	x20, x1, [x19, #40]
	bl	liblinux_pal_mem_swap_in_range
	mov	w20, w0
	cbnz	w0, .LBB11_44
.LBB11_13:
	ldr	w8, [x19, #4]
	cmp	w8, #1
	b.lt	.LBB11_16
// %bb.14:
	mov	x21, xzr
	mov	w22, #32
.LBB11_15:                              // =>This Inner Loop Header: Depth=1
	ldr	x8, [x19, #32]
	ldr	x0, [x8, x22]
	bl	vfree
	ldrsw	x8, [x19, #4]
	add	x21, x21, #1
	add	x22, x22, #40
	cmp	x21, x8
	b.lt	.LBB11_15
.LBB11_16:
	str	w20, [x19, #24]
	bl	dmabuf_systrace_end
	ldr	w1, [x19]
	tbnz	w20, #31, .LBB11_35
// %bb.17:
	ldr	w2, [x19, #4]
	adrp	x0, .L.str.49
	add	x0, x0, :lo12:.L.str.49
	bl	dmabuf_systrace_begin
	ldr	w8, [x19, #4]
	cmp	w8, #0
	b.le	.LBB11_31
// %bb.18:
	mov	x27, xzr
	mov	x28, xzr
	mov	w20, wzr
	mov	w23, #1
	adrp	x21, .L.str.37
	add	x21, x21, :lo12:.L.str.37
	adrp	x22, .L__func__.do_batch_resume_free
	add	x22, x22, :lo12:.L__func__.do_batch_resume_free
	b	.LBB11_21
.LBB11_19:                              //   in Loop: Header=BB11_21 Depth=1
	mov	x0, x21
	mov	x1, x22
	mov	x2, x25
	bl	printk
.LBB11_20:                              //   in Loop: Header=BB11_21 Depth=1
	ldrsw	x8, [x19, #4]
	add	x28, x28, #1
	add	x27, x27, #40
	cmp	x28, x8
	b.ge	.LBB11_27
.LBB11_21:                              // =>This Inner Loop Header: Depth=1
	ldr	x8, [x19, #32]
	add	x8, x8, x27
	ldp	x25, x24, [x8]
	cbz	x24, .LBB11_19
// %bb.22:                              //   in Loop: Header=BB11_21 Depth=1
	ldr	w2, [x19, #24]
	mov	x0, x24
	mov	x1, x25
	bl	dmabuf_resume_post_io
	tbnz	w0, #31, .LBB11_26
// %bb.23:                              //   in Loop: Header=BB11_21 Depth=1
	bl	get_dmabuf_diff_write_enable
	tbz	w0, #0, .LBB11_20
.LBB11_24:                              //   in Loop: Header=BB11_21 Depth=1
	mov	x0, x24
	bl	get_magic_from_dmabuf
	bl	get_diff_checksum_info
	cbz	x0, .LBB11_20
// %bb.25:                              //   in Loop: Header=BB11_21 Depth=1
	str	w23, [x0, #16]
	b	.LBB11_20
.LBB11_26:                              //   in Loop: Header=BB11_21 Depth=1
	mov	w26, w0
	adrp	x0, .L.str.50
	add	x0, x0, :lo12:.L.str.50
	mov	x1, x22
	mov	x2, x25
	bl	printk
	mov	w20, w26
	bl	get_dmabuf_diff_write_enable
	tbz	w0, #0, .LBB11_20
	b	.LBB11_24
.LBB11_27:
	bl	dmabuf_systrace_end
	tbnz	w20, #31, .LBB11_45
.LBB11_28:
	mov	w20, wzr
.LBB11_29:
	bl	dmabuf_systrace_end
.LBB11_30:
	mov	w0, w20
	ldp	x20, x19, [sp, #80]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #64]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #48]             // 16-byte Folded Reload
	ldp	x26, x25, [sp, #32]             // 16-byte Folded Reload
	ldp	x28, x27, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #96             // 16-byte Folded Reload
	retab
.LBB11_31:
	bl	dmabuf_systrace_end
	b	.LBB11_28
.LBB11_32:
	adrp	x0, .L.str.38
	add	x0, x0, :lo12:.L.str.38
	adrp	x1, .L__func__.do_batch_resume_sync
	add	x1, x1, :lo12:.L__func__.do_batch_resume_sync
	bl	printk
	mov	w20, #-22
	b	.LBB11_30
.LBB11_33:
	ldr	w2, [x19, #4]
	adrp	x0, .L.str.40
	add	x0, x0, :lo12:.L.str.40
	ldr	x3, [x19, #16]
	adrp	x1, .L__func__.do_batch_resume_sync
	add	x1, x1, :lo12:.L__func__.do_batch_resume_sync
	bl	printk
	b	.LBB11_2
.LBB11_34:
	adrp	x0, .L.str.44
	add	x0, x0, :lo12:.L.str.44
	adrp	x1, .L__func__.do_batch_resume_io
	add	x1, x1, :lo12:.L__func__.do_batch_resume_io
	bl	printk
	mov	w20, #-22
	b	.LBB11_13
.LBB11_35:
	adrp	x0, .L.str.41
	add	x0, x0, :lo12:.L.str.41
	bl	printk
	ldr	x8, [x19, #32]
	cbz	x8, .LBB11_46
// %bb.36:
	ldr	w8, [x19, #4]
	cmp	w8, #1
	b.lt	.LBB11_29
// %bb.37:
	mov	x24, xzr
	mov	x25, xzr
	adrp	x21, .L.str.37
	add	x21, x21, :lo12:.L.str.37
	adrp	x22, .L__func__.dmabuf_release_reclaimed_locks
	add	x22, x22, :lo12:.L__func__.dmabuf_release_reclaimed_locks
.LBB11_38:                              // =>This Inner Loop Header: Depth=1
	ldr	x8, [x19, #32]
	add	x9, x8, x24
	ldr	x23, [x9, #8]
	cbz	x23, .LBB11_41
// %bb.39:                              //   in Loop: Header=BB11_38 Depth=1
	mov	x0, x23
	bl	dmabuf_release_lock
	mov	x0, x23
	bl	dma_buf_put
.LBB11_40:                              //   in Loop: Header=BB11_38 Depth=1
	ldrsw	x8, [x19, #4]
	add	x25, x25, #1
	add	x24, x24, #40
	cmp	x25, x8
	b.lt	.LBB11_38
	b	.LBB11_29
.LBB11_41:                              //   in Loop: Header=BB11_38 Depth=1
	ldr	x2, [x8, x24]
	mov	x0, x21
	mov	x1, x22
	bl	printk
	b	.LBB11_40
.LBB11_42:
	adrp	x0, .L.str.45
	add	x0, x0, :lo12:.L.str.45
	bl	printk
	mov	w20, #-12
	b	.LBB11_13
.LBB11_43:
	adrp	x0, .L.str.46
	add	x0, x0, :lo12:.L.str.46
	bl	printk
	mov	x0, x20
	bl	vfree
	mov	w20, #-12
	b	.LBB11_13
.LBB11_44:
	adrp	x0, .L.str.47
	add	x0, x0, :lo12:.L.str.47
	bl	printk
	b	.LBB11_13
.LBB11_45:
	ldr	w1, [x19]
	adrp	x0, .L.str.42
	add	x0, x0, :lo12:.L.str.42
	bl	printk
	b	.LBB11_29
.LBB11_46:
	adrp	x0, .L.str.48
	add	x0, x0, :lo12:.L.str.48
	bl	printk
	b	.LBB11_29
.Lfunc_end11:
	.size	do_batch_resume_sync, .Lfunc_end11-do_batch_resume_sync
                                        // -- End function
	.type	.L.str,@object                  // @.str
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str:
	.asciz	"\0013%s: add pid[%d] info failed!\n"
	.size	.L.str, 32

	.type	.L__func__.mm_dmabuf_reclaim_ino,@object // @__func__.mm_dmabuf_reclaim_ino
.L__func__.mm_dmabuf_reclaim_ino:
	.asciz	"mm_dmabuf_reclaim_ino"
	.size	.L__func__.mm_dmabuf_reclaim_ino, 22

	.type	.L.str.1,@object                // @.str.1
.L.str.1:
	.asciz	"\0013%s: dmabuf reclaim len is %lu, which exceeds the maximum value: [%d] \n"
	.size	.L.str.1, 73

	.type	.L.str.2,@object                // @.str.2
.L.str.2:
	.asciz	"\0013%s: dmabuf reclaim fail\n"
	.size	.L.str.2, 27

	.type	.L.str.3,@object                // @.str.3
.L.str.3:
	.asciz	"%s pid[%d]"
	.size	.L.str.3, 11

	.type	.L__func__.mm_dmabuf_resume_pid,@object // @__func__.mm_dmabuf_resume_pid
.L__func__.mm_dmabuf_resume_pid:
	.asciz	"mm_dmabuf_resume_pid"
	.size	.L__func__.mm_dmabuf_resume_pid, 21

	.type	resume_wait_queue,@object       // @resume_wait_queue
	.data
	.p2align	3
resume_wait_queue:
	.zero	4
	.zero	4
	.xword	resume_wait_queue+8
	.xword	resume_wait_queue+8
	.size	resume_wait_queue, 24

	.type	.L.str.4,@object                // @.str.4
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str.4:
	.asciz	"\0013%s: pid[%d] swap in fail!!!\n"
	.size	.L.str.4, 31

	.type	.L.str.5,@object                // @.str.5
.L.str.5:
	.asciz	"\0013%s, dmabuf get by ino[%lu] fail\n"
	.size	.L.str.5, 35

	.type	.L.str.6,@object                // @.str.6
.L.str.6:
	.asciz	"\0016[DMA_SWAP]%s: Proc-In pid[%d] size[%llu] KB, duration[%llu] us\n"
	.size	.L.str.6, 66

	.type	.L.str.7,@object                // @.str.7
.L.str.7:
	.asciz	"%s, pid[%d]"
	.size	.L.str.7, 12

	.type	.L__func__.mm_dmabuf_resume_pid_batch,@object // @__func__.mm_dmabuf_resume_pid_batch
.L__func__.mm_dmabuf_resume_pid_batch:
	.asciz	"mm_dmabuf_resume_pid_batch"
	.size	.L__func__.mm_dmabuf_resume_pid_batch, 27

	.type	.L.str.8,@object                // @.str.8
.L.str.8:
	.asciz	"\0016[DMA_SWAP]%s: pid[%d] start to swap-in\n"
	.size	.L.str.8, 42

	.type	.L.str.9,@object                // @.str.9
.L.str.9:
	.asciz	"\0016gpu page fault trigger\n"
	.size	.L.str.9, 26

	.type	.L.str.10,@object               // @.str.10
.L.str.10:
	.asciz	"\0013%s: dmabuf reclaim not enable\n"
	.size	.L.str.10, 33

	.type	.L__func__.gpu_pf_dmabuf_resume_inos,@object // @__func__.gpu_pf_dmabuf_resume_inos
.L__func__.gpu_pf_dmabuf_resume_inos:
	.asciz	"gpu_pf_dmabuf_resume_inos"
	.size	.L__func__.gpu_pf_dmabuf_resume_inos, 26

	.type	.L.str.11,@object               // @.str.11
.L.str.11:
	.asciz	"\0013%s: get dmabuf by ino[%lu] failed\n"
	.size	.L.str.11, 37

	.type	.L.str.12,@object               // @.str.12
.L.str.12:
	.asciz	"\0013%s: gpu page fault resume ino[%lu] failed\n"
	.size	.L.str.12, 45

	.type	.L.str.13,@object               // @.str.13
.L.str.13:
	.asciz	"\0013%s: gpu page fault resume ino:%lu failed with ret 0\n"
	.size	.L.str.13, 55

	.type	.L.str.14,@object               // @.str.14
.L.str.14:
	.asciz	"\0016this gpu page fault resume ino[%lu] size[%lu]\n"
	.size	.L.str.14, 49

	.type	.L.str.15,@object               // @.str.15
.L.str.15:
	.asciz	"GPU PAGE FAULT"
	.size	.L.str.15, 15

	.type	.L.str.16,@object               // @.str.16
.L.str.16:
	.asciz	"\0016cpu page fault trigger\n"
	.size	.L.str.16, 26

	.type	.L__func__.cpu_pf_dmabuf_resume_ino,@object // @__func__.cpu_pf_dmabuf_resume_ino
.L__func__.cpu_pf_dmabuf_resume_ino:
	.asciz	"cpu_pf_dmabuf_resume_ino"
	.size	.L__func__.cpu_pf_dmabuf_resume_ino, 25

	.type	.L.str.17,@object               // @.str.17
.L.str.17:
	.asciz	"\0013%s: cpu page fault resume ino[%lu] failed\n"
	.size	.L.str.17, 45

	.type	.L.str.18,@object               // @.str.18
.L.str.18:
	.asciz	"\0013%s: cpu page fault resume ino:%lu failed with ret 0\n"
	.size	.L.str.18, 55

	.type	.L.str.19,@object               // @.str.19
.L.str.19:
	.asciz	"\0016this cpu page fault resume ino[%lu] size[%lu]\n"
	.size	.L.str.19, 49

	.type	.L.str.20,@object               // @.str.20
.L.str.20:
	.asciz	"CPU PAGE FAULT"
	.size	.L.str.20, 15

	.type	.L.str.21,@object               // @.str.21
.L.str.21:
	.asciz	"\0013%s: dmabuf or dmabuf->priv is NULL\n"
	.size	.L.str.21, 38

	.type	.L__func__.mm_dmabuf_free_ext,@object // @__func__.mm_dmabuf_free_ext
.L__func__.mm_dmabuf_free_ext:
	.asciz	"mm_dmabuf_free_ext"
	.size	.L__func__.mm_dmabuf_free_ext, 19

	.type	.L.str.22,@object               // @.str.22
.L.str.22:
	.asciz	"\0013%s: get buffer lock fail\n"
	.size	.L.str.22, 28

	.type	.L.str.23,@object               // @.str.23
.L.str.23:
	.asciz	"\0013%s: fail, ret[%d]\n"
	.size	.L.str.23, 21

	.type	.L.str.24,@object               // @.str.24
.L.str.24:
	.asciz	"\0013%s: dmabuf file get by pid[%d] fd[%u] fail\n"
	.size	.L.str.24, 46

	.type	.L__func__.mm_dmabuf_reclaim_fd,@object // @__func__.mm_dmabuf_reclaim_fd
.L__func__.mm_dmabuf_reclaim_fd:
	.asciz	"mm_dmabuf_reclaim_fd"
	.size	.L__func__.mm_dmabuf_reclaim_fd, 21

	.type	.L.str.25,@object               // @.str.25
.L.str.25:
	.asciz	"\0013%s: file get by pid[%d] fd[%u] is not dma file\n"
	.size	.L.str.25, 50

	.type	.L.str.26,@object               // @.str.26
.L.str.26:
	.asciz	"\0013%s: dmabuf get by pid[%d] fail\n"
	.size	.L.str.26, 34

	.type	.L.str.27,@object               // @.str.27
.L.str.27:
	.asciz	"%s pid[%d] fd[%u]"
	.size	.L.str.27, 18

	.type	.L__func__.mm_dmabuf_resume_fd,@object // @__func__.mm_dmabuf_resume_fd
.L__func__.mm_dmabuf_resume_fd:
	.asciz	"mm_dmabuf_resume_fd"
	.size	.L__func__.mm_dmabuf_resume_fd, 20

	.type	.L.str.28,@object               // @.str.28
.L.str.28:
	.asciz	"\0013reclaimed_dmabuf_para malloc failed\n"
	.size	.L.str.28, 39

	.type	.L.str.29,@object               // @.str.29
.L.str.29:
	.asciz	"\0013dmabuf do_batch_resume_sync failed, para_count=%d\n"
	.size	.L.str.29, 53

	.type	.L.str.30,@object               // @.str.30
.L.str.30:
	.asciz	"\0013do_batch_resume_sync failed, para_count=%d\n"
	.size	.L.str.30, 46

	.type	.L.str.31,@object               // @.str.31
.L.str.31:
	.asciz	"\0016[DMA_SWAP]%s, total_buf_num=%d, aggre_buf_num=%d\n"
	.size	.L.str.31, 52

	.type	.L__func__.dmabuf_resume_batch_swap_in,@object // @__func__.dmabuf_resume_batch_swap_in
.L__func__.dmabuf_resume_batch_swap_in:
	.asciz	"dmabuf_resume_batch_swap_in"
	.size	.L__func__.dmabuf_resume_batch_swap_in, 28

	.type	.L.str.32,@object               // @.str.32
.L.str.32:
	.asciz	"\0013alloc_aggregate_dmabuf_para failed, count=%d\n"
	.size	.L.str.32, 48

	.type	.L.str.36,@object               // @.str.36
.L.str.36:
	.asciz	"\0013%s, dmabuf_entries kzalloc failed\n"
	.size	.L.str.36, 37

	.type	.L__func__.alloc_aggregate_dmabuf_para,@object // @__func__.alloc_aggregate_dmabuf_para
.L__func__.alloc_aggregate_dmabuf_para:
	.asciz	"alloc_aggregate_dmabuf_para"
	.size	.L__func__.alloc_aggregate_dmabuf_para, 28

	.type	.L.str.37,@object               // @.str.37
.L.str.37:
	.asciz	"\0013%s, dmabuf get by ino_num[%lu] fail\n"
	.size	.L.str.37, 39

	.type	.L__func__.get_dmabuf_and_parameters,@object // @__func__.get_dmabuf_and_parameters
.L__func__.get_dmabuf_and_parameters:
	.asciz	"get_dmabuf_and_parameters"
	.size	.L__func__.get_dmabuf_and_parameters, 26

	.type	.L.str.38,@object               // @.str.38
.L.str.38:
	.asciz	"\0013%s, para is NULL"
	.size	.L.str.38, 19

	.type	.L__func__.do_batch_resume_sync,@object // @__func__.do_batch_resume_sync
.L__func__.do_batch_resume_sync:
	.asciz	"do_batch_resume_sync"
	.size	.L__func__.do_batch_resume_sync, 21

	.type	.L.str.39,@object               // @.str.39
.L.str.39:
	.asciz	"%s, count=%d, size=%llu"
	.size	.L.str.39, 24

	.type	.L.str.40,@object               // @.str.40
.L.str.40:
	.asciz	"\0016[DMA_SWAP]%s: start batch, buffer_count:%d, size=%llu\n"
	.size	.L.str.40, 57

	.type	.L.str.41,@object               // @.str.41
.L.str.41:
	.asciz	"\0013dmabuf do_batch_resume_io failed, para_count=%d\n"
	.size	.L.str.41, 51

	.type	.L.str.42,@object               // @.str.42
.L.str.42:
	.asciz	"\0013dmabuf do_batch_resume_free failed, para_count=%d\n"
	.size	.L.str.42, 53

	.type	.L.str.43,@object               // @.str.43
.L.str.43:
	.asciz	"do_batch_resume_io, count=%d, size=%llu"
	.size	.L.str.43, 40

	.type	.L.str.44,@object               // @.str.44
.L.str.44:
	.asciz	"\0013%s, dmabuf get extid num value 0\n"
	.size	.L.str.44, 36

	.type	.L__func__.do_batch_resume_io,@object // @__func__.do_batch_resume_io
.L__func__.do_batch_resume_io:
	.asciz	"do_batch_resume_io"
	.size	.L__func__.do_batch_resume_io, 19

	.type	.L.str.45,@object               // @.str.45
.L.str.45:
	.asciz	"\0013extid_table_all malloc failed\n"
	.size	.L.str.45, 33

	.type	.L.str.46,@object               // @.str.46
.L.str.46:
	.asciz	"\0013pa_array_all malloc failed\n"
	.size	.L.str.46, 30

	.type	.L.str.47,@object               // @.str.47
.L.str.47:
	.asciz	"\0013liblinux_pal_mem_swap_in_range, swap in fail\n"
	.size	.L.str.47, 48

	.type	.L.str.48,@object               // @.str.48
.L.str.48:
	.asciz	"\0013invalid reclaimed dmabuf para\n"
	.size	.L.str.48, 33

	.type	.L__func__.dmabuf_release_reclaimed_locks,@object // @__func__.dmabuf_release_reclaimed_locks
.L__func__.dmabuf_release_reclaimed_locks:
	.asciz	"dmabuf_release_reclaimed_locks"
	.size	.L__func__.dmabuf_release_reclaimed_locks, 31

	.type	.L.str.49,@object               // @.str.49
.L.str.49:
	.asciz	"do_batch_resume_free, count=%d, buf_num=%d"
	.size	.L.str.49, 43

	.type	.L__func__.do_batch_resume_free,@object // @__func__.do_batch_resume_free
.L__func__.do_batch_resume_free:
	.asciz	"do_batch_resume_free"
	.size	.L__func__.do_batch_resume_free, 21

	.type	.L.str.50,@object               // @.str.50
.L.str.50:
	.asciz	"\0013%s: dmabuf swap in post fail, ino[%lu]\n"
	.size	.L.str.50, 42

	.type	.L.str.51,@object               // @.str.51
.L.str.51:
	.asciz	"\0013aggregate dmabuf para is null\n"
	.size	.L.str.51, 33

	.type	.L.str.52,@object               // @.str.52
.L.str.52:
	.asciz	"MEMMGR"
	.size	.L.str.52, 7

	.type	.L.str.53,@object               // @.str.53
.L.str.53:
	.asciz	"APPMEMINFO_REPORT"
	.size	.L.str.53, 18

	.type	.L.str.54,@object               // @.str.54
.L.str.54:
	.asciz	"\0013hisysevent create failed\n"
	.size	.L.str.54, 28

	.type	.L.str.55,@object               // @.str.55
.L.str.55:
	.asciz	"%lu"
	.size	.L.str.55, 4

	.type	.L.str.56,@object               // @.str.56
.L.str.56:
	.asciz	"\0013%s: copy dmabuf size to string failed\n"
	.size	.L.str.56, 41

	.type	.L__func__.send_page_fault_event,@object // @__func__.send_page_fault_event
.L__func__.send_page_fault_event:
	.asciz	"send_page_fault_event"
	.size	.L__func__.send_page_fault_event, 22

	.type	.L.str.57,@object               // @.str.57
.L.str.57:
	.asciz	"\0013%s: copy dmabuf ino to string failed\n"
	.size	.L.str.57, 40

	.type	.L.str.58,@object               // @.str.58
.L.str.58:
	.asciz	"APPNAME"
	.size	.L.str.58, 8

	.type	.L.str.59,@object               // @.str.59
.L.str.59:
	.asciz	"APP1"
	.size	.L.str.59, 5

	.type	.L.str.60,@object               // @.str.60
.L.str.60:
	.asciz	"APP2"
	.size	.L.str.60, 5

	.type	.L.str.61,@object               // @.str.61
.L.str.61:
	.asciz	"APP3"
	.size	.L.str.61, 5

	.type	.L.str.62,@object               // @.str.62
.L.str.62:
	.asciz	"APP4"
	.size	.L.str.62, 5

	.type	.L.str.63,@object               // @.str.63
.L.str.63:
	.asciz	"\0013send hisysevent fail\n"
	.size	.L.str.63, 24

	.ident	"OHOS (BiSheng Mobile STD 203.2.0.B048) clang version 15.0.4 (llvm-project 911c6ef03e04)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym resume_wait_queue

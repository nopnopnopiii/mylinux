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
	.file	"dfa_error.c"
	.globl	dfa_eh_timed_out                // -- Begin function dfa_eh_timed_out
	.p2align	2
	.type	dfa_eh_timed_out,@function
dfa_eh_timed_out:                       // @dfa_eh_timed_out
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-80]!           // 16-byte Folded Spill
	ldr	x9, [x0, #56]
	stp	x24, x23, [sp, #32]             // 16-byte Folded Spill
	mov	w8, #9408
	stp	x22, x21, [sp, #48]             // 16-byte Folded Spill
	stp	x20, x19, [sp, #64]             // 16-byte Folded Spill
	mov	x20, x0
	ldr	x23, [x9]
	mov	x2, xzr
	str	x25, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	add	x21, x23, x8
	ldrsw	x1, [x23, #2584]
	mov	x0, x21
	add	x19, x23, #2320
	bl	find_next_bit
	ldr	w8, [x23, #2584]
	mov	x22, x0
	cmp	w8, w22
	b.le	.LBB0_4
// %bb.1:
	mov	w24, #216
	mov	x25, #4294967296
.LBB0_2:                                // =>This Inner Loop Header: Depth=1
	ldr	x9, [x23, #2544]
	nop
	smaddl	x9, w22, w24, x9
	ldr	x9, [x9, #72]
	cmp	x9, x20
	b.eq	.LBB0_6
// %bb.3:                               //   in Loop: Header=BB0_2 Depth=1
	lsl	x9, x22, #32
	sxtw	x1, w8
	add	x9, x9, x25
	mov	x0, x21
	asr	x2, x9, #32
	bl	find_next_bit
	ldr	w8, [x23, #2584]
	mov	x22, x0
	cmp	w8, w22
	b.gt	.LBB0_2
.LBB0_4:
	mov	x0, x19
	bl	dfa_dump_lrbp_status
	ldr	x8, [x20, #224]
	adrp	x1, .L.str.1
	add	x1, x1, :lo12:.L.str.1
	ldr	x9, [x20, #272]
	ldr	x0, [x23, #2416]
	ldrb	w2, [x8]
	ldr	w3, [x9, #32]
	bl	_dev_err
	mov	w0, #1
.LBB0_5:
	ldp	x20, x19, [sp, #64]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #48]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #32]             // 16-byte Folded Reload
	ldr	x25, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #80             // 16-byte Folded Reload
	retab
.LBB0_6:
	ldr	x8, [x20, #272]
	ldr	x20, [x23, #2416]
	ldr	w21, [x8, #32]
	bl	ktime_get
	mov	x4, x0
	adrp	x1, .L.str
	add	x1, x1, :lo12:.L.str
	mov	x0, x20
	mov	w2, w22
	mov	w3, w21
	bl	_dev_err
	mov	x0, x19
	bl	dfa_dump_lrbp_status
	mov	w2, #18271
	mov	x0, x19
	mov	w1, w22
	movk	w2, #14160, lsl #16
	bl	dsm_ufs_update_upiu_info
	mov	x0, x19
	bl	schedule_ufs_dsm_work
	mov	w0, wzr
	b	.LBB0_5
.Lfunc_end0:
	.size	dfa_eh_timed_out, .Lfunc_end0-dfa_eh_timed_out
                                        // -- End function
	.globl	dfa_try_to_abort_task           // -- Begin function dfa_try_to_abort_task
	.p2align	2
	.type	dfa_try_to_abort_task,@function
dfa_try_to_abort_task:                  // @dfa_try_to_abort_task
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-96]!           // 16-byte Folded Spill
	add	w8, w1, #63
	cmp	w1, #0
	ldr	x9, [x0, #224]
	mov	w10, #216
	csel	w8, w8, w1, lt
	stp	x20, x19, [sp, #80]             // 16-byte Folded Spill
	mov	w19, w1
	asr	w8, w8, #6
	smaddl	x9, w1, w10, x9
	mov	w12, #7088
	mov	w10, #1
	add	x8, x0, w8, sxtw #3
	stp	x26, x25, [sp, #32]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x24, x23, [sp, #48]             // 16-byte Folded Spill
	mov	x20, x0
	stp	x22, x21, [sp, #64]             // 16-byte Folded Spill
	mov	w11, #15
	add	x24, x8, x12
	add	x23, x9, #108
	lsl	x25, x10, x19
	mov	w26, #-10
	adrp	x21, .L.str.3
	add	x21, x21, :lo12:.L.str.3
	str	x27, [sp, #16]                  // 8-byte Folded Spill
	strb	w11, [x29, #28]
.LBB1_1:                                // =>This Inner Loop Header: Depth=1
	ldrb	w1, [x23]
	add	x4, x29, #28
	mov	x0, x20
	mov	w2, w19
	mov	w3, #128
	bl	dfa_exec_tm_cmd
	mov	w22, w0
	ldrb	w27, [x29, #28]
	cbnz	w0, .LBB1_3
// %bb.2:                               //   in Loop: Header=BB1_1 Depth=1
	cmp	w27, #8
	b.eq	.LBB1_8
.LBB1_3:                                //   in Loop: Header=BB1_1 Depth=1
	orr	w8, w22, w27
	ldr	x0, [x20, #96]
	cbnz	w8, .LBB1_11
// %bb.4:                               //   in Loop: Header=BB1_1 Depth=1
	mov	x1, x21
	mov	w2, w19
	bl	_dev_err
	ldr	x8, [x24]
	tst	x8, x25
	b.eq	.LBB1_12
// %bb.5:                               //   in Loop: Header=BB1_1 Depth=1
	mov	w0, #100
	mov	w1, #200
	bl	usleep_range
	adds	w26, w26, #1
	b.lo	.LBB1_1
// %bb.6:
	mov	w0, #-16
.LBB1_7:
	ldp	x20, x19, [sp, #80]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #64]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #48]             // 16-byte Folded Reload
	ldp	x26, x25, [sp, #32]             // 16-byte Folded Reload
	ldr	x27, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #96             // 16-byte Folded Reload
	retab
.LBB1_8:
	ldr	x0, [x20, #96]
	adrp	x1, .L.str.2
	add	x1, x1, :lo12:.L.str.2
	mov	w2, w19
	bl	_dev_err
	ldrb	w1, [x23]
	add	x4, x29, #28
	mov	x0, x20
	mov	w2, w19
	mov	w3, #1
	bl	dfa_exec_tm_cmd
	cbnz	w0, .LBB1_7
// %bb.9:
	ldrb	w21, [x29, #28]
	cbz	w21, .LBB1_7
// %bb.10:
	ldr	x0, [x20, #96]
	adrp	x1, .L.str.6
	add	x1, x1, :lo12:.L.str.6
	mov	w2, w19
	mov	w3, w21
	bl	_dev_err
	mov	w0, w21
	b	.LBB1_7
.LBB1_11:
	adrp	x1, .L.str.5
	add	x1, x1, :lo12:.L.str.5
	mov	w2, w19
	mov	w3, w22
	bl	_dev_err
	cmp	w22, #0
	csel	w0, w27, w22, eq
	b	.LBB1_7
.LBB1_12:
	ldr	x0, [x20, #96]
	adrp	x1, .L.str.4
	add	x1, x1, :lo12:.L.str.4
	mov	w2, w19
	mov	w3, wzr
	bl	_dev_err
	mov	w0, wzr
	b	.LBB1_7
.Lfunc_end1:
	.size	dfa_try_to_abort_task, .Lfunc_end1-dfa_try_to_abort_task
                                        // -- End function
	.p2align	2                               // -- Begin function dfa_exec_tm_cmd
	.type	dfa_exec_tm_cmd,@function
dfa_exec_tm_cmd:                        // @dfa_exec_tm_cmd
// %bb.0:
	pacib	x30, sp
	sub	sp, sp, #176
	stp	x24, x23, [sp, #128]            // 16-byte Folded Spill
	mov	w23, w1
	stp	x22, x21, [sp, #144]            // 16-byte Folded Spill
	mov	w22, w2
	and	w24, w3, #0xff
	stp	x29, x30, [sp, #80]             // 16-byte Folded Spill
	stp	x20, x19, [sp, #160]            // 16-byte Folded Spill
	add	x29, sp, #80
	mov	x21, x4
	mov	x19, x0
	ldr	x0, [x0, #96]
	adrp	x1, .L.str.38
	add	x1, x1, :lo12:.L.str.38
	mov	w2, w23
	mov	w3, w22
	mov	w4, w24
	str	x27, [sp, #96]                  // 8-byte Folded Spill
	stp	x26, x25, [sp, #112]            // 16-byte Folded Spill
	str	wzr, [x29, #28]
	stp	xzr, xzr, [x29, #-16]
	stp	xzr, xzr, [x29, #-32]
	bl	_dev_err
	add	x20, x19, #3888
	mov	x0, x20
	bl	mutex_lock
	add	x1, x29, #28
	mov	x0, x19
	bl	dfa_get_dev_cmd_tag
	tbz	w0, #0, .LBB2_9
.LBB2_1:
	sub	x8, x29, #32
	adrp	x1, .L.str.43
	add	x1, x1, :lo12:.L.str.43
	add	x0, x8, #8
	adrp	x2, __init_completion.__key
	add	x2, x2, :lo12:__init_completion.__key
	stur	wzr, [x29, #-32]
	bl	__init_swait_queue_head
	ldr	x8, [x19, #224]
	mov	w10, #216
	ldrsw	x9, [x29, #28]
	nop
	madd	x25, x9, x10, x8
	mov	x27, x25
	ldr	x8, [x27, #72]!
	cbnz	x8, .LBB2_16
.LBB2_2:
	mov	w8, #7416
	add	x0, x19, x8
	bl	__raw_spin_lock_irqsave
	ldr	w1, [x29, #28]
	adrp	x2, .L__func__.dfa_exec_tm_cmd
	add	x2, x2, :lo12:.L__func__.dfa_exec_tm_cmd
	mov	x0, x19
	bl	dfa_lrbp_configure
	cbnz	w0, .LBB2_6
// %bb.3:
	ldr	w8, [x29, #28]
	mov	w9, #256
	mov	x0, x19
	mov	x1, x25
	strb	wzr, [sp, #8]
	stp	xzr, xzr, [x27]
	str	xzr, [x27, #16]
	str	w8, [x25, #104]
	strb	wzr, [x25, #177]
	strh	w9, [x25, #108]
	bl	ufshcd_update_dev_cmd_lun
	mov	w8, #1
	add	x1, sp, #8
	mov	x0, x25
	mov	w2, #3
	str	w8, [x25, #100]
	bl	ufshcd_prepare_req_desc_hdr
	ldr	x26, [x25, #16]
	mov	w1, #32
	mov	w2, wzr
	mov	w3, #32
	mov	x0, x26
	bl	memset_s
	lsl	w8, w23, #8
	lsl	w9, w24, #8
	orr	w8, w8, #0x4000000
	rev	w10, w23
	rev	w8, w8
	rev	w11, w22
	mov	w1, #52
	mov	w2, wzr
	mov	w3, #52
	stp	w8, w9, [x26]
	stp	w10, w11, [x26, #12]
	ldr	x0, [x25, #24]
	bl	memset_s
	sub	x8, x29, #32
	mov	x0, x19
	str	x8, [x19, #3920]
	//APP
	dsb	st
	//NO_APP
	ldr	w1, [x29, #28]
	bl	dfa_send_command
	mov	x0, x19
	bl	dfa_irq_sche_unlock
	ldr	x0, [x19, #3920]
	mov	w1, #10
	bl	wait_for_completion_timeout
	mov	x22, x0
	ldr	w1, [x29, #28]
	mov	x0, x19
	mov	x2, x25
	bl	dfa_reset_dev_cmd_complete
	cbz	x22, .LBB2_17
// %bb.4:
	ldrb	w26, [x25, #195]
	cbnz	w26, .LBB2_15
// %bb.5:
	ldr	x8, [x25, #24]
	ldrb	w8, [x8, #15]
	strb	w8, [x21]
	b	.LBB2_7
.LBB2_6:
	mov	w26, w0
	mov	x0, x19
	bl	dfa_irq_sche_unlock
.LBB2_7:
	add	x0, x19, #3928
	mov	w1, #3
	mov	w2, #1
	mov	x3, xzr
	bl	__wake_up
	mov	x0, x20
	bl	mutex_unlock
	mov	x0, x19
	bl	dfa_put_dev_cmd_tag
	cmn	w26, #110
	b.eq	.LBB2_12
.LBB2_8:
	mov	w0, w26
	ldr	x27, [sp, #96]                  // 8-byte Folded Reload
	ldp	x20, x19, [sp, #160]            // 16-byte Folded Reload
	ldp	x22, x21, [sp, #144]            // 16-byte Folded Reload
	ldp	x24, x23, [sp, #128]            // 16-byte Folded Reload
	ldp	x26, x25, [sp, #112]            // 16-byte Folded Reload
	ldp	x29, x30, [sp, #80]             // 16-byte Folded Reload
	add	sp, sp, #176
	retab
.LBB2_9:
	add	x0, sp, #8
	mov	w1, wzr
	stp	xzr, xzr, [sp, #32]
	stp	xzr, xzr, [sp, #16]
	str	xzr, [sp, #8]
	bl	init_wait_entry
	add	x25, x19, #3928
.LBB2_10:                               // =>This Inner Loop Header: Depth=1
	add	x1, sp, #8
	mov	x0, x25
	mov	w2, #2
	bl	prepare_to_wait_event
	add	x1, x29, #28
	mov	x0, x19
	bl	dfa_get_dev_cmd_tag
	tbnz	w0, #0, .LBB2_14
// %bb.11:                              //   in Loop: Header=BB2_10 Depth=1
	bl	schedule
	b	.LBB2_10
.LBB2_12:
	mov	w8, #7176
	mov	w9, #7232
	add	x0, x19, x8
	add	x1, x19, x9
	bl	kthread_queue_work
	tbnz	w0, #0, .LBB2_8
// %bb.13:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.42
	add	x1, x1, :lo12:.L.str.42
	bl	_dev_err
	b	.LBB2_8
.LBB2_14:
	add	x1, sp, #8
	mov	x0, x25
	bl	finish_wait
	b	.LBB2_1
.LBB2_15:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.40
	add	x1, x1, :lo12:.L.str.40
	adrp	x2, .L__func__.dfa_exec_tm_cmd
	add	x2, x2, :lo12:.L__func__.dfa_exec_tm_cmd
	mov	w3, w26
	bl	_dev_err
	b	.LBB2_7
.LBB2_16:
	adrp	x0, .L.str.39
	add	x0, x0, :lo12:.L.str.39
	mov	w1, #157
	mov	w2, #9
	mov	x3, xzr
	bl	warn_slowpath_fmt
	b	.LBB2_2
.LBB2_17:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.41
	add	x1, x1, :lo12:.L.str.41
	adrp	x2, .L__func__.dfa_exec_tm_cmd
	add	x2, x2, :lo12:.L__func__.dfa_exec_tm_cmd
	bl	_dev_err
	mov	x0, x19
	bl	dfa_dump_lrbp_status
	ldr	x8, [x19, #376]
	mov	w26, #-110
	add	x8, x8, #1
	str	x8, [x19, #376]
	b	.LBB2_7
.Lfunc_end2:
	.size	dfa_exec_tm_cmd, .Lfunc_end2-dfa_exec_tm_cmd
                                        // -- End function
	.globl	dfa_print_host_state            // -- Begin function dfa_print_host_state
	.p2align	2
	.type	dfa_print_host_state,@function
dfa_print_host_state:                   // @dfa_print_host_state
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-48]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #32]             // 16-byte Folded Spill
	mov	x19, x0
	mov	w8, #4120
	stp	x22, x21, [sp, #16]             // 16-byte Folded Spill
	add	x21, x0, x8
	ldr	x20, [x0, #112]
	ldr	x0, [x0, #96]
	adrp	x1, .L.str.7
	add	x1, x1, :lo12:.L.str.7
	ldr	w2, [x19, #1240]
	mov	x29, sp
	bl	_dev_err
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.8
	add	x1, x1, :lo12:.L.str.8
	ldr	w2, [x19, #1584]
	ldr	w3, [x19, #1588]
	bl	_dev_err
	ldp	w2, w3, [x19, #128]
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.9
	add	x1, x1, :lo12:.L.str.9
	bl	_dev_err
	mov	w8, #5040
	ldr	x0, [x19, #96]
	ldr	w2, [x19, #208]
	adrp	x1, .L.str.10
	add	x1, x1, :lo12:.L.str.10
	ldrb	w3, [x19, x8]
	bl	_dev_err
	ldp	x8, x0, [x19, #88]
	adrp	x1, .L.str.11
	add	x1, x1, :lo12:.L.str.11
	ldrb	w2, [x19, #4072]
	ldrh	w8, [x8, #592]
	and	w3, w8, #0x1
	bl	_dev_err
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.12
	add	x1, x1, :lo12:.L.str.12
	ldr	w2, [x19, #4328]
	bl	_dev_err
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.13
	add	x1, x1, :lo12:.L.str.13
	ldr	w2, [x19, #1248]
	ldr	w3, [x19, #4140]
	bl	_dev_err
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.14
	add	x1, x1, :lo12:.L.str.14
	ldr	w2, [x19, #272]
	ldr	w3, [x19, #256]
	ldr	w4, [x19, #4548]
	bl	_dev_err
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.15
	add	x1, x1, :lo12:.L.str.15
	ldr	w2, [x19, #708]
	ldr	w3, [x19, #712]
	bl	_dev_err
	cbz	x20, .LBB3_2
// %bb.1:
	ldp	x2, x3, [x20, #200]
	adrp	x1, .L.str.16
	add	x1, x1, :lo12:.L.str.16
	ldr	x0, [x19, #96]
	ldr	x4, [x20, #216]
	bl	_dev_err
.LBB3_2:
	adrp	x20, .L.str.17
	add	x20, x20, :lo12:.L.str.17
	ldr	x0, [x19, #96]
	mov	x1, x20
	ldr	x3, [x19, #7088]
	mov	w2, wzr
	bl	_dev_err
	ldr	x0, [x19, #96]
	mov	x1, x20
	ldr	x3, [x19, #7096]
	mov	w2, #1
	bl	_dev_err
	ldr	x0, [x19, #96]
	mov	x1, x20
	ldr	x3, [x19, #7104]
	mov	w2, #2
	bl	_dev_err
	ldr	x0, [x19, #96]
	mov	x1, x20
	ldr	x3, [x19, #7112]
	mov	w2, #3
	bl	_dev_err
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.18
	add	x1, x1, :lo12:.L.str.18
	ldr	w2, [x19, #7120]
	bl	_dev_err
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.19
	add	x1, x1, :lo12:.L.str.19
	ldr	w2, [x19, #7272]
	bl	_dev_err
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.20
	add	x1, x1, :lo12:.L.str.20
	ldr	w2, [x19, #7276]
	bl	_dev_err
	ldr	x22, [x19, #4120]
	cmp	x22, x21
	b.eq	.LBB3_10
// %bb.3:
	adrp	x20, .L.str.21
	add	x20, x20, :lo12:.L.str.21
	b	.LBB3_5
.LBB3_4:                                //   in Loop: Header=BB3_5 Depth=1
	ldr	x22, [x22]
	cmp	x22, x21
	b.eq	.LBB3_10
.LBB3_5:                                // =>This Inner Loop Header: Depth=1
	ldr	x8, [x22, #16]
	cbz	x8, .LBB3_4
// %bb.6:                               //   in Loop: Header=BB3_5 Depth=1
	cmn	x8, #1, lsl #12                 // =4096
	b.hi	.LBB3_4
// %bb.7:                               //   in Loop: Header=BB3_5 Depth=1
	ldr	w8, [x22, #36]
	cbz	w8, .LBB3_4
// %bb.8:                               //   in Loop: Header=BB3_5 Depth=1
	ldr	w8, [x22, #32]
	cbz	w8, .LBB3_4
// %bb.9:                               //   in Loop: Header=BB3_5 Depth=1
	ldr	x0, [x19, #96]
	mov	x1, x20
	ldr	x2, [x22, #24]
	ldr	w3, [x22, #40]
	bl	_dev_err
	b	.LBB3_4
.LBB3_10:
	ldp	x20, x19, [sp, #32]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #48             // 16-byte Folded Reload
	retab
.Lfunc_end3:
	.size	dfa_print_host_state, .Lfunc_end3-dfa_print_host_state
                                        // -- End function
	.globl	dfa_abort                       // -- Begin function dfa_abort
	.p2align	2
	.type	dfa_abort,@function
dfa_abort:                              // @dfa_abort
// %bb.0:
	pacib	x30, sp
	sub	sp, sp, #112
	ldr	x8, [x0, #56]
	stp	x20, x19, [sp, #96]             // 16-byte Folded Spill
	stp	x22, x21, [sp, #80]             // 16-byte Folded Spill
	mov	x21, x0
	mov	x2, x21
	stp	x29, x30, [sp, #16]             // 16-byte Folded Spill
	ldr	x19, [x8]
	stp	x28, x27, [sp, #32]             // 16-byte Folded Spill
	stp	x26, x25, [sp, #48]             // 16-byte Folded Spill
	add	x29, sp, #16
	stp	x24, x23, [sp, #64]             // 16-byte Folded Spill
	add	x20, x19, #2320
	mov	x0, x19
	mov	x1, x20
	bl	ufshcd_get_tag_from_cmd
                                        // kill: def $w0 killed $w0 def $x0
	add	w8, w0, #63
	cmp	w0, #0
	csel	w8, w8, w0, lt
	mov	w22, w0
	asr	w8, w8, #6
	add	x9, x20, w8, sxtw #3
	ldr	x8, [x19, #2544]
	ldr	x9, [x9, #7088]
	lsr	x9, x9, x0
	tbnz	w9, #0, .LBB4_2
// %bb.1:
	ubfx	x8, x22, #6, #26
	ldr	x0, [x19, #2416]
	adrp	x1, .L.str.22
	add	x1, x1, :lo12:.L.str.22
	add	x8, x20, w8, uxtw #3
	mov	w2, w22
	ldr	x3, [x8, #7088]
	bl	_dev_err
	b	.LBB4_7
.LBB4_2:
	mov	w9, #216
	umaddl	x23, w0, w9, x8
	ldr	x0, [x19, #2416]
	ldrb	w8, [x23, #108]
	cmp	w8, #208
	b.ne	.LBB4_4
// %bb.3:
	adrp	x1, .L.str.23
	add	x1, x1, :lo12:.L.str.23
	bl	_dev_err
	b	.LBB4_5
.LBB4_4:
	adrp	x1, .L.str.24
	add	x1, x1, :lo12:.L.str.24
	mov	w2, w22
	bl	_dev_err
	mov	w8, #9448
	ldrb	w8, [x19, x8]
	sub	w8, w8, #1
	cmp	w8, #1
	b.hi	.LBB4_10
.LBB4_5:
	mov	w9, #9552
	mov	w8, #9496
	add	x20, x19, x9
	add	x0, x19, x8
	mov	x1, x20
	bl	kthread_queue_work
	tbz	w0, #0, .LBB4_9
.LBB4_6:
	mov	x0, x20
	bl	kthread_flush_work
.LBB4_7:
	mov	w0, #8194
.LBB4_8:
	ldp	x20, x19, [sp, #96]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #80]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #64]             // 16-byte Folded Reload
	ldp	x26, x25, [sp, #48]             // 16-byte Folded Reload
	ldp	x28, x27, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp, #16]             // 16-byte Folded Reload
	add	sp, sp, #112
	retab
.LBB4_9:
	ldr	x0, [x19, #2416]
	adrp	x1, .L.str.32
	add	x1, x1, :lo12:.L.str.32
	adrp	x2, .L__func__.dfa_force_reset_sync
	add	x2, x2, :lo12:.L__func__.dfa_force_reset_sync
	bl	_dev_err
	b	.LBB4_6
.LBB4_10:
	ldr	x8, [x19, #2544]
	mov	w27, #216
	madd	x8, x22, x27, x8
	ldr	x0, [x8, #72]
	bl	scsi_print_command
	ldr	w8, [x19, #6460]
	cbnz	w8, .LBB4_12
// %bb.11:
	mov	x0, x20
	bl	dfa_print_host_state
	mov	x0, x20
	bl	dfa_dump_lrbp_status
	ldr	w8, [x20, #4140]
.LBB4_12:
	add	w8, w8, #1
	mov	x2, x21
	str	w8, [x20, #4140]
	ldr	x8, [x21, #56]
	ldr	x24, [x8]
	add	x26, x24, #2320
	mov	x0, x24
	mov	x1, x26
	bl	ufshcd_get_tag_from_cmd
	ldr	x25, [x24, #2544]
                                        // kill: def $w0 killed $w0 def $x0
	sxtw	x9, w0
	smaddl	x28, w0, w27, x25
	ldrb	w8, [x28, #176]!
	cbnz	w8, .LBB4_19
// %bb.13:
	ldr	x27, [x24, #9392]
	adrp	x1, .L.str.49
	add	x1, x1, :lo12:.L.str.49
	ldr	x0, [x24, #2416]
	mov	w3, w9
	str	x9, [sp, #8]                    // 8-byte Folded Spill
	ldr	w2, [x27, #36]
	bl	_dev_err
	mov	x0, x27
	mov	w1, #1
	bl	dfa_mcq_stop_run_sq
	mov	x0, x26
	bl	dfa_dump_lrbp_status
	ldp	w9, w14, [x27, #60]
	ldr	w8, [x27, #32]
	udiv	w10, w14, w8
	msub	w10, w10, w8, w14
	cmp	w10, w9
	b.eq	.LBB4_24
// %bb.14:
	ldr	x12, [sp, #8]                   // 8-byte Folded Reload
	mov	w11, #216
	mov	w10, wzr
	madd	x11, x12, x11, x25
	ldr	x12, [x27]
	add	x12, x12, x14, lsl #6
	add	w14, w14, #1
	ldr	x11, [x11, #184]
	ldr	w13, [x11, #16]
	b	.LBB4_16
.LBB4_15:                               //   in Loop: Header=BB4_16 Depth=1
	add	w15, w14, w10
	add	w10, w10, #1
	udiv	w16, w15, w8
	msub	w15, w16, w8, w15
	cmp	w15, w9
	b.eq	.LBB4_24
.LBB4_16:                               // =>This Inner Loop Header: Depth=1
	mov	w15, w10
	add	x15, x12, x15, lsl #6
	ldr	w16, [x15, #16]
	cmp	w16, w13
	b.ne	.LBB4_15
// %bb.17:                              //   in Loop: Header=BB4_16 Depth=1
	ldr	w16, [x15, #20]
	ldr	w17, [x11, #20]
	cmp	w16, w17
	b.ne	.LBB4_15
// %bb.18:
	ldr	w8, [x15]
	mov	x0, x27
	mov	w1, wzr
	orr	w8, w8, #0xf0000000
	str	w8, [x15]
	bl	dfa_mcq_stop_run_sq
	ldr	x0, [x24, #2416]
	adrp	x1, .L.str.47
	add	x1, x1, :lo12:.L.str.47
	ldr	w2, [x27, #36]
	ldr	x3, [sp, #8]                    // 8-byte Folded Reload
                                        // kill: def $w3 killed $w3 killed $x3
	bl	_dev_err
	b	.LBB4_20
.LBB4_19:
	ldr	x0, [x24, #2416]
	adrp	x1, .L.str.46
	add	x1, x1, :lo12:.L.str.46
	mov	w2, w9
	bl	_dev_err
.LBB4_20:
	mov	w25, #-14
.LBB4_21:
	mov	x0, x20
	bl	dfa_put_dev_cmd_tag
	ldr	x0, [x19, #2416]
	adrp	x1, .L.str.25
	add	x1, x1, :lo12:.L.str.25
	mov	w2, w25
	bl	_dev_err
	mov	w8, #9408
	ldrsw	x1, [x19, #2584]
	add	x20, x19, x8
	mov	x2, xzr
	mov	x0, x20
	bl	find_next_bit
	ldr	w9, [x19, #2584]
	mov	x8, x0
	cmp	w9, w8
	b.le	.LBB4_26
// %bb.22:
	mov	w21, #216
	mov	w22, #1
.LBB4_23:                               // =>This Inner Loop Header: Depth=1
	ldr	x9, [x19, #2544]
	mov	x0, x20
	smaddl	x9, w8, w21, x9
	add	w8, w8, #1
	sxtw	x2, w8
	strb	w22, [x9, #176]
	ldrsw	x1, [x19, #2584]
	bl	find_next_bit
	ldr	w9, [x19, #2584]
	mov	x8, x0
	mov	w0, #8195
	cmp	w9, w8
	b.gt	.LBB4_23
	b	.LBB4_8
.LBB4_24:
	mov	x0, x27
	mov	w1, wzr
	bl	dfa_mcq_stop_run_sq
	mov	x0, x26
	ldr	x1, [sp, #8]                    // 8-byte Folded Reload
                                        // kill: def $w1 killed $w1 killed $x1
	bl	dfa_try_to_abort_task
	cbnz	w0, .LBB4_27
// %bb.25:
	mov	x0, x21
	bl	scsi_dma_unmap
	ldr	x8, [x19, #2544]
	mov	w9, #216
	madd	x8, x22, x9, x8
	str	xzr, [x8, #72]
	bl	ktime_get
	mov	x2, x0
	mov	x0, x20
	mov	x1, x23
	bl	ufstt_unprep_handler
	mov	w8, #6248
	mov	w1, #3
	add	x0, x19, x8
	mov	w2, #1
	mov	x3, xzr
	bl	__wake_up
	mov	x0, x20
	bl	dfa_put_dev_cmd_tag
	b	.LBB4_7
.LBB4_26:
	mov	w0, #8195
	b	.LBB4_8
.LBB4_27:
	mov	w25, w0
	ldr	x0, [x24, #2416]
	adrp	x1, .L.str.48
	add	x1, x1, :lo12:.L.str.48
	mov	w2, w25
	bl	_dev_err
	mov	w8, #1
	strb	w8, [x28]
	b	.LBB4_21
.Lfunc_end4:
	.size	dfa_abort, .Lfunc_end4-dfa_abort
                                        // -- End function
	.globl	dfa_force_reset_sync            // -- Begin function dfa_force_reset_sync
	.p2align	2
	.type	dfa_force_reset_sync,@function
dfa_force_reset_sync:                   // @dfa_force_reset_sync
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	mov	x20, x0
	mov	w9, #7232
	mov	w8, #7176
	add	x19, x20, x9
	add	x0, x0, x8
	mov	x1, x19
	mov	x29, sp
	bl	kthread_queue_work
	tbz	w0, #0, .LBB5_2
.LBB5_1:
	mov	x0, x19
	bl	kthread_flush_work
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.LBB5_2:
	ldr	x0, [x20, #96]
	adrp	x1, .L.str.32
	add	x1, x1, :lo12:.L.str.32
	adrp	x2, .L__func__.dfa_force_reset_sync
	add	x2, x2, :lo12:.L__func__.dfa_force_reset_sync
	bl	_dev_err
	b	.LBB5_1
.Lfunc_end5:
	.size	dfa_force_reset_sync, .Lfunc_end5-dfa_force_reset_sync
                                        // -- End function
	.globl	dfa_dump_fw_log                 // -- Begin function dfa_dump_fw_log
	.p2align	2
	.type	dfa_dump_fw_log,@function
dfa_dump_fw_log:                        // @dfa_dump_fw_log
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	ldr	x8, [x0, #112]
	str	x19, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	cbz	x8, .LBB6_2
// %bb.1:
	ldr	x8, [x0, #120]
	cbnz	x8, .LBB6_3
.LBB6_2:
	ldr	x19, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.LBB6_3:
	add	x8, x0, #128
	//APP
	// atomic64_add_return
	prfm	pstl1strm, [x8]
.Ltmp0:
	ldxr	x9, [x8]
	add	x9, x9, #1
	stlxr	w10, x9, [x8]
	cbnz	w10, .Ltmp0
	dmb	ish
	//NO_APP
	ldp	x2, x8, [x0, #112]
	and	x9, x9, #0x3
	mov	w10, #17408
	mov	x19, x0
	mov	w1, #17408
	mov	w3, #17408
	madd	x0, x9, x10, x8
	bl	memcpy_s
	cbnz	w0, .LBB6_5
// %bb.4:
	ldr	x8, [x19]
	adrp	x1, .L.str.50
	add	x1, x1, :lo12:.L.str.50
	ldr	x0, [x8, #96]
	bl	_dev_err
	ldr	x5, [x19, #112]
	adrp	x0, .L.str.51
	add	x0, x0, :lo12:.L.str.51
	adrp	x1, .L.str.52
	add	x1, x1, :lo12:.L.str.52
	mov	w2, #2
	mov	w3, #32
	mov	w4, #4
	mov	w6, #17408
	mov	w7, #1
	bl	print_hex_dump
	ldr	x8, [x19]
	adrp	x1, .L.str.53
	add	x1, x1, :lo12:.L.str.53
	ldr	x0, [x8, #96]
	bl	_dev_err
	b	.LBB6_2
.LBB6_5:
	adrp	x0, .L.str.26
	add	x0, x0, :lo12:.L.str.26
	bl	printk
	b	.LBB6_2
.Lfunc_end6:
	.size	dfa_dump_fw_log, .Lfunc_end6-dfa_dump_fw_log
                                        // -- End function
	.globl	dfa_dump_for_rpmb               // -- Begin function dfa_dump_for_rpmb
	.p2align	2
	.type	dfa_dump_for_rpmb,@function
dfa_dump_for_rpmb:                      // @dfa_dump_for_rpmb
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	adrp	x19, :got:hba_rpmb_dfa
	mov	x29, sp
	ldr	x19, [x19, :got_lo12:hba_rpmb_dfa]
	ldr	x8, [x19]
	cbz	x8, .LBB7_4
// %bb.1:
	mov	w9, #7040
	ldrb	w9, [x8, x9]
	cbz	w9, .LBB7_5
// %bb.2:
	mov	w20, #7032
	add	x0, x8, x20
	bl	dfa_dump_error_reg
	ldr	x8, [x19]
	add	x0, x8, x20
	bl	dfa_dump_fw_log
.LBB7_3:
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.LBB7_4:
	adrp	x0, .L.str.27
	add	x0, x0, :lo12:.L.str.27
	b	.LBB7_6
.LBB7_5:
	adrp	x0, .L.str.28
	add	x0, x0, :lo12:.L.str.28
.LBB7_6:
	adrp	x1, .L__func__.dfa_dump_for_rpmb
	add	x1, x1, :lo12:.L__func__.dfa_dump_for_rpmb
	bl	printk
	b	.LBB7_3
.Lfunc_end7:
	.size	dfa_dump_for_rpmb, .Lfunc_end7-dfa_dump_for_rpmb
                                        // -- End function
	.p2align	2                               // -- Begin function dfa_dump_error_reg
	.type	dfa_dump_error_reg,@function
dfa_dump_error_reg:                     // @dfa_dump_error_reg
// %bb.0:
	pacib	x30, sp
	sub	sp, sp, #80
	ldr	w8, [x0, #48]
	stp	x29, x30, [sp, #16]             // 16-byte Folded Spill
	str	x23, [sp, #32]                  // 8-byte Folded Spill
	add	x29, sp, #16
	stp	x22, x21, [sp, #48]             // 16-byte Folded Spill
	cmp	w8, #61
	stp	x20, x19, [sp, #64]             // 16-byte Folded Spill
	b.lo	.LBB8_3
// %bb.1:
	mov	x19, x0
	mov	w20, #60
	mov	w22, #4912
	mov	w23, #2752
	adrp	x21, .L.str.54
	add	x21, x21, :lo12:.L.str.54
.LBB8_2:                                // =>This Inner Loop Header: Depth=1
	ldr	x8, [x19, #24]
	mov	x1, x21
	ldr	x9, [x19]
	mov	w2, w20
	add	x8, x8, x23
	ldr	x0, [x9, #96]
	//APP
.Ltmp1:
	ldr	w3, [x8]
.Ltmp2:
	.section	.altinstructions,"a",@progbits
.Ltmp3:
	.word	.Ltmp1-.Ltmp3
.Ltmp5:
	.word	.Ltmp4-.Ltmp5
	.hword	1
	.byte	.Ltmp2-.Ltmp1
	.byte	.Ltmp6-.Ltmp4
	.text

	.text	1
.Ltmp4:
	ldar	w3, [x8]
.Ltmp6:
.Ltmp7:
.org (.Ltmp7-(.Ltmp6-.Ltmp4))+(.Ltmp2-.Ltmp1), 0
.Ltmp8:
.org (.Ltmp8-(.Ltmp2-.Ltmp1))+(.Ltmp6-.Ltmp4), 0
	.text


	//NO_APP
	mov	w8, w3
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp9:
	cbnz	x8, .Ltmp9
	//NO_APP
	ldr	x8, [x19, #24]
	add	x8, x8, x23
	add	x8, x8, #4
	//APP
.Ltmp10:
	ldr	w4, [x8]
.Ltmp11:
	.section	.altinstructions,"a",@progbits
.Ltmp12:
	.word	.Ltmp10-.Ltmp12
.Ltmp14:
	.word	.Ltmp13-.Ltmp14
	.hword	1
	.byte	.Ltmp11-.Ltmp10
	.byte	.Ltmp15-.Ltmp13
	.text

	.text	1
.Ltmp13:
	ldar	w4, [x8]
.Ltmp15:
.Ltmp16:
.org (.Ltmp16-(.Ltmp15-.Ltmp13))+(.Ltmp11-.Ltmp10), 0
.Ltmp17:
.org (.Ltmp17-(.Ltmp11-.Ltmp10))+(.Ltmp15-.Ltmp13), 0
	.text


	//NO_APP
	mov	w8, w4
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp18:
	cbnz	x8, .Ltmp18
	//NO_APP
	ldr	x8, [x19, #24]
	add	x8, x8, x23
	add	x8, x8, #1280
	//APP
.Ltmp19:
	ldr	w5, [x8]
.Ltmp20:
	.section	.altinstructions,"a",@progbits
.Ltmp21:
	.word	.Ltmp19-.Ltmp21
.Ltmp23:
	.word	.Ltmp22-.Ltmp23
	.hword	1
	.byte	.Ltmp20-.Ltmp19
	.byte	.Ltmp24-.Ltmp22
	.text

	.text	1
.Ltmp22:
	ldar	w5, [x8]
.Ltmp24:
.Ltmp25:
.org (.Ltmp25-(.Ltmp24-.Ltmp22))+(.Ltmp20-.Ltmp19), 0
.Ltmp26:
.org (.Ltmp26-(.Ltmp20-.Ltmp19))+(.Ltmp24-.Ltmp22), 0
	.text


	//NO_APP
	mov	w8, w5
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp27:
	cbnz	x8, .Ltmp27
	//NO_APP
	ldr	x8, [x19, #24]
	add	x8, x8, x23
	add	x8, x8, #1284
	//APP
.Ltmp28:
	ldr	w6, [x8]
.Ltmp29:
	.section	.altinstructions,"a",@progbits
.Ltmp30:
	.word	.Ltmp28-.Ltmp30
.Ltmp32:
	.word	.Ltmp31-.Ltmp32
	.hword	1
	.byte	.Ltmp29-.Ltmp28
	.byte	.Ltmp33-.Ltmp31
	.text

	.text	1
.Ltmp31:
	ldar	w6, [x8]
.Ltmp33:
.Ltmp34:
.org (.Ltmp34-(.Ltmp33-.Ltmp31))+(.Ltmp29-.Ltmp28), 0
.Ltmp35:
.org (.Ltmp35-(.Ltmp29-.Ltmp28))+(.Ltmp33-.Ltmp31), 0
	.text


	//NO_APP
	mov	w8, w6
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp36:
	cbnz	x8, .Ltmp36
	//NO_APP
	ldr	x8, [x19, #24]
	add	x8, x8, x22
	add	x8, x8, #4
	//APP
.Ltmp37:
	ldr	w7, [x8]
.Ltmp38:
	.section	.altinstructions,"a",@progbits
.Ltmp39:
	.word	.Ltmp37-.Ltmp39
.Ltmp41:
	.word	.Ltmp40-.Ltmp41
	.hword	1
	.byte	.Ltmp38-.Ltmp37
	.byte	.Ltmp42-.Ltmp40
	.text

	.text	1
.Ltmp40:
	ldar	w7, [x8]
.Ltmp42:
.Ltmp43:
.org (.Ltmp43-(.Ltmp42-.Ltmp40))+(.Ltmp38-.Ltmp37), 0
.Ltmp44:
.org (.Ltmp44-(.Ltmp38-.Ltmp37))+(.Ltmp42-.Ltmp40), 0
	.text


	//NO_APP
	mov	w8, w7
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp45:
	cbnz	x8, .Ltmp45
	//NO_APP
	ldr	x8, [x19, #24]
	add	x8, x8, x22
	//APP
.Ltmp46:
	ldr	w8, [x8]
.Ltmp47:
	.section	.altinstructions,"a",@progbits
.Ltmp48:
	.word	.Ltmp46-.Ltmp48
.Ltmp50:
	.word	.Ltmp49-.Ltmp50
	.hword	1
	.byte	.Ltmp47-.Ltmp46
	.byte	.Ltmp51-.Ltmp49
	.text

	.text	1
.Ltmp49:
	ldar	w8, [x8]
.Ltmp51:
.Ltmp52:
.org (.Ltmp52-(.Ltmp51-.Ltmp49))+(.Ltmp47-.Ltmp46), 0
.Ltmp53:
.org (.Ltmp53-(.Ltmp47-.Ltmp46))+(.Ltmp51-.Ltmp49), 0
	.text


	//NO_APP
	mov	w9, w8
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x9, x9, x9
.Ltmp54:
	cbnz	x9, .Ltmp54
	//NO_APP
	str	w8, [sp]
	bl	_dev_err
	ldr	w8, [x19, #48]
	add	x20, x20, #1
	add	x22, x22, #12
	add	x23, x23, #8
	cmp	x20, x8
	b.lo	.LBB8_2
.LBB8_3:
	ldp	x20, x19, [sp, #64]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #48]             // 16-byte Folded Reload
	ldp	x29, x30, [sp, #16]             // 16-byte Folded Reload
	ldr	x23, [sp, #32]                  // 8-byte Folded Reload
	add	sp, sp, #80
	retab
.Lfunc_end8:
	.size	dfa_dump_error_reg, .Lfunc_end8-dfa_dump_error_reg
                                        // -- End function
	.globl	dfa_error_handler               // -- Begin function dfa_error_handler
	.p2align	2
	.type	dfa_error_handler,@function
dfa_error_handler:                      // @dfa_error_handler
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	ldur	x0, [x0, #-200]
	mov	x29, sp
	bl	dfa_reset_directly
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	retab
.Lfunc_end9:
	.size	dfa_error_handler, .Lfunc_end9-dfa_error_handler
                                        // -- End function
	.p2align	2                               // -- Begin function dfa_reset_directly
	.type	dfa_reset_directly,@function
dfa_reset_directly:                     // @dfa_reset_directly
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-80]!           // 16-byte Folded Spill
	mov	w8, #6193
	stp	x26, x25, [sp, #16]             // 16-byte Folded Spill
	add	x26, x0, x8
	stp	x24, x23, [sp, #32]             // 16-byte Folded Spill
	stp	x22, x21, [sp, #48]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x20, x19, [sp, #64]             // 16-byte Folded Spill
	ldrb	w8, [x26, #571]
	cbnz	w8, .LBB10_4
// %bb.1:
	mov	x19, x0
	ldr	x0, [x0, #96]
	adrp	x1, .L.str.55
	add	x1, x1, :lo12:.L.str.55
.LBB10_2:
	bl	_dev_err
.LBB10_3:
	ldp	x20, x19, [sp, #64]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #48]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #32]             // 16-byte Folded Reload
	ldp	x26, x25, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #80             // 16-byte Folded Reload
	retab
.LBB10_4:
	mov	w9, #7272
	mov	x8, xzr
	add	x9, x0, x9
	mov	w22, #1
	//APP
	prfm	pstl1strm, [x9]
.Ltmp55:
	ldxr	w11, [x9]
	eor	w10, w11, w8
	cbnz	w10, .Ltmp56
	stlxr	w10, w22, [x9]
	cbnz	w10, .Ltmp55
	dmb	ish
.Ltmp56:
	//NO_APP
	cbnz	w11, .LBB10_12
// %bb.5:
	add	x20, x0, #1264
	mov	x19, x0
	mov	x0, x20
	mov	w23, #7412
	bl	down
	mov	w8, #7280
	add	x21, x19, x8
	mov	x0, x21
	bl	mutex_lock
	str	w22, [x19, #7276]
	adrp	x1, .L.str.57
	add	x1, x1, :lo12:.L.str.57
	ldr	x0, [x19, #96]
	bl	_dev_err
	ldr	x0, [x19, #88]
	bl	scsi_block_requests
	mov	x0, x21
	bl	mutex_unlock
	ldr	w8, [x19, #212]
	cbnz	w8, .LBB10_13
// %bb.6:
	mov	x0, x19
	mov	w1, wzr
	mov	w8, #7032
	add	x22, x19, x8
	bl	dfa_lowpower_vote_status_sync
	adrp	x8, :got:gufs_sk_state
	mov	x0, x22
	ldr	x8, [x8, :got_lo12:gufs_sk_state]
	str	wzr, [x8]
	bl	dfa_dump_error_reg
	mov	x0, x19
	mov	w1, #3
	bl	dfa_send_scsi_ssu
	cbz	w0, .LBB10_8
// %bb.7:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.35
	add	x1, x1, :lo12:.L.str.35
	bl	_dev_err
.LBB10_8:
	mov	x0, x22
	bl	dfa_dump_fw_log
	ldr	x8, [x19, #7056]
	mov	x0, x19
	mov	w1, #1
	add	x8, x8, #4
	//APP
.Ltmp57:
	ldr	w8, [x8]
.Ltmp58:
	.section	.altinstructions,"a",@progbits
.Ltmp59:
	.word	.Ltmp57-.Ltmp59
.Ltmp61:
	.word	.Ltmp60-.Ltmp61
	.hword	1
	.byte	.Ltmp58-.Ltmp57
	.byte	.Ltmp62-.Ltmp60
	.text

	.text	1
.Ltmp60:
	ldar	w8, [x8]
.Ltmp62:
.Ltmp63:
.org (.Ltmp63-(.Ltmp62-.Ltmp60))+(.Ltmp58-.Ltmp57), 0
.Ltmp64:
.org (.Ltmp64-(.Ltmp58-.Ltmp57))+(.Ltmp62-.Ltmp60), 0
	.text


	//NO_APP
	//APP
	dmb	oshld
	//NO_APP
	mov	w9, w8
	and	w8, w8, #0xfffffffe
	//APP
	eor	x9, x9, x9
.Ltmp65:
	cbnz	x9, .Ltmp65
	//NO_APP
	//APP
	dmb	oshst
	//NO_APP
	ldr	x9, [x19, #7056]
	add	x9, x9, #4
	//APP
	str	w8, [x9]
	//NO_APP
	bl	dfa_mcq_transfer_req_compl_all
	mov	w24, #4999
.LBB10_9:                               // =>This Inner Loop Header: Depth=1
	ldr	x8, [x19, #7048]
	add	x8, x8, #68
	//APP
.Ltmp66:
	ldr	w22, [x8]
.Ltmp67:
	.section	.altinstructions,"a",@progbits
.Ltmp68:
	.word	.Ltmp66-.Ltmp68
.Ltmp70:
	.word	.Ltmp69-.Ltmp70
	.hword	1
	.byte	.Ltmp67-.Ltmp66
	.byte	.Ltmp71-.Ltmp69
	.text

	.text	1
.Ltmp69:
	ldar	w22, [x8]
.Ltmp71:
.Ltmp72:
.org (.Ltmp72-(.Ltmp71-.Ltmp69))+(.Ltmp67-.Ltmp66), 0
.Ltmp73:
.org (.Ltmp73-(.Ltmp67-.Ltmp66))+(.Ltmp71-.Ltmp69), 0
	.text


	//NO_APP
	//APP
	dmb	oshld
	//NO_APP
	mov	w8, w22
	//APP
	eor	x9, x8, x8
.Ltmp74:
	cbnz	x9, .Ltmp74
	//NO_APP
	tbnz	w8, #4, .LBB10_28
// %bb.10:                              //   in Loop: Header=BB10_9 Depth=1
	mov	w0, #4295
	bl	__const_udelay
	sub	w24, w24, #1
	cmn	w24, #1
	b.ne	.LBB10_9
.LBB10_11:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.36
	add	x1, x1, :lo12:.L.str.36
	mov	w2, w22
	bl	_dev_err
	b	.LBB10_14
.LBB10_12:
	mov	x19, x0
	ldr	x0, [x0, #96]
	adrp	x1, .L.str.56
	add	x1, x1, :lo12:.L.str.56
	b	.LBB10_2
.LBB10_13:
	adrp	x8, :got:gufs_sk_state
	ldr	x8, [x8, :got_lo12:gufs_sk_state]
	str	wzr, [x8]
.LBB10_14:
	mov	x0, x21
	bl	mutex_lock
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.59
	add	x1, x1, :lo12:.L.str.59
	bl	_dev_err
	mov	w1, #18254
	mov	x0, x19
	movk	w1, #14160, lsl #16
	bl	dsm_ufs_update_host_reset_info
	cbnz	w0, .LBB10_16
// %bb.15:
	mov	x0, x19
	bl	schedule_ufs_dsm_work
.LBB10_16:
	mov	x0, x19
	add	x23, x19, x23
	bl	dfa_early_reset
	mov	w22, w0
	cbnz	w0, .LBB10_19
// %bb.17:
	mov	x0, x19
	bl	dfa_que_proc_init
	mov	w22, w0
	cbnz	w0, .LBB10_19
// %bb.18:
	mov	x0, x19
	bl	dfa_dhq_slot_clear
.LBB10_19:
	mov	x0, x19
	bl	dfa_dump_lrbp_status
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.60
	add	x1, x1, :lo12:.L.str.60
	bl	_dev_err
	cbz	w22, .LBB10_21
// %bb.20:
	mov	w0, #35
	mov	x1, xzr
	movk	w0, #32768, lsl #16
	mov	x2, xzr
	bl	rdr_syserr_process_for_ap
.LBB10_21:
	mov	w8, #1
	mov	x0, x19
	mov	w1, #1
	str	w8, [x19, #128]
	//APP
	// atomic_add
	prfm	pstl1strm, [x23]
.Ltmp75:
	ldxr	w8, [x23]
	add	w8, w8, #1
	stxr	w9, w8, [x23]
	cbnz	w9, .Ltmp75

	//NO_APP
	str	wzr, [x19, #7272]
	bl	dfa_uie_init
	cbnz	w0, .LBB10_29
// %bb.22:
	ldr	x22, [x19, #88]
	mov	x1, xzr
	mov	x0, x22
	bl	__scsi_iterate_devices
	cbnz	x0, .LBB10_24
.LBB10_23:
	mov	x0, x19
	str	wzr, [x19, #7276]
	strb	wzr, [x26]
	bl	hufs_wb_config
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.58
	add	x1, x1, :lo12:.L.str.58
	bl	_dev_err
	ldr	x0, [x19, #88]
	bl	scsi_unblock_requests
	ldr	x8, [x19, #88]
	mov	x0, x19
	strb	wzr, [x8, #496]
	bl	dfa_set_timestamp_attr
	mov	x0, x21
	bl	mutex_unlock
	mov	x0, x20
	bl	up
	b	.LBB10_3
.LBB10_24:
	mov	x23, x0
	adrp	x24, .L.str.61
	add	x24, x24, :lo12:.L.str.61
	adrp	x25, .L__func__.dfa_send_request_sense
	add	x25, x25, :lo12:.L__func__.dfa_send_request_sense
	b	.LBB10_26
.LBB10_25:                              //   in Loop: Header=BB10_26 Depth=1
	mov	x0, x22
	mov	x1, x23
	bl	__scsi_iterate_devices
	mov	x23, x0
	cbz	x0, .LBB10_23
.LBB10_26:                              // =>This Inner Loop Header: Depth=1
	mov	x0, x19
	mov	x1, x23
	mov	w2, #1500
	mov	w3, wzr
	bl	ufshcd_send_scsi_request_sense
	cbz	w0, .LBB10_25
// %bb.27:                              //   in Loop: Header=BB10_26 Depth=1
	mov	w3, w0
	ldr	x0, [x19, #96]
	mov	x1, x24
	mov	x2, x25
	bl	_dev_err
	b	.LBB10_25
.LBB10_28:
	//APP
	dmb	oshst
	//NO_APP
	cmp	w24, #0
	ldr	x8, [x19, #7048]
	mov	w9, #48
	add	x8, x8, #68
	//APP
	str	w9, [x8]
	//NO_APP
	b.le	.LBB10_11
	b	.LBB10_14
.LBB10_29:
	adrp	x0, .L.str.44
	add	x0, x0, :lo12:.L.str.44
	adrp	x1, .L.str.39
	add	x1, x1, :lo12:.L.str.39
	adrp	x3, .L__func__.dfa_reset_directly
	add	x3, x3, :lo12:.L__func__.dfa_reset_directly
	mov	w2, #868
	bl	printk
	adrp	x0, .L.str.45
	add	x0, x0, :lo12:.L.str.45
	bl	panic
.Lfunc_end10:
	.size	dfa_reset_directly, .Lfunc_end10-dfa_reset_directly
                                        // -- End function
	.globl	dfa_schedule_eh                 // -- Begin function dfa_schedule_eh
	.p2align	2
	.type	dfa_schedule_eh,@function
dfa_schedule_eh:                        // @dfa_schedule_eh
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	cmn	x0, #2320
	str	x19, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	b.eq	.LBB11_4
// %bb.1:
	ldr	w8, [x0, #9592]
	cbnz	w8, .LBB11_5
// %bb.2:
	mov	x19, x0
	mov	w8, #9496
	mov	w9, #9552
	add	x0, x0, x8
	add	x1, x19, x9
	bl	kthread_queue_work
	tbz	w0, #0, .LBB11_6
.LBB11_3:
	ldr	x19, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.LBB11_4:
	adrp	x0, .L.str.29
	add	x0, x0, :lo12:.L.str.29
	adrp	x1, .L__func__.dfa_schedule_eh
	add	x1, x1, :lo12:.L__func__.dfa_schedule_eh
	bl	printk
	b	.LBB11_3
.LBB11_5:
	mov	x19, x0
	ldr	x0, [x0, #2416]
	adrp	x1, .L.str.30
	add	x1, x1, :lo12:.L.str.30
	b	.LBB11_7
.LBB11_6:
	ldr	x0, [x19, #2416]
	adrp	x1, .L.str.31
	add	x1, x1, :lo12:.L.str.31
.LBB11_7:
	adrp	x2, .L__func__.dfa_schedule_eh
	add	x2, x2, :lo12:.L__func__.dfa_schedule_eh
	bl	_dev_err
	b	.LBB11_3
.Lfunc_end11:
	.size	dfa_schedule_eh, .Lfunc_end11-dfa_schedule_eh
                                        // -- End function
	.globl	dfa_proc_reset_req_work_fn      // -- Begin function dfa_proc_reset_req_work_fn
	.p2align	2
	.type	dfa_proc_reset_req_work_fn,@function
dfa_proc_reset_req_work_fn:             // @dfa_proc_reset_req_work_fn
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	str	x19, [sp, #16]                  // 8-byte Folded Spill
	mov	w8, #2
	add	x9, x0, #88
	//APP
	prfm	pstl1strm, [x9]
.Ltmp76:
	ldxr	w2, [x9]
	eor	w10, w2, #0x1
	cbnz	w10, .Ltmp77
	stlxr	w10, w8, [x9]
	cbnz	w10, .Ltmp76
	dmb	ish
.Ltmp77:
	//NO_APP
	mov	x8, #-7320
	cmp	w2, #1
	add	x19, x0, x8
	mov	x29, sp
	b.ne	.LBB12_3
// %bb.1:
	mov	x0, x19
	bl	dfa_reset_directly
	str	wzr, [x19, #7408]
.LBB12_2:
	ldr	x19, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.LBB12_3:
	cmp	w2, #2
	b.ne	.LBB12_5
// %bb.4:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.33
	add	x1, x1, :lo12:.L.str.33
	b	.LBB12_6
.LBB12_5:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.34
	add	x1, x1, :lo12:.L.str.34
.LBB12_6:
	bl	_dev_err
	b	.LBB12_2
.Lfunc_end12:
	.size	dfa_proc_reset_req_work_fn, .Lfunc_end12-dfa_proc_reset_req_work_fn
                                        // -- End function
	.globl	dfa_freeze_ssu_power_down       // -- Begin function dfa_freeze_ssu_power_down
	.p2align	2
	.type	dfa_freeze_ssu_power_down,@function
dfa_freeze_ssu_power_down:              // @dfa_freeze_ssu_power_down
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-48]!           // 16-byte Folded Spill
	mov	w1, wzr
	mov	w8, #7032
	stp	x22, x21, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x20, x19, [sp, #32]             // 16-byte Folded Spill
	mov	x20, x0
	add	x19, x0, x8
	bl	dfa_lowpower_vote_status_sync
	mov	x0, x20
	mov	w1, #3
	bl	dfa_send_scsi_ssu
	cbnz	w0, .LBB13_7
.LBB13_1:
	mov	w22, #2999
.LBB13_2:                               // =>This Inner Loop Header: Depth=1
	ldr	x8, [x20, #7048]
	add	x8, x8, #68
	//APP
.Ltmp78:
	ldr	w21, [x8]
.Ltmp79:
	.section	.altinstructions,"a",@progbits
.Ltmp80:
	.word	.Ltmp78-.Ltmp80
.Ltmp82:
	.word	.Ltmp81-.Ltmp82
	.hword	1
	.byte	.Ltmp79-.Ltmp78
	.byte	.Ltmp83-.Ltmp81
	.text

	.text	1
.Ltmp81:
	ldar	w21, [x8]
.Ltmp83:
.Ltmp84:
.org (.Ltmp84-(.Ltmp83-.Ltmp81))+(.Ltmp79-.Ltmp78), 0
.Ltmp85:
.org (.Ltmp85-(.Ltmp79-.Ltmp78))+(.Ltmp83-.Ltmp81), 0
	.text


	//NO_APP
	//APP
	dmb	oshld
	//NO_APP
	mov	w8, w21
	//APP
	eor	x9, x8, x8
.Ltmp86:
	cbnz	x9, .Ltmp86
	//NO_APP
	tbnz	w8, #4, .LBB13_4
// %bb.3:                               //   in Loop: Header=BB13_2 Depth=1
	mov	w0, #35160
	movk	w0, #65, lsl #16
	bl	__const_udelay
	sub	w22, w22, #1
	cmn	w22, #1
	b.ne	.LBB13_2
	b	.LBB13_6
.LBB13_4:
	//APP
	dmb	oshst
	//NO_APP
	cmp	w22, #0
	ldr	x8, [x20, #7048]
	mov	w9, #48
	add	x8, x8, #68
	//APP
	str	w9, [x8]
	//NO_APP
	b.le	.LBB13_6
.LBB13_5:
	ldp	x20, x19, [sp, #32]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #48             // 16-byte Folded Reload
	retab
.LBB13_6:
	ldr	x0, [x20, #96]
	adrp	x1, .L.str.36
	add	x1, x1, :lo12:.L.str.36
	mov	w2, w21
	bl	_dev_err
	mov	x0, x19
	bl	dfa_dump_error_reg
	mov	x0, x19
	bl	dfa_dump_fw_log
	mov	w0, #35
	mov	x1, xzr
	movk	w0, #32768, lsl #16
	mov	x2, xzr
	bl	rdr_syserr_process_for_ap
	b	.LBB13_5
.LBB13_7:
	ldr	x0, [x20, #96]
	adrp	x1, .L.str.35
	add	x1, x1, :lo12:.L.str.35
	bl	_dev_err
	mov	x0, x19
	bl	dfa_dump_error_reg
	mov	x0, x19
	bl	dfa_dump_fw_log
	mov	w0, #35
	mov	x1, xzr
	movk	w0, #32768, lsl #16
	mov	x2, xzr
	bl	rdr_syserr_process_for_ap
	b	.LBB13_1
.Lfunc_end13:
	.size	dfa_freeze_ssu_power_down, .Lfunc_end13-dfa_freeze_ssu_power_down
                                        // -- End function
	.p2align	2                               // -- Begin function dfa_send_scsi_ssu
	.type	dfa_send_scsi_ssu,@function
dfa_send_scsi_ssu:                      // @dfa_send_scsi_ssu
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-80]!           // 16-byte Folded Spill
	stp	x28, x25, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x24, x23, [sp, #32]             // 16-byte Folded Spill
	stp	x22, x21, [sp, #48]             // 16-byte Folded Spill
	stp	x20, x19, [sp, #64]             // 16-byte Folded Spill
	sub	sp, sp, #432
	mov	w19, w1
	mov	x20, x0
	mov	w8, #27
	add	x0, sp, #24
	mov	w1, wzr
	mov	w2, #392
	sturh	wzr, [x29, #-4]
	stur	w8, [x29, #-8]
	stur	xzr, [x29, #-16]
	bl	memset
	ldr	x8, [x20, #296]
	mov	w10, #2000
	ldr	x9, [x20, #88]
	ldr	x8, [x8, #240]
	ldr	x0, [x9, #56]
	tst	x8, #0x40
	mov	w8, #12000
	csel	w22, w10, w8, eq
	bl	__raw_spin_lock_irqsave
	ldr	x21, [x20, #112]
	cbnz	x21, .LBB14_18
// %bb.1:
	mov	x24, x0
.LBB14_2:
	mov	w23, #-19
.LBB14_3:
	adrp	x9, :got:liblinux_preempt_offset
	adrp	x12, :got:liblinux_preempt_key
	//APP
	mrs	x11, TPIDR_EL0

	//NO_APP
	mov	w8, wzr
	ldr	x9, [x9, :got_lo12:liblinux_preempt_offset]
	ldr	x10, [x20, #88]
	ldr	w9, [x9]
	ldr	x10, [x10, #56]
	ldr	x12, [x12, :got_lo12:liblinux_preempt_key]
	//APP
	stlrb	w8, [x10]
	//NO_APP
	sub	x9, x11, x9
	ldr	w8, [x12]
	ldr	x10, [x9]
	ldr	x10, [x10, x8, lsl #3]
	ldrb	w11, [x10, #24]
	cbnz	w11, .LBB14_11
// %bb.4:
	ldr	w11, [x10, #12]
	cbz	w11, .LBB14_27
// %bb.5:
	cmp	x24, #1
	b.eq	.LBB14_11
// %bb.6:
	str	xzr, [x10, #16]
	//APP
	//NO_APP
	ldr	x11, [x9]
	ldr	x24, [x11, x8, lsl #3]
	ldr	w11, [x24, #8]
	sub	w11, w11, #1
	str	w11, [x24, #8]
	ldr	w11, [x24, #8]
	cbnz	w11, .LBB14_9
// %bb.7:
	ldrb	w11, [x24, #24]
	cbnz	w11, .LBB14_9
// %bb.8:
	ldr	x11, [x24]
	//APP
	mrs	x12, TPIDRRO_EL0
	lsr	x12, x12, #56

	//NO_APP
	adrp	x13, :got:__preempt_disabled
	and	x12, x12, #0xffffffff
	lsl	x12, x12, #2
	mov	w15, #1
	ldr	x13, [x13, :got_lo12:__preempt_disabled]
	ldr	w14, [x13, x12]
	sub	w14, w14, #1
	str	w14, [x13, x12]
	str	w15, [x11, #4]
	ldr	w12, [x11, #8]
	cbnz	w12, .LBB14_29
.LBB14_9:
	ldr	w11, [x24, #8]
	tbnz	w11, #31, .LBB14_30
.LBB14_10:
	str	wzr, [x10, #12]
.LBB14_11:
	//APP
	//NO_APP
	ldr	x9, [x9]
	ldr	x24, [x9, x8, lsl #3]
	ldr	w8, [x24, #8]
	sub	w8, w8, #1
	str	w8, [x24, #8]
	ldr	w8, [x24, #8]
	cbnz	w8, .LBB14_14
// %bb.12:
	ldrb	w8, [x24, #24]
	cbnz	w8, .LBB14_14
// %bb.13:
	ldr	x8, [x24]
	//APP
	mrs	x9, TPIDRRO_EL0
	lsr	x9, x9, #56

	//NO_APP
	adrp	x10, :got:__preempt_disabled
	and	x9, x9, #0xffffffff
	lsl	x9, x9, #2
	mov	w12, #1
	ldr	x10, [x10, :got_lo12:__preempt_disabled]
	ldr	w11, [x10, x9]
	sub	w11, w11, #1
	str	w11, [x10, x9]
	str	w12, [x8, #4]
	ldr	w9, [x8, #8]
	cbnz	w9, .LBB14_28
.LBB14_14:
	ldr	w8, [x24, #8]
	tbnz	w8, #31, .LBB14_30
.LBB14_15:
	cbnz	w23, .LBB14_22
// %bb.16:
	adrp	x8, :got:kmalloc_caches
	lsl	w9, w19, #4
	mov	w1, #3520
	mov	w2, #96
	ldr	x8, [x8, :got_lo12:kmalloc_caches]
	sturb	w9, [x29, #-4]
	ldr	x0, [x8, #56]
	bl	kmem_cache_alloc_trace
	cbnz	x0, .LBB14_24
// %bb.17:
	ldr	x0, [x20, #96]
	adrp	x1, .L.str.64
	add	x1, x1, :lo12:.L.str.64
	bl	_dev_err
	mov	w23, #-12
	b	.LBB14_23
.LBB14_18:
	mov	x24, x0
	mov	x0, x21
	bl	scsi_device_get
	mov	w23, w0
	cbnz	w0, .LBB14_3
// %bb.19:
	ldr	w8, [x21, #2136]
	cmp	w8, #7
	b.hi	.LBB14_3
// %bb.20:
	mov	w9, #1
	lsl	w8, w9, w8
	mov	w9, #208
	tst	w8, w9
	b.eq	.LBB14_3
// %bb.21:
	ldr	x0, [x20, #96]
	adrp	x1, .L.str.62
	add	x1, x1, :lo12:.L.str.62
	bl	_dev_err
	mov	x0, x21
	bl	scsi_device_put
	b	.LBB14_2
.LBB14_22:
	ldr	x0, [x20, #96]
	adrp	x1, .L.str.63
	add	x1, x1, :lo12:.L.str.63
	bl	_dev_err
.LBB14_23:
	mov	w0, w23
	add	sp, sp, #432
	ldp	x20, x19, [sp, #64]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #48]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #32]             // 16-byte Folded Reload
	ldp	x28, x25, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #80             // 16-byte Folded Reload
	retab
.LBB14_24:
	mov	x24, x0
	add	x0, sp, #24
	mov	w1, #392
	mov	w2, wzr
	mov	w3, #392
	bl	memset_s
	add	x0, sp, #24
	sub	x2, x29, #8
	mov	x1, x21
	mov	x3, x24
	mov	w4, #3
	mov	x5, xzr
	mov	w6, wzr
	mov	w7, wzr
	bl	ufshcd_compose_scsi_cmd
	add	x1, sp, #24
	mov	x0, x20
	mov	w2, w22
	bl	dfa_exec_spec_cmd
	mov	w23, w0
	ldr	x0, [x20, #96]
	adrp	x1, .L.str.65
	add	x1, x1, :lo12:.L.str.65
	mov	w2, w19
	mov	w3, w23
	bl	_dev_err
	lsr	w8, w23, #24
	cmp	w8, #8
	b.eq	.LBB14_26
.LBB14_25:
	mov	x0, x24
	bl	kfree
	mov	x0, x21
	bl	scsi_device_put
	b	.LBB14_23
.LBB14_26:
	sub	x2, x29, #16
	mov	x0, x21
	mov	x1, xzr
	bl	scsi_print_sense_hdr
	b	.LBB14_25
.LBB14_27:
	adrp	x0, .L.str.44
	add	x0, x0, :lo12:.L.str.44
	adrp	x1, .L.str.39
	add	x1, x1, :lo12:.L.str.39
	adrp	x3, .L__func__.arch_local_irq_restore
	add	x3, x3, :lo12:.L__func__.arch_local_irq_restore
	mov	w2, #80
	b	.LBB14_31
.LBB14_28:
	mov	x25, x8
	bl	kernel_thread_preempt_enable
	str	wzr, [x25, #8]
	ldr	w8, [x24, #8]
	tbz	w8, #31, .LBB14_15
	b	.LBB14_30
.LBB14_29:
	stp	x10, x8, [sp, #8]               // 16-byte Folded Spill
	mov	x25, x11
	str	x9, [sp]                        // 8-byte Folded Spill
	bl	kernel_thread_preempt_enable
	ldp	x9, x10, [sp]                   // 16-byte Folded Reload
	ldr	x8, [sp, #16]                   // 8-byte Folded Reload
	str	wzr, [x25, #8]
	ldr	w11, [x24, #8]
	tbz	w11, #31, .LBB14_10
.LBB14_30:
	str	wzr, [x24, #8]
	adrp	x0, .L.str.44
	add	x0, x0, :lo12:.L.str.44
	adrp	x1, .L.str.39
	add	x1, x1, :lo12:.L.str.39
	adrp	x3, .L__func__.__preempt_count_sub
	add	x3, x3, :lo12:.L__func__.__preempt_count_sub
	mov	w2, #154
.LBB14_31:
	bl	printk
	adrp	x0, .L.str.45
	add	x0, x0, :lo12:.L.str.45
	bl	panic
.Lfunc_end14:
	.size	dfa_send_scsi_ssu, .Lfunc_end14-dfa_send_scsi_ssu
                                        // -- End function
	.globl	dfa_thaw_ssu_power_active       // -- Begin function dfa_thaw_ssu_power_active
	.p2align	2
	.type	dfa_thaw_ssu_power_active,@function
dfa_thaw_ssu_power_active:              // @dfa_thaw_ssu_power_active
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	mov	w1, wzr
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	mov	x19, x0
	bl	dfa_lowpower_vote_status_sync
	mov	x0, x19
	mov	w1, #1
	bl	dfa_send_scsi_ssu
	cbnz	w0, .LBB15_2
.LBB15_1:
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.LBB15_2:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.37
	add	x1, x1, :lo12:.L.str.37
	mov	w8, #7032
	add	x20, x19, x8
	bl	_dev_err
	mov	x0, x20
	bl	dfa_dump_error_reg
	mov	x0, x20
	bl	dfa_dump_fw_log
	mov	w0, #35
	mov	x1, xzr
	movk	w0, #32768, lsl #16
	mov	x2, xzr
	bl	rdr_syserr_process_for_ap
	b	.LBB15_1
.Lfunc_end15:
	.size	dfa_thaw_ssu_power_active, .Lfunc_end15-dfa_thaw_ssu_power_active
                                        // -- End function
	.p2align	2                               // -- Begin function dfa_irq_sche_unlock
	.type	dfa_irq_sche_unlock,@function
dfa_irq_sche_unlock:                    // @dfa_irq_sche_unlock
// %bb.0:
	pacib	x30, sp
	sub	sp, sp, #64
	adrp	x9, :got:liblinux_preempt_offset
	stp	x29, x30, [sp, #32]             // 16-byte Folded Spill
	str	x19, [sp, #48]                  // 8-byte Folded Spill
	adrp	x12, :got:liblinux_preempt_key
	//APP
	mrs	x11, TPIDR_EL0

	//NO_APP
	mov	w8, wzr
	ldr	x9, [x9, :got_lo12:liblinux_preempt_offset]
	mov	w10, #7416
	ldr	x12, [x12, :got_lo12:liblinux_preempt_key]
	add	x10, x0, x10
	//APP
	stlrb	w8, [x10]
	//NO_APP
	add	x29, sp, #32
	ldr	w9, [x9]
	ldr	w8, [x12]
	sub	x9, x11, x9
	ldr	x10, [x9]
	ldr	x10, [x10, x8, lsl #3]
	ldrb	w11, [x10, #24]
	cbnz	w11, .LBB16_6
// %bb.1:
	ldr	w11, [x10, #12]
	cbz	w11, .LBB16_15
// %bb.2:
	str	xzr, [x10, #16]
	//APP
	//NO_APP
	ldr	x11, [x9]
	ldr	x11, [x11, x8, lsl #3]
	ldr	w12, [x11, #8]
	sub	w12, w12, #1
	str	w12, [x11, #8]
	ldr	w12, [x11, #8]
	cbnz	w12, .LBB16_4
// %bb.3:
	ldrb	w12, [x11, #24]
	cbz	w12, .LBB16_12
.LBB16_4:
	ldr	w12, [x11, #8]
	tbnz	w12, #31, .LBB16_16
// %bb.5:
	str	wzr, [x10, #12]
.LBB16_6:
	//APP
	//NO_APP
	ldr	x9, [x9]
	ldr	x8, [x9, x8, lsl #3]
	ldr	w9, [x8, #8]
	sub	w9, w9, #1
	str	w9, [x8, #8]
	ldr	w9, [x8, #8]
	cbnz	w9, .LBB16_8
// %bb.7:
	ldrb	w9, [x8, #24]
	cbz	w9, .LBB16_10
.LBB16_8:
	ldr	w9, [x8, #8]
	tbnz	w9, #31, .LBB16_14
// %bb.9:
	ldp	x29, x30, [sp, #32]             // 16-byte Folded Reload
	ldr	x19, [sp, #48]                  // 8-byte Folded Reload
	add	sp, sp, #64
	retab
.LBB16_10:
	ldr	x9, [x8]
	//APP
	mrs	x10, TPIDRRO_EL0
	lsr	x10, x10, #56

	//NO_APP
	adrp	x11, :got:__preempt_disabled
	and	x10, x10, #0xffffffff
	lsl	x10, x10, #2
	mov	w13, #1
	ldr	x11, [x11, :got_lo12:__preempt_disabled]
	ldr	w12, [x11, x10]
	sub	w12, w12, #1
	str	w12, [x11, x10]
	str	w13, [x9, #4]
	ldr	w10, [x9, #8]
	cbz	w10, .LBB16_8
// %bb.11:
	str	x8, [x29, #24]                  // 8-byte Folded Spill
	mov	x19, x9
	bl	kernel_thread_preempt_enable
	ldr	x8, [x29, #24]                  // 8-byte Folded Reload
	str	wzr, [x19, #8]
	b	.LBB16_8
.LBB16_12:
	ldr	x12, [x11]
	//APP
	mrs	x13, TPIDRRO_EL0
	lsr	x13, x13, #56

	//NO_APP
	adrp	x14, :got:__preempt_disabled
	and	x13, x13, #0xffffffff
	lsl	x13, x13, #2
	mov	w16, #1
	ldr	x14, [x14, :got_lo12:__preempt_disabled]
	ldr	w15, [x14, x13]
	sub	w15, w15, #1
	str	w15, [x14, x13]
	str	w16, [x12, #4]
	ldr	w13, [x12, #8]
	cbz	w13, .LBB16_4
// %bb.13:
	str	x8, [x29, #24]                  // 8-byte Folded Spill
	mov	x19, x12
	str	x9, [sp, #16]                   // 8-byte Folded Spill
	stur	x10, [x29, #-8]                 // 8-byte Folded Spill
	str	x11, [sp, #8]                   // 8-byte Folded Spill
	bl	kernel_thread_preempt_enable
	ldp	x11, x9, [sp, #8]               // 16-byte Folded Reload
	ldur	x10, [x29, #-8]                 // 8-byte Folded Reload
	ldr	x8, [x29, #24]                  // 8-byte Folded Reload
	str	wzr, [x19, #8]
	b	.LBB16_4
.LBB16_14:
	str	wzr, [x8, #8]
	b	.LBB16_17
.LBB16_15:
	adrp	x0, .L.str.44
	add	x0, x0, :lo12:.L.str.44
	adrp	x1, .L.str.39
	add	x1, x1, :lo12:.L.str.39
	adrp	x3, .L__func__.arch_local_irq_restore
	add	x3, x3, :lo12:.L__func__.arch_local_irq_restore
	mov	w2, #80
	b	.LBB16_18
.LBB16_16:
	str	wzr, [x11, #8]
.LBB16_17:
	adrp	x0, .L.str.44
	add	x0, x0, :lo12:.L.str.44
	adrp	x1, .L.str.39
	add	x1, x1, :lo12:.L.str.39
	adrp	x3, .L__func__.__preempt_count_sub
	add	x3, x3, :lo12:.L__func__.__preempt_count_sub
	mov	w2, #154
.LBB16_18:
	bl	printk
	adrp	x0, .L.str.45
	add	x0, x0, :lo12:.L.str.45
	bl	panic
.Lfunc_end16:
	.size	dfa_irq_sche_unlock, .Lfunc_end16-dfa_irq_sche_unlock
                                        // -- End function
	.p2align	2                               // -- Begin function __raw_spin_lock_irqsave
	.type	__raw_spin_lock_irqsave,@function
__raw_spin_lock_irqsave:                // @__raw_spin_lock_irqsave
// %bb.0:
	pacib	x30, sp
	sub	sp, sp, #64
	adrp	x9, :got:liblinux_preempt_offset
	stp	x29, x30, [sp, #16]             // 16-byte Folded Spill
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	adrp	x10, :got:liblinux_preempt_key
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	//APP
	mrs	x8, TPIDR_EL0

	//NO_APP
	ldr	x9, [x9, :got_lo12:liblinux_preempt_offset]
	add	x29, sp, #16
	ldr	x10, [x10, :got_lo12:liblinux_preempt_key]
	ldr	w9, [x9]
	sub	x22, x8, x9
	ldr	w8, [x10]
	ldr	x10, [x22]
	ldr	x21, [x10, x8, lsl #3]
	ldrb	w10, [x21, #24]
	cbnz	w10, .LBB17_5
// %bb.1:
	ldr	w20, [x21, #12]
	cbnz	w20, .LBB17_6
// %bb.2:
	xpaci	x30
	mov	x19, x0
	str	x30, [x21, #16]
	ldr	x10, [x22]
	ldr	x10, [x10, x8, lsl #3]
	ldr	w11, [x10, #8]
	cbnz	w11, .LBB17_4
// %bb.3:
	ldrb	w11, [x10, #24]
	cbz	w11, .LBB17_15
.LBB17_4:
	ldr	w11, [x10, #8]
	mov	w12, #1
	add	w11, w11, #1
	str	w11, [x10, #8]
	//APP
	//NO_APP
	str	w12, [x21, #12]
	ldr	x9, [x22]
	ldr	x21, [x9, x8, lsl #3]
	b	.LBB17_7
.LBB17_5:
	mov	x19, x0
	mov	x20, xzr
	ldr	w8, [x21, #8]
	cbz	w8, .LBB17_8
	b	.LBB17_9
.LBB17_6:
	mov	x19, x0
.LBB17_7:
	cmp	w20, #0
	cset	w20, ne
	ldr	w8, [x21, #8]
	cbnz	w8, .LBB17_9
.LBB17_8:
	ldrb	w8, [x21, #24]
	cbz	w8, .LBB17_11
.LBB17_9:
	ldr	w9, [x21, #8]
	mov	x8, xzr
	mov	w10, #1
	add	w9, w9, #1
	str	w9, [x21, #8]
	//APP
	//NO_APP
	//APP
	prfm	pstl1strm, [x19]
.Ltmp87:
	ldaxr	w1, [x19]
	eor	w9, w1, w8
	cbnz	w9, .Ltmp88
	stxr	w9, w10, [x19]
	cbnz	w9, .Ltmp87

.Ltmp88:
	//NO_APP
	cbnz	w1, .LBB17_19
.LBB17_10:
	mov	x0, x20
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp, #16]             // 16-byte Folded Reload
	add	sp, sp, #64
	retab
.LBB17_11:
	ldr	x9, [x21]
	mov	w8, #2
	adrp	x22, :got:__preempt_disabled
	str	w8, [x9, #4]
	//APP
	//NO_APP
	//APP
	mrs	x10, TPIDRRO_EL0
	lsr	x10, x10, #56

	//NO_APP
	ldr	x22, [x22, :got_lo12:__preempt_disabled]
	ldr	w8, [x22, w10, uxtw #2]
	cmp	w8, #0
	b.gt	.LBB17_20
// %bb.12:
	ldr	w9, [x9, #4]
	cmp	w9, #3
	b.eq	.LBB17_20
// %bb.13:
	and	x9, x10, #0xffffffff
.LBB17_14:
	add	w8, w8, #1
	str	w8, [x22, x9, lsl #2]
	b	.LBB17_9
.LBB17_15:
	ldr	x13, [x10]
	mov	w11, #2
	str	w11, [x13, #4]
	adrp	x11, :got:__preempt_disabled
	//APP
	//NO_APP
	//APP
	mrs	x14, TPIDRRO_EL0
	lsr	x14, x14, #56

	//NO_APP
	ldr	x11, [x11, :got_lo12:__preempt_disabled]
	ldr	w12, [x11, w14, uxtw #2]
	cmp	w12, #0
	b.gt	.LBB17_21
// %bb.16:
	ldr	w13, [x13, #4]
	cmp	w13, #3
	b.eq	.LBB17_21
// %bb.17:
	and	x13, x14, #0xffffffff
.LBB17_18:
	add	w12, w12, #1
	str	w12, [x11, x13, lsl #2]
	b	.LBB17_4
.LBB17_19:
	mov	x0, x19
	bl	queued_spin_lock_slowpath
	b	.LBB17_10
.LBB17_20:
	bl	kernel_thread_preempt_disable
	//APP
	mrs	x9, TPIDRRO_EL0
	lsr	x9, x9, #56

	//NO_APP
	ldr	w8, [x22, w9, uxtw #2]
	and	x9, x9, #0xffffffff
	b	.LBB17_14
.LBB17_21:
	stp	x8, x10, [sp]                   // 16-byte Folded Spill
	bl	kernel_thread_preempt_disable
	adrp	x11, :got:__preempt_disabled
	ldr	x11, [x11, :got_lo12:__preempt_disabled]
	ldp	x8, x10, [sp]                   // 16-byte Folded Reload
	//APP
	mrs	x13, TPIDRRO_EL0
	lsr	x13, x13, #56

	//NO_APP
	ldr	w12, [x11, w13, uxtw #2]
	and	x13, x13, #0xffffffff
	b	.LBB17_18
.Lfunc_end17:
	.size	__raw_spin_lock_irqsave, .Lfunc_end17-__raw_spin_lock_irqsave
                                        // -- End function
	.type	hba_rpmb_dfa,@object            // @hba_rpmb_dfa
	.bss
	.globl	hba_rpmb_dfa
	.p2align	3
hba_rpmb_dfa:
	.xword	0
	.size	hba_rpmb_dfa, 8

	.type	.L.str,@object                  // @.str
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str:
	.asciz	"[DFA] index:%d, tag:%d, current:%lld\n"
	.size	.L.str, 38

	.type	.L.str.1,@object                // @.str.1
.L.str.1:
	.asciz	"[DFA] cmd[%x] tag[%d] is timeout which can't be found."
	.size	.L.str.1, 55

	.type	.L.str.2,@object                // @.str.2
.L.str.2:
	.asciz	"[DFA] cmd pending in the device. tag = %d\n"
	.size	.L.str.2, 43

	.type	.L.str.3,@object                // @.str.3
.L.str.3:
	.asciz	"[DFA] cmd at tag %d not pending in the device\n"
	.size	.L.str.3, 47

	.type	.L.str.4,@object                // @.str.4
.L.str.4:
	.asciz	"[DFA] cmd at tag=%d is cleared, err:%d\n"
	.size	.L.str.4, 40

	.type	.L.str.5,@object                // @.str.5
.L.str.5:
	.asciz	"[DFA] no response from device. tag:%d, err:%d\n"
	.size	.L.str.5, 47

	.type	.L.str.6,@object                // @.str.6
.L.str.6:
	.asciz	"[DFA] issued tag = %d, err %d\n"
	.size	.L.str.6, 31

	.type	.L.str.7,@object                // @.str.7
.L.str.7:
	.asciz	"UFS Host state=%d\n"
	.size	.L.str.7, 19

	.type	.L.str.8,@object                // @.str.8
.L.str.8:
	.asciz	"saved_err=0x%x, saved_uic_err=0x%x\n"
	.size	.L.str.8, 36

	.type	.L.str.9,@object                // @.str.9
.L.str.9:
	.asciz	"Device power mode=%d, UIC link state=%d\n"
	.size	.L.str.9, 41

	.type	.L.str.10,@object               // @.str.10
.L.str.10:
	.asciz	"PM in progress=%d, sys. suspended=%d\n"
	.size	.L.str.10, 38

	.type	.L.str.11,@object               // @.str.11
.L.str.11:
	.asciz	"Auto BKOPS=%d, Host self-block=%d\n"
	.size	.L.str.11, 35

	.type	.L.str.12,@object               // @.str.12
.L.str.12:
	.asciz	"Clk gate=%d\n"
	.size	.L.str.12, 13

	.type	.L.str.13,@object               // @.str.13
.L.str.13:
	.asciz	"error handling flags=0x%x, req. abort count=%d\n"
	.size	.L.str.13, 48

	.type	.L.str.14,@object               // @.str.14
.L.str.14:
	.asciz	"hba->ufs_version=0x%x, Host capabilities=0x%x, caps=0x%x\n"
	.size	.L.str.14, 58

	.type	.L.str.15,@object               // @.str.15
.L.str.15:
	.asciz	"quirks=0x%x, dev. quirks=0x%x\n"
	.size	.L.str.15, 31

	.type	.L.str.16,@object               // @.str.16
.L.str.16:
	.asciz	"UFS dev info: %.8s %.16s rev %.4s\n"
	.size	.L.str.16, 35

	.type	.L.str.17,@object               // @.str.17
.L.str.17:
	.asciz	"outstanding:%u - 0x%lx\n"
	.size	.L.str.17, 24

	.type	.L.str.18,@object               // @.str.18
.L.str.18:
	.asciz	"dfa_inflts:%d\n"
	.size	.L.str.18, 15

	.type	.L.str.19,@object               // @.str.19
.L.str.19:
	.asciz	"dfa reset:%d\n"
	.size	.L.str.19, 14

	.type	.L.str.20,@object               // @.str.20
.L.str.20:
	.asciz	"dfa blocked:%d\n"
	.size	.L.str.20, 16

	.type	.L.str.21,@object               // @.str.21
.L.str.21:
	.asciz	"clk: %s, rate: %u\n"
	.size	.L.str.21, 19

	.type	.L.str.22,@object               // @.str.22
.L.str.22:
	.asciz	"[DFA] cmd at tag:%u already completed, outstanding:0x%lx\n"
	.size	.L.str.22, 58

	.type	.L.str.23,@object               // @.str.23
.L.str.23:
	.asciz	"[DFA] try to abort W-LUN\n"
	.size	.L.str.23, 26

	.type	.L.str.24,@object               // @.str.24
.L.str.24:
	.asciz	"[DFA] Device abort task at tag %u\n"
	.size	.L.str.24, 35

	.type	.L.str.25,@object               // @.str.25
.L.str.25:
	.asciz	"[DFA] failed with err %d\n"
	.size	.L.str.25, 26

	.type	.L.str.26,@object               // @.str.26
.L.str.26:
	.asciz	"\0013dfa_dump_fw_log memcpy_s fail\n"
	.size	.L.str.26, 33

	.type	.L.str.27,@object               // @.str.27
.L.str.27:
	.asciz	"\0013[%s]hba err, stop print dfa log\n"
	.size	.L.str.27, 35

	.type	.L__func__.dfa_dump_for_rpmb,@object // @__func__.dfa_dump_for_rpmb
.L__func__.dfa_dump_for_rpmb:
	.asciz	"dfa_dump_for_rpmb"
	.size	.L__func__.dfa_dump_for_rpmb, 18

	.type	.L.str.28,@object               // @.str.28
.L.str.28:
	.asciz	"\0013[%s]not dfa, stop print dfa log\n"
	.size	.L.str.28, 35

	.type	.L.str.29,@object               // @.str.29
.L.str.29:
	.asciz	"\0013%s, hba NULL\n"
	.size	.L.str.29, 16

	.type	.L__func__.dfa_schedule_eh,@object // @__func__.dfa_schedule_eh
.L__func__.dfa_schedule_eh:
	.asciz	"dfa_schedule_eh"
	.size	.L__func__.dfa_schedule_eh, 16

	.type	.L.str.30,@object               // @.str.30
.L.str.30:
	.asciz	"%s, in reset\n"
	.size	.L.str.30, 14

	.type	.L.str.31,@object               // @.str.31
.L.str.31:
	.asciz	"%s, queue dhba->eh_worker fail\n"
	.size	.L.str.31, 32

	.type	.L.str.32,@object               // @.str.32
.L.str.32:
	.asciz	"%s: queue hba->eh_worker failed !\n"
	.size	.L.str.32, 35

	.type	.L__func__.dfa_force_reset_sync,@object // @__func__.dfa_force_reset_sync
.L__func__.dfa_force_reset_sync:
	.asciz	"dfa_force_reset_sync"
	.size	.L__func__.dfa_force_reset_sync, 21

	.type	.L.str.33,@object               // @.str.33
.L.str.33:
	.asciz	"dfa reset timer woker, work doing %d.\n"
	.size	.L.str.33, 39

	.type	.L.str.34,@object               // @.str.34
.L.str.34:
	.asciz	"dfa reset timer woker, wrong status %d.\n"
	.size	.L.str.34, 41

	.type	.L.str.35,@object               // @.str.35
.L.str.35:
	.asciz	"[DFA] send pwrdown mode failed\n"
	.size	.L.str.35, 32

	.type	.L.str.36,@object               // @.str.36
.L.str.36:
	.asciz	"[DFA] wait DFA_CPU_PD timeout, val:0x%x\n"
	.size	.L.str.36, 41

	.type	.L.str.37,@object               // @.str.37
.L.str.37:
	.asciz	"[DFA] send pwr active mode failed\n"
	.size	.L.str.37, 35

	.type	.L.str.38,@object               // @.str.38
.L.str.38:
	.asciz	"[DFA], abort lun:%d, tag:%d, func:%u\n"
	.size	.L.str.38, 38

	.type	.L.str.39,@object               // @.str.39
.L.str.39:
	.asciz	"ldk"
	.size	.L.str.39, 4

	.type	.L__func__.dfa_exec_tm_cmd,@object // @__func__.dfa_exec_tm_cmd
.L__func__.dfa_exec_tm_cmd:
	.asciz	"dfa_exec_tm_cmd"
	.size	.L__func__.dfa_exec_tm_cmd, 16

	.type	.L.str.40,@object               // @.str.40
.L.str.40:
	.asciz	"%s: failed, ocs = 0x%x\n"
	.size	.L.str.40, 24

	.type	.L.str.41,@object               // @.str.41
.L.str.41:
	.asciz	"%s timedout\n"
	.size	.L.str.41, 13

	.type	.L.str.42,@object               // @.str.42
.L.str.42:
	.asciz	"[DFA] queue dhba->eh_worker fail\n"
	.size	.L.str.42, 34

	.type	__init_completion.__key,@object // @__init_completion.__key
	.local	__init_completion.__key
	.comm	__init_completion.__key,1,1
	.type	.L.str.43,@object               // @.str.43
.L.str.43:
	.asciz	"&x->wait"
	.size	.L.str.43, 9

	.type	.L.str.44,@object               // @.str.44
.L.str.44:
	.asciz	"BUG: failure at %s:%d/%s()!\n"
	.size	.L.str.44, 29

	.type	.L__func__.arch_local_irq_restore,@object // @__func__.arch_local_irq_restore
.L__func__.arch_local_irq_restore:
	.asciz	"arch_local_irq_restore"
	.size	.L__func__.arch_local_irq_restore, 23

	.type	.L.str.45,@object               // @.str.45
.L.str.45:
	.asciz	"BUG!"
	.size	.L.str.45, 5

	.type	.L__func__.__preempt_count_sub,@object // @__func__.__preempt_count_sub
.L__func__.__preempt_count_sub:
	.asciz	"__preempt_count_sub"
	.size	.L__func__.__preempt_count_sub, 20

	.type	.L.str.46,@object               // @.str.46
.L.str.46:
	.asciz	"[DFA] skip abort. tag %d failed earlier\n"
	.size	.L.str.46, 41

	.type	.L.str.47,@object               // @.str.47
.L.str.47:
	.asciz	"[DFA] cmd found in sq. dhq=%d, tag=%d\n"
	.size	.L.str.47, 39

	.type	.L.str.48,@object               // @.str.48
.L.str.48:
	.asciz	"[DFA] device abort failed %d\n"
	.size	.L.str.48, 30

	.type	.L.str.49,@object               // @.str.49
.L.str.49:
	.asciz	"[DFA] abort entry id:%u tag:%d\n"
	.size	.L.str.49, 32

	.type	.L.str.50,@object               // @.str.50
.L.str.50:
	.asciz	"DFA FW log print start\n"
	.size	.L.str.50, 24

	.type	.L.str.51,@object               // @.str.51
.L.str.51:
	.asciz	"\0013"
	.size	.L.str.51, 3

	.type	.L.str.52,@object               // @.str.52
.L.str.52:
	.asciz	"DFA FW log:"
	.size	.L.str.52, 12

	.type	.L.str.53,@object               // @.str.53
.L.str.53:
	.asciz	"DFA FW log print end\n"
	.size	.L.str.53, 22

	.type	.L.str.54,@object               // @.str.54
.L.str.54:
	.asciz	"[DFA] QUE_PROC %u SQH:0x%08x SQT:0x%08x CQH:0x%08x CQT:0x%08x CQIE:0x%08x CQIS:0x%08x\n"
	.size	.L.str.54, 87

	.type	.L.str.55,@object               // @.str.55
.L.str.55:
	.asciz	"[DFA] skip reset before ufs init completed\n"
	.size	.L.str.55, 44

	.type	.L.str.56,@object               // @.str.56
.L.str.56:
	.asciz	"[DFA] in reset, skip this one\n"
	.size	.L.str.56, 31

	.type	.L.str.57,@object               // @.str.57
.L.str.57:
	.asciz	"[DFA] reset ++ block_requests\n"
	.size	.L.str.57, 31

	.type	.L__func__.dfa_reset_directly,@object // @__func__.dfa_reset_directly
.L__func__.dfa_reset_directly:
	.asciz	"dfa_reset_directly"
	.size	.L__func__.dfa_reset_directly, 19

	.type	.L.str.58,@object               // @.str.58
.L.str.58:
	.asciz	"[DFA] reset -- unblock_requests\n"
	.size	.L.str.58, 33

	.type	.L.str.59,@object               // @.str.59
.L.str.59:
	.asciz	"dfa_ufs_reset enter\n"
	.size	.L.str.59, 21

	.type	.L.str.60,@object               // @.str.60
.L.str.60:
	.asciz	"dfa_ufs_reset exit\n"
	.size	.L.str.60, 20

	.type	.L.str.61,@object               // @.str.61
.L.str.61:
	.asciz	"%s: failed with err %d\n"
	.size	.L.str.61, 24

	.type	.L__func__.dfa_send_request_sense,@object // @__func__.dfa_send_request_sense
.L__func__.dfa_send_request_sense:
	.asciz	"dfa_send_request_sense"
	.size	.L__func__.dfa_send_request_sense, 23

	.type	.L__const.dfa_send_scsi_ssu.cmd,@object // @__const.dfa_send_scsi_ssu.cmd
	.section	.rodata,"a",@progbits
.L__const.dfa_send_scsi_ssu.cmd:
	.asciz	"\033\000\000\000\000"
	.size	.L__const.dfa_send_scsi_ssu.cmd, 6

	.type	.L.str.62,@object               // @.str.62
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str.62:
	.asciz	"[DFA] sdp get failed\n"
	.size	.L.str.62, 22

	.type	.L.str.63,@object               // @.str.63
.L.str.63:
	.asciz	"[DFA] sdp NULL\n"
	.size	.L.str.63, 16

	.type	.L.str.64,@object               // @.str.64
.L.str.64:
	.asciz	"[DFA] sense buffer alloc failed\n"
	.size	.L.str.64, 33

	.type	.L.str.65,@object               // @.str.65
.L.str.65:
	.asciz	"[DFA] emergency ssu pwr_mode %u ret:%d\n"
	.size	.L.str.65, 40

	.ident	"OHOS (BiSheng Mobile STD 203.2.0.B048) clang version 15.0.4 (llvm-project 911c6ef03e04)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym __init_completion.__key

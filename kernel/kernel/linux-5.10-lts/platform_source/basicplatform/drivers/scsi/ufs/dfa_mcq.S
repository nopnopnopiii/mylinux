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
	.file	"dfa_mcq.c"
	.globl	dfa_set_sdev                    // -- Begin function dfa_set_sdev
	.p2align	2
	.type	dfa_set_sdev,@function
dfa_set_sdev:                           // @dfa_set_sdev
// %bb.0:
	mov	w9, #9360
	ldr	x8, [x0]
	ldrb	w9, [x8, x9]
	cbnz	w9, .LBB0_2
.LBB0_1:
	ret
.LBB0_2:
	ldr	x9, [x0, #120]
	cmp	x9, #3
	b.ne	.LBB0_1
// %bb.3:
	adrp	x9, dfa_sdev
	add	x8, x8, #2320
	adrp	x10, dfa_hba
	str	x0, [x9, :lo12:dfa_sdev]
	str	x8, [x10, :lo12:dfa_hba]
	ret
.Lfunc_end0:
	.size	dfa_set_sdev, .Lfunc_end0-dfa_set_sdev
                                        // -- End function
	.globl	is_dfa_ftl_inf                  // -- Begin function is_dfa_ftl_inf
	.p2align	2
	.type	is_dfa_ftl_inf,@function
is_dfa_ftl_inf:                         // @is_dfa_ftl_inf
// %bb.0:
	adrp	x8, dfa_hba
	ldr	x8, [x8, :lo12:dfa_hba]
	cbz	x8, .LBB1_2
// %bb.1:
	mov	w9, #7128
	ldrb	w8, [x8, x9]
	cmp	w8, #1
	cset	w0, eq
	ret
.LBB1_2:
	mov	w0, wzr
	ret
.Lfunc_end1:
	.size	is_dfa_ftl_inf, .Lfunc_end1-is_dfa_ftl_inf
                                        // -- End function
	.globl	get_dfa_work_mode               // -- Begin function get_dfa_work_mode
	.p2align	2
	.type	get_dfa_work_mode,@function
get_dfa_work_mode:                      // @get_dfa_work_mode
// %bb.0:
	mov	w8, #7128
	ldrb	w0, [x0, x8]
	ret
.Lfunc_end2:
	.size	get_dfa_work_mode, .Lfunc_end2-get_dfa_work_mode
                                        // -- End function
	.globl	dfa_get_base_addr               // -- Begin function dfa_get_base_addr
	.p2align	2
	.type	dfa_get_base_addr,@function
dfa_get_base_addr:                      // @dfa_get_base_addr
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	mov	x20, x1
	mov	x19, x0
	mov	x0, x1
	mov	w1, #5
	mov	x29, sp
	bl	of_iomap
	str	x0, [x19, #7048]
	cbz	x0, .LBB3_4
// %bb.1:
	mov	x0, x20
	mov	w1, #6
	bl	of_iomap
	str	x0, [x19, #7056]
	cbz	x0, .LBB3_5
// %bb.2:
	mov	w0, wzr
.LBB3_3:
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.LBB3_4:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str
	add	x1, x1, :lo12:.L.str
	bl	_dev_err
	b	.LBB3_6
.LBB3_5:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.1
	add	x1, x1, :lo12:.L.str.1
	bl	_dev_err
	ldr	x0, [x19, #7048]
	bl	iounmap
.LBB3_6:
	mov	w0, #-12
	b	.LBB3_3
.Lfunc_end3:
	.size	dfa_get_base_addr, .Lfunc_end3-dfa_get_base_addr
                                        // -- End function
	.globl	dfa_link_startup                // -- Begin function dfa_link_startup
	.p2align	2
	.type	dfa_link_startup,@function
dfa_link_startup:                       // @dfa_link_startup
// %bb.0:
	pacib	x30, sp
	sub	sp, sp, #48
	mov	w8, #4148
	mov	x10, #5
	str	x19, [sp, #32]                  // 8-byte Folded Spill
	mov	x19, x0
	mov	x9, #4294967297
	add	x8, x0, x8
	movk	x10, #5, lsl #32
	ldr	x0, [x0, #96]
	adrp	x7, .L.str.6
	add	x7, x7, :lo12:.L.str.6
	adrp	x1, .L.str.7
	add	x1, x1, :lo12:.L.str.7
	adrp	x2, .L__func__.dfa_link_startup
	add	x2, x2, :lo12:.L__func__.dfa_link_startup
	mov	w3, #1
	mov	w4, #1
	mov	w5, #1
	mov	w6, #1
	stp	x29, x30, [sp, #16]             // 16-byte Folded Spill
	add	x29, sp, #16
	stp	x9, x9, [x8]
	str	x10, [x8, #16]
	str	wzr, [x19, #4172]
	str	wzr, [sp, #8]
	str	x7, [sp]
	bl	_dev_err
	mov	x0, x19
	mov	w1, wzr
	bl	dfa_uie_init
	cbnz	w0, .LBB4_2
// %bb.1:
	ldp	x29, x30, [sp, #16]             // 16-byte Folded Reload
	ldr	x19, [sp, #32]                  // 8-byte Folded Reload
	add	sp, sp, #48
	retab
.LBB4_2:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.8
	add	x1, x1, :lo12:.L.str.8
	bl	_dev_err
	adrp	x0, .L.str.9
	add	x0, x0, :lo12:.L.str.9
	adrp	x1, .L.str.10
	add	x1, x1, :lo12:.L.str.10
	adrp	x3, .L__func__.dfa_link_startup
	add	x3, x3, :lo12:.L__func__.dfa_link_startup
	mov	w2, #183
	bl	printk
	adrp	x0, .L.str.11
	add	x0, x0, :lo12:.L.str.11
	bl	panic
.Lfunc_end4:
	.size	dfa_link_startup, .Lfunc_end4-dfa_link_startup
                                        // -- End function
	.globl	dfa_get_dev_cmd_tag             // -- Begin function dfa_get_dev_cmd_tag
	.p2align	2
	.type	dfa_get_dev_cmd_tag,@function
dfa_get_dev_cmd_tag:                    // @dfa_get_dev_cmd_tag
// %bb.0:
	ldr	x8, [x0, #7088]
	tbz	w8, #15, .LBB5_2
// %bb.1:
	mov	w0, wzr
	ret
.LBB5_2:
	mov	w8, #7088
	add	x8, x0, x8
	//APP
	// atomic64_fetch_or_acquire
	prfm	pstl1strm, [x8]
.Ltmp0:
	ldaxr	x9, [x8]
	orr	x10, x9, #0x8000
	stxr	w11, x10, [x8]
	cbnz	w11, .Ltmp0

	//NO_APP
	tbz	w9, #15, .LBB5_4
// %bb.3:
	mov	w0, wzr
	ret
.LBB5_4:
	mov	w8, #15
	mov	w9, #7120
	add	x9, x0, x9
	mov	w0, #1
	str	w8, [x1]
	//APP
	// atomic_add
	prfm	pstl1strm, [x9]
.Ltmp1:
	ldxr	w8, [x9]
	add	w8, w8, #1
	stxr	w10, w8, [x9]
	cbnz	w10, .Ltmp1

	//NO_APP
	ret
.Lfunc_end5:
	.size	dfa_get_dev_cmd_tag, .Lfunc_end5-dfa_get_dev_cmd_tag
                                        // -- End function
	.globl	dfa_put_dev_cmd_tag             // -- Begin function dfa_put_dev_cmd_tag
	.p2align	2
	.type	dfa_put_dev_cmd_tag,@function
dfa_put_dev_cmd_tag:                    // @dfa_put_dev_cmd_tag
// %bb.0:
	mov	w8, #7088
	mov	w9, #32768
	add	x8, x0, x8
	mov	w10, #7120
	//APP
	// atomic64_fetch_andnot_release
	prfm	pstl1strm, [x8]
.Ltmp2:
	ldxr	x12, [x8]
	bic	x13, x12, x9
	stlxr	w14, x13, [x8]
	cbnz	w14, .Ltmp2

	//NO_APP
	add	x10, x0, x10
	mov	w11, #1
	//APP
	// atomic_sub
	prfm	pstl1strm, [x10]
.Ltmp3:
	ldxr	w8, [x10]
	sub	w8, w8, w11
	stxr	w9, w8, [x10]
	cbnz	w9, .Ltmp3

	//NO_APP
	ret
.Lfunc_end6:
	.size	dfa_put_dev_cmd_tag, .Lfunc_end6-dfa_put_dev_cmd_tag
                                        // -- End function
	.globl	dfa_inflt_req_clear             // -- Begin function dfa_inflt_req_clear
	.p2align	2
	.type	dfa_inflt_req_clear,@function
dfa_inflt_req_clear:                    // @dfa_inflt_req_clear
// %bb.0:
	cmp	w1, #15
	b.eq	.LBB7_4
// %bb.1:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	add	w8, w1, #63
	cmp	w1, #0
	csel	w8, w8, w1, lt
	mov	w11, #7088
	asr	w9, w8, #6
	and	w8, w8, #0xffffffc0
	sub	w8, w1, w8
	str	x19, [sp, #16]                  // 8-byte Folded Spill
	add	x10, x0, w9, sxtw #3
	lsr	w9, w8, #6
	add	x10, x10, x11
	mov	w12, #1
	mov	w2, w1
	mov	x19, x0
	ldr	x11, [x10, w9, uxtw #3]
	lsl	x8, x12, x8
	mov	x29, sp
	tst	x11, x8
	b.eq	.LBB7_5
// %bb.2:
	add	x9, x10, x9, lsl #3
	//APP
	// atomic64_fetch_andnot
	prfm	pstl1strm, [x9]
.Ltmp4:
	ldxr	x10, [x9]
	bic	x11, x10, x8
	stlxr	w12, x11, [x9]
	cbnz	w12, .Ltmp4
	dmb	ish
	//NO_APP
	tst	x10, x8
	b.eq	.LBB7_5
.LBB7_3:
	mov	w8, #7120
	mov	w9, #1
	add	x8, x19, x8
	//APP
	// atomic_sub
	prfm	pstl1strm, [x8]
.Ltmp5:
	ldxr	w10, [x8]
	sub	w10, w10, w9
	stxr	w11, w10, [x8]
	cbnz	w11, .Ltmp5

	//NO_APP
	ldr	x19, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	autibsp
.LBB7_4:
	ret
.LBB7_5:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.12
	add	x1, x1, :lo12:.L.str.12
	bl	_dev_err
	b	.LBB7_3
.Lfunc_end7:
	.size	dfa_inflt_req_clear, .Lfunc_end7-dfa_inflt_req_clear
                                        // -- End function
	.globl	dfa_mcq_stop_run_sq             // -- Begin function dfa_mcq_stop_run_sq
	.p2align	2
	.type	dfa_mcq_stop_run_sq,@function
dfa_mcq_stop_run_sq:                    // @dfa_mcq_stop_run_sq
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	ldr	x8, [x0, #48]
	stp	x24, x23, [sp, #16]             // 16-byte Folded Spill
	ldr	w9, [x0, #40]
	mov	w23, #20
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	mov	w19, w1
	madd	x8, x9, x23, x8
	mov	w9, #5152
	mov	x21, x0
	and	w20, w1, #0x1
	add	x8, x8, x9
	//APP
.Ltmp6:
	ldr	w8, [x8]
.Ltmp7:
	.section	.altinstructions,"a",@progbits
.Ltmp8:
	.word	.Ltmp6-.Ltmp8
.Ltmp10:
	.word	.Ltmp9-.Ltmp10
	.hword	1
	.byte	.Ltmp7-.Ltmp6
	.byte	.Ltmp11-.Ltmp9
	.text

	.text	1
.Ltmp9:
	ldar	w8, [x8]
.Ltmp11:
.Ltmp12:
.org (.Ltmp12-(.Ltmp11-.Ltmp9))+(.Ltmp7-.Ltmp6), 0
.Ltmp13:
.org (.Ltmp13-(.Ltmp7-.Ltmp6))+(.Ltmp11-.Ltmp9), 0
	.text


	//NO_APP
	mov	w10, w8
	//APP
	dmb	oshld
	//NO_APP
	bfxil	w8, w1, #0, #1
	//APP
	eor	x10, x10, x10
.Ltmp14:
	cbnz	x10, .Ltmp14
	//NO_APP
	//APP
	dmb	oshst
	//NO_APP
	ldr	x10, [x0, #48]
	ldr	w11, [x0, #40]
	nop
	madd	x10, x11, x23, x10
	add	x9, x10, x9
	//APP
	str	w8, [x9]
	//NO_APP
	bl	ktime_get
	mov	x22, x0
	bl	ktime_get
	ldr	x8, [x21, #48]
	ldr	w9, [x21, #40]
	nop
	madd	x8, x9, x23, x8
	mov	w9, #5160
	add	x8, x8, x9
	//APP
.Ltmp15:
	ldr	w8, [x8]
.Ltmp16:
	.section	.altinstructions,"a",@progbits
.Ltmp17:
	.word	.Ltmp15-.Ltmp17
.Ltmp19:
	.word	.Ltmp18-.Ltmp19
	.hword	1
	.byte	.Ltmp16-.Ltmp15
	.byte	.Ltmp20-.Ltmp18
	.text

	.text	1
.Ltmp18:
	ldar	w8, [x8]
.Ltmp20:
.Ltmp21:
.org (.Ltmp21-(.Ltmp20-.Ltmp18))+(.Ltmp16-.Ltmp15), 0
.Ltmp22:
.org (.Ltmp22-(.Ltmp16-.Ltmp15))+(.Ltmp20-.Ltmp18), 0
	.text


	//NO_APP
	//APP
	dmb	oshld
	//NO_APP
	mov	w8, w8
	//APP
	eor	x9, x8, x8
.Ltmp23:
	cbnz	x9, .Ltmp23
	//NO_APP
	tbnz	w8, #0, .LBB8_4
// %bb.1:
	mov	w8, #51712
	mov	w23, #20
	movk	w8, #15258, lsl #16
	mov	w24, #5160
	add	x22, x22, x8
.LBB8_2:                                // =>This Inner Loop Header: Depth=1
	cmp	x0, x22
	b.gt	.LBB8_9
// %bb.3:                               //   in Loop: Header=BB8_2 Depth=1
	mov	w0, #42950
	bl	__const_udelay
	bl	ktime_get
	ldr	x8, [x21, #48]
	ldr	w9, [x21, #40]
	nop
	madd	x8, x9, x23, x8
	add	x8, x8, x24
	//APP
.Ltmp24:
	ldr	w8, [x8]
.Ltmp25:
	.section	.altinstructions,"a",@progbits
.Ltmp26:
	.word	.Ltmp24-.Ltmp26
.Ltmp28:
	.word	.Ltmp27-.Ltmp28
	.hword	1
	.byte	.Ltmp25-.Ltmp24
	.byte	.Ltmp29-.Ltmp27
	.text

	.text	1
.Ltmp27:
	ldar	w8, [x8]
.Ltmp29:
.Ltmp30:
.org (.Ltmp30-(.Ltmp29-.Ltmp27))+(.Ltmp25-.Ltmp24), 0
.Ltmp31:
.org (.Ltmp31-(.Ltmp25-.Ltmp24))+(.Ltmp29-.Ltmp27), 0
	.text


	//NO_APP
	//APP
	dmb	oshld
	//NO_APP
	mov	w8, w8
	//APP
	eor	x9, x8, x8
.Ltmp32:
	cbnz	x9, .Ltmp32
	//NO_APP
	tbz	w8, #0, .LBB8_2
.LBB8_4:
	//APP
	dmb	oshst
	//NO_APP
	mov	w10, #20
	ldr	x8, [x21, #48]
	ldr	w9, [x21, #40]
	nop
	madd	x8, x9, x10, x8
	mov	w9, #5160
	add	x8, x8, x9
	mov	w9, #1
	//APP
	str	w9, [x8]
	//NO_APP
	ldr	x8, [x21, #48]
	ldr	w9, [x21, #40]
	nop
	madd	x8, x9, x10, x8
	mov	w9, #5156
	add	x8, x8, x9
	//APP
.Ltmp33:
	ldr	w3, [x8]
.Ltmp34:
	.section	.altinstructions,"a",@progbits
.Ltmp35:
	.word	.Ltmp33-.Ltmp35
.Ltmp37:
	.word	.Ltmp36-.Ltmp37
	.hword	1
	.byte	.Ltmp34-.Ltmp33
	.byte	.Ltmp38-.Ltmp36
	.text

	.text	1
.Ltmp36:
	ldar	w3, [x8]
.Ltmp38:
.Ltmp39:
.org (.Ltmp39-(.Ltmp38-.Ltmp36))+(.Ltmp34-.Ltmp33), 0
.Ltmp40:
.org (.Ltmp40-(.Ltmp34-.Ltmp33))+(.Ltmp38-.Ltmp36), 0
	.text


	//NO_APP
	mov	w8, w3
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp41:
	cbnz	x8, .Ltmp41
	//NO_APP
	tbz	w19, #0, .LBB8_6
// %bb.5:
	cmp	w3, #1
	b.eq	.LBB8_8
.LBB8_6:
	tbnz	w19, #0, .LBB8_10
// %bb.7:
	cbnz	w3, .LBB8_10
.LBB8_8:
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	retab
.LBB8_9:
	ldr	w3, [x21, #36]
	adrp	x0, .L.str.13
	add	x0, x0, :lo12:.L.str.13
	adrp	x1, .L__func__.dfa_mcq_stop_run_sq
	add	x1, x1, :lo12:.L__func__.dfa_mcq_stop_run_sq
	b	.LBB8_11
.LBB8_10:
	adrp	x0, .L.str.72
	add	x0, x0, :lo12:.L.str.72
	adrp	x1, .L__func__.dfa_mcq_check_stop_run_status
	add	x1, x1, :lo12:.L__func__.dfa_mcq_check_stop_run_status
.LBB8_11:
	mov	w2, w20
	bl	printk
	b	.LBB8_8
.Lfunc_end8:
	.size	dfa_mcq_stop_run_sq, .Lfunc_end8-dfa_mcq_stop_run_sq
                                        // -- End function
	.globl	dfa_mcq_transfer_req_compl_all  // -- Begin function dfa_mcq_transfer_req_compl_all
	.p2align	2
	.type	dfa_mcq_transfer_req_compl_all,@function
dfa_mcq_transfer_req_compl_all:         // @dfa_mcq_transfer_req_compl_all
// %bb.0:
	pacib	x30, sp
	sub	sp, sp, #112
	stp	x29, x30, [sp, #16]             // 16-byte Folded Spill
	add	x29, sp, #16
	stp	x28, x27, [sp, #32]             // 16-byte Folded Spill
	stp	x26, x25, [sp, #48]             // 16-byte Folded Spill
	stp	x24, x23, [sp, #64]             // 16-byte Folded Spill
	stp	x22, x21, [sp, #80]             // 16-byte Folded Spill
	stp	x20, x19, [sp, #96]             // 16-byte Folded Spill
	ldr	w8, [x0, #7120]
	cbnz	w8, .LBB9_2
.LBB9_1:
	ldp	x20, x19, [sp, #96]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #80]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #64]             // 16-byte Folded Reload
	ldp	x26, x25, [sp, #48]             // 16-byte Folded Reload
	ldp	x28, x27, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp, #16]             // 16-byte Folded Reload
	add	sp, sp, #112
	retab
.LBB9_2:
	mov	x19, x0
	mov	w20, w1
	ldr	x0, [x0, #96]
	adrp	x1, .L.str.14
	add	x1, x1, :lo12:.L.str.14
	ldr	w2, [x19, #7120]
	bl	_dev_err
	tbnz	w20, #0, .LBB9_19
// %bb.3:
	ldr	w8, [x19, #7080]
	cbz	w8, .LBB9_1
// %bb.4:
	adrp	x8, :got:liblinux_preempt_offset
	adrp	x9, :got:liblinux_preempt_key
	adrp	x23, :got:__preempt_disabled
	mov	x21, xzr
	mov	x22, xzr
	//APP
	mrs	x10, TPIDR_EL0

	//NO_APP
	ldr	x8, [x8, :got_lo12:liblinux_preempt_offset]
	mov	w27, #1
	ldr	x9, [x9, :got_lo12:liblinux_preempt_key]
	ldr	x23, [x23, :got_lo12:__preempt_disabled]
	ldr	w8, [x8]
	ldr	w24, [x9]
	sub	x25, x10, x8
.LBB9_5:                                // =>This Inner Loop Header: Depth=1
	ldr	x8, [x25]
	ldr	x28, [x19, #7072]
	ldr	x26, [x8, x24, lsl #3]
	ldr	w8, [x26, #8]
	cbnz	w8, .LBB9_7
// %bb.6:                               //   in Loop: Header=BB9_5 Depth=1
	ldrb	w8, [x26, #24]
	cbz	w8, .LBB9_12
.LBB9_7:                                //   in Loop: Header=BB9_5 Depth=1
	ldr	w9, [x26, #8]
	add	x20, x28, x21
	mov	x8, xzr
	add	x10, x20, #68
	add	w9, w9, #1
	str	w9, [x26, #8]
	//APP
	//NO_APP
	//APP
	prfm	pstl1strm, [x10]
.Ltmp42:
	ldaxr	w1, [x10]
	eor	w9, w1, w8
	cbnz	w9, .Ltmp43
	stxr	w9, w27, [x10]
	cbnz	w9, .Ltmp42

.Ltmp43:
	//NO_APP
	cbnz	w1, .LBB9_17
.LBB9_8:                                //   in Loop: Header=BB9_5 Depth=1
	mov	x0, x19
	mov	x1, x20
	bl	dfa_mcq_transfer_req_compl
	add	x9, x28, x21
	mov	w8, wzr
	add	x9, x9, #68
	//APP
	stlrb	w8, [x9]
	//NO_APP
	//APP
	//NO_APP
	ldr	x8, [x25]
	ldr	x20, [x8, x24, lsl #3]
	ldr	w8, [x20, #8]
	sub	w8, w8, #1
	str	w8, [x20, #8]
	ldr	w8, [x20, #8]
	cbnz	w8, .LBB9_10
// %bb.9:                               //   in Loop: Header=BB9_5 Depth=1
	ldrb	w8, [x20, #24]
	cbz	w8, .LBB9_15
.LBB9_10:                               //   in Loop: Header=BB9_5 Depth=1
	ldr	w8, [x20, #8]
	tbnz	w8, #31, .LBB9_43
// %bb.11:                              //   in Loop: Header=BB9_5 Depth=1
	ldr	w8, [x19, #7080]
	add	x22, x22, #1
	add	x21, x21, #80
	cmp	x22, x8
	b.lo	.LBB9_5
	b	.LBB9_1
.LBB9_12:                               //   in Loop: Header=BB9_5 Depth=1
	ldr	x10, [x26]
	mov	w8, #2
	str	w8, [x10, #4]
	//APP
	//NO_APP
	//APP
	mrs	x9, TPIDRRO_EL0
	lsr	x9, x9, #56

	//NO_APP
	ldr	w8, [x23, w9, uxtw #2]
	cmp	w8, #0
	b.gt	.LBB9_18
// %bb.13:                              //   in Loop: Header=BB9_5 Depth=1
	ldr	w10, [x10, #4]
	cmp	w10, #3
	b.eq	.LBB9_18
.LBB9_14:                               //   in Loop: Header=BB9_5 Depth=1
	and	x9, x9, #0xffffffff
	add	w8, w8, #1
	str	w8, [x23, x9, lsl #2]
	b	.LBB9_7
.LBB9_15:                               //   in Loop: Header=BB9_5 Depth=1
	ldr	x26, [x20]
	//APP
	mrs	x8, TPIDRRO_EL0
	lsr	x8, x8, #56

	//NO_APP
	and	x8, x8, #0xffffffff
	lsl	x8, x8, #2
	ldr	w9, [x23, x8]
	sub	w9, w9, #1
	str	w9, [x23, x8]
	str	w27, [x26, #4]
	ldr	w8, [x26, #8]
	cbz	w8, .LBB9_10
// %bb.16:                              //   in Loop: Header=BB9_5 Depth=1
	bl	kernel_thread_preempt_enable
	str	wzr, [x26, #8]
	b	.LBB9_10
.LBB9_17:                               //   in Loop: Header=BB9_5 Depth=1
	add	x8, x28, x21
	add	x0, x8, #68
	bl	queued_spin_lock_slowpath
	b	.LBB9_8
.LBB9_18:                               //   in Loop: Header=BB9_5 Depth=1
	bl	kernel_thread_preempt_disable
	//APP
	mrs	x9, TPIDRRO_EL0
	lsr	x9, x9, #56

	//NO_APP
	ldr	w8, [x23, w9, uxtw #2]
	b	.LBB9_14
.LBB9_19:
	mov	w8, #7088
	ldrsw	x1, [x19, #264]
	add	x20, x19, x8
	mov	x2, xzr
	mov	x0, x20
	bl	find_next_bit
	ldr	w8, [x19, #264]
	mov	x21, x0
	cmp	w8, w21
	b.ls	.LBB9_1
// %bb.20:
	adrp	x8, :got:liblinux_preempt_offset
	adrp	x10, :got:liblinux_preempt_key
	//APP
	mrs	x9, TPIDR_EL0

	//NO_APP
	mov	w28, #1
	ldr	x8, [x8, :got_lo12:liblinux_preempt_offset]
	ldr	x10, [x10, :got_lo12:liblinux_preempt_key]
	ldr	w8, [x8]
	ldr	w23, [x10]
	mov	w10, #7088
	sub	x27, x9, x8
	add	x8, x19, x10
	str	x8, [sp, #8]                    // 8-byte Folded Spill
	mov	w8, #7120
	add	x8, x19, x8
	str	x8, [sp]                        // 8-byte Folded Spill
.LBB9_21:                               // =>This Inner Loop Header: Depth=1
	ldr	x8, [x27]
	ldr	x26, [x19, #224]
	ldr	x25, [x8, x23, lsl #3]
	ldr	x22, [x19, #7072]
	ldr	w8, [x25, #8]
	cbnz	w8, .LBB9_23
// %bb.22:                              //   in Loop: Header=BB9_21 Depth=1
	ldrb	w8, [x25, #24]
	cbz	w8, .LBB9_34
.LBB9_23:                               //   in Loop: Header=BB9_21 Depth=1
	ldr	w9, [x25, #8]
	mov	x8, xzr
	add	x24, x22, #68
	add	w9, w9, #1
	str	w9, [x25, #8]
	//APP
	//NO_APP
	//APP
	prfm	pstl1strm, [x24]
.Ltmp44:
	ldaxr	w1, [x24]
	eor	w9, w1, w8
	cbnz	w9, .Ltmp45
	stxr	w9, w28, [x24]
	cbnz	w9, .Ltmp44

.Ltmp45:
	//NO_APP
	cbnz	w1, .LBB9_41
.LBB9_24:                               //   in Loop: Header=BB9_21 Depth=1
	ldr	x8, [x22, #48]
	mov	w10, #216
	ldr	w9, [x22, #36]
	add	x8, x8, x9, lsl #3
	and	x9, x21, #0xffffffff
	add	x8, x8, #3556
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
	madd	x25, x9, x10, x26
	mov	w9, w8
	lsr	w8, w8, #5
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x9, x9, x9
.Ltmp54:
	cbnz	x9, .Ltmp54
	//NO_APP
	str	w8, [x22, #72]
	ldrb	w8, [x25, #195]
	cmp	w8, #15
	b.ne	.LBB9_40
.LBB9_25:                               //   in Loop: Header=BB9_21 Depth=1
	mov	x0, x19
	mov	w1, w21
	bl	dfa_compl_one_task
	ldr	w8, [x22, #76]
	cmp	w21, #15
	ldr	w9, [x22, #32]
	add	w8, w8, #1
	udiv	w10, w8, w9
	msub	w8, w10, w9, w8
	str	w8, [x22, #76]
	//APP
	dmb	oshst
	//NO_APP
	ldr	x8, [x22, #48]
	ldr	w9, [x22, #36]
	ldr	w10, [x22, #76]
	add	x8, x8, x9, lsl #3
	lsl	w9, w10, #5
	add	x8, x8, #3552
	//APP
	str	w9, [x8]
	//NO_APP
	b.eq	.LBB9_33
// %bb.26:                              //   in Loop: Header=BB9_21 Depth=1
	add	w8, w21, #63
	cmp	w21, #0
	csel	w8, w8, w21, lt
	mov	w11, #7088
	asr	w9, w8, #6
	and	w8, w8, #0xffffffc0
	sub	w8, w21, w8
	add	x10, x19, w9, sxtw #3
	lsr	w9, w8, #6
	add	x10, x10, x11
	lsl	x8, x28, x8
	ldr	x11, [x10, w9, uxtw #3]
	tst	x11, x8
	b.eq	.LBB9_39
// %bb.27:                              //   in Loop: Header=BB9_21 Depth=1
	add	x9, x10, x9, lsl #3
	//APP
	// atomic64_fetch_andnot
	prfm	pstl1strm, [x9]
.Ltmp55:
	ldxr	x10, [x9]
	bic	x11, x10, x8
	stlxr	w12, x11, [x9]
	cbnz	w12, .Ltmp55
	dmb	ish
	//NO_APP
	tst	x10, x8
	b.eq	.LBB9_39
.LBB9_28:                               //   in Loop: Header=BB9_21 Depth=1
	mov	w8, #7120
	add	x8, x19, x8
	//APP
	// atomic_sub
	prfm	pstl1strm, [x8]
.Ltmp56:
	ldxr	w9, [x8]
	sub	w9, w9, w28
	stxr	w10, w9, [x8]
	cbnz	w10, .Ltmp56

	//NO_APP
.LBB9_29:                               //   in Loop: Header=BB9_21 Depth=1
	mov	w8, wzr
	//APP
	stlrb	w8, [x24]
	//NO_APP
	//APP
	//NO_APP
	ldr	x8, [x27]
	ldr	x22, [x8, x23, lsl #3]
	ldr	w8, [x22, #8]
	sub	w8, w8, #1
	str	w8, [x22, #8]
	ldr	w8, [x22, #8]
	cbnz	w8, .LBB9_31
// %bb.30:                              //   in Loop: Header=BB9_21 Depth=1
	ldrb	w8, [x22, #24]
	cbz	w8, .LBB9_37
.LBB9_31:                               //   in Loop: Header=BB9_21 Depth=1
	ldr	w8, [x22, #8]
	tbnz	w8, #31, .LBB9_45
// %bb.32:                              //   in Loop: Header=BB9_21 Depth=1
	ldrsw	x1, [x19, #264]
	add	w2, w21, #1
	mov	x0, x20
	bl	find_next_bit
	ldr	w8, [x19, #264]
	mov	x21, x0
	cmp	w8, w21
	b.hi	.LBB9_21
	b	.LBB9_1
.LBB9_33:                               //   in Loop: Header=BB9_21 Depth=1
	ldr	x11, [sp, #8]                   // 8-byte Folded Reload
	mov	w12, #32768
	//APP
	// atomic64_fetch_andnot_release
	prfm	pstl1strm, [x11]
.Ltmp57:
	ldxr	x8, [x11]
	bic	x9, x8, x12
	stlxr	w10, x9, [x11]
	cbnz	w10, .Ltmp57

	//NO_APP
	ldr	x10, [sp]                       // 8-byte Folded Reload
	//APP
	// atomic_sub
	prfm	pstl1strm, [x10]
.Ltmp58:
	ldxr	w8, [x10]
	sub	w8, w8, w28
	stxr	w9, w8, [x10]
	cbnz	w9, .Ltmp58

	//NO_APP
	b	.LBB9_29
.LBB9_34:                               //   in Loop: Header=BB9_21 Depth=1
	ldr	x10, [x25]
	mov	w8, #2
	str	w8, [x10, #4]
	adrp	x8, :got:__preempt_disabled
	//APP
	//NO_APP
	//APP
	mrs	x9, TPIDRRO_EL0
	lsr	x9, x9, #56

	//NO_APP
	ldr	x8, [x8, :got_lo12:__preempt_disabled]
	ldr	w8, [x8, w9, uxtw #2]
	cmp	w8, #0
	b.gt	.LBB9_42
// %bb.35:                              //   in Loop: Header=BB9_21 Depth=1
	ldr	w10, [x10, #4]
	cmp	w10, #3
	b.eq	.LBB9_42
.LBB9_36:                               //   in Loop: Header=BB9_21 Depth=1
	adrp	x10, :got:__preempt_disabled
	and	x9, x9, #0xffffffff
	add	w8, w8, #1
	ldr	x10, [x10, :got_lo12:__preempt_disabled]
	str	w8, [x10, x9, lsl #2]
	b	.LBB9_23
.LBB9_37:                               //   in Loop: Header=BB9_21 Depth=1
	ldr	x24, [x22]
	//APP
	mrs	x8, TPIDRRO_EL0
	lsr	x8, x8, #56

	//NO_APP
	adrp	x10, :got:__preempt_disabled
	and	x8, x8, #0xffffffff
	lsl	x8, x8, #2
	ldr	x10, [x10, :got_lo12:__preempt_disabled]
	ldr	w9, [x10, x8]
	sub	w9, w9, #1
	str	w9, [x10, x8]
	str	w28, [x24, #4]
	ldr	w8, [x24, #8]
	cbz	w8, .LBB9_31
// %bb.38:                              //   in Loop: Header=BB9_21 Depth=1
	bl	kernel_thread_preempt_enable
	str	wzr, [x24, #8]
	b	.LBB9_31
.LBB9_39:                               //   in Loop: Header=BB9_21 Depth=1
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.12
	add	x1, x1, :lo12:.L.str.12
	mov	w2, w21
	bl	_dev_err
	b	.LBB9_28
.LBB9_40:                               //   in Loop: Header=BB9_21 Depth=1
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.15
	add	x1, x1, :lo12:.L.str.15
	ldrb	w3, [x25, #128]
	mov	w2, w21
	bl	_dev_err
	mov	w8, #15
	strb	w8, [x25, #195]
	b	.LBB9_25
.LBB9_41:                               //   in Loop: Header=BB9_21 Depth=1
	mov	x0, x24
	bl	queued_spin_lock_slowpath
	b	.LBB9_24
.LBB9_42:                               //   in Loop: Header=BB9_21 Depth=1
	bl	kernel_thread_preempt_disable
	adrp	x8, :got:__preempt_disabled
	//APP
	mrs	x9, TPIDRRO_EL0
	lsr	x9, x9, #56

	//NO_APP
	ldr	x8, [x8, :got_lo12:__preempt_disabled]
	ldr	w8, [x8, w9, uxtw #2]
	b	.LBB9_36
.LBB9_43:
	str	wzr, [x20, #8]
.LBB9_44:
	adrp	x0, .L.str.9
	add	x0, x0, :lo12:.L.str.9
	adrp	x1, .L.str.10
	add	x1, x1, :lo12:.L.str.10
	adrp	x3, .L__func__.__preempt_count_sub
	add	x3, x3, :lo12:.L__func__.__preempt_count_sub
	mov	w2, #154
	bl	printk
	adrp	x0, .L.str.11
	add	x0, x0, :lo12:.L.str.11
	bl	panic
.LBB9_45:
	str	wzr, [x22, #8]
	b	.LBB9_44
.Lfunc_end9:
	.size	dfa_mcq_transfer_req_compl_all, .Lfunc_end9-dfa_mcq_transfer_req_compl_all
                                        // -- End function
	.p2align	2                               // -- Begin function dfa_compl_one_task
	.type	dfa_compl_one_task,@function
dfa_compl_one_task:                     // @dfa_compl_one_task
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	stp	x24, x23, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	mov	w23, w1
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	mov	x19, x0
	bl	ktime_get
	ldr	x8, [x19, #224]
	mov	w9, #216
	smaddl	x20, w23, w9, x8
	ldr	x22, [x20, #72]
	ldr	w8, [x20, #100]
	cmp	x22, #0
	and	w9, w8, #0xfffffffe
	ccmp	w9, #2, #4, ne
	b.ne	.LBB10_6
// %bb.1:
	mov	x21, x0
	sub	w8, w8, #1
	cmp	w8, #1
	b.hi	.LBB10_4
// %bb.2:
	ldr	x0, [x19, #3920]
	cbz	x0, .LBB10_4
// %bb.3:
	bl	complete
.LBB10_4:
	mov	w23, wzr
.LBB10_5:
	mov	x0, x19
	bl	ufs_cmd_compl_status_sync
	mov	x0, x19
	mov	x1, x20
	mov	w2, w23
	mov	x3, x21
	bl	ufshcd_complete_time
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	retab
.LBB10_6:
	mov	x21, x0
	mov	x0, x19
	mov	w1, w23
	bl	dsm_ufs_restore_cmd
	mov	x0, x19
	mov	x1, x20
	mov	w2, #1
	bl	dfa_transfer_rsp_status
	mov	w24, w0
	mov	x0, x22
	bl	scsi_dma_unmap
	str	w24, [x22, #368]
	ldrb	w8, [x20, #177]
	cbz	w8, .LBB10_8
.LBB10_7:
	mov	x0, x19
	mov	x1, x20
	str	xzr, [x20, #72]
	bl	ufstt_unprep_fn
	ldr	x8, [x22, #224]
	mov	w9, #10254
	mov	x0, x22
	ldrb	w23, [x8]
	ldr	x8, [x22, #288]
	blraa	x8, x9
	b	.LBB10_5
.LBB10_8:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.73
	add	x1, x1, :lo12:.L.str.73
	mov	w2, w23
	bl	_dev_err
	b	.LBB10_7
.Lfunc_end10:
	.size	dfa_compl_one_task, .Lfunc_end10-dfa_compl_one_task
                                        // -- End function
	.p2align	2                               // -- Begin function dfa_mcq_transfer_req_compl
	.type	dfa_mcq_transfer_req_compl,@function
dfa_mcq_transfer_req_compl:             // @dfa_mcq_transfer_req_compl
// %bb.0:
	pacib	x30, sp
	sub	sp, sp, #128
	ldr	x8, [x1, #48]
	stp	x29, x30, [sp, #32]             // 16-byte Folded Spill
	ldr	w9, [x1, #36]
	stp	x28, x27, [sp, #48]             // 16-byte Folded Spill
	stp	x26, x25, [sp, #64]             // 16-byte Folded Spill
	add	x29, sp, #32
	stp	x24, x23, [sp, #80]             // 16-byte Folded Spill
	add	x8, x8, x9, lsl #3
	stp	x22, x21, [sp, #96]             // 16-byte Folded Spill
	add	x8, x8, #3556
	stp	x20, x19, [sp, #112]            // 16-byte Folded Spill
	//APP
.Ltmp59:
	ldr	w9, [x8]
.Ltmp60:
	.section	.altinstructions,"a",@progbits
.Ltmp61:
	.word	.Ltmp59-.Ltmp61
.Ltmp63:
	.word	.Ltmp62-.Ltmp63
	.hword	1
	.byte	.Ltmp60-.Ltmp59
	.byte	.Ltmp64-.Ltmp62
	.text

	.text	1
.Ltmp62:
	ldar	w9, [x8]
.Ltmp64:
.Ltmp65:
.org (.Ltmp65-(.Ltmp64-.Ltmp62))+(.Ltmp60-.Ltmp59), 0
.Ltmp66:
.org (.Ltmp66-(.Ltmp60-.Ltmp59))+(.Ltmp64-.Ltmp62), 0
	.text


	//NO_APP
	mov	w8, w9
	//APP
	dmb	oshld
	//NO_APP
	lsr	w9, w9, #5
	//APP
	eor	x8, x8, x8
.Ltmp67:
	cbnz	x8, .Ltmp67
	//NO_APP
	ldr	w8, [x1, #76]
	str	w9, [x1, #72]
	cmp	w8, w9
	b.ne	.LBB11_2
.LBB11_1:
	ldp	x20, x19, [sp, #112]            // 16-byte Folded Reload
	ldp	x22, x21, [sp, #96]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #80]             // 16-byte Folded Reload
	ldp	x26, x25, [sp, #64]             // 16-byte Folded Reload
	ldp	x28, x27, [sp, #48]             // 16-byte Folded Reload
	ldp	x29, x30, [sp, #32]             // 16-byte Folded Reload
	add	sp, sp, #128
	retab
.LBB11_2:
	mov	w9, #7120
	mov	x19, x1
	mov	x20, x0
	mov	w28, #5120
	mov	w21, #216
	mov	w26, #7088
	mov	w27, #1
	add	x25, x0, x9
	adrp	x23, .L.str.12
	add	x23, x23, :lo12:.L.str.12
.LBB11_3:                               // =>This Inner Loop Header: Depth=1
	ldr	x9, [x19, #16]
	mov	w8, w8
	ldr	x3, [x20, #64]
	add	x22, x9, x8, lsl #5
	ldp	w8, w9, [x22]
	and	x2, x8, #0xffffff80
	bfi	x2, x9, #32, #32
	subs	x8, x2, x3
	b.lo	.LBB11_12
// %bb.4:                               //   in Loop: Header=BB11_3 Depth=1
	ldr	x9, [x20, #304]
	add	x9, x28, x9, lsl #8
	udiv	x24, x8, x9
	ldr	w8, [x20, #264]
	cmp	w8, w24
	b.ls	.LBB11_13
// %bb.5:                               //   in Loop: Header=BB11_3 Depth=1
	ldr	x8, [x20, #224]
	cmp	w24, #15
	ldrb	w9, [x22, #16]
	nop
	smaddl	x8, w24, w21, x8
	and	w9, w9, #0xf
	strb	w9, [x8, #195]
	b.eq	.LBB11_9
// %bb.6:                               //   in Loop: Header=BB11_3 Depth=1
	add	w8, w24, #63
	cmp	w24, #0
	csel	w8, w8, w24, lt
	asr	w9, w8, #6
	and	w8, w8, #0xffffffc0
	sub	w8, w24, w8
	add	x10, x20, w9, sxtw #3
	lsr	w9, w8, #6
	add	x10, x10, x26
	lsl	x8, x27, x8
	ldr	x11, [x10, w9, uxtw #3]
	tst	x11, x8
	b.eq	.LBB11_11
// %bb.7:                               //   in Loop: Header=BB11_3 Depth=1
	add	x9, x10, x9, lsl #3
	//APP
	// atomic64_fetch_andnot
	prfm	pstl1strm, [x9]
.Ltmp68:
	ldxr	x10, [x9]
	bic	x11, x10, x8
	stlxr	w12, x11, [x9]
	cbnz	w12, .Ltmp68
	dmb	ish
	//NO_APP
	tst	x10, x8
	b.eq	.LBB11_11
.LBB11_8:                               //   in Loop: Header=BB11_3 Depth=1
	//APP
	// atomic_sub
	prfm	pstl1strm, [x25]
.Ltmp69:
	ldxr	w8, [x25]
	sub	w8, w8, w27
	stxr	w9, w8, [x25]
	cbnz	w9, .Ltmp69

	//NO_APP
.LBB11_9:                               //   in Loop: Header=BB11_3 Depth=1
	mov	x0, x20
	mov	w1, w24
	bl	dfa_compl_one_task
	ldr	w8, [x19, #76]
	ldr	w9, [x19, #32]
	add	w8, w8, #1
	udiv	w10, w8, w9
	msub	w8, w10, w9, w8
	str	w8, [x19, #76]
	//APP
	dmb	oshst
	//NO_APP
	ldr	x8, [x19, #48]
	ldr	w9, [x19, #36]
	ldr	w10, [x19, #76]
	add	x8, x8, x9, lsl #3
	lsl	w9, w10, #5
	add	x8, x8, #3552
	//APP
	str	w9, [x8]
	//NO_APP
.LBB11_10:                              //   in Loop: Header=BB11_3 Depth=1
	ldp	w9, w8, [x19, #72]
	cmp	w8, w9
	b.ne	.LBB11_3
	b	.LBB11_1
.LBB11_11:                              //   in Loop: Header=BB11_3 Depth=1
	ldr	x0, [x20, #96]
	mov	x1, x23
	mov	w2, w24
	bl	_dev_err
	b	.LBB11_8
.LBB11_12:                              //   in Loop: Header=BB11_3 Depth=1
	ldr	x0, [x20, #96]
	adrp	x1, .L.str.75
	add	x1, x1, :lo12:.L.str.75
	bl	_dev_err
	ldr	w24, [x20, #264]
.LBB11_13:                              //   in Loop: Header=BB11_3 Depth=1
	ldr	w4, [x19, #36]
	mov	w12, #12
	ldr	x8, [x19, #48]
	adrp	x1, .L.str.74
	add	x1, x1, :lo12:.L.str.74
	ldr	x0, [x20, #96]
	ldr	w3, [x22, #20]
	mov	w2, w24
	add	x8, x8, x4, lsl #3
                                        // kill: def $w4 killed $w4 killed $x4
	add	x8, x8, #2272
	//APP
.Ltmp70:
	ldr	w5, [x8]
.Ltmp71:
	.section	.altinstructions,"a",@progbits
.Ltmp72:
	.word	.Ltmp70-.Ltmp72
.Ltmp74:
	.word	.Ltmp73-.Ltmp74
	.hword	1
	.byte	.Ltmp71-.Ltmp70
	.byte	.Ltmp75-.Ltmp73
	.text

	.text	1
.Ltmp73:
	ldar	w5, [x8]
.Ltmp75:
.Ltmp76:
.org (.Ltmp76-(.Ltmp75-.Ltmp73))+(.Ltmp71-.Ltmp70), 0
.Ltmp77:
.org (.Ltmp77-(.Ltmp71-.Ltmp70))+(.Ltmp75-.Ltmp73), 0
	.text


	//NO_APP
	mov	w8, w5
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp78:
	cbnz	x8, .Ltmp78
	//NO_APP
	ldr	x8, [x19, #48]
	ldr	w9, [x19, #36]
	add	x8, x8, x9, lsl #3
	add	x8, x8, #2276
	//APP
.Ltmp79:
	ldr	w6, [x8]
.Ltmp80:
	.section	.altinstructions,"a",@progbits
.Ltmp81:
	.word	.Ltmp79-.Ltmp81
.Ltmp83:
	.word	.Ltmp82-.Ltmp83
	.hword	1
	.byte	.Ltmp80-.Ltmp79
	.byte	.Ltmp84-.Ltmp82
	.text

	.text	1
.Ltmp82:
	ldar	w6, [x8]
.Ltmp84:
.Ltmp85:
.org (.Ltmp85-(.Ltmp84-.Ltmp82))+(.Ltmp80-.Ltmp79), 0
.Ltmp86:
.org (.Ltmp86-(.Ltmp80-.Ltmp79))+(.Ltmp84-.Ltmp82), 0
	.text


	//NO_APP
	mov	w8, w6
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp87:
	cbnz	x8, .Ltmp87
	//NO_APP
	ldr	x8, [x19, #48]
	ldr	w9, [x19, #36]
	add	x8, x8, x9, lsl #3
	add	x8, x8, #3552
	//APP
.Ltmp88:
	ldr	w7, [x8]
.Ltmp89:
	.section	.altinstructions,"a",@progbits
.Ltmp90:
	.word	.Ltmp88-.Ltmp90
.Ltmp92:
	.word	.Ltmp91-.Ltmp92
	.hword	1
	.byte	.Ltmp89-.Ltmp88
	.byte	.Ltmp93-.Ltmp91
	.text

	.text	1
.Ltmp91:
	ldar	w7, [x8]
.Ltmp93:
.Ltmp94:
.org (.Ltmp94-(.Ltmp93-.Ltmp91))+(.Ltmp89-.Ltmp88), 0
.Ltmp95:
.org (.Ltmp95-(.Ltmp89-.Ltmp88))+(.Ltmp93-.Ltmp91), 0
	.text


	//NO_APP
	mov	w8, w7
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp96:
	cbnz	x8, .Ltmp96
	//NO_APP
	ldr	x8, [x19, #48]
	ldr	w9, [x19, #36]
	add	x8, x8, x9, lsl #3
	add	x8, x8, #3556
	//APP
.Ltmp97:
	ldr	w8, [x8]
.Ltmp98:
	.section	.altinstructions,"a",@progbits
.Ltmp99:
	.word	.Ltmp97-.Ltmp99
.Ltmp101:
	.word	.Ltmp100-.Ltmp101
	.hword	1
	.byte	.Ltmp98-.Ltmp97
	.byte	.Ltmp102-.Ltmp100
	.text

	.text	1
.Ltmp100:
	ldar	w8, [x8]
.Ltmp102:
.Ltmp103:
.org (.Ltmp103-(.Ltmp102-.Ltmp100))+(.Ltmp98-.Ltmp97), 0
.Ltmp104:
.org (.Ltmp104-(.Ltmp98-.Ltmp97))+(.Ltmp102-.Ltmp100), 0
	.text


	//NO_APP
	mov	w9, w8
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x9, x9, x9
.Ltmp105:
	cbnz	x9, .Ltmp105
	//NO_APP
	ldr	x9, [x19, #48]
	ldr	w10, [x19, #36]
	nop
	madd	x9, x10, x12, x9
	mov	w10, #4196
	add	x9, x9, x10
	//APP
.Ltmp106:
	ldr	w9, [x9]
.Ltmp107:
	.section	.altinstructions,"a",@progbits
.Ltmp108:
	.word	.Ltmp106-.Ltmp108
.Ltmp110:
	.word	.Ltmp109-.Ltmp110
	.hword	1
	.byte	.Ltmp107-.Ltmp106
	.byte	.Ltmp111-.Ltmp109
	.text

	.text	1
.Ltmp109:
	ldar	w9, [x9]
.Ltmp111:
.Ltmp112:
.org (.Ltmp112-(.Ltmp111-.Ltmp109))+(.Ltmp107-.Ltmp106), 0
.Ltmp113:
.org (.Ltmp113-(.Ltmp107-.Ltmp106))+(.Ltmp111-.Ltmp109), 0
	.text


	//NO_APP
	mov	w10, w9
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x10, x10, x10
.Ltmp114:
	cbnz	x10, .Ltmp114
	//NO_APP
	ldr	x10, [x19, #48]
	ldr	w11, [x19, #36]
	nop
	madd	x10, x11, x12, x10
	mov	w11, #4192
	add	x10, x10, x11
	//APP
.Ltmp115:
	ldr	w10, [x10]
.Ltmp116:
	.section	.altinstructions,"a",@progbits
.Ltmp117:
	.word	.Ltmp115-.Ltmp117
.Ltmp119:
	.word	.Ltmp118-.Ltmp119
	.hword	1
	.byte	.Ltmp116-.Ltmp115
	.byte	.Ltmp120-.Ltmp118
	.text

	.text	1
.Ltmp118:
	ldar	w10, [x10]
.Ltmp120:
.Ltmp121:
.org (.Ltmp121-(.Ltmp120-.Ltmp118))+(.Ltmp116-.Ltmp115), 0
.Ltmp122:
.org (.Ltmp122-(.Ltmp116-.Ltmp115))+(.Ltmp120-.Ltmp118), 0
	.text


	//NO_APP
	mov	w11, w10
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x11, x11, x11
.Ltmp123:
	cbnz	x11, .Ltmp123
	//NO_APP
	str	w10, [sp, #16]
	str	w9, [sp, #8]
	str	w8, [sp]
	bl	_dev_err
	ldr	w8, [x19, #76]
	ldr	w9, [x19, #32]
	add	w8, w8, #1
	udiv	w10, w8, w9
	msub	w8, w10, w9, w8
	str	w8, [x19, #76]
	//APP
	dmb	oshst
	//NO_APP
	ldr	x8, [x19, #48]
	ldr	w9, [x19, #36]
	ldr	w10, [x19, #76]
	add	x8, x8, x9, lsl #3
	lsl	w9, w10, #5
	add	x8, x8, #3552
	//APP
	str	w9, [x8]
	//NO_APP
	b	.LBB11_10
.Lfunc_end11:
	.size	dfa_mcq_transfer_req_compl, .Lfunc_end11-dfa_mcq_transfer_req_compl
                                        // -- End function
	.globl	dfa_enable_ooo_mode             // -- Begin function dfa_enable_ooo_mode
	.p2align	2
	.type	dfa_enable_ooo_mode,@function
dfa_enable_ooo_mode:                    // @dfa_enable_ooo_mode
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	//APP
	dmb	oshst
	//NO_APP
	mov	w9, #13776
	ldr	x8, [x0]
	mov	x29, sp
	add	x8, x8, x9
	//APP
.Ltmp124:
	ldr	w8, [x8]
.Ltmp125:
	.section	.altinstructions,"a",@progbits
.Ltmp126:
	.word	.Ltmp124-.Ltmp126
.Ltmp128:
	.word	.Ltmp127-.Ltmp128
	.hword	1
	.byte	.Ltmp125-.Ltmp124
	.byte	.Ltmp129-.Ltmp127
	.text

	.text	1
.Ltmp127:
	ldar	w8, [x8]
.Ltmp129:
.Ltmp130:
.org (.Ltmp130-(.Ltmp129-.Ltmp127))+(.Ltmp125-.Ltmp124), 0
.Ltmp131:
.org (.Ltmp131-(.Ltmp125-.Ltmp124))+(.Ltmp129-.Ltmp127), 0
	.text


	//NO_APP
	mov	w9, w8
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x9, x9, x9
.Ltmp132:
	cbnz	x9, .Ltmp132
	//NO_APP
	tbz	w1, #0, .LBB12_2
// %bb.1:
	ldr	x9, [x0]
	mov	w10, #13776
	orr	w8, w8, #0x100
	add	x9, x9, x10
	//APP
	str	w8, [x9]
	//NO_APP
	b	.LBB12_3
.LBB12_2:
	ldr	x9, [x0]
	mov	w10, #13776
	and	w8, w8, #0xfffffeff
	add	x9, x9, x10
	//APP
	str	w8, [x9]
	//NO_APP
.LBB12_3:
	ldr	x8, [x0]
	mov	w9, #13776
	ldr	x0, [x0, #96]
	adrp	x1, .L.str.16
	add	x1, x1, :lo12:.L.str.16
	add	x8, x8, x9
	//APP
.Ltmp133:
	ldr	w2, [x8]
.Ltmp134:
	.section	.altinstructions,"a",@progbits
.Ltmp135:
	.word	.Ltmp133-.Ltmp135
.Ltmp137:
	.word	.Ltmp136-.Ltmp137
	.hword	1
	.byte	.Ltmp134-.Ltmp133
	.byte	.Ltmp138-.Ltmp136
	.text

	.text	1
.Ltmp136:
	ldar	w2, [x8]
.Ltmp138:
.Ltmp139:
.org (.Ltmp139-(.Ltmp138-.Ltmp136))+(.Ltmp134-.Ltmp133), 0
.Ltmp140:
.org (.Ltmp140-(.Ltmp134-.Ltmp133))+(.Ltmp138-.Ltmp136), 0
	.text


	//NO_APP
	mov	w8, w2
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp141:
	cbnz	x8, .Ltmp141
	//NO_APP
	bl	_dev_err
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	retab
.Lfunc_end12:
	.size	dfa_enable_ooo_mode, .Lfunc_end12-dfa_enable_ooo_mode
                                        // -- End function
	.globl	dfa_mcq_make_queues_operational // -- Begin function dfa_mcq_make_queues_operational
	.p2align	2
	.type	dfa_mcq_make_queues_operational,@function
dfa_mcq_make_queues_operational:        // @dfa_mcq_make_queues_operational
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-96]!           // 16-byte Folded Spill
	ldr	w8, [x0, #7080]
	stp	x28, x27, [sp, #16]             // 16-byte Folded Spill
	stp	x26, x25, [sp, #32]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x24, x23, [sp, #48]             // 16-byte Folded Spill
	stp	x22, x21, [sp, #64]             // 16-byte Folded Spill
	stp	x20, x19, [sp, #80]             // 16-byte Folded Spill
	cbz	w8, .LBB13_3
// %bb.1:
	mov	x19, x0
	mov	x21, xzr
	mov	x22, xzr
	mov	w23, #60
	mov	w25, #28
	mov	w26, #12
	mov	w28, #1
	mov	w24, #4196
	adrp	x20, .L.str.17
	add	x20, x20, :lo12:.L.str.17
.LBB13_2:                               // =>This Inner Loop Header: Depth=1
	mov	w8, #52429
	ldr	x9, [x19, #7072]
	movk	w8, #52428, lsl #16
	add	w2, w22, #60
	mov	x1, x20
	umull	x8, w23, w8
	add	x27, x9, x21
	lsr	x8, x8, #34
	add	w8, w8, w8, lsl #2
	sub	w8, w22, w8
	add	w8, w8, #60
	stp	w2, w8, [x27, #36]
	ldr	x0, [x19, #96]
	bl	_dev_err
	ldr	w8, [x27, #32]
	//APP
	dmb	oshst
	//NO_APP
	ldr	x9, [x19, #7056]
	add	x22, x22, #1
	ldr	w10, [x27, #36]
	add	w23, w23, #1
	lsl	w11, w8, #3
	lsl	w8, w8, #4
	sub	w11, w11, #1
	sub	w8, w8, #1
	madd	x9, x10, x25, x9
	ldr	w10, [x27, #8]
	add	x21, x21, #80
	add	x9, x9, #36
	//APP
	str	w10, [x9]
	//NO_APP
	//APP
	dmb	oshst
	//NO_APP
	ldr	x9, [x19, #7056]
	ldr	w10, [x27, #36]
	nop
	madd	x9, x10, x25, x9
	ldr	w10, [x27, #12]
	add	x9, x9, #40
	//APP
	str	w10, [x9]
	//NO_APP
	//APP
	dmb	oshst
	//NO_APP
	ldr	x9, [x19, #7056]
	ldr	w10, [x27, #36]
	nop
	madd	x9, x10, x25, x9
	ldr	w10, [x27, #24]
	add	x9, x9, #52
	//APP
	str	w10, [x9]
	//NO_APP
	//APP
	dmb	oshst
	//NO_APP
	ldr	x9, [x19, #7056]
	ldr	w10, [x27, #36]
	nop
	madd	x9, x10, x25, x9
	ldr	w10, [x27, #28]
	add	x9, x9, #56
	//APP
	str	w10, [x9]
	//NO_APP
	//APP
	dmb	oshst
	//NO_APP
	ldr	x9, [x19, #7056]
	ldr	w10, [x27, #36]
	nop
	madd	x9, x10, x26, x9
	mov	w10, #4192
	add	x9, x9, x10
	//APP
	str	w28, [x9]
	//NO_APP
	//APP
	dmb	oshst
	//NO_APP
	ldr	x9, [x19, #7056]
	ldr	w10, [x27, #36]
	nop
	madd	x9, x10, x26, x9
	add	x9, x9, x24
	//APP
	str	w28, [x9]
	//NO_APP
	//APP
	dmb	oshst
	//NO_APP
	ldr	x9, [x19, #7056]
	ldr	w10, [x27, #36]
	nop
	madd	x9, x10, x25, x9
	mov	w10, #-2147483648
	bfxil	w10, w11, #0, #16
	add	x9, x9, #48
	//APP
	str	w10, [x9]
	//NO_APP
	//APP
	dmb	oshst
	//NO_APP
	ldr	w9, [x27, #36]
	ldr	x10, [x19, #7056]
	bfi	w8, w9, #16, #16
	madd	x10, x9, x25, x10
	orr	w8, w8, #0x80000000
	add	x9, x10, #32
	//APP
	str	w8, [x9]
	//NO_APP
	ldr	w8, [x19, #7080]
	cmp	x22, x8
	b.lo	.LBB13_2
.LBB13_3:
	ldp	x20, x19, [sp, #80]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #64]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #48]             // 16-byte Folded Reload
	ldp	x26, x25, [sp, #32]             // 16-byte Folded Reload
	ldp	x28, x27, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #96             // 16-byte Folded Reload
	retab
.Lfunc_end13:
	.size	dfa_mcq_make_queues_operational, .Lfunc_end13-dfa_mcq_make_queues_operational
                                        // -- End function
	.globl	dfa_is_need_report_bit_error    // -- Begin function dfa_is_need_report_bit_error
	.p2align	2
	.type	dfa_is_need_report_bit_error,@function
dfa_is_need_report_bit_error:           // @dfa_is_need_report_bit_error
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-48]!           // 16-byte Folded Spill
	mov	w8, #6444
	stp	x20, x19, [sp, #32]             // 16-byte Folded Spill
	mov	x19, x0
	add	x0, x0, x8
	adrp	x1, .L.str.18
	add	x1, x1, :lo12:.L.str.18
	mov	w2, #12
	str	x21, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	bl	strncmp
	adrp	x20, .L.str.22
	add	x20, x20, :lo12:.L.str.22
	cbnz	w0, .LBB14_4
// %bb.1:
	adrp	x8, :got:kmalloc_caches
	mov	w1, #3264
	mov	w2, #8192
	ldr	x8, [x8, :got_lo12:kmalloc_caches]
	ldr	x0, [x8, #104]
	bl	kmem_cache_alloc_trace
	cbnz	x0, .LBB14_6
.LBB14_2:
	mov	w21, #1
.LBB14_3:
	ldp	x20, x19, [sp, #32]             // 16-byte Folded Reload
	mov	w0, w21
	ldr	x21, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #48             // 16-byte Folded Reload
	retab
.LBB14_4:
	mov	w21, #1
.LBB14_5:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.20
	add	x1, x1, :lo12:.L.str.20
	mov	x2, x20
	bl	_dev_err
	b	.LBB14_3
.LBB14_6:
	mov	w1, #8192
	mov	w2, wzr
	mov	w3, #8192
	mov	x21, x0
	bl	memset_s
	mov	x0, x19
	mov	x1, x21
	mov	w2, #8192
	bl	ufshcd_read_fsr
	cbnz	w0, .LBB14_8
// %bb.7:
	ldrb	w8, [x21, #32]
	mov	x0, x21
	adrp	x9, .L.str.21
	add	x9, x9, :lo12:.L.str.21
	ands	w10, w8, #0xff
	cmp	w10, #1
	csel	x9, x9, x20, eq
	tst	w8, #0xff
	adrp	x8, .L.str.23
	add	x8, x8, :lo12:.L.str.23
	cset	w21, ne
	csel	x20, x8, x9, eq
	bl	kfree
	b	.LBB14_5
.LBB14_8:
	mov	x0, x21
	bl	kfree
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.19
	add	x1, x1, :lo12:.L.str.19
	adrp	x2, .L__func__.dfa_is_need_report_bit_error
	add	x2, x2, :lo12:.L__func__.dfa_is_need_report_bit_error
	bl	_dev_err
	b	.LBB14_2
.Lfunc_end14:
	.size	dfa_is_need_report_bit_error, .Lfunc_end14-dfa_is_need_report_bit_error
                                        // -- End function
	.globl	dfa_dmd_handle                  // -- Begin function dfa_dmd_handle
	.p2align	2
	.type	dfa_dmd_handle,@function
dfa_dmd_handle:                         // @dfa_dmd_handle
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	mov	x19, x0
	ldr	x0, [x0, #96]
	adrp	x1, .L.str.24
	add	x1, x1, :lo12:.L.str.24
	adrp	x2, .L__func__.dfa_dmd_handle
	add	x2, x2, :lo12:.L__func__.dfa_dmd_handle
	ldr	w3, [x19, #7136]
	mov	w20, #18242
	mov	x29, sp
	movk	w20, #14160, lsl #16
	bl	_dev_err
	mov	w8, #7140
	ldr	w3, [x19, #7136]
	ldrb	w8, [x19, x8]
	cbnz	w8, .LBB15_9
.LBB15_1:
	tbnz	w3, #2, .LBB15_15
// %bb.2:
	tbnz	w3, #4, .LBB15_16
.LBB15_3:
	tbnz	w3, #7, .LBB15_17
.LBB15_4:
	tbnz	w3, #11, .LBB15_18
.LBB15_5:
	tbnz	w3, #17, .LBB15_19
.LBB15_6:
	tbz	w3, #30, .LBB15_8
.LBB15_7:
	add	w2, w20, #28
	mov	x0, x19
	mov	w1, #-1
	bl	dsm_ufs_update_upiu_info
	ldr	w8, [x19, #7136]
	eor	w3, w8, #0x40000000
	str	w3, [x19, #7136]
.LBB15_8:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.25
	add	x1, x1, :lo12:.L.str.25
	adrp	x2, .L__func__.dfa_dmd_handle
	add	x2, x2, :lo12:.L__func__.dfa_dmd_handle
	bl	_dev_err
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.LBB15_9:
	tbnz	w3, #3, .LBB15_20
// %bb.10:
	tbnz	w3, #5, .LBB15_21
.LBB15_11:
	tbnz	w3, #6, .LBB15_22
.LBB15_12:
	tbnz	w3, #12, .LBB15_23
.LBB15_13:
	tbz	w3, #16, .LBB15_1
.LBB15_14:
	add	w1, w20, #14
	mov	x0, x19
	bl	dsm_ufs_update_error_info
	ldr	w8, [x19, #7136]
	eor	w3, w8, #0x10000
	str	w3, [x19, #7136]
	b	.LBB15_1
.LBB15_15:
	mov	w1, #18242
	mov	x0, x19
	movk	w1, #14160, lsl #16
	bl	dsm_ufs_update_error_info
	ldr	w8, [x19, #7136]
	eor	w3, w8, #0x4
	str	w3, [x19, #7136]
	tbz	w3, #4, .LBB15_3
.LBB15_16:
	add	w1, w20, #2
	mov	x0, x19
	bl	dsm_ufs_update_error_info
	ldr	w8, [x19, #7136]
	eor	w3, w8, #0x10
	str	w3, [x19, #7136]
	tbz	w3, #7, .LBB15_4
.LBB15_17:
	add	w2, w20, #5
	mov	x0, x19
	mov	w1, #-1
	bl	dsm_ufs_update_upiu_info
	ldr	w8, [x19, #7136]
	eor	w3, w8, #0x80
	str	w3, [x19, #7136]
	tbz	w3, #11, .LBB15_5
.LBB15_18:
	add	w1, w20, #9
	mov	x0, x19
	bl	dsm_ufs_update_error_info
	ldr	w8, [x19, #7136]
	eor	w3, w8, #0x800
	str	w3, [x19, #7136]
	tbz	w3, #17, .LBB15_6
.LBB15_19:
	mov	x0, x19
	bl	dsm_ufs_updata_ice_info
	ldr	w8, [x19, #7136]
	eor	w3, w8, #0x20000
	str	w3, [x19, #7136]
	tbnz	w3, #30, .LBB15_7
	b	.LBB15_8
.LBB15_20:
	add	w1, w20, #1
	mov	x0, x19
	bl	dsm_ufs_update_uic_info
	ldr	w8, [x19, #7136]
	eor	w3, w8, #0x8
	str	w3, [x19, #7136]
	tbz	w3, #5, .LBB15_11
.LBB15_21:
	add	w1, w20, #3
	mov	x0, x19
	bl	dsm_ufs_update_error_info
	ldr	w8, [x19, #7136]
	eor	w3, w8, #0x20
	str	w3, [x19, #7136]
	tbz	w3, #6, .LBB15_12
.LBB15_22:
	add	w1, w20, #4
	mov	x0, x19
	bl	dsm_ufs_update_error_info
	ldr	w8, [x19, #7136]
	eor	w3, w8, #0x40
	str	w3, [x19, #7136]
	tbz	w3, #12, .LBB15_13
.LBB15_23:
	add	w1, w20, #10
	mov	x0, x19
	bl	dsm_ufs_update_error_info
	ldr	w8, [x19, #7136]
	eor	w3, w8, #0x1000
	str	w3, [x19, #7136]
	tbz	w3, #16, .LBB15_1
	b	.LBB15_14
.Lfunc_end15:
	.size	dfa_dmd_handle, .Lfunc_end15-dfa_dmd_handle
                                        // -- End function
	.globl	dfa_dsm_handler                 // -- Begin function dfa_dsm_handler
	.p2align	2
	.type	dfa_dsm_handler,@function
dfa_dsm_handler:                        // @dfa_dsm_handler
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-48]!           // 16-byte Folded Spill
	ldr	x8, [x0, #7048]
	str	x21, [sp, #16]                  // 8-byte Folded Spill
	stp	x20, x19, [sp, #32]             // 16-byte Folded Spill
	ldr	x21, [x0, #296]
	adrp	x20, .L__func__.dfa_dsm_handler
	add	x20, x20, :lo12:.L__func__.dfa_dsm_handler
	add	x8, x8, #540
	mov	x19, x0
	//APP
.Ltmp142:
	ldr	w8, [x8]
.Ltmp143:
	.section	.altinstructions,"a",@progbits
.Ltmp144:
	.word	.Ltmp142-.Ltmp144
.Ltmp146:
	.word	.Ltmp145-.Ltmp146
	.hword	1
	.byte	.Ltmp143-.Ltmp142
	.byte	.Ltmp147-.Ltmp145
	.text

	.text	1
.Ltmp145:
	ldar	w8, [x8]
.Ltmp147:
.Ltmp148:
.org (.Ltmp148-(.Ltmp147-.Ltmp145))+(.Ltmp143-.Ltmp142), 0
.Ltmp149:
.org (.Ltmp149-(.Ltmp143-.Ltmp142))+(.Ltmp147-.Ltmp145), 0
	.text


	//NO_APP
	mov	w9, w8
	//APP
	dmb	oshld
	//NO_APP
	adrp	x1, .L.str.26
	add	x1, x1, :lo12:.L.str.26
	//APP
	eor	x9, x9, x9
.Ltmp150:
	cbnz	x9, .Ltmp150
	//NO_APP
	ldr	w9, [x0, #7136]
	mov	x2, x20
	ldr	x0, [x0, #96]
	mov	x29, sp
	orr	w3, w9, w8
	str	w3, [x19, #7136]
	bl	_dev_err
	mov	w8, #7140
	adrp	x9, .L.str.28
	add	x9, x9, :lo12:.L.str.28
	adrp	x10, .L.str.29
	add	x10, x10, :lo12:.L.str.29
	ldr	x0, [x19, #96]
	ldrb	w8, [x19, x8]
	adrp	x1, .L.str.27
	add	x1, x1, :lo12:.L.str.27
	mov	x2, x20
	cmp	w8, #0
	csel	x3, x10, x9, eq
	bl	_dev_err
	ldr	x8, [x21, #80]
	adrp	x1, .L.str.30
	add	x1, x1, :lo12:.L.str.30
	ldr	x0, [x19, #96]
	add	x8, x8, #476
	//APP
.Ltmp151:
	ldr	w2, [x8]
.Ltmp152:
	.section	.altinstructions,"a",@progbits
.Ltmp153:
	.word	.Ltmp151-.Ltmp153
.Ltmp155:
	.word	.Ltmp154-.Ltmp155
	.hword	1
	.byte	.Ltmp152-.Ltmp151
	.byte	.Ltmp156-.Ltmp154
	.text

	.text	1
.Ltmp154:
	ldar	w2, [x8]
.Ltmp156:
.Ltmp157:
.org (.Ltmp157-(.Ltmp156-.Ltmp154))+(.Ltmp152-.Ltmp151), 0
.Ltmp158:
.org (.Ltmp158-(.Ltmp152-.Ltmp151))+(.Ltmp156-.Ltmp154), 0
	.text


	//NO_APP
	mov	w8, w2
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp159:
	cbnz	x8, .Ltmp159
	//NO_APP
	bl	_dev_err
	ldr	x8, [x19, #7048]
	add	x8, x8, #544
	//APP
.Ltmp160:
	ldr	w2, [x8]
.Ltmp161:
	.section	.altinstructions,"a",@progbits
.Ltmp162:
	.word	.Ltmp160-.Ltmp162
.Ltmp164:
	.word	.Ltmp163-.Ltmp164
	.hword	1
	.byte	.Ltmp161-.Ltmp160
	.byte	.Ltmp165-.Ltmp163
	.text

	.text	1
.Ltmp163:
	ldar	w2, [x8]
.Ltmp165:
.Ltmp166:
.org (.Ltmp166-(.Ltmp165-.Ltmp163))+(.Ltmp161-.Ltmp160), 0
.Ltmp167:
.org (.Ltmp167-(.Ltmp161-.Ltmp160))+(.Ltmp165-.Ltmp163), 0
	.text


	//NO_APP
	mov	w8, w2
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp168:
	cbnz	x8, .Ltmp168
	//NO_APP
	tbz	w2, #31, .LBB16_3
// %bb.1:
	and	w8, w2, #0x1f
	cbz	w8, .LBB16_3
// %bb.2:
	mov	x0, x19
	mov	w1, wzr
	bl	ufshcd_update_evt_hist
.LBB16_3:
	ldr	x8, [x19, #7048]
	add	x8, x8, #548
	//APP
.Ltmp169:
	ldr	w2, [x8]
.Ltmp170:
	.section	.altinstructions,"a",@progbits
.Ltmp171:
	.word	.Ltmp169-.Ltmp171
.Ltmp173:
	.word	.Ltmp172-.Ltmp173
	.hword	1
	.byte	.Ltmp170-.Ltmp169
	.byte	.Ltmp174-.Ltmp172
	.text

	.text	1
.Ltmp172:
	ldar	w2, [x8]
.Ltmp174:
.Ltmp175:
.org (.Ltmp175-(.Ltmp174-.Ltmp172))+(.Ltmp170-.Ltmp169), 0
.Ltmp176:
.org (.Ltmp176-(.Ltmp170-.Ltmp169))+(.Ltmp174-.Ltmp172), 0
	.text


	//NO_APP
	mov	w8, w2
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp177:
	cbnz	x8, .Ltmp177
	//NO_APP
	tbz	w2, #31, .LBB16_6
// %bb.4:
	and	w8, w2, #0xffff
	cbz	w8, .LBB16_6
// %bb.5:
	mov	x0, x19
	mov	w1, #1
	bl	ufshcd_update_evt_hist
.LBB16_6:
	ldr	x8, [x19, #7048]
	add	x8, x8, #552
	//APP
.Ltmp178:
	ldr	w2, [x8]
.Ltmp179:
	.section	.altinstructions,"a",@progbits
.Ltmp180:
	.word	.Ltmp178-.Ltmp180
.Ltmp182:
	.word	.Ltmp181-.Ltmp182
	.hword	1
	.byte	.Ltmp179-.Ltmp178
	.byte	.Ltmp183-.Ltmp181
	.text

	.text	1
.Ltmp181:
	ldar	w2, [x8]
.Ltmp183:
.Ltmp184:
.org (.Ltmp184-(.Ltmp183-.Ltmp181))+(.Ltmp179-.Ltmp178), 0
.Ltmp185:
.org (.Ltmp185-(.Ltmp179-.Ltmp178))+(.Ltmp183-.Ltmp181), 0
	.text


	//NO_APP
	mov	w8, w2
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp186:
	cbnz	x8, .Ltmp186
	//NO_APP
	tbz	w2, #31, .LBB16_9
// %bb.7:
	and	w8, w2, #0x7
	cbz	w8, .LBB16_9
// %bb.8:
	mov	x0, x19
	mov	w1, #2
	bl	ufshcd_update_evt_hist
.LBB16_9:
	ldr	x8, [x19, #7048]
	add	x8, x8, #556
	//APP
.Ltmp187:
	ldr	w2, [x8]
.Ltmp188:
	.section	.altinstructions,"a",@progbits
.Ltmp189:
	.word	.Ltmp187-.Ltmp189
.Ltmp191:
	.word	.Ltmp190-.Ltmp191
	.hword	1
	.byte	.Ltmp188-.Ltmp187
	.byte	.Ltmp192-.Ltmp190
	.text

	.text	1
.Ltmp190:
	ldar	w2, [x8]
.Ltmp192:
.Ltmp193:
.org (.Ltmp193-(.Ltmp192-.Ltmp190))+(.Ltmp188-.Ltmp187), 0
.Ltmp194:
.org (.Ltmp194-(.Ltmp188-.Ltmp187))+(.Ltmp192-.Ltmp190), 0
	.text


	//NO_APP
	mov	w8, w2
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp195:
	cbnz	x8, .Ltmp195
	//NO_APP
	tbz	w2, #31, .LBB16_12
// %bb.10:
	and	w8, w2, #0x7f
	cbz	w8, .LBB16_12
// %bb.11:
	mov	x0, x19
	mov	w1, #3
	bl	ufshcd_update_evt_hist
.LBB16_12:
	ldr	x8, [x19, #7048]
	add	x8, x8, #560
	//APP
.Ltmp196:
	ldr	w2, [x8]
.Ltmp197:
	.section	.altinstructions,"a",@progbits
.Ltmp198:
	.word	.Ltmp196-.Ltmp198
.Ltmp200:
	.word	.Ltmp199-.Ltmp200
	.hword	1
	.byte	.Ltmp197-.Ltmp196
	.byte	.Ltmp201-.Ltmp199
	.text

	.text	1
.Ltmp199:
	ldar	w2, [x8]
.Ltmp201:
.Ltmp202:
.org (.Ltmp202-(.Ltmp201-.Ltmp199))+(.Ltmp197-.Ltmp196), 0
.Ltmp203:
.org (.Ltmp203-(.Ltmp197-.Ltmp196))+(.Ltmp201-.Ltmp199), 0
	.text


	//NO_APP
	mov	w8, w2
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp204:
	cbnz	x8, .Ltmp204
	//NO_APP
	mvn	w8, w2
	tst	w8, #0x80000001
	b.eq	.LBB16_15
.LBB16_13:
	mov	w8, #7136
	ldrb	w8, [x19, x8]
	tbnz	w8, #3, .LBB16_16
.LBB16_14:
	mov	x0, x19
	bl	schedule_ufs_dsm_work
	ldp	x20, x19, [sp, #32]             // 16-byte Folded Reload
	ldr	x21, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #48             // 16-byte Folded Reload
	retab
.LBB16_15:
	mov	x0, x19
	mov	w1, #4
	bl	ufshcd_update_evt_hist
	b	.LBB16_13
.LBB16_16:
	ldr	x8, [x19, #7048]
	adrp	x1, .L.str.31
	add	x1, x1, :lo12:.L.str.31
	adrp	x2, .L__func__.dfa_dsm_handler
	add	x2, x2, :lo12:.L__func__.dfa_dsm_handler
	add	x8, x8, #564
	//APP
.Ltmp205:
	ldr	w8, [x8]
.Ltmp206:
	.section	.altinstructions,"a",@progbits
.Ltmp207:
	.word	.Ltmp205-.Ltmp207
.Ltmp209:
	.word	.Ltmp208-.Ltmp209
	.hword	1
	.byte	.Ltmp206-.Ltmp205
	.byte	.Ltmp210-.Ltmp208
	.text

	.text	1
.Ltmp208:
	ldar	w8, [x8]
.Ltmp210:
.Ltmp211:
.org (.Ltmp211-(.Ltmp210-.Ltmp208))+(.Ltmp206-.Ltmp205), 0
.Ltmp212:
.org (.Ltmp212-(.Ltmp206-.Ltmp205))+(.Ltmp210-.Ltmp208), 0
	.text


	//NO_APP
	//APP
	dmb	oshld
	//NO_APP
	mov	w9, w8
	//APP
	eor	x9, x9, x9
.Ltmp213:
	cbnz	x9, .Ltmp213
	//NO_APP
	str	w8, [x19, #7420]
	ldr	x8, [x19, #7048]
	add	x8, x8, #568
	//APP
.Ltmp214:
	ldr	w4, [x8]
.Ltmp215:
	.section	.altinstructions,"a",@progbits
.Ltmp216:
	.word	.Ltmp214-.Ltmp216
.Ltmp218:
	.word	.Ltmp217-.Ltmp218
	.hword	1
	.byte	.Ltmp215-.Ltmp214
	.byte	.Ltmp219-.Ltmp217
	.text

	.text	1
.Ltmp217:
	ldar	w4, [x8]
.Ltmp219:
.Ltmp220:
.org (.Ltmp220-(.Ltmp219-.Ltmp217))+(.Ltmp215-.Ltmp214), 0
.Ltmp221:
.org (.Ltmp221-(.Ltmp215-.Ltmp214))+(.Ltmp219-.Ltmp217), 0
	.text


	//NO_APP
	//APP
	dmb	oshld
	//NO_APP
	mov	w8, w4
	//APP
	eor	x8, x8, x8
.Ltmp222:
	cbnz	x8, .Ltmp222
	//NO_APP
	str	w4, [x19, #7424]
	ldr	x0, [x19, #96]
	ldr	w3, [x19, #7420]
	bl	_dev_err
	b	.LBB16_14
.Lfunc_end16:
	.size	dfa_dsm_handler, .Lfunc_end16-dfa_dsm_handler
                                        // -- End function
	.globl	dfa_get_intr_core_irq           // -- Begin function dfa_get_intr_core_irq
	.p2align	2
	.type	dfa_get_intr_core_irq,@function
dfa_get_intr_core_irq:                  // @dfa_get_intr_core_irq
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	str	x19, [sp, #16]                  // 8-byte Folded Spill
	mov	x19, x1
	mov	w1, #1
	mov	x29, sp
	bl	platform_get_irq
	str	w0, [x19, #7124]
	tbnz	w0, #31, .LBB17_2
.LBB17_1:
	ldr	x19, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.LBB17_2:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.32
	add	x1, x1, :lo12:.L.str.32
	bl	_dev_err
	b	.LBB17_1
.Lfunc_end17:
	.size	dfa_get_intr_core_irq, .Lfunc_end17-dfa_get_intr_core_irq
                                        // -- End function
	.globl	dfa_mcq_add_timeout_check_timer // -- Begin function dfa_mcq_add_timeout_check_timer
	.p2align	2
	.type	dfa_mcq_add_timeout_check_timer,@function
dfa_mcq_add_timeout_check_timer:        // @dfa_mcq_add_timeout_check_timer
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	adrp	x9, :got:jiffies
	mov	w8, #6984
	add	x0, x0, x8
	mov	x29, sp
	ldr	x9, [x9, :got_lo12:jiffies]
	ldr	x9, [x9]
	add	x1, x9, #500
	bl	mod_timer
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	retab
.Lfunc_end18:
	.size	dfa_mcq_add_timeout_check_timer, .Lfunc_end18-dfa_mcq_add_timeout_check_timer
                                        // -- End function
	.globl	dfa_dhq_slot_clear              // -- Begin function dfa_dhq_slot_clear
	.p2align	2
	.type	dfa_dhq_slot_clear,@function
dfa_dhq_slot_clear:                     // @dfa_dhq_slot_clear
// %bb.0:
	ldr	w8, [x0, #7080]
	cbz	w8, .LBB19_3
// %bb.1:
	mov	x8, xzr
	mov	x9, xzr
.LBB19_2:                               // =>This Inner Loop Header: Depth=1
	ldr	x10, [x0, #7072]
	add	x9, x9, #1
	add	x10, x10, x8
	add	x8, x8, #80
	ldr	x11, [x10, #48]
	ldr	w12, [x10, #36]
	add	x11, x11, x12, lsl #3
	add	x11, x11, #2272
	//APP
.Ltmp223:
	ldr	w11, [x11]
.Ltmp224:
	.section	.altinstructions,"a",@progbits
.Ltmp225:
	.word	.Ltmp223-.Ltmp225
.Ltmp227:
	.word	.Ltmp226-.Ltmp227
	.hword	1
	.byte	.Ltmp224-.Ltmp223
	.byte	.Ltmp228-.Ltmp226
	.text

	.text	1
.Ltmp226:
	ldar	w11, [x11]
.Ltmp228:
.Ltmp229:
.org (.Ltmp229-(.Ltmp228-.Ltmp226))+(.Ltmp224-.Ltmp223), 0
.Ltmp230:
.org (.Ltmp230-(.Ltmp224-.Ltmp223))+(.Ltmp228-.Ltmp226), 0
	.text


	//NO_APP
	mov	w12, w11
	//APP
	dmb	oshld
	//NO_APP
	lsr	w11, w11, #6
	//APP
	eor	x12, x12, x12
.Ltmp231:
	cbnz	x12, .Ltmp231
	//NO_APP
	ldr	x12, [x10, #48]
	ldr	w13, [x10, #36]
	str	w11, [x10, #64]
	add	x12, x12, x13, lsl #3
	add	x12, x12, #2276
	//APP
.Ltmp232:
	ldr	w11, [x12]
.Ltmp233:
	.section	.altinstructions,"a",@progbits
.Ltmp234:
	.word	.Ltmp232-.Ltmp234
.Ltmp236:
	.word	.Ltmp235-.Ltmp236
	.hword	1
	.byte	.Ltmp233-.Ltmp232
	.byte	.Ltmp237-.Ltmp235
	.text

	.text	1
.Ltmp235:
	ldar	w11, [x12]
.Ltmp237:
.Ltmp238:
.org (.Ltmp238-(.Ltmp237-.Ltmp235))+(.Ltmp233-.Ltmp232), 0
.Ltmp239:
.org (.Ltmp239-(.Ltmp233-.Ltmp232))+(.Ltmp237-.Ltmp235), 0
	.text


	//NO_APP
	mov	w12, w11
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x12, x12, x12
.Ltmp240:
	cbnz	x12, .Ltmp240
	//NO_APP
	lsr	w11, w11, #6
	ldr	x12, [x10, #48]
	ldr	w13, [x10, #36]
	str	w11, [x10, #60]
	add	x12, x12, x13, lsl #3
	add	x12, x12, #3552
	//APP
.Ltmp241:
	ldr	w11, [x12]
.Ltmp242:
	.section	.altinstructions,"a",@progbits
.Ltmp243:
	.word	.Ltmp241-.Ltmp243
.Ltmp245:
	.word	.Ltmp244-.Ltmp245
	.hword	1
	.byte	.Ltmp242-.Ltmp241
	.byte	.Ltmp246-.Ltmp244
	.text

	.text	1
.Ltmp244:
	ldar	w11, [x12]
.Ltmp246:
.Ltmp247:
.org (.Ltmp247-(.Ltmp246-.Ltmp244))+(.Ltmp242-.Ltmp241), 0
.Ltmp248:
.org (.Ltmp248-(.Ltmp242-.Ltmp241))+(.Ltmp246-.Ltmp244), 0
	.text


	//NO_APP
	mov	w12, w11
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x12, x12, x12
.Ltmp249:
	cbnz	x12, .Ltmp249
	//NO_APP
	lsr	w11, w11, #5
	ldr	x12, [x10, #48]
	ldr	w13, [x10, #36]
	str	w11, [x10, #76]
	add	x12, x12, x13, lsl #3
	add	x12, x12, #3556
	//APP
.Ltmp250:
	ldr	w11, [x12]
.Ltmp251:
	.section	.altinstructions,"a",@progbits
.Ltmp252:
	.word	.Ltmp250-.Ltmp252
.Ltmp254:
	.word	.Ltmp253-.Ltmp254
	.hword	1
	.byte	.Ltmp251-.Ltmp250
	.byte	.Ltmp255-.Ltmp253
	.text

	.text	1
.Ltmp253:
	ldar	w11, [x12]
.Ltmp255:
.Ltmp256:
.org (.Ltmp256-(.Ltmp255-.Ltmp253))+(.Ltmp251-.Ltmp250), 0
.Ltmp257:
.org (.Ltmp257-(.Ltmp251-.Ltmp250))+(.Ltmp255-.Ltmp253), 0
	.text


	//NO_APP
	mov	w12, w11
	lsr	w11, w11, #5
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x12, x12, x12
.Ltmp258:
	cbnz	x12, .Ltmp258
	//NO_APP
	str	w11, [x10, #72]
	ldr	w10, [x0, #7080]
	cmp	x9, x10
	b.lo	.LBB19_2
.LBB19_3:
	ret
.Lfunc_end19:
	.size	dfa_dhq_slot_clear, .Lfunc_end19-dfa_dhq_slot_clear
                                        // -- End function
	.globl	dfa_config_mcq                  // -- Begin function dfa_config_mcq
	.p2align	2
	.type	dfa_config_mcq,@function
dfa_config_mcq:                         // @dfa_config_mcq
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	stp	x24, x23, [sp, #16]             // 16-byte Folded Spill
	mov	w23, #1
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	ldr	x22, [x0, #296]
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	mov	w10, #1048592
	str	w23, [x0, #7080]
	mov	w8, wzr
	//APP
	dmb	oshst
	//NO_APP
	mov	x29, sp
	ldr	x9, [x22, #32]
	mov	x19, x0
	mov	w20, w1
	add	x9, x9, #1792
	//APP
	str	w10, [x9]
	//NO_APP
	//APP
	dmb	oshst
	//NO_APP
	ldr	x9, [x0, #7048]
	add	x9, x9, #4
	//APP
	str	w8, [x9]
	//NO_APP
	//APP
	dmb	oshst
	//NO_APP
	mov	w9, #4
	ldr	x8, [x0, #7048]
	add	x8, x8, #272
	//APP
	str	w23, [x8]
	//NO_APP
	//APP
	dmb	oshst
	//NO_APP
	ldr	x8, [x0, #7048]
	add	x8, x8, #380
	//APP
	str	w9, [x8]
	//NO_APP
	bl	ufs_disable_auto_h8_status_sync
	//APP
	dmb	oshst
	//NO_APP
	mov	w21, #37855
	ldr	x8, [x19, #7048]
	movk	w21, #4, lsl #16
	add	x8, x8, #12
	//APP
	str	w23, [x8]
	//NO_APP
	//APP
	dsb	st
	//NO_APP
	//APP
	dmb	oshst
	//NO_APP
	ldr	x8, [x19, #7048]
	add	x8, x8, #16
	//APP
	str	w23, [x8]
	//NO_APP
.LBB20_1:                               // =>This Inner Loop Header: Depth=1
	ldr	x8, [x19, #7048]
	add	x8, x8, #12
	//APP
.Ltmp259:
	ldr	w8, [x8]
.Ltmp260:
	.section	.altinstructions,"a",@progbits
.Ltmp261:
	.word	.Ltmp259-.Ltmp261
.Ltmp263:
	.word	.Ltmp262-.Ltmp263
	.hword	1
	.byte	.Ltmp260-.Ltmp259
	.byte	.Ltmp264-.Ltmp262
	.text

	.text	1
.Ltmp262:
	ldar	w8, [x8]
.Ltmp264:
.Ltmp265:
.org (.Ltmp265-(.Ltmp264-.Ltmp262))+(.Ltmp260-.Ltmp259), 0
.Ltmp266:
.org (.Ltmp266-(.Ltmp260-.Ltmp259))+(.Ltmp264-.Ltmp262), 0
	.text


	//NO_APP
	mov	w9, w8
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x9, x9, x9
.Ltmp267:
	cbnz	x9, .Ltmp267
	//NO_APP
	tbnz	w8, #0, .LBB20_9
// %bb.2:                               //   in Loop: Header=BB20_1 Depth=1
	mov	w0, #42950
	bl	__const_udelay
	sub	w21, w21, #1
	cmn	w21, #1
	b.ne	.LBB20_1
.LBB20_3:
	ldr	x8, [x22, #32]
	adrp	x1, .L.str.76
	add	x1, x1, :lo12:.L.str.76
	ldr	x0, [x19, #96]
	add	x8, x8, #12
	//APP
.Ltmp268:
	ldr	w2, [x8]
.Ltmp269:
	.section	.altinstructions,"a",@progbits
.Ltmp270:
	.word	.Ltmp268-.Ltmp270
.Ltmp272:
	.word	.Ltmp271-.Ltmp272
	.hword	1
	.byte	.Ltmp269-.Ltmp268
	.byte	.Ltmp273-.Ltmp271
	.text

	.text	1
.Ltmp271:
	ldar	w2, [x8]
.Ltmp273:
.Ltmp274:
.org (.Ltmp274-(.Ltmp273-.Ltmp271))+(.Ltmp269-.Ltmp268), 0
.Ltmp275:
.org (.Ltmp275-(.Ltmp269-.Ltmp268))+(.Ltmp273-.Ltmp271), 0
	.text


	//NO_APP
	mov	w8, w2
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp276:
	cbnz	x8, .Ltmp276
	//NO_APP
	bl	_dev_err
	ldr	x8, [x22, #32]
	adrp	x1, .L.str.77
	add	x1, x1, :lo12:.L.str.77
	ldr	x0, [x19, #96]
	add	x8, x8, #104
	//APP
.Ltmp277:
	ldr	w2, [x8]
.Ltmp278:
	.section	.altinstructions,"a",@progbits
.Ltmp279:
	.word	.Ltmp277-.Ltmp279
.Ltmp281:
	.word	.Ltmp280-.Ltmp281
	.hword	1
	.byte	.Ltmp278-.Ltmp277
	.byte	.Ltmp282-.Ltmp280
	.text

	.text	1
.Ltmp280:
	ldar	w2, [x8]
.Ltmp282:
.Ltmp283:
.org (.Ltmp283-(.Ltmp282-.Ltmp280))+(.Ltmp278-.Ltmp277), 0
.Ltmp284:
.org (.Ltmp284-(.Ltmp278-.Ltmp277))+(.Ltmp282-.Ltmp280), 0
	.text


	//NO_APP
	mov	w8, w2
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp285:
	cbnz	x8, .Ltmp285
	//NO_APP
	bl	_dev_err
	ldr	x8, [x22, #32]
	adrp	x1, .L.str.78
	add	x1, x1, :lo12:.L.str.78
	ldr	x0, [x19, #96]
	add	x8, x8, #1028
	//APP
.Ltmp286:
	ldr	w2, [x8]
.Ltmp287:
	.section	.altinstructions,"a",@progbits
.Ltmp288:
	.word	.Ltmp286-.Ltmp288
.Ltmp290:
	.word	.Ltmp289-.Ltmp290
	.hword	1
	.byte	.Ltmp287-.Ltmp286
	.byte	.Ltmp291-.Ltmp289
	.text

	.text	1
.Ltmp289:
	ldar	w2, [x8]
.Ltmp291:
.Ltmp292:
.org (.Ltmp292-(.Ltmp291-.Ltmp289))+(.Ltmp287-.Ltmp286), 0
.Ltmp293:
.org (.Ltmp293-(.Ltmp287-.Ltmp286))+(.Ltmp291-.Ltmp289), 0
	.text


	//NO_APP
	mov	w8, w2
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp294:
	cbnz	x8, .Ltmp294
	//NO_APP
	bl	_dev_err
	ldr	x8, [x22, #32]
	adrp	x1, .L.str.79
	add	x1, x1, :lo12:.L.str.79
	ldr	x0, [x19, #96]
	add	x8, x8, #1792
	//APP
.Ltmp295:
	ldr	w2, [x8]
.Ltmp296:
	.section	.altinstructions,"a",@progbits
.Ltmp297:
	.word	.Ltmp295-.Ltmp297
.Ltmp299:
	.word	.Ltmp298-.Ltmp299
	.hword	1
	.byte	.Ltmp296-.Ltmp295
	.byte	.Ltmp300-.Ltmp298
	.text

	.text	1
.Ltmp298:
	ldar	w2, [x8]
.Ltmp300:
.Ltmp301:
.org (.Ltmp301-(.Ltmp300-.Ltmp298))+(.Ltmp296-.Ltmp295), 0
.Ltmp302:
.org (.Ltmp302-(.Ltmp296-.Ltmp295))+(.Ltmp300-.Ltmp298), 0
	.text


	//NO_APP
	mov	w8, w2
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp303:
	cbnz	x8, .Ltmp303
	//NO_APP
	bl	_dev_err
	mov	w20, wzr
	mov	w23, #256
	adrp	x21, .L.str.80
	add	x21, x21, :lo12:.L.str.80
.LBB20_4:                               // =>This Inner Loop Header: Depth=1
	ldr	x8, [x19, #7048]
	mov	x1, x21
	ldr	x0, [x19, #96]
	mov	w2, w20
	add	x8, x8, x23
	//APP
.Ltmp304:
	ldr	w3, [x8]
.Ltmp305:
	.section	.altinstructions,"a",@progbits
.Ltmp306:
	.word	.Ltmp304-.Ltmp306
.Ltmp308:
	.word	.Ltmp307-.Ltmp308
	.hword	1
	.byte	.Ltmp305-.Ltmp304
	.byte	.Ltmp309-.Ltmp307
	.text

	.text	1
.Ltmp307:
	ldar	w3, [x8]
.Ltmp309:
.Ltmp310:
.org (.Ltmp310-(.Ltmp309-.Ltmp307))+(.Ltmp305-.Ltmp304), 0
.Ltmp311:
.org (.Ltmp311-(.Ltmp305-.Ltmp304))+(.Ltmp309-.Ltmp307), 0
	.text


	//NO_APP
	mov	w8, w3
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp312:
	cbnz	x8, .Ltmp312
	//NO_APP
	bl	_dev_err
	add	x23, x23, #4
	add	w20, w20, #1
	cmp	x23, #384
	b.ne	.LBB20_4
// %bb.5:
	mov	w20, wzr
	mov	w23, #512
	adrp	x21, .L.str.81
	add	x21, x21, :lo12:.L.str.81
.LBB20_6:                               // =>This Inner Loop Header: Depth=1
	ldr	x8, [x19, #7048]
	mov	x1, x21
	ldr	x0, [x19, #96]
	mov	w2, w20
	add	x8, x8, x23
	//APP
.Ltmp313:
	ldr	w3, [x8]
.Ltmp314:
	.section	.altinstructions,"a",@progbits
.Ltmp315:
	.word	.Ltmp313-.Ltmp315
.Ltmp317:
	.word	.Ltmp316-.Ltmp317
	.hword	1
	.byte	.Ltmp314-.Ltmp313
	.byte	.Ltmp318-.Ltmp316
	.text

	.text	1
.Ltmp316:
	ldar	w3, [x8]
.Ltmp318:
.Ltmp319:
.org (.Ltmp319-(.Ltmp318-.Ltmp316))+(.Ltmp314-.Ltmp313), 0
.Ltmp320:
.org (.Ltmp320-(.Ltmp314-.Ltmp313))+(.Ltmp318-.Ltmp316), 0
	.text


	//NO_APP
	mov	w8, w3
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp321:
	cbnz	x8, .Ltmp321
	//NO_APP
	bl	_dev_err
	add	x23, x23, #4
	add	w20, w20, #1
	cmp	x23, #640
	b.ne	.LBB20_6
// %bb.7:
	mov	w8, #1
	mov	x0, x19
	str	w8, [x19, #7272]
	bl	dfa_early_reset
	str	wzr, [x19, #7272]
	mov	w9, #1048576
	//APP
	dmb	oshst
	//NO_APP
	mov	w19, #-110
	ldr	x8, [x22, #32]
	add	x8, x8, #1792
	//APP
	str	w9, [x8]
	//NO_APP
.LBB20_8:
	mov	w0, w19
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	retab
.LBB20_9:
	//APP
	dmb	oshst
	//NO_APP
	cmp	w21, #1
	ldr	x8, [x19, #7048]
	mov	w9, #1
	add	x8, x8, #12
	//APP
	str	w9, [x8]
	//NO_APP
	b.lt	.LBB20_3
// %bb.10:
	mov	w8, #48
	mov	w9, #3552
.LBB20_11:                              // =>This Inner Loop Header: Depth=1
	//APP
	dmb	oshst
	//NO_APP
	mov	w10, wzr
	ldr	x11, [x19, #7056]
	add	x11, x11, x8
	//APP
	str	w10, [x11]
	//NO_APP
	//APP
	dmb	oshst
	//NO_APP
	ldr	x11, [x19, #7056]
	add	x11, x11, x8
	add	x8, x8, #28
	sub	x11, x11, #16
	//APP
	str	w10, [x11]
	//NO_APP
	//APP
	dmb	oshst
	//NO_APP
	cmp	x8, #2288
	ldr	x11, [x19, #7056]
	add	x11, x11, x9
	sub	x11, x11, #1276
	//APP
	str	w10, [x11]
	//NO_APP
	//APP
	dmb	oshst
	//NO_APP
	ldr	x11, [x19, #7056]
	add	x11, x11, x9
	add	x9, x9, #8
	//APP
	str	w10, [x11]
	//NO_APP
	b.ne	.LBB20_11
// %bb.12:
	//APP
	dmb	oshst
	//NO_APP
	mov	w9, #2
	ldr	x8, [x19, #7048]
	mov	x0, x19
	add	x8, x8, #272
	//APP
	str	w9, [x8]
	//NO_APP
	//APP
	dmb	oshst
	//NO_APP
	mov	w9, #4
	ldr	x8, [x19, #7048]
	add	x8, x8, #380
	//APP
	str	w9, [x8]
	//NO_APP
	bl	ufs_disable_auto_h8_status_sync
	//APP
	dmb	oshst
	//NO_APP
	mov	w9, #1
	ldr	x8, [x19, #7048]
	add	x8, x8, #16
	//APP
	str	w9, [x8]
	//NO_APP
	//APP
	dmb	oshst
	//NO_APP
	mov	w9, #1048576
	ldr	x8, [x22, #32]
	add	x8, x8, #1792
	//APP
	str	w9, [x8]
	//NO_APP
	//APP
	dmb	oshst
	//NO_APP
	ldr	x8, [x22, #32]
	add	x8, x8, #1792
	//APP
	str	w9, [x8]
	//NO_APP
	tbz	w20, #0, .LBB20_15
// %bb.13:
	ldr	w8, [x19, #7080]
	mov	w2, #3520
	ldr	x0, [x19, #96]
	add	x8, x8, x8, lsl #2
	lsl	x1, x8, #4
	bl	devm_kmalloc
	str	x0, [x19, #7072]
	cbnz	x0, .LBB20_25
// %bb.14:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.82
	add	x1, x1, :lo12:.L.str.82
	bl	_dev_err
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.33
	add	x1, x1, :lo12:.L.str.33
	mov	w2, #-12
	mov	w19, #-12
	bl	_dev_err
	b	.LBB20_8
.LBB20_15:
	ldr	w8, [x19, #7080]
.LBB20_16:
	cbz	w8, .LBB20_19
// %bb.17:
	mov	x8, xzr
	mov	x9, xzr
.LBB20_18:                              // =>This Inner Loop Header: Depth=1
	ldr	x10, [x19, #7072]
	add	x9, x9, #1
	add	x10, x10, x8
	add	x8, x8, #80
	ldr	x11, [x10, #48]
	ldr	w12, [x10, #36]
	add	x11, x11, x12, lsl #3
	add	x11, x11, #2272
	//APP
.Ltmp322:
	ldr	w11, [x11]
.Ltmp323:
	.section	.altinstructions,"a",@progbits
.Ltmp324:
	.word	.Ltmp322-.Ltmp324
.Ltmp326:
	.word	.Ltmp325-.Ltmp326
	.hword	1
	.byte	.Ltmp323-.Ltmp322
	.byte	.Ltmp327-.Ltmp325
	.text

	.text	1
.Ltmp325:
	ldar	w11, [x11]
.Ltmp327:
.Ltmp328:
.org (.Ltmp328-(.Ltmp327-.Ltmp325))+(.Ltmp323-.Ltmp322), 0
.Ltmp329:
.org (.Ltmp329-(.Ltmp323-.Ltmp322))+(.Ltmp327-.Ltmp325), 0
	.text


	//NO_APP
	mov	w12, w11
	//APP
	dmb	oshld
	//NO_APP
	lsr	w11, w11, #6
	//APP
	eor	x12, x12, x12
.Ltmp330:
	cbnz	x12, .Ltmp330
	//NO_APP
	ldr	x12, [x10, #48]
	ldr	w13, [x10, #36]
	str	w11, [x10, #64]
	add	x12, x12, x13, lsl #3
	add	x12, x12, #2276
	//APP
.Ltmp331:
	ldr	w11, [x12]
.Ltmp332:
	.section	.altinstructions,"a",@progbits
.Ltmp333:
	.word	.Ltmp331-.Ltmp333
.Ltmp335:
	.word	.Ltmp334-.Ltmp335
	.hword	1
	.byte	.Ltmp332-.Ltmp331
	.byte	.Ltmp336-.Ltmp334
	.text

	.text	1
.Ltmp334:
	ldar	w11, [x12]
.Ltmp336:
.Ltmp337:
.org (.Ltmp337-(.Ltmp336-.Ltmp334))+(.Ltmp332-.Ltmp331), 0
.Ltmp338:
.org (.Ltmp338-(.Ltmp332-.Ltmp331))+(.Ltmp336-.Ltmp334), 0
	.text


	//NO_APP
	mov	w12, w11
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x12, x12, x12
.Ltmp339:
	cbnz	x12, .Ltmp339
	//NO_APP
	lsr	w11, w11, #6
	ldr	x12, [x10, #48]
	ldr	w13, [x10, #36]
	str	w11, [x10, #60]
	add	x12, x12, x13, lsl #3
	add	x12, x12, #3552
	//APP
.Ltmp340:
	ldr	w11, [x12]
.Ltmp341:
	.section	.altinstructions,"a",@progbits
.Ltmp342:
	.word	.Ltmp340-.Ltmp342
.Ltmp344:
	.word	.Ltmp343-.Ltmp344
	.hword	1
	.byte	.Ltmp341-.Ltmp340
	.byte	.Ltmp345-.Ltmp343
	.text

	.text	1
.Ltmp343:
	ldar	w11, [x12]
.Ltmp345:
.Ltmp346:
.org (.Ltmp346-(.Ltmp345-.Ltmp343))+(.Ltmp341-.Ltmp340), 0
.Ltmp347:
.org (.Ltmp347-(.Ltmp341-.Ltmp340))+(.Ltmp345-.Ltmp343), 0
	.text


	//NO_APP
	mov	w12, w11
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x12, x12, x12
.Ltmp348:
	cbnz	x12, .Ltmp348
	//NO_APP
	lsr	w11, w11, #5
	ldr	x12, [x10, #48]
	ldr	w13, [x10, #36]
	str	w11, [x10, #76]
	add	x12, x12, x13, lsl #3
	add	x12, x12, #3556
	//APP
.Ltmp349:
	ldr	w11, [x12]
.Ltmp350:
	.section	.altinstructions,"a",@progbits
.Ltmp351:
	.word	.Ltmp349-.Ltmp351
.Ltmp353:
	.word	.Ltmp352-.Ltmp353
	.hword	1
	.byte	.Ltmp350-.Ltmp349
	.byte	.Ltmp354-.Ltmp352
	.text

	.text	1
.Ltmp352:
	ldar	w11, [x12]
.Ltmp354:
.Ltmp355:
.org (.Ltmp355-(.Ltmp354-.Ltmp352))+(.Ltmp350-.Ltmp349), 0
.Ltmp356:
.org (.Ltmp356-(.Ltmp350-.Ltmp349))+(.Ltmp354-.Ltmp352), 0
	.text


	//NO_APP
	mov	w12, w11
	lsr	w11, w11, #5
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x12, x12, x12
.Ltmp357:
	cbnz	x12, .Ltmp357
	//NO_APP
	str	w11, [x10, #72]
	ldr	w10, [x19, #7080]
	cmp	x9, x10
	b.lo	.LBB20_18
.LBB20_19:
	ldr	w2, [x19, #7124]
	cmp	w2, #0
	b.gt	.LBB20_21
// %bb.20:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.85
	add	x1, x1, :lo12:.L.str.85
	bl	_dev_err
	mov	w20, #-19
	b	.LBB20_35
.LBB20_21:
	ldr	x24, [x19, #296]
	//APP
	dmb	oshst
	//NO_APP
	ldr	x8, [x19, #7048]
	mov	w10, #48071
	adrp	x2, dfa_acore_irq_handler
	add	x2, x2, :lo12:dfa_acore_irq_handler
	mov	w9, #1
	adrp	x5, .L.str.86
	add	x5, x5, :lo12:.L.str.86
	add	x8, x8, #12
	//APP
	str	w9, [x8]
	//NO_APP
	ldr	x0, [x19, #96]
	ldr	w1, [x19, #7124]
	mov	x3, xzr
	mov	w4, #128
	mov	x6, x19
	pacia	x2, x10
	bl	devm_request_threaded_irq
	mov	w20, w0
	ldr	x0, [x19, #96]
	cbnz	w20, .LBB20_33
// %bb.22:
	mov	w8, #5987
	adrp	x2, dfa_mcq_write_msi_msg
	add	x2, x2, :lo12:dfa_mcq_write_msi_msg
	mov	w1, #325
	pacia	x2, x8
	bl	platform_msi_domain_alloc_irqs
	mov	w20, w0
	ldr	x0, [x19, #96]
	cbnz	w20, .LBB20_39
// %bb.23:
	ldr	x21, [x0, #600]
	add	x8, x0, #600
	cmp	x21, x8
	b.ne	.LBB20_40
.LBB20_24:
	//APP
	dmb	oshst
	//NO_APP
	mov	w10, #1
	ldr	x8, [x19, #7056]
	mov	w9, #131072
	//APP
	str	w9, [x8]
	//NO_APP
	strb	w10, [x24, #333]
	b	.LBB20_36
.LBB20_25:
	ldr	w8, [x19, #7080]
	cbz	w8, .LBB20_28
// %bb.26:
	mov	w8, wzr
	mov	w9, #80
	mov	w10, #64
.LBB20_27:                              // =>This Inner Loop Header: Depth=1
	ldr	x11, [x19, #7072]
	nop
	smaddl	x11, w8, w9, x11
	add	w8, w8, #1
	str	w10, [x11, #32]
	ldr	x12, [x19, #7056]
	str	wzr, [x11, #56]
	str	wzr, [x11, #68]
	str	x12, [x11, #48]
	ldr	w11, [x19, #7080]
	cmp	w8, w11
	b.lo	.LBB20_27
.LBB20_28:
	mov	w8, #6984
	mov	w9, #48793
	adrp	x1, dfa_mcq_transfer_req_check
	add	x1, x1, :lo12:dfa_mcq_transfer_req_check
	add	x0, x19, x8
	mov	w2, wzr
	mov	x3, xzr
	mov	x4, xzr
	pacia	x1, x9
	bl	init_timer_key
	ldr	w8, [x19, #7080]
	cbz	w8, .LBB20_19
// %bb.29:
	mov	w21, wzr
	mov	w22, #80
	adrp	x20, .L.str.83
	add	x20, x20, :lo12:.L.str.83
	adrp	x23, .L.str.84
	add	x23, x23, :lo12:.L.str.84
.LBB20_30:                              // =>This Inner Loop Header: Depth=1
	ldr	x8, [x19, #7072]
	mov	w3, #3264
	ldr	x0, [x19, #96]
	mov	x4, xzr
	smaddl	x24, w21, w22, x8
	add	x2, x24, #8
	ldr	w8, [x24, #32]
	lsl	x1, x8, #6
	bl	dmam_alloc_attrs
	str	x0, [x24]
	cbz	x0, .LBB20_46
// %bb.31:                              //   in Loop: Header=BB20_30 Depth=1
	ldr	w8, [x24, #32]
	add	x2, x24, #24
	ldr	x0, [x19, #96]
	mov	w3, #3264
	mov	x4, xzr
	lsl	x1, x8, #5
	bl	dmam_alloc_attrs
	str	x0, [x24, #16]
	cbz	x0, .LBB20_45
// %bb.32:                              //   in Loop: Header=BB20_30 Depth=1
	ldr	w8, [x19, #7080]
	add	w21, w21, #1
	cmp	w21, w8
	b.lo	.LBB20_30
	b	.LBB20_16
.LBB20_33:
	adrp	x1, .L.str.87
	add	x1, x1, :lo12:.L.str.87
.LBB20_34:
	mov	w2, w20
	bl	_dev_err
.LBB20_35:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.34
	add	x1, x1, :lo12:.L.str.34
	mov	w2, w20
	bl	_dev_info
.LBB20_36:
	ldr	x8, [x19, #7056]
	mov	x0, x19
	add	x8, x8, #4
	//APP
.Ltmp358:
	ldr	w8, [x8]
.Ltmp359:
	.section	.altinstructions,"a",@progbits
.Ltmp360:
	.word	.Ltmp358-.Ltmp360
.Ltmp362:
	.word	.Ltmp361-.Ltmp362
	.hword	1
	.byte	.Ltmp359-.Ltmp358
	.byte	.Ltmp363-.Ltmp361
	.text

	.text	1
.Ltmp361:
	ldar	w8, [x8]
.Ltmp363:
.Ltmp364:
.org (.Ltmp364-(.Ltmp363-.Ltmp361))+(.Ltmp359-.Ltmp358), 0
.Ltmp365:
.org (.Ltmp365-(.Ltmp359-.Ltmp358))+(.Ltmp363-.Ltmp361), 0
	.text


	//NO_APP
	//APP
	dmb	oshld
	//NO_APP
	mov	w9, w8
	orr	w8, w8, #0x1
	//APP
	eor	x9, x9, x9
.Ltmp366:
	cbnz	x9, .Ltmp366
	//NO_APP
	//APP
	dmb	oshst
	//NO_APP
	ldr	x9, [x19, #7056]
	add	x9, x9, #4
	//APP
	str	w8, [x9]
	//NO_APP
	bl	dfa_mcq_make_queues_operational
	mov	w8, #6828
	ldrb	w9, [x19, #259]
	mov	w10, #1
	strb	w10, [x19, x8]
	tbz	w9, #1, .LBB20_38
// %bb.37:
	//APP
	dmb	oshst
	//NO_APP
	mov	w9, #13776
	ldr	x8, [x19]
	adrp	x1, .L.str.16
	add	x1, x1, :lo12:.L.str.16
	add	x8, x8, x9
	//APP
.Ltmp367:
	ldr	w8, [x8]
.Ltmp368:
	.section	.altinstructions,"a",@progbits
.Ltmp369:
	.word	.Ltmp367-.Ltmp369
.Ltmp371:
	.word	.Ltmp370-.Ltmp371
	.hword	1
	.byte	.Ltmp368-.Ltmp367
	.byte	.Ltmp372-.Ltmp370
	.text

	.text	1
.Ltmp370:
	ldar	w8, [x8]
.Ltmp372:
.Ltmp373:
.org (.Ltmp373-(.Ltmp372-.Ltmp370))+(.Ltmp368-.Ltmp367), 0
.Ltmp374:
.org (.Ltmp374-(.Ltmp368-.Ltmp367))+(.Ltmp372-.Ltmp370), 0
	.text


	//NO_APP
	mov	w10, w8
	//APP
	dmb	oshld
	//NO_APP
	orr	w8, w8, #0x100
	//APP
	eor	x10, x10, x10
.Ltmp375:
	cbnz	x10, .Ltmp375
	//NO_APP
	ldr	x10, [x19]
	add	x10, x10, x9
	//APP
	str	w8, [x10]
	//NO_APP
	ldr	x8, [x19]
	ldr	x0, [x19, #96]
	add	x8, x8, x9
	//APP
.Ltmp376:
	ldr	w2, [x8]
.Ltmp377:
	.section	.altinstructions,"a",@progbits
.Ltmp378:
	.word	.Ltmp376-.Ltmp378
.Ltmp380:
	.word	.Ltmp379-.Ltmp380
	.hword	1
	.byte	.Ltmp377-.Ltmp376
	.byte	.Ltmp381-.Ltmp379
	.text

	.text	1
.Ltmp379:
	ldar	w2, [x8]
.Ltmp381:
.Ltmp382:
.org (.Ltmp382-(.Ltmp381-.Ltmp379))+(.Ltmp377-.Ltmp376), 0
.Ltmp383:
.org (.Ltmp383-(.Ltmp377-.Ltmp376))+(.Ltmp381-.Ltmp379), 0
	.text


	//NO_APP
	mov	w8, w2
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp384:
	cbnz	x8, .Ltmp384
	//NO_APP
	bl	_dev_err
.LBB20_38:
	ldr	x8, [x19, #7056]
	mov	w9, #4912
	ldr	x0, [x19, #96]
	//APP
.Ltmp385:
	ldr	w2, [x8]
.Ltmp386:
	.section	.altinstructions,"a",@progbits
.Ltmp387:
	.word	.Ltmp385-.Ltmp387
.Ltmp389:
	.word	.Ltmp388-.Ltmp389
	.hword	1
	.byte	.Ltmp386-.Ltmp385
	.byte	.Ltmp390-.Ltmp388
	.text

	.text	1
.Ltmp388:
	ldar	w2, [x8]
.Ltmp390:
.Ltmp391:
.org (.Ltmp391-(.Ltmp390-.Ltmp388))+(.Ltmp386-.Ltmp385), 0
.Ltmp392:
.org (.Ltmp392-(.Ltmp386-.Ltmp385))+(.Ltmp390-.Ltmp388), 0
	.text


	//NO_APP
	mov	w8, w2
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp393:
	cbnz	x8, .Ltmp393
	//NO_APP
	adrp	x1, .L.str.35
	add	x1, x1, :lo12:.L.str.35
	ldr	x8, [x19, #7056]
	add	x8, x8, #16
	//APP
.Ltmp394:
	ldr	w3, [x8]
.Ltmp395:
	.section	.altinstructions,"a",@progbits
.Ltmp396:
	.word	.Ltmp394-.Ltmp396
.Ltmp398:
	.word	.Ltmp397-.Ltmp398
	.hword	1
	.byte	.Ltmp395-.Ltmp394
	.byte	.Ltmp399-.Ltmp397
	.text

	.text	1
.Ltmp397:
	ldar	w3, [x8]
.Ltmp399:
.Ltmp400:
.org (.Ltmp400-(.Ltmp399-.Ltmp397))+(.Ltmp395-.Ltmp394), 0
.Ltmp401:
.org (.Ltmp401-(.Ltmp395-.Ltmp394))+(.Ltmp399-.Ltmp397), 0
	.text


	//NO_APP
	mov	w8, w3
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp402:
	cbnz	x8, .Ltmp402
	//NO_APP
	ldr	x8, [x19, #7056]
	add	x8, x8, #20
	//APP
.Ltmp403:
	ldr	w4, [x8]
.Ltmp404:
	.section	.altinstructions,"a",@progbits
.Ltmp405:
	.word	.Ltmp403-.Ltmp405
.Ltmp407:
	.word	.Ltmp406-.Ltmp407
	.hword	1
	.byte	.Ltmp404-.Ltmp403
	.byte	.Ltmp408-.Ltmp406
	.text

	.text	1
.Ltmp406:
	ldar	w4, [x8]
.Ltmp408:
.Ltmp409:
.org (.Ltmp409-(.Ltmp408-.Ltmp406))+(.Ltmp404-.Ltmp403), 0
.Ltmp410:
.org (.Ltmp410-(.Ltmp404-.Ltmp403))+(.Ltmp408-.Ltmp406), 0
	.text


	//NO_APP
	mov	w8, w4
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp411:
	cbnz	x8, .Ltmp411
	//NO_APP
	ldr	x8, [x19, #7056]
	add	x8, x8, #4
	//APP
.Ltmp412:
	ldr	w5, [x8]
.Ltmp413:
	.section	.altinstructions,"a",@progbits
.Ltmp414:
	.word	.Ltmp412-.Ltmp414
.Ltmp416:
	.word	.Ltmp415-.Ltmp416
	.hword	1
	.byte	.Ltmp413-.Ltmp412
	.byte	.Ltmp417-.Ltmp415
	.text

	.text	1
.Ltmp415:
	ldar	w5, [x8]
.Ltmp417:
.Ltmp418:
.org (.Ltmp418-(.Ltmp417-.Ltmp415))+(.Ltmp413-.Ltmp412), 0
.Ltmp419:
.org (.Ltmp419-(.Ltmp413-.Ltmp412))+(.Ltmp417-.Ltmp415), 0
	.text


	//NO_APP
	mov	w8, w5
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp420:
	cbnz	x8, .Ltmp420
	//NO_APP
	ldr	x8, [x19, #7056]
	add	x8, x8, x9
	//APP
.Ltmp421:
	ldr	w6, [x8]
.Ltmp422:
	.section	.altinstructions,"a",@progbits
.Ltmp423:
	.word	.Ltmp421-.Ltmp423
.Ltmp425:
	.word	.Ltmp424-.Ltmp425
	.hword	1
	.byte	.Ltmp422-.Ltmp421
	.byte	.Ltmp426-.Ltmp424
	.text

	.text	1
.Ltmp424:
	ldar	w6, [x8]
.Ltmp426:
.Ltmp427:
.org (.Ltmp427-(.Ltmp426-.Ltmp424))+(.Ltmp422-.Ltmp421), 0
.Ltmp428:
.org (.Ltmp428-(.Ltmp422-.Ltmp421))+(.Ltmp426-.Ltmp424), 0
	.text


	//NO_APP
	mov	w8, w6
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp429:
	cbnz	x8, .Ltmp429
	//NO_APP
	mov	w9, #4916
	ldr	x8, [x19, #7056]
	add	x8, x8, x9
	//APP
.Ltmp430:
	ldr	w7, [x8]
.Ltmp431:
	.section	.altinstructions,"a",@progbits
.Ltmp432:
	.word	.Ltmp430-.Ltmp432
.Ltmp434:
	.word	.Ltmp433-.Ltmp434
	.hword	1
	.byte	.Ltmp431-.Ltmp430
	.byte	.Ltmp435-.Ltmp433
	.text

	.text	1
.Ltmp433:
	ldar	w7, [x8]
.Ltmp435:
.Ltmp436:
.org (.Ltmp436-(.Ltmp435-.Ltmp433))+(.Ltmp431-.Ltmp430), 0
.Ltmp437:
.org (.Ltmp437-(.Ltmp431-.Ltmp430))+(.Ltmp435-.Ltmp433), 0
	.text


	//NO_APP
	mov	w8, w7
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp438:
	cbnz	x8, .Ltmp438
	//NO_APP
	bl	_dev_err
	mov	w19, wzr
	b	.LBB20_8
.LBB20_39:
	adrp	x1, .L.str.88
	add	x1, x1, :lo12:.L.str.88
	b	.LBB20_34
.LBB20_40:
	mov	w8, #48071
	adrp	x22, dfa_mcq_esi_handler
	add	x22, x22, :lo12:dfa_mcq_esi_handler
	adrp	x23, .L.str.89
	add	x23, x23, :lo12:.L.str.89
	pacia	x22, x8
	b	.LBB20_42
.LBB20_41:                              //   in Loop: Header=BB20_42 Depth=1
	ldr	x21, [x21]
	add	x8, x0, #600
	cmp	x21, x8
	b.eq	.LBB20_24
.LBB20_42:                              // =>This Inner Loop Header: Depth=1
	ldrh	w8, [x21, #80]
	cmp	w8, #220
	b.ne	.LBB20_41
// %bb.43:                              //   in Loop: Header=BB20_42 Depth=1
	ldr	w1, [x21, #16]
	mov	x2, x22
	mov	x3, xzr
	mov	w4, #128
	mov	x5, x23
	mov	x6, x21
	bl	devm_request_threaded_irq
	cbnz	w0, .LBB20_47
// %bb.44:                              //   in Loop: Header=BB20_42 Depth=1
	ldr	x0, [x19, #96]
	b	.LBB20_41
.LBB20_45:
	mov	x20, x23
.LBB20_46:
	ldr	x0, [x19, #96]
	mov	x1, x20
	bl	_dev_err
	mov	w19, #-12
	b	.LBB20_8
.LBB20_47:
	mov	w20, w0
	ldr	x0, [x19, #96]
	ldr	w3, [x21, #16]
	adrp	x1, .L.str.90
	add	x1, x1, :lo12:.L.str.90
	adrp	x2, .L__func__.dfa_mcq_config_esi
	add	x2, x2, :lo12:.L__func__.dfa_mcq_config_esi
	mov	w4, w20
	bl	_dev_err
	ldr	x0, [x19, #96]
	ldr	x22, [x0, #600]
.LBB20_48:                              // =>This Inner Loop Header: Depth=1
	add	x8, x0, #600
	cmp	x22, x8
	b.eq	.LBB20_51
// %bb.49:                              //   in Loop: Header=BB20_48 Depth=1
	cmp	x22, x21
	b.eq	.LBB20_51
// %bb.50:                              //   in Loop: Header=BB20_48 Depth=1
	ldr	w1, [x22, #16]
	mov	x2, x19
	bl	devm_free_irq
	ldr	x0, [x19, #96]
	ldr	x22, [x22]
	b	.LBB20_48
.LBB20_51:
	ldr	w1, [x19, #7124]
	mov	x2, x19
	bl	devm_free_irq
	ldr	x0, [x19, #96]
	bl	platform_msi_domain_free_irqs
	b	.LBB20_35
.Lfunc_end20:
	.size	dfa_config_mcq, .Lfunc_end20-dfa_config_mcq
                                        // -- End function
	.globl	dfa_prepare_req_desc_hdr        // -- Begin function dfa_prepare_req_desc_hdr
	.p2align	2
	.type	dfa_prepare_req_desc_hdr,@function
dfa_prepare_req_desc_hdr:               // @dfa_prepare_req_desc_hdr
// %bb.0:
	ldr	x8, [x0, #184]
	cmp	w2, #2
	b.eq	.LBB21_3
// %bb.1:
	cmp	w2, #1
	b.ne	.LBB21_4
// %bb.2:
	mov	w9, #301989888
	mov	w10, #32
	b	.LBB21_5
.LBB21_3:
	mov	w9, #335544320
	mov	w10, #64
	b	.LBB21_5
.LBB21_4:
	mov	w10, wzr
	mov	w9, #268435456
.LBB21_5:
	strb	w10, [x1]
	orr	w12, w9, #0x1000000
	ldrb	w11, [x0, #109]
	strh	wzr, [x8, #28]
	ldr	w10, [x8, #8]
	cmp	w11, #0
	orr	w10, w10, #0xf
	csel	w9, w9, w12, eq
	stp	w10, wzr, [x8, #8]
	stp	w9, wzr, [x8]
	ret
.Lfunc_end21:
	.size	dfa_prepare_req_desc_hdr, .Lfunc_end21-dfa_prepare_req_desc_hdr
                                        // -- End function
	.globl	dfa_uie_utrd_prepare            // -- Begin function dfa_uie_utrd_prepare
	.p2align	2
	.type	dfa_uie_utrd_prepare,@function
dfa_uie_utrd_prepare:                   // @dfa_uie_utrd_prepare
// %bb.0:
	pacib	x30, sp
	sub	sp, sp, #128
	stp	x29, x30, [sp, #80]             // 16-byte Folded Spill
	add	x29, sp, #80
	stp	x22, x21, [sp, #96]             // 16-byte Folded Spill
	stp	x20, x19, [sp, #112]            // 16-byte Folded Spill
	stp	xzr, xzr, [sp, #56]
	stp	xzr, xzr, [sp, #40]
	stp	xzr, xzr, [sp, #24]
	str	wzr, [sp, #20]
	str	xzr, [sp, #8]
	str	wzr, [sp, #4]
	cbz	x1, .LBB22_8
// %bb.1:
	ldr	x8, [x1, #72]
	mov	x20, x1
	mov	x19, x0
	ldr	x21, [x1, #184]
	ldr	x9, [x8, #224]
	ldrb	w9, [x9]
	cmp	w9, #40
	b.eq	.LBB22_4
// %bb.2:
	cmp	w9, #136
	b.eq	.LBB22_4
// %bb.3:
	cmp	w9, #42
	b.ne	.LBB22_7
.LBB22_4:
	mov	w9, #8388608
	ldr	x8, [x8, #272]
	str	w9, [sp, #72]
	cbz	x8, .LBB22_7
// %bb.5:
	ldr	x8, [x8, #192]
	cbz	x8, .LBB22_7
// %bb.6:
	add	x2, sp, #4
	add	x3, sp, #20
	add	x4, sp, #8
	mov	x0, x19
	mov	x1, x20
	bl	hufs_crypto_set_keyindex
	ldr	x8, [x20, #72]
	add	x9, sp, #24
	add	x2, x9, #32
	add	x3, x9, #36
	add	x4, x9, #40
	add	x5, x9, #44
	ldr	x8, [x8, #272]
	mov	x0, x20
	mov	x1, x19
	ldr	x8, [x8, #56]
	ldr	x22, [x8, #128]
	bl	hufs_get_meta_data_factor
	ldr	w8, [sp, #72]
	ldr	w9, [sp, #20]
	ldr	w10, [sp, #4]
	orr	w8, w9, w8
	lsr	x9, x22, #32
	orr	w9, w10, w9
	stp	w8, w22, [sp, #24]
	str	w9, [sp, #36]
	ldr	w9, [x21]
	orr	w8, w9, w8
	str	w8, [x21]
	ldr	w8, [sp, #28]
	str	w8, [x21, #4]
	ldr	w8, [sp, #36]
	str	w8, [x21, #12]
	ldr	w8, [sp, #56]
	str	w8, [x21, #32]
	ldr	w8, [sp, #60]
	str	w8, [x21, #36]
	ldr	w8, [sp, #64]
	str	w8, [x21, #40]
	ldr	w8, [sp, #68]
	str	w8, [x21, #44]
.LBB22_7:
	ldp	x20, x19, [sp, #112]            // 16-byte Folded Reload
	ldp	x22, x21, [sp, #96]             // 16-byte Folded Reload
	ldp	x29, x30, [sp, #80]             // 16-byte Folded Reload
	add	sp, sp, #128
	retab
.LBB22_8:
	mov	x19, x0
	ldr	x0, [x0, #96]
	adrp	x1, .L.str.36
	add	x1, x1, :lo12:.L.str.36
	bl	_dev_err
	b	.LBB22_7
.Lfunc_end22:
	.size	dfa_uie_utrd_prepare, .Lfunc_end22-dfa_uie_utrd_prepare
                                        // -- End function
	.globl	dfa_memory_alloc                // -- Begin function dfa_memory_alloc
	.p2align	2
	.type	dfa_memory_alloc,@function
dfa_memory_alloc:                       // @dfa_memory_alloc
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	ldr	w9, [x0, #264]
	mov	w8, #5120
	ldr	x10, [x0, #304]
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	mov	x19, x0
	ldr	x0, [x0, #96]
	sub	w9, w9, #1
	add	x20, x19, #64
	add	x8, x8, x10, lsl #8
	sxtw	x9, w9
	mov	w10, #19456
	mov	x2, x20
	madd	x1, x8, x9, x10
	mov	w3, #3264
	mov	x4, xzr
	mov	x29, sp
	bl	dmam_alloc_attrs
	str	x0, [x19, #32]
	cbz	x0, .LBB23_7
// %bb.1:
	ldrh	w8, [x20]
	tst	w8, #0xfff
	b.ne	.LBB23_6
// %bb.2:
	ldrsw	x8, [x19, #264]
	mov	w9, #216
	umulh	x10, x8, x9
	cmp	xzr, x10
	b.ne	.LBB23_8
// %bb.3:
	mul	x1, x8, x9
	ldr	x0, [x19, #96]
	mov	w2, #3520
	bl	devm_kmalloc
	str	x0, [x19, #224]
	cbz	x0, .LBB23_9
// %bb.4:
	mov	w0, wzr
.LBB23_5:
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.LBB23_6:
	adrp	x0, .L.str.10
	add	x0, x0, :lo12:.L.str.10
	mov	w1, #1584
	mov	w2, #9
	mov	x3, xzr
	bl	warn_slowpath_fmt
.LBB23_7:
	adrp	x1, .L.str.37
	add	x1, x1, :lo12:.L.str.37
	b	.LBB23_10
.LBB23_8:
	str	xzr, [x19, #224]
.LBB23_9:
	adrp	x1, .L.str.38
	add	x1, x1, :lo12:.L.str.38
.LBB23_10:
	ldr	x0, [x19, #96]
	bl	_dev_err
	mov	w0, #-12
	b	.LBB23_5
.Lfunc_end23:
	.size	dfa_memory_alloc, .Lfunc_end23-dfa_memory_alloc
                                        // -- End function
	.globl	dfa_lrbp_configure              // -- Begin function dfa_lrbp_configure
	.p2align	2
	.type	dfa_lrbp_configure,@function
dfa_lrbp_configure:                     // @dfa_lrbp_configure
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-96]!           // 16-byte Folded Spill
	ldr	x8, [x0, #224]
	mov	w9, #216
	stp	x22, x21, [sp, #64]             // 16-byte Folded Spill
	mov	w11, #17408
	stp	x28, x27, [sp, #16]             // 16-byte Folded Spill
	cmp	w1, #15
	umaddl	x22, w1, w9, x8
	stp	x26, x25, [sp, #32]             // 16-byte Folded Spill
	stp	x24, x23, [sp, #48]             // 16-byte Folded Spill
	mov	w8, #5120
	stp	x20, x19, [sp, #80]             // 16-byte Folded Spill
	mov	w19, w1
	mov	x20, x0
	mov	w12, #15
	strb	wzr, [x22, #193]
	csel	w23, w11, w8, eq
	//APP
	mrs	x10, TPIDRRO_EL0
	lsr	x10, x10, #56

	//NO_APP
	mov	x29, sp
	ldr	x9, [x22, #72]
	strb	w10, [x22, #194]
	strb	w12, [x22, #195]
	//APP
	mrs	x8, TPIDR_EL0

	//NO_APP
	cbz	x9, .LBB24_15
// %bb.1:
	ldr	x10, [x9, #272]
	cbz	x10, .LBB24_15
// %bb.2:
	ldr	x10, [x9, #224]
	ldrb	w11, [x10]
	mov	w10, #4
	cmp	w11, #65
	b.gt	.LBB24_5
// %bb.3:
	cmp	w11, #40
	b.eq	.LBB24_7
// %bb.4:
	cmp	w11, #42
	b.eq	.LBB24_8
	b	.LBB24_9
.LBB24_5:
	cmp	w11, #66
	b.eq	.LBB24_8
// %bb.6:
	cmp	w11, #181
	b.eq	.LBB24_8
	b	.LBB24_9
.LBB24_7:
	mov	w10, #3
.LBB24_8:
	strb	w10, [x22, #193]
.LBB24_9:
	ldrb	w10, [x22, #108]
	cmp	w10, #1
	b.hi	.LBB24_11
// %bb.10:
	strb	wzr, [x22, #193]
.LBB24_11:
	ldr	x10, [x9, #224]
	ldrb	w10, [x10]
	sub	w11, w10, #59
	cmp	w11, #1
	b.hi	.LBB24_13
// %bb.12:
	strb	wzr, [x22, #193]
	ldr	x9, [x9, #224]
	ldrb	w10, [x9]
.LBB24_13:
	cmp	w10, #27
	b.ne	.LBB24_15
// %bb.14:
	strb	wzr, [x22, #193]
.LBB24_15:
	adrp	x9, :got:liblinux_preempt_offset
	adrp	x10, :got:liblinux_preempt_key
	ldr	x9, [x9, :got_lo12:liblinux_preempt_offset]
	ldr	x10, [x10, :got_lo12:liblinux_preempt_key]
	ldr	x26, [x20, #7072]
	ldr	w9, [x9]
	ldr	w24, [x10]
	add	x21, x26, #56
	sub	x25, x8, x9
	ldr	x8, [x25]
	ldr	x27, [x8, x24, lsl #3]
	ldr	w8, [x27, #8]
	cbnz	w8, .LBB24_17
// %bb.16:
	ldrb	w8, [x27, #24]
	cbz	w8, .LBB24_24
.LBB24_17:
	ldr	w9, [x27, #8]
	mov	x8, xzr
	mov	w10, #1
	add	w9, w9, #1
	str	w9, [x27, #8]
	//APP
	//NO_APP
	//APP
	prfm	pstl1strm, [x21]
.Ltmp439:
	ldaxr	w1, [x21]
	eor	w9, w1, w8
	cbnz	w9, .Ltmp440
	stxr	w9, w10, [x21]
	cbnz	w9, .Ltmp439

.Ltmp440:
	//NO_APP
	cbnz	w1, .LBB24_35
.LBB24_18:
	ldr	x8, [x26, #48]
	ldr	w9, [x26, #36]
	add	x8, x8, x9, lsl #3
	add	x8, x8, #2272
	//APP
.Ltmp441:
	ldr	w9, [x8]
.Ltmp442:
	.section	.altinstructions,"a",@progbits
.Ltmp443:
	.word	.Ltmp441-.Ltmp443
.Ltmp445:
	.word	.Ltmp444-.Ltmp445
	.hword	1
	.byte	.Ltmp442-.Ltmp441
	.byte	.Ltmp446-.Ltmp444
	.text

	.text	1
.Ltmp444:
	ldar	w9, [x8]
.Ltmp446:
.Ltmp447:
.org (.Ltmp447-(.Ltmp446-.Ltmp444))+(.Ltmp442-.Ltmp441), 0
.Ltmp448:
.org (.Ltmp448-(.Ltmp442-.Ltmp441))+(.Ltmp446-.Ltmp444), 0
	.text


	//NO_APP
	mov	w8, w9
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp449:
	cbnz	x8, .Ltmp449
	//NO_APP
	lsr	w13, w9, #6
	ldr	w8, [x26, #60]
	ldr	w10, [x26, #32]
	str	w13, [x26, #64]
	add	w11, w8, #1
	udiv	w12, w11, w10
	msub	w9, w12, w10, w11
	cmp	w9, w13
	b.eq	.LBB24_30
// %bb.19:
	str	w9, [x26, #60]
	mov	w10, wzr
	add	x11, x26, #56
	ldr	x21, [x26]
	//APP
	stlrb	w10, [x11]
	//NO_APP
	//APP
	//NO_APP
	ldr	x9, [x25]
	ldr	x24, [x9, x24, lsl #3]
	ldr	w9, [x24, #8]
	sub	w9, w9, #1
	str	w9, [x24, #8]
	ldr	w9, [x24, #8]
	cbnz	w9, .LBB24_21
// %bb.20:
	ldrb	w9, [x24, #24]
	cbz	w9, .LBB24_28
.LBB24_21:
	ldr	w9, [x24, #8]
	tbnz	w9, #31, .LBB24_36
// %bb.22:
	ldr	x9, [x20, #304]
	mov	w11, #5120
	ldr	x10, [x20, #64]
	lsl	w8, w8, #6
	add	x8, x21, x8
	mov	w12, #16896
	add	x9, x11, x9, lsl #8
	mov	w11, w19
	mov	w13, #512
	mov	w0, wzr
	madd	x9, x9, x11, x10
	mov	w10, #271
	movk	w10, #1023, lsl #16
	str	w10, [x8, #8]
	and	w10, w19, #0xffff
	str	x9, [x8, #16]
	mov	w9, #4608
	ldr	w11, [x20, #708]
	cmp	w10, #15
	csel	w9, w12, w9, eq
	mov	w10, #128
	lsr	w12, w9, #2
	tst	w11, #0x200
	lsr	w11, w23, #2
	csel	w10, w10, w13, eq
	csel	w11, w11, w23, eq
	csel	w9, w12, w9, eq
	strh	w10, [x8, #26]
	strh	w11, [x8, #30]
	strh	w9, [x8, #24]
	str	x8, [x22, #184]
.LBB24_23:
	ldp	x20, x19, [sp, #80]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #64]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #48]             // 16-byte Folded Reload
	ldp	x26, x25, [sp, #32]             // 16-byte Folded Reload
	ldp	x28, x27, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #96             // 16-byte Folded Reload
	retab
.LBB24_24:
	ldr	x9, [x27]
	mov	w8, #2
	adrp	x28, :got:__preempt_disabled
	str	w8, [x9, #4]
	//APP
	//NO_APP
	//APP
	mrs	x10, TPIDRRO_EL0
	lsr	x10, x10, #56

	//NO_APP
	ldr	x28, [x28, :got_lo12:__preempt_disabled]
	ldr	w8, [x28, w10, uxtw #2]
	cmp	w8, #0
	b.gt	.LBB24_38
// %bb.25:
	ldr	w9, [x9, #4]
	cmp	w9, #3
	b.eq	.LBB24_38
// %bb.26:
	and	x9, x10, #0xffffffff
.LBB24_27:
	add	w8, w8, #1
	str	w8, [x28, x9, lsl #2]
	b	.LBB24_17
.LBB24_28:
	ldr	x25, [x24]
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
	str	w12, [x25, #4]
	ldr	w9, [x25, #8]
	cbz	w9, .LBB24_21
// %bb.29:
	mov	w26, w8
	bl	kernel_thread_preempt_enable
	mov	w8, w26
	str	wzr, [x25, #8]
	b	.LBB24_21
.LBB24_30:
	mov	w8, wzr
	//APP
	stlrb	w8, [x21]
	//NO_APP
	//APP
	//NO_APP
	ldr	x8, [x25]
	ldr	x21, [x8, x24, lsl #3]
	ldr	w8, [x21, #8]
	sub	w8, w8, #1
	str	w8, [x21, #8]
	ldr	w8, [x21, #8]
	cbnz	w8, .LBB24_33
// %bb.31:
	ldrb	w8, [x21, #24]
	cbnz	w8, .LBB24_33
// %bb.32:
	ldr	x22, [x21]
	//APP
	mrs	x8, TPIDRRO_EL0
	lsr	x8, x8, #56

	//NO_APP
	adrp	x9, :got:__preempt_disabled
	and	x8, x8, #0xffffffff
	lsl	x8, x8, #2
	mov	w11, #1
	ldr	x9, [x9, :got_lo12:__preempt_disabled]
	ldr	w10, [x9, x8]
	sub	w10, w10, #1
	str	w10, [x9, x8]
	str	w11, [x22, #4]
	ldr	w8, [x22, #8]
	cbnz	w8, .LBB24_39
.LBB24_33:
	ldr	w8, [x21, #8]
	tbnz	w8, #31, .LBB24_40
.LBB24_34:
	ldr	x0, [x20, #96]
	adrp	x1, .L.str.39
	add	x1, x1, :lo12:.L.str.39
	mov	w2, w19
	bl	_dev_err
	mov	w0, #-1
	b	.LBB24_23
.LBB24_35:
	mov	x0, x21
	bl	queued_spin_lock_slowpath
	b	.LBB24_18
.LBB24_36:
	str	wzr, [x24, #8]
.LBB24_37:
	adrp	x0, .L.str.9
	add	x0, x0, :lo12:.L.str.9
	adrp	x1, .L.str.10
	add	x1, x1, :lo12:.L.str.10
	adrp	x3, .L__func__.__preempt_count_sub
	add	x3, x3, :lo12:.L__func__.__preempt_count_sub
	mov	w2, #154
	bl	printk
	adrp	x0, .L.str.11
	add	x0, x0, :lo12:.L.str.11
	bl	panic
.LBB24_38:
	bl	kernel_thread_preempt_disable
	//APP
	mrs	x9, TPIDRRO_EL0
	lsr	x9, x9, #56

	//NO_APP
	ldr	w8, [x28, w9, uxtw #2]
	and	x9, x9, #0xffffffff
	b	.LBB24_27
.LBB24_39:
	bl	kernel_thread_preempt_enable
	str	wzr, [x22, #8]
	ldr	w8, [x21, #8]
	tbz	w8, #31, .LBB24_34
.LBB24_40:
	str	wzr, [x21, #8]
	b	.LBB24_37
.Lfunc_end24:
	.size	dfa_lrbp_configure, .Lfunc_end24-dfa_lrbp_configure
                                        // -- End function
	.globl	dfa_host_memory_configure       // -- Begin function dfa_host_memory_configure
	.p2align	2
	.type	dfa_host_memory_configure,@function
dfa_host_memory_configure:              // @dfa_host_memory_configure
// %bb.0:
	ldr	w8, [x0, #264]
	cmp	w8, #1
	b.lt	.LBB25_8
// %bb.1:
	mov	w8, #7040
	mov	x9, xzr
	mov	w11, #192
	ldrb	w10, [x0, x8]
	ldr	x8, [x0, #64]
.LBB25_2:                               // =>This Inner Loop Header: Depth=1
	ldr	x12, [x0, #224]
	add	x9, x9, #1
	strb	w10, [x12, x11]
	add	x11, x11, #216
	ldrsw	x12, [x0, #264]
	cmp	x9, x12
	b.lt	.LBB25_2
// %bb.3:
	cmp	w12, #1
	b.lt	.LBB25_8
// %bb.4:
	mov	w11, #5120
	mov	x9, xzr
	mov	x10, xzr
	mov	w12, #64
	mov	w13, #17408
	mov	w14, w11
	b	.LBB25_6
.LBB25_5:                               //   in Loop: Header=BB25_6 Depth=1
	ldrsw	x15, [x0, #264]
	add	x10, x10, #1
	add	x12, x12, #216
	add	x9, x9, #64
	cmp	x10, x15
	b.ge	.LBB25_8
.LBB25_6:                               // =>This Inner Loop Header: Depth=1
	ldr	x15, [x0, #72]
	and	w2, w10, #0xffff
	ldr	x16, [x0, #224]
	cmp	w2, #15
	ldr	x17, [x0, #304]
	csel	w14, w13, w14, eq
	add	x15, x9, x15
	ldr	x1, [x0, #32]
	add	x16, x16, x12
	add	x17, x11, x17, lsl #8
	stur	x15, [x16, #-24]
	mul	x16, x17, x2
	ldr	x15, [x0, #224]
	add	x17, x16, x8
	add	x15, x15, x12
	stur	x17, [x15, #-16]
	add	x15, x1, x16
	ldr	x3, [x0, #224]
	add	x1, x17, #512
	add	x17, x17, w14, uxth
	add	x16, x3, x12
	stur	x15, [x16, #-48]
	ldr	x16, [x0, #224]
	add	x16, x16, x12
	stur	x1, [x16, #-8]
	add	x16, x15, #512
	ldr	x1, [x0, #224]
	add	x1, x1, x12
	stur	x16, [x1, #-40]
	ldr	x1, [x0, #224]
	str	x17, [x1, x12]
	add	x1, x15, x11
	ldr	x17, [x0, #224]
	add	x17, x17, x12
	stur	x1, [x17, #-32]
	b.ne	.LBB25_5
// %bb.7:                               //   in Loop: Header=BB25_6 Depth=1
	ldr	x17, [x0, #224]
	add	x15, x15, x13
	add	x17, x17, x12
	stur	x16, [x17, #-40]
	ldr	x16, [x0, #224]
	add	x16, x16, x12
	stur	x15, [x16, #-32]
	b	.LBB25_5
.LBB25_8:
	ret
.Lfunc_end25:
	.size	dfa_host_memory_configure, .Lfunc_end25-dfa_host_memory_configure
                                        // -- End function
	.globl	dfa_send_command                // -- Begin function dfa_send_command
	.p2align	2
	.type	dfa_send_command,@function
dfa_send_command:                       // @dfa_send_command
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	ldr	x8, [x0, #224]
	mov	w9, #216
	stp	x24, x23, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	mov	w20, w1
	mov	x19, x0
	umaddl	x21, w1, w9, x8
	bl	ktime_get
	mov	w9, #255
	mov	w10, #1
	ldr	x8, [x21, #72]
	strb	wzr, [x21, #128]
	stp	x0, xzr, [x21, #112]
	str	w9, [x21, #132]
	strb	w10, [x21, #177]
	cbz	x8, .LBB26_3
// %bb.1:
	ldr	x9, [x8, #224]
	ldrb	w9, [x9]
	strb	w9, [x21, #128]
	ldr	x8, [x8, #272]
	cbz	x8, .LBB26_3
// %bb.2:
	ldr	w8, [x8, #32]
	str	w8, [x21, #132]
.LBB26_3:
	ldrb	w8, [x21, #108]
	cmp	w8, #196
	b.eq	.LBB26_15
// %bb.4:
	cmp	w20, #15
	b.eq	.LBB26_8
.LBB26_5:
	add	w8, w20, #63
	cmp	w20, #0
	csel	w8, w8, w20, lt
	mov	w11, #7088
	asr	w9, w8, #6
	and	w8, w8, #0xffffffc0
	sub	w8, w20, w8
	mov	w12, #1
	add	x10, x19, w9, sxtw #3
	lsr	w9, w8, #6
	add	x10, x10, x11
	lsl	x8, x12, x8
	ldr	x11, [x10, w9, uxtw #3]
	tst	x11, x8
	b.ne	.LBB26_22
// %bb.6:
	add	x9, x10, x9, lsl #3
	//APP
	// atomic64_fetch_or
	prfm	pstl1strm, [x9]
.Ltmp450:
	ldxr	x10, [x9]
	orr	x11, x10, x8
	stlxr	w12, x11, [x9]
	cbnz	w12, .Ltmp450
	dmb	ish
	//NO_APP
	tst	x10, x8
	b.ne	.LBB26_22
.LBB26_7:
	mov	w8, #7120
	add	x8, x19, x8
	//APP
	// atomic_add
	prfm	pstl1strm, [x8]
.Ltmp451:
	ldxr	w9, [x8]
	add	w9, w9, #1
	stxr	w10, w9, [x8]
	cbnz	w10, .Ltmp451

	//NO_APP
.LBB26_8:
	mov	x0, x19
	bl	ufs_send_cmd_status_sync
	adrp	x8, :got:jiffies
	mov	w9, #6984
	add	x0, x19, x9
	ldr	x8, [x8, :got_lo12:jiffies]
	ldr	x20, [x19, #7072]
	ldr	x8, [x8]
	add	x1, x8, #500
	bl	mod_timer
	adrp	x8, :got:liblinux_preempt_offset
	adrp	x10, :got:liblinux_preempt_key
	//APP
	mrs	x9, TPIDR_EL0

	//NO_APP
	add	x19, x20, #56
	ldr	x8, [x8, :got_lo12:liblinux_preempt_offset]
	ldr	x10, [x10, :got_lo12:liblinux_preempt_key]
	ldr	w8, [x8]
	ldr	w21, [x10]
	sub	x22, x9, x8
	ldr	x8, [x22]
	ldr	x23, [x8, x21, lsl #3]
	ldr	w8, [x23, #8]
	cbnz	w8, .LBB26_10
// %bb.9:
	ldrb	w8, [x23, #24]
	cbz	w8, .LBB26_16
.LBB26_10:
	ldr	w9, [x23, #8]
	mov	x8, xzr
	mov	w10, #1
	add	w9, w9, #1
	str	w9, [x23, #8]
	//APP
	//NO_APP
	//APP
	prfm	pstl1strm, [x19]
.Ltmp452:
	ldaxr	w1, [x19]
	eor	w9, w1, w8
	cbnz	w9, .Ltmp453
	stxr	w9, w10, [x19]
	cbnz	w9, .Ltmp452

.Ltmp453:
	//NO_APP
	cbnz	w1, .LBB26_23
.LBB26_11:
	//APP
	dmb	oshst
	//NO_APP
	mov	w8, wzr
	ldr	x10, [x20, #48]
	ldr	w11, [x20, #36]
	ldr	w9, [x20, #60]
	add	x10, x10, x11, lsl #3
	add	x11, x20, #56
	lsl	w9, w9, #6
	add	x10, x10, #2276
	//APP
	str	w9, [x10]
	//NO_APP
	//APP
	stlrb	w8, [x11]
	//NO_APP
	//APP
	//NO_APP
	ldr	x8, [x22]
	ldr	x19, [x8, x21, lsl #3]
	ldr	w8, [x19, #8]
	sub	w8, w8, #1
	str	w8, [x19, #8]
	ldr	w8, [x19, #8]
	cbnz	w8, .LBB26_13
// %bb.12:
	ldrb	w8, [x19, #24]
	cbz	w8, .LBB26_20
.LBB26_13:
	ldr	w8, [x19, #8]
	tbnz	w8, #31, .LBB26_24
// %bb.14:
	//APP
	dsb	st
	//NO_APP
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	retab
.LBB26_15:
	bl	dfx_getcurtime
	adrp	x8, :got:g_rpmb_ufs_start_time
	ldr	x8, [x8, :got_lo12:g_rpmb_ufs_start_time]
	str	x0, [x8]
	cmp	w20, #15
	b.ne	.LBB26_5
	b	.LBB26_8
.LBB26_16:
	ldr	x9, [x23]
	mov	w8, #2
	adrp	x24, :got:__preempt_disabled
	str	w8, [x9, #4]
	//APP
	//NO_APP
	//APP
	mrs	x10, TPIDRRO_EL0
	lsr	x10, x10, #56

	//NO_APP
	ldr	x24, [x24, :got_lo12:__preempt_disabled]
	ldr	w8, [x24, w10, uxtw #2]
	cmp	w8, #0
	b.gt	.LBB26_25
// %bb.17:
	ldr	w9, [x9, #4]
	cmp	w9, #3
	b.eq	.LBB26_25
// %bb.18:
	and	x9, x10, #0xffffffff
.LBB26_19:
	add	w8, w8, #1
	str	w8, [x24, x9, lsl #2]
	b	.LBB26_10
.LBB26_20:
	ldr	x20, [x19]
	//APP
	mrs	x8, TPIDRRO_EL0
	lsr	x8, x8, #56

	//NO_APP
	adrp	x9, :got:__preempt_disabled
	and	x8, x8, #0xffffffff
	lsl	x8, x8, #2
	mov	w11, #1
	ldr	x9, [x9, :got_lo12:__preempt_disabled]
	ldr	w10, [x9, x8]
	sub	w10, w10, #1
	str	w10, [x9, x8]
	str	w11, [x20, #4]
	ldr	w8, [x20, #8]
	cbz	w8, .LBB26_13
// %bb.21:
	bl	kernel_thread_preempt_enable
	str	wzr, [x20, #8]
	b	.LBB26_13
.LBB26_22:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.102
	add	x1, x1, :lo12:.L.str.102
	mov	w2, w20
	bl	_dev_err
	b	.LBB26_7
.LBB26_23:
	mov	x0, x19
	bl	queued_spin_lock_slowpath
	b	.LBB26_11
.LBB26_24:
	adrp	x0, .L.str.9
	add	x0, x0, :lo12:.L.str.9
	adrp	x1, .L.str.10
	add	x1, x1, :lo12:.L.str.10
	adrp	x3, .L__func__.__preempt_count_sub
	add	x3, x3, :lo12:.L__func__.__preempt_count_sub
	mov	w2, #154
	str	wzr, [x19, #8]
	bl	printk
	adrp	x0, .L.str.11
	add	x0, x0, :lo12:.L.str.11
	bl	panic
.LBB26_25:
	bl	kernel_thread_preempt_disable
	//APP
	mrs	x9, TPIDRRO_EL0
	lsr	x9, x9, #56

	//NO_APP
	ldr	w8, [x24, w9, uxtw #2]
	and	x9, x9, #0xffffffff
	b	.LBB26_19
.Lfunc_end26:
	.size	dfa_send_command, .Lfunc_end26-dfa_send_command
                                        // -- End function
	.globl	dfa_queuecommand                // -- Begin function dfa_queuecommand
	.p2align	2
	.type	dfa_queuecommand,@function
dfa_queuecommand:                       // @dfa_queuecommand
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-80]!           // 16-byte Folded Spill
	ldr	x8, [x1, #272]
	str	x25, [sp, #16]                  // 8-byte Folded Spill
	stp	x24, x23, [sp, #32]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x22, x21, [sp, #48]             // 16-byte Folded Spill
	stp	x20, x19, [sp, #64]             // 16-byte Folded Spill
	ldr	w20, [x8, #32]
	ldr	w8, [x0, #9596]
	cbnz	w8, .LBB27_15
// %bb.1:
	add	w8, w20, #63
	cmp	w20, #0
	csel	w8, w8, w20, lt
	add	x19, x0, #2320
	asr	w8, w8, #6
	mov	x22, x0
	add	x8, x19, w8, sxtw #3
	ldr	x8, [x8, #7088]
	lsr	x8, x8, x20
	tbnz	w8, #0, .LBB27_20
// %bb.2:
	ldr	w8, [x0, #2528]
	cbnz	w8, .LBB27_14
// %bb.3:
	mov	w8, #7360
	ldrb	w8, [x22, x8]
	cbnz	w8, .LBB27_14
// %bb.4:
	mov	w8, w20
	ldr	x9, [x22, #2544]
	mov	w10, #216
	sxtw	x8, w8
	mov	x21, x1
	madd	x23, x8, x10, x9
	mov	w8, #96
	mov	w10, #49408
	str	x1, [x23, #72]
	str	w8, [x23, #88]
	ldr	x8, [x1, #280]
	str	wzr, [x23, #92]
	str	w20, [x23, #104]
	str	x8, [x23, #80]
	ldr	x8, [x1, #56]
	ldr	x8, [x8, #120]
	and	x9, x8, #0xff00
	cmp	x9, x10
	cset	w9, eq
	bfi	w8, w9, #7, #1
	mov	w9, #6868
	strb	w8, [x23, #108]
	ldrb	w8, [x22, x9]
	tbnz	w8, #4, .LBB27_9
.LBB27_5:
	mov	w8, #1
.LBB27_6:
	mov	x0, x19
	mov	x1, x21
	strb	w8, [x23, #109]
	strh	wzr, [x23, #176]
	bl	ufshcd_start_delay_work
	mov	w8, #9736
	add	x0, x22, x8
	bl	__raw_spin_lock_irqsave
	mov	x0, x19
	mov	w1, w20
	bl	dfa_lrbp_configure
	cbz	w0, .LBB27_11
// %bb.7:
	mov	w24, w0
	str	xzr, [x23, #72]
.LBB27_8:
	mov	x0, x19
	bl	dfa_irq_sche_unlock
	b	.LBB27_16
.LBB27_9:
	ldrb	w8, [x19, #708]
	tbnz	w8, #0, .LBB27_5
// %bb.10:
	mov	w8, wzr
	b	.LBB27_6
.LBB27_11:
	mov	x0, x19
	mov	x1, x23
	bl	ufshcd_comp_scsi_upiu
	cbz	w0, .LBB27_17
// %bb.12:
	mov	w24, w0
	str	xzr, [x23, #72]
.LBB27_13:
	mov	x0, x19
	bl	dfa_pack_fail_rollback
	b	.LBB27_8
.LBB27_14:
	ldr	x0, [x22, #2416]
	adrp	x1, .L.str.41
	add	x1, x1, :lo12:.L.str.41
	bl	_dev_err
.LBB27_15:
	mov	w24, #4181
.LBB27_16:
	mov	w0, w24
	ldr	x25, [sp, #16]                  // 8-byte Folded Reload
	ldp	x20, x19, [sp, #64]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #48]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #80             // 16-byte Folded Reload
	retab
.LBB27_17:
	ldr	x25, [x23, #72]
	mov	x0, x25
	bl	scsi_dma_map
	tbnz	w0, #31, .LBB27_21
// %bb.18:
	cbnz	w0, .LBB27_22
// %bb.19:
	ldr	x8, [x23, #184]
	strh	wzr, [x8, #28]
	b	.LBB27_27
.LBB27_20:
	ldr	x8, [x1, #224]
	adrp	x1, .L.str.40
	add	x1, x1, :lo12:.L.str.40
	ldr	x0, [x22, #2416]
	mov	w3, w20
	ldrb	w2, [x8]
	bl	_dev_err
	b	.LBB27_15
.LBB27_21:
	mov	w24, w0
	mov	x0, x19
	mov	x1, x23
	str	xzr, [x23, #72]
	bl	ufstt_unprep_fn
	b	.LBB27_13
.LBB27_22:
	ldrb	w8, [x19, #709]
	tbnz	w8, #1, .LBB27_24
// %bb.23:
	mov	w24, w0
	mov	w8, w0
	b	.LBB27_25
.LBB27_24:
	ldr	w8, [x22, #2624]
	mov	w24, w0
	mul	w8, w8, w0
.LBB27_25:
	ldr	x9, [x23, #184]
	strh	w8, [x9, #28]
	ldr	x0, [x25, #232]
	ldr	x23, [x23, #32]
.LBB27_26:                              // =>This Inner Loop Header: Depth=1
	ldr	x8, [x0, #16]
	str	w8, [x23]
	ldr	w8, [x0, #20]
	str	w8, [x23, #4]
	ldr	x8, [x22, #2624]
	add	x23, x23, x8
	bl	sg_next
	subs	w24, w24, #1
	b.ne	.LBB27_26
.LBB27_27:
	//APP
	dsb	st
	//NO_APP
	mov	x0, x19
	mov	x1, x21
	bl	ufshcd_check_disable_dev_tmt_cnt
	mov	x0, x19
	mov	w1, w20
	bl	dfa_send_command
	mov	w24, wzr
	b	.LBB27_8
.Lfunc_end27:
	.size	dfa_queuecommand, .Lfunc_end27-dfa_queuecommand
                                        // -- End function
	.p2align	2                               // -- Begin function dfa_pack_fail_rollback
	.type	dfa_pack_fail_rollback,@function
dfa_pack_fail_rollback:                 // @dfa_pack_fail_rollback
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	adrp	x8, :got:liblinux_preempt_offset
	stp	x24, x23, [sp, #16]             // 16-byte Folded Spill
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	adrp	x10, :got:liblinux_preempt_key
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	//APP
	mrs	x9, TPIDR_EL0

	//NO_APP
	ldr	x8, [x8, :got_lo12:liblinux_preempt_offset]
	mov	x29, sp
	ldr	x10, [x10, :got_lo12:liblinux_preempt_key]
	ldr	x22, [x0, #7072]
	ldr	w8, [x8]
	ldr	w20, [x10]
	add	x19, x22, #56
	sub	x21, x9, x8
	ldr	x8, [x21]
	ldr	x23, [x8, x20, lsl #3]
	ldr	w8, [x23, #8]
	cbnz	w8, .LBB28_2
// %bb.1:
	ldrb	w8, [x23, #24]
	cbz	w8, .LBB28_7
.LBB28_2:
	ldr	w9, [x23, #8]
	mov	x8, xzr
	mov	w10, #1
	add	w9, w9, #1
	str	w9, [x23, #8]
	//APP
	//NO_APP
	//APP
	prfm	pstl1strm, [x19]
.Ltmp454:
	ldaxr	w1, [x19]
	eor	w9, w1, w8
	cbnz	w9, .Ltmp455
	stxr	w9, w10, [x19]
	cbnz	w9, .Ltmp454

.Ltmp455:
	//NO_APP
	cbnz	w1, .LBB28_13
.LBB28_3:
	ldr	w9, [x22, #60]
	mov	w8, wzr
	ldr	w10, [x22, #32]
	add	w9, w9, w10
	sub	w9, w9, #1
	udiv	w11, w9, w10
	msub	w9, w11, w10, w9
	add	x10, x22, #56
	str	w9, [x22, #60]
	//APP
	stlrb	w8, [x10]
	//NO_APP
	//APP
	//NO_APP
	ldr	x8, [x21]
	ldr	x19, [x8, x20, lsl #3]
	ldr	w8, [x19, #8]
	sub	w8, w8, #1
	str	w8, [x19, #8]
	ldr	w8, [x19, #8]
	cbnz	w8, .LBB28_5
// %bb.4:
	ldrb	w8, [x19, #24]
	cbz	w8, .LBB28_11
.LBB28_5:
	ldr	w8, [x19, #8]
	tbnz	w8, #31, .LBB28_14
// %bb.6:
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	retab
.LBB28_7:
	ldr	x9, [x23]
	mov	w8, #2
	adrp	x24, :got:__preempt_disabled
	str	w8, [x9, #4]
	//APP
	//NO_APP
	//APP
	mrs	x10, TPIDRRO_EL0
	lsr	x10, x10, #56

	//NO_APP
	ldr	x24, [x24, :got_lo12:__preempt_disabled]
	ldr	w8, [x24, w10, uxtw #2]
	cmp	w8, #0
	b.gt	.LBB28_15
// %bb.8:
	ldr	w9, [x9, #4]
	cmp	w9, #3
	b.eq	.LBB28_15
// %bb.9:
	and	x9, x10, #0xffffffff
.LBB28_10:
	add	w8, w8, #1
	str	w8, [x24, x9, lsl #2]
	b	.LBB28_2
.LBB28_11:
	ldr	x20, [x19]
	//APP
	mrs	x8, TPIDRRO_EL0
	lsr	x8, x8, #56

	//NO_APP
	adrp	x9, :got:__preempt_disabled
	and	x8, x8, #0xffffffff
	lsl	x8, x8, #2
	mov	w11, #1
	ldr	x9, [x9, :got_lo12:__preempt_disabled]
	ldr	w10, [x9, x8]
	sub	w10, w10, #1
	str	w10, [x9, x8]
	str	w11, [x20, #4]
	ldr	w8, [x20, #8]
	cbz	w8, .LBB28_5
// %bb.12:
	bl	kernel_thread_preempt_enable
	str	wzr, [x20, #8]
	b	.LBB28_5
.LBB28_13:
	mov	x0, x19
	bl	queued_spin_lock_slowpath
	b	.LBB28_3
.LBB28_14:
	adrp	x0, .L.str.9
	add	x0, x0, :lo12:.L.str.9
	adrp	x1, .L.str.10
	add	x1, x1, :lo12:.L.str.10
	adrp	x3, .L__func__.__preempt_count_sub
	add	x3, x3, :lo12:.L__func__.__preempt_count_sub
	mov	w2, #154
	str	wzr, [x19, #8]
	bl	printk
	adrp	x0, .L.str.11
	add	x0, x0, :lo12:.L.str.11
	bl	panic
.LBB28_15:
	bl	kernel_thread_preempt_disable
	//APP
	mrs	x9, TPIDRRO_EL0
	lsr	x9, x9, #56

	//NO_APP
	ldr	w8, [x24, w9, uxtw #2]
	and	x9, x9, #0xffffffff
	b	.LBB28_10
.Lfunc_end28:
	.size	dfa_pack_fail_rollback, .Lfunc_end28-dfa_pack_fail_rollback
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
	cbnz	w11, .LBB29_6
// %bb.1:
	ldr	w11, [x10, #12]
	cbz	w11, .LBB29_15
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
	cbnz	w12, .LBB29_4
// %bb.3:
	ldrb	w12, [x11, #24]
	cbz	w12, .LBB29_12
.LBB29_4:
	ldr	w12, [x11, #8]
	tbnz	w12, #31, .LBB29_16
// %bb.5:
	str	wzr, [x10, #12]
.LBB29_6:
	//APP
	//NO_APP
	ldr	x9, [x9]
	ldr	x8, [x9, x8, lsl #3]
	ldr	w9, [x8, #8]
	sub	w9, w9, #1
	str	w9, [x8, #8]
	ldr	w9, [x8, #8]
	cbnz	w9, .LBB29_8
// %bb.7:
	ldrb	w9, [x8, #24]
	cbz	w9, .LBB29_10
.LBB29_8:
	ldr	w9, [x8, #8]
	tbnz	w9, #31, .LBB29_14
// %bb.9:
	ldp	x29, x30, [sp, #32]             // 16-byte Folded Reload
	ldr	x19, [sp, #48]                  // 8-byte Folded Reload
	add	sp, sp, #64
	retab
.LBB29_10:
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
	cbz	w10, .LBB29_8
// %bb.11:
	str	x8, [x29, #24]                  // 8-byte Folded Spill
	mov	x19, x9
	bl	kernel_thread_preempt_enable
	ldr	x8, [x29, #24]                  // 8-byte Folded Reload
	str	wzr, [x19, #8]
	b	.LBB29_8
.LBB29_12:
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
	cbz	w13, .LBB29_4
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
	b	.LBB29_4
.LBB29_14:
	str	wzr, [x8, #8]
	b	.LBB29_17
.LBB29_15:
	adrp	x0, .L.str.9
	add	x0, x0, :lo12:.L.str.9
	adrp	x1, .L.str.10
	add	x1, x1, :lo12:.L.str.10
	adrp	x3, .L__func__.arch_local_irq_restore
	add	x3, x3, :lo12:.L__func__.arch_local_irq_restore
	mov	w2, #80
	b	.LBB29_18
.LBB29_16:
	str	wzr, [x11, #8]
.LBB29_17:
	adrp	x0, .L.str.9
	add	x0, x0, :lo12:.L.str.9
	adrp	x1, .L.str.10
	add	x1, x1, :lo12:.L.str.10
	adrp	x3, .L__func__.__preempt_count_sub
	add	x3, x3, :lo12:.L__func__.__preempt_count_sub
	mov	w2, #154
.LBB29_18:
	bl	printk
	adrp	x0, .L.str.11
	add	x0, x0, :lo12:.L.str.11
	bl	panic
.Lfunc_end29:
	.size	dfa_irq_sche_unlock, .Lfunc_end29-dfa_irq_sche_unlock
                                        // -- End function
	.globl	dfa_reset_dev_cmd_complete      // -- Begin function dfa_reset_dev_cmd_complete
	.p2align	2
	.type	dfa_reset_dev_cmd_complete,@function
dfa_reset_dev_cmd_complete:             // @dfa_reset_dev_cmd_complete
// %bb.0:
	pacib	x30, sp
	sub	sp, sp, #64
	ldr	x8, [x0, #7072]
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	mov	x19, x0
	stp	x29, x30, [sp, #16]             // 16-byte Folded Spill
	str	x21, [sp, #32]                  // 8-byte Folded Spill
	add	x29, sp, #16
	add	x20, x8, #68
	mov	x0, x20
	bl	__raw_spin_lock_irqsave
	adrp	x10, :got:liblinux_preempt_offset
	adrp	x11, :got:liblinux_preempt_key
	//APP
	mrs	x8, TPIDR_EL0

	//NO_APP
	mov	w9, wzr
	ldr	x10, [x10, :got_lo12:liblinux_preempt_offset]
	ldr	x11, [x11, :got_lo12:liblinux_preempt_key]
	str	xzr, [x19, #3920]
	//APP
	stlrb	w9, [x20]
	//NO_APP
	ldr	w10, [x10]
	ldr	w19, [x11]
	sub	x8, x8, x10
	ldr	x9, [x8]
	ldr	x20, [x9, x19, lsl #3]
	ldrb	w9, [x20, #24]
	cbnz	w9, .LBB30_3
// %bb.1:
	ldr	w9, [x20, #12]
	cbz	w9, .LBB30_18
// %bb.2:
	cmp	x0, #1
	b.ne	.LBB30_7
.LBB30_3:
	//APP
	//NO_APP
	ldr	x8, [x8]
	ldr	x19, [x8, x19, lsl #3]
	ldr	w8, [x19, #8]
	sub	w8, w8, #1
	str	w8, [x19, #8]
	ldr	w8, [x19, #8]
	cbnz	w8, .LBB30_5
// %bb.4:
	ldrb	w8, [x19, #24]
	cbz	w8, .LBB30_11
.LBB30_5:
	ldr	w8, [x19, #8]
	tbnz	w8, #31, .LBB30_15
// %bb.6:
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x29, x30, [sp, #16]             // 16-byte Folded Reload
	ldr	x21, [sp, #32]                  // 8-byte Folded Reload
	add	sp, sp, #64
	retab
.LBB30_7:
	str	xzr, [x20, #16]
	//APP
	//NO_APP
	ldr	x9, [x8]
	ldr	x9, [x9, x19, lsl #3]
	ldr	w10, [x9, #8]
	sub	w10, w10, #1
	str	w10, [x9, #8]
	ldr	w10, [x9, #8]
	cbnz	w10, .LBB30_9
// %bb.8:
	ldrb	w10, [x9, #24]
	cbz	w10, .LBB30_13
.LBB30_9:
	ldr	w10, [x9, #8]
	tbnz	w10, #31, .LBB30_19
// %bb.10:
	str	wzr, [x20, #12]
	b	.LBB30_3
.LBB30_11:
	ldr	x20, [x19]
	//APP
	mrs	x8, TPIDRRO_EL0
	lsr	x8, x8, #56

	//NO_APP
	adrp	x9, :got:__preempt_disabled
	and	x8, x8, #0xffffffff
	lsl	x8, x8, #2
	mov	w11, #1
	ldr	x9, [x9, :got_lo12:__preempt_disabled]
	ldr	w10, [x9, x8]
	sub	w10, w10, #1
	str	w10, [x9, x8]
	str	w11, [x20, #4]
	ldr	w8, [x20, #8]
	cbz	w8, .LBB30_5
// %bb.12:
	bl	kernel_thread_preempt_enable
	str	wzr, [x20, #8]
	b	.LBB30_5
.LBB30_13:
	ldr	x10, [x9]
	//APP
	mrs	x11, TPIDRRO_EL0
	lsr	x11, x11, #56

	//NO_APP
	adrp	x12, :got:__preempt_disabled
	and	x11, x11, #0xffffffff
	lsl	x11, x11, #2
	mov	w14, #1
	ldr	x12, [x12, :got_lo12:__preempt_disabled]
	ldr	w13, [x12, x11]
	sub	w13, w13, #1
	str	w13, [x12, x11]
	str	w14, [x10, #4]
	ldr	w11, [x10, #8]
	cbz	w11, .LBB30_9
// %bb.14:
	str	x8, [x29, #24]                  // 8-byte Folded Spill
	mov	x21, x10
	str	x9, [sp, #8]                    // 8-byte Folded Spill
	bl	kernel_thread_preempt_enable
	ldr	x9, [sp, #8]                    // 8-byte Folded Reload
	ldr	x8, [x29, #24]                  // 8-byte Folded Reload
	str	wzr, [x21, #8]
	b	.LBB30_9
.LBB30_15:
	str	wzr, [x19, #8]
.LBB30_16:
	adrp	x0, .L.str.9
	add	x0, x0, :lo12:.L.str.9
	adrp	x1, .L.str.10
	add	x1, x1, :lo12:.L.str.10
	adrp	x3, .L__func__.__preempt_count_sub
	add	x3, x3, :lo12:.L__func__.__preempt_count_sub
	mov	w2, #154
.LBB30_17:
	bl	printk
	adrp	x0, .L.str.11
	add	x0, x0, :lo12:.L.str.11
	bl	panic
.LBB30_18:
	adrp	x0, .L.str.9
	add	x0, x0, :lo12:.L.str.9
	adrp	x1, .L.str.10
	add	x1, x1, :lo12:.L.str.10
	adrp	x3, .L__func__.arch_local_irq_restore
	add	x3, x3, :lo12:.L__func__.arch_local_irq_restore
	mov	w2, #80
	b	.LBB30_17
.LBB30_19:
	str	wzr, [x9, #8]
	b	.LBB30_16
.Lfunc_end30:
	.size	dfa_reset_dev_cmd_complete, .Lfunc_end30-dfa_reset_dev_cmd_complete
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
	cbnz	w10, .LBB31_5
// %bb.1:
	ldr	w20, [x21, #12]
	cbnz	w20, .LBB31_6
// %bb.2:
	xpaci	x30
	mov	x19, x0
	str	x30, [x21, #16]
	ldr	x10, [x22]
	ldr	x10, [x10, x8, lsl #3]
	ldr	w11, [x10, #8]
	cbnz	w11, .LBB31_4
// %bb.3:
	ldrb	w11, [x10, #24]
	cbz	w11, .LBB31_15
.LBB31_4:
	ldr	w11, [x10, #8]
	mov	w12, #1
	add	w11, w11, #1
	str	w11, [x10, #8]
	//APP
	//NO_APP
	str	w12, [x21, #12]
	ldr	x9, [x22]
	ldr	x21, [x9, x8, lsl #3]
	b	.LBB31_7
.LBB31_5:
	mov	x19, x0
	mov	x20, xzr
	ldr	w8, [x21, #8]
	cbz	w8, .LBB31_8
	b	.LBB31_9
.LBB31_6:
	mov	x19, x0
.LBB31_7:
	cmp	w20, #0
	cset	w20, ne
	ldr	w8, [x21, #8]
	cbnz	w8, .LBB31_9
.LBB31_8:
	ldrb	w8, [x21, #24]
	cbz	w8, .LBB31_11
.LBB31_9:
	ldr	w9, [x21, #8]
	mov	x8, xzr
	mov	w10, #1
	add	w9, w9, #1
	str	w9, [x21, #8]
	//APP
	//NO_APP
	//APP
	prfm	pstl1strm, [x19]
.Ltmp456:
	ldaxr	w1, [x19]
	eor	w9, w1, w8
	cbnz	w9, .Ltmp457
	stxr	w9, w10, [x19]
	cbnz	w9, .Ltmp456

.Ltmp457:
	//NO_APP
	cbnz	w1, .LBB31_19
.LBB31_10:
	mov	x0, x20
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp, #16]             // 16-byte Folded Reload
	add	sp, sp, #64
	retab
.LBB31_11:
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
	b.gt	.LBB31_20
// %bb.12:
	ldr	w9, [x9, #4]
	cmp	w9, #3
	b.eq	.LBB31_20
// %bb.13:
	and	x9, x10, #0xffffffff
.LBB31_14:
	add	w8, w8, #1
	str	w8, [x22, x9, lsl #2]
	b	.LBB31_9
.LBB31_15:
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
	b.gt	.LBB31_21
// %bb.16:
	ldr	w13, [x13, #4]
	cmp	w13, #3
	b.eq	.LBB31_21
// %bb.17:
	and	x13, x14, #0xffffffff
.LBB31_18:
	add	w12, w12, #1
	str	w12, [x11, x13, lsl #2]
	b	.LBB31_4
.LBB31_19:
	mov	x0, x19
	bl	queued_spin_lock_slowpath
	b	.LBB31_10
.LBB31_20:
	bl	kernel_thread_preempt_disable
	//APP
	mrs	x9, TPIDRRO_EL0
	lsr	x9, x9, #56

	//NO_APP
	ldr	w8, [x22, w9, uxtw #2]
	and	x9, x9, #0xffffffff
	b	.LBB31_14
.LBB31_21:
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
	b	.LBB31_18
.Lfunc_end31:
	.size	__raw_spin_lock_irqsave, .Lfunc_end31-__raw_spin_lock_irqsave
                                        // -- End function
	.globl	dfa_exec_dev_cmd                // -- Begin function dfa_exec_dev_cmd
	.p2align	2
	.type	dfa_exec_dev_cmd,@function
dfa_exec_dev_cmd:                       // @dfa_exec_dev_cmd
// %bb.0:
	pacib	x30, sp
	sub	sp, sp, #144
	stp	x29, x30, [sp, #80]             // 16-byte Folded Spill
	add	x29, sp, #80
	stp	x24, x23, [sp, #96]             // 16-byte Folded Spill
	stp	x22, x21, [sp, #112]            // 16-byte Folded Spill
	stp	x20, x19, [sp, #128]            // 16-byte Folded Spill
	stp	xzr, xzr, [x29, #-16]
	stp	xzr, xzr, [x29, #-32]
	ldr	w8, [x0, #7272]
	cbnz	w8, .LBB32_14
// %bb.1:
	mov	w20, w2
	mov	x19, x0
	mov	w22, w1
	ldr	x8, [x0, #7088]
	tbnz	w8, #15, .LBB32_3
// %bb.2:
	mov	w8, #7088
	add	x8, x19, x8
	//APP
	// atomic64_fetch_or_acquire
	prfm	pstl1strm, [x8]
.Ltmp458:
	ldaxr	x9, [x8]
	orr	x10, x9, #0x8000
	stxr	w11, x10, [x8]
	cbnz	w11, .Ltmp458

	//NO_APP
	tbz	w9, #15, .LBB32_17
.LBB32_3:
	add	x0, sp, #8
	mov	w1, wzr
	stp	xzr, xzr, [sp, #32]
	stp	xzr, xzr, [sp, #16]
	str	xzr, [sp, #8]
	bl	init_wait_entry
	mov	w8, #7088
	add	x21, x19, #3928
	add	x23, x19, x8
	b	.LBB32_5
.LBB32_4:                               //   in Loop: Header=BB32_5 Depth=1
	bl	schedule
.LBB32_5:                               // =>This Inner Loop Header: Depth=1
	add	x1, sp, #8
	mov	x0, x21
	mov	w2, #2
	bl	prepare_to_wait_event
	ldr	x8, [x19, #7088]
	tbnz	w8, #15, .LBB32_4
// %bb.6:                               //   in Loop: Header=BB32_5 Depth=1
	//APP
	// atomic64_fetch_or_acquire
	prfm	pstl1strm, [x23]
.Ltmp459:
	ldaxr	x8, [x23]
	orr	x9, x8, #0x8000
	stxr	w10, x9, [x23]
	cbnz	w10, .Ltmp459

	//NO_APP
	tbnz	w8, #15, .LBB32_4
// %bb.7:
	mov	w8, #7120
	add	x1, sp, #8
	add	x8, x19, x8
	//APP
	// atomic_add
	prfm	pstl1strm, [x8]
.Ltmp460:
	ldxr	w9, [x8]
	add	w9, w9, #1
	stxr	w10, w9, [x8]
	cbnz	w10, .Ltmp460

	//NO_APP
	mov	x0, x21
	bl	finish_wait
.LBB32_8:
	sub	x8, x29, #32
	adrp	x1, .L.str.103
	add	x1, x1, :lo12:.L.str.103
	add	x0, x8, #8
	adrp	x2, __init_completion.__key
	add	x2, x2, :lo12:__init_completion.__key
	stur	wzr, [x29, #-32]
	bl	__init_swait_queue_head
	ldr	x23, [x19, #224]
	ldr	x8, [x23, #3312]
	add	x21, x23, #3240
	add	x24, x23, #3312
	cbnz	x8, .LBB32_29
.LBB32_9:
	mov	w8, #7416
	add	x0, x19, x8
	bl	__raw_spin_lock_irqsave
	mov	w8, #15
	mov	w9, #256
	mov	x0, x19
	mov	x1, x21
	stp	xzr, xzr, [x24]
	str	xzr, [x24, #16]
	str	w8, [x23, #3344]
	strb	wzr, [x23, #3417]
	strh	w9, [x23, #3348]
	str	w22, [x19, #3880]
	bl	ufshcd_update_dev_cmd_lun
	mov	x0, x19
	mov	w1, #15
	bl	dfa_lrbp_configure
	cbnz	w0, .LBB32_15
// %bb.10:
	mov	w8, #1
	ldr	x9, [x23, #3424]
	ldrb	w10, [x23, #3349]
	mov	w11, #285212672
	str	w8, [x23, #3340]
	mov	w8, #268435456
	cmp	w10, #0
	ldr	w10, [x9, #8]
	csel	w8, w8, w11, eq
	strh	wzr, [x9, #28]
	orr	w10, w10, #0xf
	stp	w8, wzr, [x9]
	stp	w10, wzr, [x9, #8]
	ldr	w8, [x19, #3880]
	cbz	w8, .LBB32_18
// %bb.11:
	cmp	w8, #2
	b.eq	.LBB32_19
// %bb.12:
	mov	x0, x19
	cmp	w8, #1
	b.ne	.LBB32_26
// %bb.13:
	mov	x1, x21
	mov	w2, wzr
	bl	ufshcd_prepare_utp_query_req_upiu
	b	.LBB32_20
.LBB32_14:
	mov	w20, #-16
	b	.LBB32_23
.LBB32_15:
	mov	w20, #-1
.LBB32_16:
	mov	x0, x19
	bl	dfa_irq_sche_unlock
	b	.LBB32_22
.LBB32_17:
	mov	w8, #7120
	add	x8, x19, x8
	//APP
	// atomic_add
	prfm	pstl1strm, [x8]
.Ltmp461:
	ldxr	w9, [x8]
	add	w9, w9, #1
	stxr	w10, w9, [x8]
	cbnz	w10, .Ltmp461

	//NO_APP
	b	.LBB32_8
.LBB32_18:
	mov	x0, x21
	bl	ufshcd_prepare_utp_nop_upiu
	b	.LBB32_20
.LBB32_19:
	mov	x0, x21
	bl	ufshcd_prepare_utp_verify_upiu
.LBB32_20:
	sub	x8, x29, #32
	mov	x0, x19
	mov	w1, #15
	str	x8, [x19, #3920]
	//APP
	dsb	st
	//NO_APP
	bl	dfa_send_command
	mov	x0, x19
	bl	dfa_irq_sche_unlock
	mov	w0, w20
	ldr	x22, [x19, #3920]
	bl	__msecs_to_jiffies
	mov	x1, x0
	mov	x0, x22
	bl	wait_for_completion_timeout
	mov	x20, x0
	mov	x0, x19
	bl	dfa_reset_dev_cmd_complete
	cbz	x20, .LBB32_30
// %bb.21:
	ldrb	w20, [x23, #3435]
	cbz	w20, .LBB32_27
.LBB32_22:
	mov	w8, #7088
	mov	w9, #32768
	add	x8, x19, x8
	mov	w10, #7120
	//APP
	// atomic64_fetch_andnot_release
	prfm	pstl1strm, [x8]
.Ltmp462:
	ldxr	x12, [x8]
	bic	x13, x12, x9
	stlxr	w14, x13, [x8]
	cbnz	w14, .Ltmp462

	//NO_APP
	add	x10, x19, x10
	mov	w11, #1
	//APP
	// atomic_sub
	prfm	pstl1strm, [x10]
.Ltmp463:
	ldxr	w8, [x10]
	sub	w8, w8, w11
	stxr	w9, w8, [x10]
	cbnz	w9, .Ltmp463

	//NO_APP
	add	x0, x19, #3928
	mov	w1, #3
	mov	w2, #1
	mov	x3, xzr
	bl	__wake_up
	cmn	w20, #110
	b.eq	.LBB32_24
.LBB32_23:
	mov	w0, w20
	ldp	x20, x19, [sp, #128]            // 16-byte Folded Reload
	ldp	x22, x21, [sp, #112]            // 16-byte Folded Reload
	ldp	x24, x23, [sp, #96]             // 16-byte Folded Reload
	ldp	x29, x30, [sp, #80]             // 16-byte Folded Reload
	add	sp, sp, #144
	retab
.LBB32_24:
	mov	w8, #7176
	mov	w9, #7232
	add	x0, x19, x8
	add	x1, x19, x9
	bl	kthread_queue_work
	tbz	w0, #0, .LBB32_28
.LBB32_25:
	mov	w20, #-110
	b	.LBB32_23
.LBB32_26:
	bl	dfa_pack_fail_rollback
	mov	w20, #-22
	b	.LBB32_16
.LBB32_27:
	mov	x0, x19
	mov	x1, x21
	bl	ufshcd_dev_cmd_completion
	mov	w20, w0
	b	.LBB32_22
.LBB32_28:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.42
	add	x1, x1, :lo12:.L.str.42
	adrp	x2, .L__func__.dfa_exec_dev_cmd
	add	x2, x2, :lo12:.L__func__.dfa_exec_dev_cmd
	bl	_dev_err
	b	.LBB32_25
.LBB32_29:
	adrp	x0, .L.str.10
	add	x0, x0, :lo12:.L.str.10
	mov	w1, #2116
	mov	w2, #9
	mov	x3, xzr
	bl	warn_slowpath_fmt
	b	.LBB32_9
.LBB32_30:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.104
	add	x1, x1, :lo12:.L.str.104
	ldrb	w3, [x23, #3368]
	ldrb	w4, [x23, #3348]
	adrp	x2, .L__func__.dfa_wait_for_dev_cmd
	add	x2, x2, :lo12:.L__func__.dfa_wait_for_dev_cmd
	bl	_dev_err
	ldr	x8, [x19, #376]
	add	x9, x8, #1
	ldr	x8, [x19, #7072]
	str	x9, [x19, #376]
	ldp	w6, w5, [x8, #72]
	ldr	w4, [x8, #60]
	cmp	w5, w6
	b.ne	.LBB32_35
// %bb.31:
	cmp	w4, w5
	b.ne	.LBB32_35
.LBB32_32:
	mov	w8, #7128
	ldrb	w8, [x19, x8]
	sub	w8, w8, #1
	cmp	w8, #2
	b.hs	.LBB32_34
.LBB32_33:
	mov	w20, #-110
	b	.LBB32_22
.LBB32_34:
	ldr	w1, [x23, #3344]
	mov	x0, x19
	bl	dfa_try_to_abort_task
	b	.LBB32_33
.LBB32_35:
	ldr	w2, [x8, #36]
	adrp	x0, .L.str.109
	add	x0, x0, :lo12:.L.str.109
	ldr	w3, [x8, #64]
	adrp	x1, .L__func__.dfa_wait_for_dev_cmd
	add	x1, x1, :lo12:.L__func__.dfa_wait_for_dev_cmd
	bl	printk
	b	.LBB32_32
.Lfunc_end32:
	.size	dfa_exec_dev_cmd, .Lfunc_end32-dfa_exec_dev_cmd
                                        // -- End function
	.globl	dfa_exec_spec_cmd               // -- Begin function dfa_exec_spec_cmd
	.p2align	2
	.type	dfa_exec_spec_cmd,@function
dfa_exec_spec_cmd:                      // @dfa_exec_spec_cmd
// %bb.0:
	pacib	x30, sp
	sub	sp, sp, #160
	stp	x29, x30, [sp, #80]             // 16-byte Folded Spill
	add	x29, sp, #80
	stp	x24, x23, [sp, #112]            // 16-byte Folded Spill
	sub	x23, x29, #32
	stp	x22, x21, [sp, #128]            // 16-byte Folded Spill
	mov	w21, w2
	stp	x20, x19, [sp, #144]            // 16-byte Folded Spill
	mov	x22, x1
	mov	x19, x0
	add	x0, x23, #8
	adrp	x1, .L.str.103
	add	x1, x1, :lo12:.L.str.103
	adrp	x2, __init_completion.__key
	add	x2, x2, :lo12:__init_completion.__key
	str	x25, [sp, #96]                  // 8-byte Folded Spill
	stp	xzr, xzr, [x29, #-16]
	stp	xzr, xzr, [x29, #-32]
	bl	__init_swait_queue_head
	add	x20, x19, #3888
	mov	x0, x20
	bl	mutex_lock
	str	x23, [x19, #3920]
	ldr	x8, [x19, #7088]
	tbnz	w8, #15, .LBB33_2
// %bb.1:
	mov	w8, #7088
	add	x8, x19, x8
	//APP
	// atomic64_fetch_or_acquire
	prfm	pstl1strm, [x8]
.Ltmp464:
	ldaxr	x9, [x8]
	orr	x10, x9, #0x8000
	stxr	w11, x10, [x8]
	cbnz	w11, .Ltmp464

	//NO_APP
	tbz	w9, #15, .LBB33_20
.LBB33_2:
	add	x0, sp, #8
	mov	w1, wzr
	stp	xzr, xzr, [sp, #32]
	stp	xzr, xzr, [sp, #16]
	str	xzr, [sp, #8]
	bl	init_wait_entry
	mov	w8, #7088
	add	x23, x19, #3928
	add	x24, x19, x8
	b	.LBB33_4
.LBB33_3:                               //   in Loop: Header=BB33_4 Depth=1
	bl	schedule
.LBB33_4:                               // =>This Inner Loop Header: Depth=1
	add	x1, sp, #8
	mov	x0, x23
	mov	w2, #2
	bl	prepare_to_wait_event
	ldr	x8, [x19, #7088]
	tbnz	w8, #15, .LBB33_3
// %bb.5:                               //   in Loop: Header=BB33_4 Depth=1
	//APP
	// atomic64_fetch_or_acquire
	prfm	pstl1strm, [x24]
.Ltmp465:
	ldaxr	x8, [x24]
	orr	x9, x8, #0x8000
	stxr	w10, x9, [x24]
	cbnz	w10, .Ltmp465

	//NO_APP
	tbnz	w8, #15, .LBB33_3
// %bb.6:
	mov	w8, #7120
	add	x1, sp, #8
	add	x8, x19, x8
	//APP
	// atomic_add
	prfm	pstl1strm, [x8]
.Ltmp466:
	ldxr	w9, [x8]
	add	w9, w9, #1
	stxr	w10, w9, [x8]
	cbnz	w10, .Ltmp466

	//NO_APP
	mov	x0, x23
	bl	finish_wait
.LBB33_7:
	ldr	x25, [x19, #224]
	ldr	x8, [x25, #3312]
	cbnz	x8, .LBB33_31
.LBB33_8:
	mov	w8, #7416
	add	x0, x19, x8
	bl	__raw_spin_lock_irqsave
	mov	w8, #15
	str	x22, [x25, #3312]
	str	wzr, [x25, #3332]
	mov	w9, #96
	mov	w10, #49408
	str	w8, [x25, #3344]
	ldr	x8, [x22, #280]
	str	w9, [x25, #3328]
	str	x8, [x25, #3320]
	ldr	x8, [x22, #56]
	ldr	x8, [x8, #120]
	and	x9, x8, #0xff00
	cmp	x9, x10
	cset	w9, eq
	bfi	w8, w9, #7, #1
	mov	w9, #4548
	strb	w8, [x25, #3348]
	ldrb	w8, [x19, x9]
	tbz	w8, #4, .LBB33_11
// %bb.9:
	ldrb	w8, [x19, #708]
	tbnz	w8, #0, .LBB33_11
// %bb.10:
	mov	w8, wzr
	b	.LBB33_12
.LBB33_11:
	mov	w8, #1
.LBB33_12:
	mov	x0, x19
	mov	w1, #15
	strb	w8, [x25, #3349]
	str	wzr, [x25, #3340]
	bl	dfa_lrbp_configure
	cbnz	w0, .LBB33_17
// %bb.13:
	add	x23, x25, #3240
	mov	x0, x19
	mov	x1, x23
	bl	ufshcd_compose_upiu
	cbnz	w0, .LBB33_21
// %bb.14:
	ldr	x24, [x25, #3312]
	mov	w8, #2
	mov	x0, x24
	str	w8, [x25, #3340]
	bl	scsi_dma_map
	tbnz	w0, #31, .LBB33_22
// %bb.15:
	cbnz	w0, .LBB33_23
// %bb.16:
	ldr	x8, [x25, #3424]
	strh	wzr, [x8, #28]
	b	.LBB33_28
.LBB33_17:
	mov	w22, #-1
.LBB33_18:
	mov	x0, x19
	bl	dfa_irq_sche_unlock
.LBB33_19:
	mov	w8, #7088
	mov	w9, #32768
	add	x8, x19, x8
	mov	w10, #7120
	//APP
	// atomic64_fetch_andnot_release
	prfm	pstl1strm, [x8]
.Ltmp467:
	ldxr	x12, [x8]
	bic	x13, x12, x9
	stlxr	w14, x13, [x8]
	cbnz	w14, .Ltmp467

	//NO_APP
	add	x10, x19, x10
	mov	w11, #1
	//APP
	// atomic_sub
	prfm	pstl1strm, [x10]
.Ltmp468:
	ldxr	w8, [x10]
	sub	w8, w8, w11
	stxr	w9, w8, [x10]
	cbnz	w9, .Ltmp468

	//NO_APP
	add	x0, x19, #3928
	mov	w1, #3
	mov	w2, #1
	mov	x3, xzr
	str	xzr, [x25, #3312]
	bl	__wake_up
	mov	x0, x20
	bl	mutex_unlock
	mov	w0, w22
	ldr	x25, [sp, #96]                  // 8-byte Folded Reload
	ldp	x20, x19, [sp, #144]            // 16-byte Folded Reload
	ldp	x22, x21, [sp, #128]            // 16-byte Folded Reload
	ldp	x24, x23, [sp, #112]            // 16-byte Folded Reload
	ldp	x29, x30, [sp, #80]             // 16-byte Folded Reload
	add	sp, sp, #160
	retab
.LBB33_20:
	mov	w8, #7120
	add	x8, x19, x8
	//APP
	// atomic_add
	prfm	pstl1strm, [x8]
.Ltmp469:
	ldxr	w9, [x8]
	add	w9, w9, #1
	stxr	w10, w9, [x8]
	cbnz	w10, .Ltmp469

	//NO_APP
	b	.LBB33_7
.LBB33_21:
	mov	w22, w0
	mov	x0, x19
	bl	dfa_pack_fail_rollback
	b	.LBB33_18
.LBB33_22:
	mov	w22, w0
	b	.LBB33_18
.LBB33_23:
	ldrb	w8, [x19, #709]
	tbnz	w8, #1, .LBB33_25
// %bb.24:
	mov	w22, w0
	mov	w8, w0
	b	.LBB33_26
.LBB33_25:
	ldr	w8, [x19, #304]
	mov	w22, w0
	mul	w8, w8, w0
.LBB33_26:
	ldr	x9, [x25, #3424]
	strh	w8, [x9, #28]
	ldr	x0, [x24, #232]
	ldr	x24, [x25, #3272]
.LBB33_27:                              // =>This Inner Loop Header: Depth=1
	ldr	x8, [x0, #16]
	str	w8, [x24]
	ldr	w8, [x0, #20]
	str	w8, [x24, #4]
	ldr	x8, [x19, #304]
	add	x24, x24, x8
	bl	sg_next
	subs	w22, w22, #1
	b.ne	.LBB33_27
.LBB33_28:
	//APP
	dsb	st
	//NO_APP
	mov	x0, x19
	mov	w1, #15
	bl	dfa_send_command
	mov	x0, x19
	bl	dfa_irq_sche_unlock
	mov	w0, w21
	ldr	x22, [x19, #3920]
	bl	__msecs_to_jiffies
	mov	x1, x0
	mov	x0, x22
	bl	wait_for_completion_timeout
	mov	x21, x0
	mov	x0, x19
	bl	dfa_reset_dev_cmd_complete
	cbz	x21, .LBB33_32
// %bb.29:
	mov	x0, x19
	mov	x1, x23
	mov	w2, wzr
	bl	dfa_transfer_rsp_status
	mov	w22, wzr
	cbz	w0, .LBB33_19
// %bb.30:
	mov	w21, w0
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.43
	add	x1, x1, :lo12:.L.str.43
	mov	w2, w21
	bl	_dev_err
	mov	w22, w21
	b	.LBB33_19
.LBB33_31:
	adrp	x0, .L.str.10
	add	x0, x0, :lo12:.L.str.10
	mov	w1, #2185
	mov	w2, #9
	mov	x3, xzr
	bl	warn_slowpath_fmt
	b	.LBB33_8
.LBB33_32:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.44
	add	x1, x1, :lo12:.L.str.44
	ldrb	w2, [x25, #3368]
	ldrb	w3, [x25, #3348]
	ldrb	w4, [x25, #3433]
	ldrb	w5, [x25, #3434]
	bl	_dev_err
	ldr	x8, [x19, #376]
	mov	w10, #12
	ldr	x21, [x19, #7072]
	adrp	x1, .L.str.45
	add	x1, x1, :lo12:.L.str.45
	ldr	x0, [x19, #96]
	add	x8, x8, #1
	str	x8, [x19, #376]
	ldr	w2, [x21, #36]
	ldr	x8, [x21, #48]
	add	x8, x8, x2, lsl #3
                                        // kill: def $w2 killed $w2 killed $x2
	add	x8, x8, #2272
	//APP
.Ltmp470:
	ldr	w3, [x8]
.Ltmp471:
	.section	.altinstructions,"a",@progbits
.Ltmp472:
	.word	.Ltmp470-.Ltmp472
.Ltmp474:
	.word	.Ltmp473-.Ltmp474
	.hword	1
	.byte	.Ltmp471-.Ltmp470
	.byte	.Ltmp475-.Ltmp473
	.text

	.text	1
.Ltmp473:
	ldar	w3, [x8]
.Ltmp475:
.Ltmp476:
.org (.Ltmp476-(.Ltmp475-.Ltmp473))+(.Ltmp471-.Ltmp470), 0
.Ltmp477:
.org (.Ltmp477-(.Ltmp471-.Ltmp470))+(.Ltmp475-.Ltmp473), 0
	.text


	//NO_APP
	mov	w8, w3
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp478:
	cbnz	x8, .Ltmp478
	//NO_APP
	ldr	x8, [x21, #48]
	ldr	w9, [x21, #36]
	add	x8, x8, x9, lsl #3
	add	x8, x8, #2276
	//APP
.Ltmp479:
	ldr	w4, [x8]
.Ltmp480:
	.section	.altinstructions,"a",@progbits
.Ltmp481:
	.word	.Ltmp479-.Ltmp481
.Ltmp483:
	.word	.Ltmp482-.Ltmp483
	.hword	1
	.byte	.Ltmp480-.Ltmp479
	.byte	.Ltmp484-.Ltmp482
	.text

	.text	1
.Ltmp482:
	ldar	w4, [x8]
.Ltmp484:
.Ltmp485:
.org (.Ltmp485-(.Ltmp484-.Ltmp482))+(.Ltmp480-.Ltmp479), 0
.Ltmp486:
.org (.Ltmp486-(.Ltmp480-.Ltmp479))+(.Ltmp484-.Ltmp482), 0
	.text


	//NO_APP
	mov	w8, w4
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp487:
	cbnz	x8, .Ltmp487
	//NO_APP
	ldr	x8, [x21, #48]
	ldr	w9, [x21, #36]
	add	x8, x8, x9, lsl #3
	add	x8, x8, #3552
	//APP
.Ltmp488:
	ldr	w5, [x8]
.Ltmp489:
	.section	.altinstructions,"a",@progbits
.Ltmp490:
	.word	.Ltmp488-.Ltmp490
.Ltmp492:
	.word	.Ltmp491-.Ltmp492
	.hword	1
	.byte	.Ltmp489-.Ltmp488
	.byte	.Ltmp493-.Ltmp491
	.text

	.text	1
.Ltmp491:
	ldar	w5, [x8]
.Ltmp493:
.Ltmp494:
.org (.Ltmp494-(.Ltmp493-.Ltmp491))+(.Ltmp489-.Ltmp488), 0
.Ltmp495:
.org (.Ltmp495-(.Ltmp489-.Ltmp488))+(.Ltmp493-.Ltmp491), 0
	.text


	//NO_APP
	mov	w8, w5
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp496:
	cbnz	x8, .Ltmp496
	//NO_APP
	ldr	x8, [x21, #48]
	ldr	w9, [x21, #36]
	add	x8, x8, x9, lsl #3
	add	x8, x8, #3556
	//APP
.Ltmp497:
	ldr	w6, [x8]
.Ltmp498:
	.section	.altinstructions,"a",@progbits
.Ltmp499:
	.word	.Ltmp497-.Ltmp499
.Ltmp501:
	.word	.Ltmp500-.Ltmp501
	.hword	1
	.byte	.Ltmp498-.Ltmp497
	.byte	.Ltmp502-.Ltmp500
	.text

	.text	1
.Ltmp500:
	ldar	w6, [x8]
.Ltmp502:
.Ltmp503:
.org (.Ltmp503-(.Ltmp502-.Ltmp500))+(.Ltmp498-.Ltmp497), 0
.Ltmp504:
.org (.Ltmp504-(.Ltmp498-.Ltmp497))+(.Ltmp502-.Ltmp500), 0
	.text


	//NO_APP
	mov	w8, w6
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp505:
	cbnz	x8, .Ltmp505
	//NO_APP
	ldr	x8, [x21, #48]
	ldr	w9, [x21, #36]
	nop
	madd	x8, x9, x10, x8
	mov	w9, #4196
	add	x8, x8, x9
	//APP
.Ltmp506:
	ldr	w7, [x8]
.Ltmp507:
	.section	.altinstructions,"a",@progbits
.Ltmp508:
	.word	.Ltmp506-.Ltmp508
.Ltmp510:
	.word	.Ltmp509-.Ltmp510
	.hword	1
	.byte	.Ltmp507-.Ltmp506
	.byte	.Ltmp511-.Ltmp509
	.text

	.text	1
.Ltmp509:
	ldar	w7, [x8]
.Ltmp511:
.Ltmp512:
.org (.Ltmp512-(.Ltmp511-.Ltmp509))+(.Ltmp507-.Ltmp506), 0
.Ltmp513:
.org (.Ltmp513-(.Ltmp507-.Ltmp506))+(.Ltmp511-.Ltmp509), 0
	.text


	//NO_APP
	mov	w8, w7
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp514:
	cbnz	x8, .Ltmp514
	//NO_APP
	ldr	x8, [x21, #48]
	ldr	w9, [x21, #36]
	nop
	madd	x8, x9, x10, x8
	mov	w9, #4192
	add	x8, x8, x9
	//APP
.Ltmp515:
	ldr	w8, [x8]
.Ltmp516:
	.section	.altinstructions,"a",@progbits
.Ltmp517:
	.word	.Ltmp515-.Ltmp517
.Ltmp519:
	.word	.Ltmp518-.Ltmp519
	.hword	1
	.byte	.Ltmp516-.Ltmp515
	.byte	.Ltmp520-.Ltmp518
	.text

	.text	1
.Ltmp518:
	ldar	w8, [x8]
.Ltmp520:
.Ltmp521:
.org (.Ltmp521-(.Ltmp520-.Ltmp518))+(.Ltmp516-.Ltmp515), 0
.Ltmp522:
.org (.Ltmp522-(.Ltmp516-.Ltmp515))+(.Ltmp520-.Ltmp518), 0
	.text


	//NO_APP
	mov	w9, w8
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x9, x9, x9
.Ltmp523:
	cbnz	x9, .Ltmp523
	//NO_APP
	str	w8, [sp]
	bl	_dev_err
	ldp	w6, w5, [x21, #72]
	ldr	w4, [x21, #60]
	cmp	w5, w6
	b.ne	.LBB33_35
// %bb.33:
	cmp	w4, w5
	b.ne	.LBB33_35
.LBB33_34:
	mov	w22, #-110
	b	.LBB33_19
.LBB33_35:
	ldr	w2, [x21, #36]
	adrp	x0, .L.str.109
	add	x0, x0, :lo12:.L.str.109
	ldr	w3, [x21, #64]
	adrp	x1, .L__func__.dfa_exec_spec_cmd
	add	x1, x1, :lo12:.L__func__.dfa_exec_spec_cmd
	bl	printk
	b	.LBB33_34
.Lfunc_end33:
	.size	dfa_exec_spec_cmd, .Lfunc_end33-dfa_exec_spec_cmd
                                        // -- End function
	.p2align	2                               // -- Begin function dfa_transfer_rsp_status
	.type	dfa_transfer_rsp_status,@function
dfa_transfer_rsp_status:                // @dfa_transfer_rsp_status
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	ldrb	w20, [x1, #195]
	str	x23, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	cbnz	w20, .LBB34_12
// %bb.1:
	ldr	x8, [x1, #24]
	mov	w22, w2
	ldrb	w2, [x8]
	cmp	w2, #33
	b.ne	.LBB34_17
// %bb.2:
	ldr	w8, [x8, #4]
	mov	x21, x1
	mov	x19, x0
	mov	x0, x1
	lsr	w23, w8, #24
	mov	w1, w23
	bl	ufshcd_scsi_cmd_status
	mov	w20, w0
	cbz	w23, .LBB34_4
// %bb.3:
	cmp	w20, #112, lsl #12              // =458752
	b.ne	.LBB34_16
.LBB34_4:
	cbnz	w23, .LBB34_7
// %bb.5:
	tbz	w22, #0, .LBB34_7
// %bb.6:
	mov	x0, x19
	mov	x1, x21
	bl	ufshpb_check_rsp_upiu_device_mode
.LBB34_7:
	ldr	w8, [x19, #208]
	cbnz	w8, .LBB34_15
.LBB34_8:
	ldrb	w8, [x19, #1248]
	tbnz	w8, #0, .LBB34_15
// %bb.9:
	mov	w8, #7128
	ldr	x9, [x21, #24]
	mov	w10, #4
	ldrb	w8, [x19, x8]
	cmp	w8, #1
	mov	w8, #8
	csel	x8, x10, x8, eq
	add	x8, x9, x8
	ldrb	w8, [x8, #1]
	tbz	w8, #0, .LBB34_15
// %bb.10:
	adrp	x8, :got:system_wq
	add	x2, x19, #1400
	mov	w0, #12
	ldr	x8, [x8, :got_lo12:system_wq]
	ldr	x1, [x8]
	bl	queue_work_on
	tbz	w0, #0, .LBB34_15
// %bb.11:
	ldr	x8, [x19, #96]
	add	x8, x8, #472
	//APP
	// atomic_add
	prfm	pstl1strm, [x8]
.Ltmp524:
	ldxr	w9, [x8]
	add	w9, w9, #1
	stxr	w10, w9, [x8]
	cbnz	w10, .Ltmp524

	//NO_APP
	b	.LBB34_15
.LBB34_12:
	mov	x21, x1
	mov	x19, x0
	cmp	w20, #15
	b.hi	.LBB34_19
// %bb.13:
	mov	w8, #1
	mov	w9, #36352
	lsl	w8, w8, w20
	tst	w8, w9
	b.eq	.LBB34_19
// %bb.14:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.105
	add	x1, x1, :lo12:.L.str.105
	ldrb	w3, [x21, #128]
	ldr	w4, [x21, #104]
	mov	w2, w20
	bl	_dev_err
	mov	w20, #851968
.LBB34_15:
	mov	w0, w20
	ldr	x23, [sp, #16]                  // 8-byte Folded Reload
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	retab
.LBB34_16:
	mov	x0, x19
	mov	x1, x21
	mov	w2, w23
	bl	ufshcd_rsp_sense_data
	ldr	w8, [x19, #208]
	cbz	w8, .LBB34_8
	b	.LBB34_15
.LBB34_17:
	mov	x19, x0
	cmp	w2, #63
	b.ne	.LBB34_21
// %bb.18:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.107
	add	x1, x1, :lo12:.L.str.107
	bl	_dev_err
	mov	w20, #458752
	b	.LBB34_15
.LBB34_19:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.106
	add	x1, x1, :lo12:.L.str.106
	ldr	w3, [x21, #104]
	mov	w2, w20
	bl	_dev_err
	mov	w1, #18248
	mov	x0, x19
	movk	w1, #14160, lsl #16
	mov	w2, w20
	bl	dsm_ufs_update_ocs_info
	cbz	w0, .LBB34_23
.LBB34_20:
	mov	x0, x19
	bl	dfa_print_host_state
	mov	w20, wzr
	b	.LBB34_15
.LBB34_21:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.108
	add	x1, x1, :lo12:.L.str.108
	bl	_dev_err
	mov	w1, #18248
	mov	x0, x19
	movk	w1, #14160, lsl #16
	mov	w2, wzr
	bl	dsm_ufs_update_ocs_info
	cbz	w0, .LBB34_24
// %bb.22:
	mov	w20, #458752
	b	.LBB34_15
.LBB34_23:
	mov	x0, x19
	bl	schedule_ufs_dsm_work
	b	.LBB34_20
.LBB34_24:
	mov	x0, x19
	bl	schedule_ufs_dsm_work
	mov	w20, #458752
	b	.LBB34_15
.Lfunc_end34:
	.size	dfa_transfer_rsp_status, .Lfunc_end34-dfa_transfer_rsp_status
                                        // -- End function
	.globl	dfa_queuecommand_directly       // -- Begin function dfa_queuecommand_directly
	.p2align	2
	.type	dfa_queuecommand_directly,@function
dfa_queuecommand_directly:              // @dfa_queuecommand_directly
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-48]!           // 16-byte Folded Spill
	stp	x22, x21, [sp, #16]             // 16-byte Folded Spill
	mov	w21, w2
	stp	x20, x19, [sp, #32]             // 16-byte Folded Spill
	mov	w20, w3
	mov	x19, x0
	ldr	w8, [x0, #7272]
	mov	x22, x1
	mov	x29, sp
	cbnz	w8, .LBB35_5
// %bb.1:
	ldr	w8, [x19, #7272]
	cbnz	w8, .LBB35_6
.LBB35_2:
	mov	x0, x19
	mov	x1, x22
	mov	w2, w21
	bl	dfa_exec_spec_cmd
	cbnz	w0, .LBB35_6
// %bb.3:
	mov	w21, wzr
.LBB35_4:
	mov	w0, w21
	ldp	x20, x19, [sp, #32]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #48             // 16-byte Folded Reload
	retab
.LBB35_5:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.46
	add	x1, x1, :lo12:.L.str.46
	bl	_dev_err
	mov	w8, #7232
	add	x0, x19, x8
	bl	kthread_flush_work
	ldr	w8, [x19, #7272]
	cbz	w8, .LBB35_2
.LBB35_6:
	ldr	w8, [x19, #7272]
	cbnz	w8, .LBB35_8
// %bb.7:
	mov	x0, x19
	mov	x1, x22
	mov	w2, w21
	bl	dfa_exec_spec_cmd
	mov	w21, w0
	b	.LBB35_9
.LBB35_8:
	mov	w21, #-16
.LBB35_9:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.47
	add	x1, x1, :lo12:.L.str.47
	mov	w2, w21
	bl	_dev_err
	cbz	w21, .LBB35_4
// %bb.10:
	tbz	w20, #0, .LBB35_4
// %bb.11:
	mov	w8, #7176
	mov	w9, #7232
	add	x0, x19, x8
	add	x1, x19, x9
	bl	kthread_queue_work
	tbnz	w0, #0, .LBB35_4
// %bb.12:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.48
	add	x1, x1, :lo12:.L.str.48
	bl	_dev_err
	b	.LBB35_4
.Lfunc_end35:
	.size	dfa_queuecommand_directly, .Lfunc_end35-dfa_queuecommand_directly
                                        // -- End function
	.globl	dfa_tt_do_scsi_cmd              // -- Begin function dfa_tt_do_scsi_cmd
	.p2align	2
	.type	dfa_tt_do_scsi_cmd,@function
dfa_tt_do_scsi_cmd:                     // @dfa_tt_do_scsi_cmd
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	str	x19, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	ldr	w8, [x0, #7276]
	cbz	w8, .LBB36_3
// %bb.1:
	mov	w0, #-16
.LBB36_2:
	ldr	x19, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.LBB36_3:
	mov	x19, x0
	bl	dfa_exec_spec_cmd
	cmn	w0, #110
	b.ne	.LBB36_2
// %bb.4:
	mov	w8, #7128
	mov	x0, x19
	ldrb	w8, [x19, x8]
	sub	w8, w8, #1
	cmp	w8, #2
	b.hs	.LBB36_6
// %bb.5:
	bl	dfa_force_reset_sync
	mov	w0, #-110
	b	.LBB36_2
.LBB36_6:
	mov	w1, #15
	bl	dfa_try_to_abort_task
	b	.LBB36_2
.Lfunc_end36:
	.size	dfa_tt_do_scsi_cmd, .Lfunc_end36-dfa_tt_do_scsi_cmd
                                        // -- End function
	.globl	dfa_suspend                     // -- Begin function dfa_suspend
	.p2align	2
	.type	dfa_suspend,@function
dfa_suspend:                            // @dfa_suspend
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-48]!           // 16-byte Folded Spill
	str	x21, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	stp	x20, x19, [sp, #32]             // 16-byte Folded Spill
	cbnz	w1, .LBB37_3
.LBB37_1:
	mov	w20, wzr
.LBB37_2:
	mov	w0, w20
	ldr	x21, [sp, #16]                  // 8-byte Folded Reload
	ldp	x20, x19, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #48             // 16-byte Folded Reload
	retab
.LBB37_3:
	ldr	x21, [x0, #296]
	ldr	w8, [x21, #316]
	cbnz	w8, .LBB37_1
// %bb.4:
	mov	w8, #1
	mov	x19, x0
	cmp	w1, #2
	str	w8, [x0, #208]
	str	w8, [x21, #316]
	b.ne	.LBB37_6
// %bb.5:
	mov	w1, #3
	b	.LBB37_7
.LBB37_6:
	ldr	w8, [x0, #140]
	adrp	x9, :got:ufs_pm_lvl_states
	lsl	x8, x8, #3
	ldr	x9, [x9, :got_lo12:ufs_pm_lvl_states]
	ldr	w1, [x9, x8]
.LBB37_7:
	//APP
	dmb	oshst
	//NO_APP
	mov	w9, #48
	ldr	x8, [x19, #7048]
	add	x8, x8, #68
	//APP
	str	w9, [x8]
	//NO_APP
	ldr	w8, [x19, #128]
	cmp	w1, w8
	b.eq	.LBB37_9
// %bb.8:
	mov	x0, x19
	bl	ufshcd_set_dev_pwr_mode
	cbnz	w0, .LBB37_19
.LBB37_9:
	mov	x0, x19
	bl	dfa_power_off
	mov	w8, #-559087616
	cmp	w0, w8
	b.eq	.LBB37_12
// %bb.10:
	cbnz	w0, .LBB37_14
// %bb.11:
	mov	w20, w0
	mov	x0, x19
	mov	w1, #1
	bl	ufs_vddc_mem_volt_vote
	b	.LBB37_16
.LBB37_12:
	mov	w8, #7176
	mov	w9, #7232
	add	x0, x19, x8
	add	x1, x19, x9
	mov	w20, #-559087616
	bl	kthread_queue_work
	tbnz	w0, #0, .LBB37_15
// %bb.13:
	adrp	x0, .L.str.50
	add	x0, x0, :lo12:.L.str.50
	adrp	x1, .L__func__.dfa_suspend
	add	x1, x1, :lo12:.L__func__.dfa_suspend
	bl	printk
	b	.LBB37_15
.LBB37_14:
	ldr	w8, [x19, #128]
	mov	w20, w0
	cmp	w8, #1
	b.ne	.LBB37_17
.LBB37_15:
	str	wzr, [x21, #316]
.LBB37_16:
	str	wzr, [x19, #208]
	b	.LBB37_2
.LBB37_17:
	mov	x0, x19
	mov	w1, #1
	bl	ufshcd_set_dev_pwr_mode
	cbz	w0, .LBB37_15
// %bb.18:
	adrp	x0, .L.str.51
	add	x0, x0, :lo12:.L.str.51
	b	.LBB37_20
.LBB37_19:
	mov	w20, w0
	adrp	x0, .L.str.49
	add	x0, x0, :lo12:.L.str.49
.LBB37_20:
	adrp	x1, .L__func__.dfa_suspend
	add	x1, x1, :lo12:.L__func__.dfa_suspend
	mov	w2, w20
	bl	printk
	b	.LBB37_15
.Lfunc_end37:
	.size	dfa_suspend, .Lfunc_end37-dfa_suspend
                                        // -- End function
	.globl	dfa_resume                      // -- Begin function dfa_resume
	.p2align	2
	.type	dfa_resume,@function
dfa_resume:                             // @dfa_resume
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-48]!           // 16-byte Folded Spill
	stp	x22, x21, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x20, x19, [sp, #32]             // 16-byte Folded Spill
	cbz	w1, .LBB38_2
// %bb.1:
	ldr	x22, [x0, #296]
	ldr	w8, [x22, #316]
	cbnz	w8, .LBB38_4
.LBB38_2:
	mov	w0, wzr
.LBB38_3:
	ldp	x20, x19, [sp, #32]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #48             // 16-byte Folded Reload
	retab
.LBB38_4:
	mov	w1, wzr
	mov	x19, x0
	bl	ufs_vddc_mem_volt_vote
	mov	x0, x19
	bl	dfa_power_on
	cbnz	w0, .LBB38_3
// %bb.5:
	mov	w8, #1
	ldr	w9, [x19, #7080]
	str	w8, [x19, #208]
	cbz	w9, .LBB38_8
// %bb.6:
	mov	x8, xzr
	mov	x9, xzr
.LBB38_7:                               // =>This Inner Loop Header: Depth=1
	ldr	x10, [x19, #7072]
	add	x9, x9, #1
	add	x10, x10, x8
	add	x8, x8, #80
	ldr	x11, [x10, #48]
	ldr	w12, [x10, #36]
	add	x11, x11, x12, lsl #3
	add	x11, x11, #2272
	//APP
.Ltmp525:
	ldr	w11, [x11]
.Ltmp526:
	.section	.altinstructions,"a",@progbits
.Ltmp527:
	.word	.Ltmp525-.Ltmp527
.Ltmp529:
	.word	.Ltmp528-.Ltmp529
	.hword	1
	.byte	.Ltmp526-.Ltmp525
	.byte	.Ltmp530-.Ltmp528
	.text

	.text	1
.Ltmp528:
	ldar	w11, [x11]
.Ltmp530:
.Ltmp531:
.org (.Ltmp531-(.Ltmp530-.Ltmp528))+(.Ltmp526-.Ltmp525), 0
.Ltmp532:
.org (.Ltmp532-(.Ltmp526-.Ltmp525))+(.Ltmp530-.Ltmp528), 0
	.text


	//NO_APP
	mov	w12, w11
	//APP
	dmb	oshld
	//NO_APP
	lsr	w11, w11, #6
	//APP
	eor	x12, x12, x12
.Ltmp533:
	cbnz	x12, .Ltmp533
	//NO_APP
	ldr	x12, [x10, #48]
	ldr	w13, [x10, #36]
	str	w11, [x10, #64]
	add	x12, x12, x13, lsl #3
	add	x12, x12, #2276
	//APP
.Ltmp534:
	ldr	w11, [x12]
.Ltmp535:
	.section	.altinstructions,"a",@progbits
.Ltmp536:
	.word	.Ltmp534-.Ltmp536
.Ltmp538:
	.word	.Ltmp537-.Ltmp538
	.hword	1
	.byte	.Ltmp535-.Ltmp534
	.byte	.Ltmp539-.Ltmp537
	.text

	.text	1
.Ltmp537:
	ldar	w11, [x12]
.Ltmp539:
.Ltmp540:
.org (.Ltmp540-(.Ltmp539-.Ltmp537))+(.Ltmp535-.Ltmp534), 0
.Ltmp541:
.org (.Ltmp541-(.Ltmp535-.Ltmp534))+(.Ltmp539-.Ltmp537), 0
	.text


	//NO_APP
	mov	w12, w11
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x12, x12, x12
.Ltmp542:
	cbnz	x12, .Ltmp542
	//NO_APP
	lsr	w11, w11, #6
	ldr	x12, [x10, #48]
	ldr	w13, [x10, #36]
	str	w11, [x10, #60]
	add	x12, x12, x13, lsl #3
	add	x12, x12, #3552
	//APP
.Ltmp543:
	ldr	w11, [x12]
.Ltmp544:
	.section	.altinstructions,"a",@progbits
.Ltmp545:
	.word	.Ltmp543-.Ltmp545
.Ltmp547:
	.word	.Ltmp546-.Ltmp547
	.hword	1
	.byte	.Ltmp544-.Ltmp543
	.byte	.Ltmp548-.Ltmp546
	.text

	.text	1
.Ltmp546:
	ldar	w11, [x12]
.Ltmp548:
.Ltmp549:
.org (.Ltmp549-(.Ltmp548-.Ltmp546))+(.Ltmp544-.Ltmp543), 0
.Ltmp550:
.org (.Ltmp550-(.Ltmp544-.Ltmp543))+(.Ltmp548-.Ltmp546), 0
	.text


	//NO_APP
	mov	w12, w11
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x12, x12, x12
.Ltmp551:
	cbnz	x12, .Ltmp551
	//NO_APP
	lsr	w11, w11, #5
	ldr	x12, [x10, #48]
	ldr	w13, [x10, #36]
	str	w11, [x10, #76]
	add	x12, x12, x13, lsl #3
	add	x12, x12, #3556
	//APP
.Ltmp552:
	ldr	w11, [x12]
.Ltmp553:
	.section	.altinstructions,"a",@progbits
.Ltmp554:
	.word	.Ltmp552-.Ltmp554
.Ltmp556:
	.word	.Ltmp555-.Ltmp556
	.hword	1
	.byte	.Ltmp553-.Ltmp552
	.byte	.Ltmp557-.Ltmp555
	.text

	.text	1
.Ltmp555:
	ldar	w11, [x12]
.Ltmp557:
.Ltmp558:
.org (.Ltmp558-(.Ltmp557-.Ltmp555))+(.Ltmp553-.Ltmp552), 0
.Ltmp559:
.org (.Ltmp559-(.Ltmp553-.Ltmp552))+(.Ltmp557-.Ltmp555), 0
	.text


	//NO_APP
	mov	w12, w11
	lsr	w11, w11, #5
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x12, x12, x12
.Ltmp560:
	cbnz	x12, .Ltmp560
	//NO_APP
	str	w11, [x10, #72]
	ldr	w10, [x19, #7080]
	cmp	x9, x10
	b.lo	.LBB38_7
.LBB38_8:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.52
	add	x1, x1, :lo12:.L.str.52
	adrp	x2, .L__func__.dfa_resume
	add	x2, x2, :lo12:.L__func__.dfa_resume
	bl	_dev_info
	ldr	w8, [x19, #128]
	cmp	w8, #1
	b.ne	.LBB38_11
.LBB38_9:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.54
	add	x1, x1, :lo12:.L.str.54
	adrp	x2, .L__func__.dfa_resume
	add	x2, x2, :lo12:.L__func__.dfa_resume
	bl	_dev_info
	mov	x0, x19
	bl	ufshcd_clear_ua_wluns
	mov	w8, #7280
	add	x21, x19, x8
	mov	x0, x21
	bl	mutex_lock
	mov	x0, x19
	bl	dfa_resume_inline_crypt_key
	mov	w20, w0
	mov	x0, x19
	bl	dfa_set_timestamp_attr
	mov	x0, x21
	bl	mutex_unlock
	cbnz	w20, .LBB38_13
.LBB38_10:
	mov	x0, x19
	bl	ufshcd_enable_autodiv
	mov	w0, wzr
	str	wzr, [x19, #208]
	str	wzr, [x22, #316]
	b	.LBB38_3
.LBB38_11:
	mov	x0, x19
	mov	w1, #1
	bl	ufshcd_set_dev_pwr_mode
	cbz	w0, .LBB38_9
// %bb.12:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.53
	add	x1, x1, :lo12:.L.str.53
	bl	_dev_err
	b	.LBB38_10
.LBB38_13:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.55
	add	x1, x1, :lo12:.L.str.55
	mov	w2, w20
	bl	_dev_err
	b	.LBB38_10
.Lfunc_end38:
	.size	dfa_resume, .Lfunc_end38-dfa_resume
                                        // -- End function
	.globl	dfa_set_timestamp_attr          // -- Begin function dfa_set_timestamp_attr
	.p2align	2
	.type	dfa_set_timestamp_attr,@function
dfa_set_timestamp_attr:                 // @dfa_set_timestamp_attr
// %bb.0:
	pacib	x30, sp
	sub	sp, sp, #64
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	add	x19, x0, #3888
	stp	x29, x30, [sp, #16]             // 16-byte Folded Spill
	add	x29, sp, #16
	mov	x20, x0
	mov	x0, x19
	str	x21, [sp, #32]                  // 8-byte Folded Spill
	str	xzr, [x29, #24]
	str	xzr, [sp, #8]
	bl	mutex_lock
	add	x1, x29, #24
	add	x2, sp, #8
	mov	x0, x20
	mov	w3, #4
	mov	w4, #48
	mov	w5, wzr
	mov	w6, wzr
	bl	ufshcd_init_query
	ldr	x8, [x29, #24]
	mov	w9, #129
	mov	w0, wzr
	strb	w9, [x8]
	ldr	x21, [x29, #24]
	bl	ktime_get_with_offset
	rev	x8, x0
	mov	x0, x20
	mov	w1, #1
	mov	w2, #1500
	str	x8, [x21, #8]
	bl	dfa_exec_dev_cmd
	cbnz	w0, .LBB39_2
.LBB39_1:
	mov	x0, x19
	bl	mutex_unlock
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x29, x30, [sp, #16]             // 16-byte Folded Reload
	ldr	x21, [sp, #32]                  // 8-byte Folded Reload
	add	sp, sp, #64
	retab
.LBB39_2:
	mov	w3, w0
	ldr	x0, [x20, #96]
	adrp	x1, .L.str.69
	add	x1, x1, :lo12:.L.str.69
	adrp	x2, .L__func__.dfa_set_timestamp_attr
	add	x2, x2, :lo12:.L__func__.dfa_set_timestamp_attr
	bl	_dev_err
	b	.LBB39_1
.Lfunc_end39:
	.size	dfa_set_timestamp_attr, .Lfunc_end39-dfa_set_timestamp_attr
                                        // -- End function
	.globl	dfa_dump_lrbp_status            // -- Begin function dfa_dump_lrbp_status
	.p2align	2
	.type	dfa_dump_lrbp_status,@function
dfa_dump_lrbp_status:                   // @dfa_dump_lrbp_status
// %bb.0:
	pacib	x30, sp
	sub	sp, sp, #80
	mov	w8, #7088
	stp	x20, x19, [sp, #64]             // 16-byte Folded Spill
	add	x20, x0, x8
	mov	x19, x0
	ldrsw	x1, [x0, #264]
	mov	x0, x20
	mov	x2, xzr
	stp	x29, x30, [sp, #16]             // 16-byte Folded Spill
	stp	x24, x23, [sp, #32]             // 16-byte Folded Spill
	add	x29, sp, #16
	stp	x22, x21, [sp, #48]             // 16-byte Folded Spill
	bl	find_next_bit
	ldr	w8, [x19, #264]
	mov	x22, x0
	cmp	w8, w22
	b.le	.LBB40_3
// %bb.1:
	mov	x24, #63439
	mov	w23, #216
	movk	x24, #58195, lsl #16
	adrp	x21, .L.str.56
	add	x21, x21, :lo12:.L.str.56
	movk	x24, #39845, lsl #32
	movk	x24, #8388, lsl #48
.LBB40_2:                               // =>This Inner Loop Header: Depth=1
	ldr	x8, [x19, #224]
	mov	x1, x21
	ldr	x0, [x19, #96]
	mov	w2, w22
	smaddl	x8, w22, w23, x8
	ldp	x9, x10, [x8, #112]
	ldr	w3, [x8, #100]
	ldrb	w4, [x8, #128]
	smulh	x9, x9, x24
	ldrb	w5, [x8, #194]
	smulh	x10, x10, x24
	ldrb	w6, [x8, #193]
	asr	x11, x9, #7
	add	x7, x11, x9, lsr #63
	asr	x9, x10, #7
	add	x8, x9, x10, lsr #63
	str	x8, [sp]
	bl	_dev_err
	add	w8, w22, #1
	ldrsw	x1, [x19, #264]
	sxtw	x2, w8
	mov	x0, x20
	bl	find_next_bit
	ldr	w8, [x19, #264]
	mov	x22, x0
	cmp	w8, w22
	b.gt	.LBB40_2
.LBB40_3:
	ldr	w8, [x19, #7080]
	cbnz	w8, .LBB40_5
.LBB40_4:
	ldp	x20, x19, [sp, #64]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #48]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp, #16]             // 16-byte Folded Reload
	add	sp, sp, #80
	retab
.LBB40_5:
	mov	x22, xzr
	mov	x23, xzr
	adrp	x20, .L.str.109
	add	x20, x20, :lo12:.L.str.109
	adrp	x21, .L__func__.dfa_dump_lrbp_status
	add	x21, x21, :lo12:.L__func__.dfa_dump_lrbp_status
	b	.LBB40_7
.LBB40_6:                               //   in Loop: Header=BB40_7 Depth=1
	add	x23, x23, #1
	add	x22, x22, #80
	cmp	x23, w8, uxtw
	b.hs	.LBB40_4
.LBB40_7:                               // =>This Inner Loop Header: Depth=1
	ldr	x9, [x19, #7072]
	add	x9, x9, x22
	ldp	w6, w5, [x9, #72]
	ldr	w4, [x9, #60]
	cmp	w5, w6
	ccmp	w4, w5, #0, eq
	b.eq	.LBB40_6
// %bb.8:                               //   in Loop: Header=BB40_7 Depth=1
	ldr	w2, [x9, #36]
	mov	x0, x20
	ldr	w3, [x9, #64]
	mov	x1, x21
	bl	printk
	ldr	w8, [x19, #7080]
	b	.LBB40_6
.Lfunc_end40:
	.size	dfa_dump_lrbp_status, .Lfunc_end40-dfa_dump_lrbp_status
                                        // -- End function
	.globl	is_dfa_host                     // -- Begin function is_dfa_host
	.p2align	2
	.type	is_dfa_host,@function
is_dfa_host:                            // @is_dfa_host
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	str	x19, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	cbz	x0, .LBB41_5
// %bb.1:
	ldr	x8, [x0, #152]
	cbz	x8, .LBB41_4
// %bb.2:
	mov	x19, x0
	ldr	x0, [x8, #8]
	cbz	x0, .LBB41_5
// %bb.3:
	adrp	x1, .L.str.57
	add	x1, x1, :lo12:.L.str.57
	mov	w2, #6
	bl	strncmp
	cbz	w0, .LBB41_6
.LBB41_4:
	mov	w0, wzr
.LBB41_5:
	ldr	x19, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.LBB41_6:
	mov	w8, #9360
	ldrb	w8, [x19, x8]
	cmp	w8, #0
	cset	w0, ne
	b	.LBB41_5
.Lfunc_end41:
	.size	is_dfa_host, .Lfunc_end41-is_dfa_host
                                        // -- End function
	.globl	is_dfa_enabled_backdata         // -- Begin function is_dfa_enabled_backdata
	.p2align	2
	.type	is_dfa_enabled_backdata,@function
is_dfa_enabled_backdata:                // @is_dfa_enabled_backdata
// %bb.0:
	ldr	x8, [x0, #296]
	ldr	x8, [x8, #48]
	add	x8, x8, #1220
	//APP
.Ltmp561:
	ldr	w8, [x8]
.Ltmp562:
	.section	.altinstructions,"a",@progbits
.Ltmp563:
	.word	.Ltmp561-.Ltmp563
.Ltmp565:
	.word	.Ltmp564-.Ltmp565
	.hword	1
	.byte	.Ltmp562-.Ltmp561
	.byte	.Ltmp566-.Ltmp564
	.text

	.text	1
.Ltmp564:
	ldar	w8, [x8]
.Ltmp566:
.Ltmp567:
.org (.Ltmp567-(.Ltmp566-.Ltmp564))+(.Ltmp562-.Ltmp561), 0
.Ltmp568:
.org (.Ltmp568-(.Ltmp562-.Ltmp561))+(.Ltmp566-.Ltmp564), 0
	.text


	//NO_APP
	//APP
	dmb	oshld
	//NO_APP
	mov	w8, w8
	tst	x8, #0x18
	//APP
	eor	x8, x8, x8
.Ltmp569:
	cbnz	x8, .Ltmp569
	//NO_APP
	cset	w0, ne
	ret
.Lfunc_end42:
	.size	is_dfa_enabled_backdata, .Lfunc_end42-is_dfa_enabled_backdata
                                        // -- End function
	.globl	dfa_mcq_params_init             // -- Begin function dfa_mcq_params_init
	.p2align	2
	.type	dfa_mcq_params_init,@function
dfa_mcq_params_init:                    // @dfa_mcq_params_init
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	ldr	x9, [x0, #7048]
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	mov	w8, #7040
	mov	x29, sp
	add	x8, x0, x8
	add	x9, x9, #256
	//APP
.Ltmp570:
	ldr	w9, [x9]
.Ltmp571:
	.section	.altinstructions,"a",@progbits
.Ltmp572:
	.word	.Ltmp570-.Ltmp572
.Ltmp574:
	.word	.Ltmp573-.Ltmp574
	.hword	1
	.byte	.Ltmp571-.Ltmp570
	.byte	.Ltmp575-.Ltmp573
	.text

	.text	1
.Ltmp573:
	ldar	w9, [x9]
.Ltmp575:
.Ltmp576:
.org (.Ltmp576-(.Ltmp575-.Ltmp573))+(.Ltmp571-.Ltmp570), 0
.Ltmp577:
.org (.Ltmp577-(.Ltmp571-.Ltmp570))+(.Ltmp575-.Ltmp573), 0
	.text


	//NO_APP
	mov	w10, w9
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x10, x10, x10
.Ltmp578:
	cbnz	x10, .Ltmp578
	//NO_APP
	cbnz	w9, .LBB43_3
// %bb.1:
	strb	wzr, [x8]
.LBB43_2:
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.LBB43_3:
	mov	w9, #1
	str	x0, [x0, #7032]
	mov	x19, x0
	adrp	x1, .L.str.58
	add	x1, x1, :lo12:.L.str.58
	adrp	x2, dfa_mcq_params_init.__key
	add	x2, x2, :lo12:dfa_mcq_params_init.__key
	strb	w9, [x8]
	str	wzr, [x0, #7120]
	ldr	x9, [x0, #7048]
	add	x9, x9, #256
	//APP
.Ltmp579:
	ldr	w9, [x9]
.Ltmp580:
	.section	.altinstructions,"a",@progbits
.Ltmp581:
	.word	.Ltmp579-.Ltmp581
.Ltmp583:
	.word	.Ltmp582-.Ltmp583
	.hword	1
	.byte	.Ltmp580-.Ltmp579
	.byte	.Ltmp584-.Ltmp582
	.text

	.text	1
.Ltmp582:
	ldar	w9, [x9]
.Ltmp584:
.Ltmp585:
.org (.Ltmp585-(.Ltmp584-.Ltmp582))+(.Ltmp580-.Ltmp579), 0
.Ltmp586:
.org (.Ltmp586-(.Ltmp580-.Ltmp579))+(.Ltmp584-.Ltmp582), 0
	.text


	//NO_APP
	mov	w10, w9
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x10, x10, x10
.Ltmp587:
	cbnz	x10, .Ltmp587
	//NO_APP
	strb	w9, [x8, #88]
	ldr	x10, [x0, #7048]
	add	x10, x10, #304
	//APP
.Ltmp588:
	ldr	w8, [x10]
.Ltmp589:
	.section	.altinstructions,"a",@progbits
.Ltmp590:
	.word	.Ltmp588-.Ltmp590
.Ltmp592:
	.word	.Ltmp591-.Ltmp592
	.hword	1
	.byte	.Ltmp589-.Ltmp588
	.byte	.Ltmp593-.Ltmp591
	.text

	.text	1
.Ltmp591:
	ldar	w8, [x10]
.Ltmp593:
.Ltmp594:
.org (.Ltmp594-(.Ltmp593-.Ltmp591))+(.Ltmp589-.Ltmp588), 0
.Ltmp595:
.org (.Ltmp595-(.Ltmp589-.Ltmp588))+(.Ltmp593-.Ltmp591), 0
	.text


	//NO_APP
	mov	w9, w8
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x9, x9, x9
.Ltmp596:
	cbnz	x9, .Ltmp596
	//NO_APP
	str	w8, [x0, #7132]
	mov	w9, #7176
	add	x20, x0, x9
	mov	x0, x20
	bl	__kthread_init_worker
	adrp	x0, :got:kthread_worker_fn
	mov	w8, #799
	adrp	x3, .L.str.59
	add	x3, x3, :lo12:.L.str.59
	mov	x1, x20
	mov	w2, #-1
	ldr	x0, [x0, :got_lo12:kthread_worker_fn]
	pacia	x0, x8
	bl	kthread_create_on_node
	mov	x20, x0
	cmn	x0, #1, lsl #12                 // =4096
	b.ls	.LBB43_10
.LBB43_4:
	mov	w8, #7232
	adrp	x9, :got:dfa_error_handler
	add	x8, x19, x8
	str	x20, [x19, #7168]
	mov	w10, #44845
	adrp	x1, .L.str.61
	add	x1, x1, :lo12:.L.str.61
	ldr	x9, [x9, :got_lo12:dfa_error_handler]
	str	xzr, [x19, #7256]
	adrp	x2, dfa_mcq_params_init.__key.60
	add	x2, x2, :lo12:dfa_mcq_params_init.__key.60
	str	xzr, [x19, #7264]
	str	x8, [x19, #7232]
	pacia	x9, x10
	str	x8, [x19, #7240]
	mov	w8, #7280
	add	x0, x19, x8
	str	x9, [x19, #7248]
	str	wzr, [x19, #7272]
	str	wzr, [x19, #7276]
	str	wzr, [x19, #7412]
	bl	__mutex_init
	mov	x8, #68719476704
	adrp	x9, :got:dfa_proc_reset_req_work_fn
	adrp	x1, :got:delayed_work_timer_fn
	mov	w10, #7328
	mov	w11, #23997
	mov	w12, #48793
	ldr	x9, [x9, :got_lo12:dfa_proc_reset_req_work_fn]
	str	x8, [x19, #7320]
	ldr	x1, [x1, :got_lo12:delayed_work_timer_fn]
	mov	w8, #7352
	add	x10, x19, x10
	add	x0, x19, x8
	mov	w2, #2097152
	mov	x3, xzr
	mov	x4, xzr
	pacia	x9, x11
	pacia	x1, x12
	str	x10, [x19, #7328]
	str	x10, [x19, #7336]
	str	x9, [x19, #7344]
	bl	init_timer_key
	adrp	x0, .L.str.62
	add	x0, x0, :lo12:.L.str.62
	mov	w1, #2
	mov	w2, wzr
	bl	alloc_workqueue
	str	x0, [x19, #7312]
	str	wzr, [x19, #7408]
	cbz	x0, .LBB43_12
// %bb.5:
	adrp	x8, dfa_mcq_params_init.registered
	str	wzr, [x19, #7416]
	ldrb	w9, [x8, :lo12:dfa_mcq_params_init.registered]
	tbnz	w9, #0, .LBB43_7
// %bb.6:
	mov	w9, #1
	strb	w9, [x8, :lo12:dfa_mcq_params_init.registered]
.LBB43_7:
	mov	x2, #1811
	mov	w0, #818151424
	mov	w1, #17408
	movk	x2, #104, lsl #48
	mov	w3, wzr
	str	xzr, [x19, #7160]
	bl	__ioremap
	str	x0, [x19, #7144]
	cbz	x0, .LBB43_11
.LBB43_8:
	mov	w0, #57344
	mov	w1, #4096
	mov	x2, #1811
	movk	w0, #12262, lsl #16
	movk	w1, #1, lsl #16
	movk	x2, #104, lsl #48
	mov	w3, wzr
	bl	__ioremap
	str	x0, [x19, #7152]
	cbnz	x0, .LBB43_2
// %bb.9:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.65
	add	x1, x1, :lo12:.L.str.65
	bl	_dev_err
	b	.LBB43_2
.LBB43_10:
	mov	x0, x20
	bl	wake_up_process
	b	.LBB43_4
.LBB43_11:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.64
	add	x1, x1, :lo12:.L.str.64
	bl	_dev_err
	b	.LBB43_8
.LBB43_12:
	adrp	x0, .L.str.63
	add	x0, x0, :lo12:.L.str.63
	bl	panic
.Lfunc_end43:
	.size	dfa_mcq_params_init, .Lfunc_end43-dfa_mcq_params_init
                                        // -- End function
	.globl	dfa_cpu_clk_vote                // -- Begin function dfa_cpu_clk_vote
	.p2align	2
	.type	dfa_cpu_clk_vote,@function
dfa_cpu_clk_vote:                       // @dfa_cpu_clk_vote
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	ldr	x20, [x0, #296]
	mov	x19, x0
	mov	x29, sp
	ldr	x0, [x20, #208]
	tbz	w1, #0, .LBB44_4
// %bb.1:
	bl	__clk_is_enabled
	tbnz	w0, #0, .LBB44_3
// %bb.2:
	ldr	x0, [x20, #208]
	bl	clk_enable
	cbnz	w0, .LBB44_8
.LBB44_3:
	//APP
	dmb	oshst
	//NO_APP
	mov	w9, #8388608
	ldr	x8, [x20, #32]
	add	x8, x8, #2384
	//APP
	str	w9, [x8]
	//NO_APP
	ldr	x0, [x20, #208]
	bl	clk_disable
	b	.LBB44_5
.LBB44_4:
	bl	clk_enable
	cbnz	w0, .LBB44_6
.LBB44_5:
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.LBB44_6:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.67
	add	x1, x1, :lo12:.L.str.67
.LBB44_7:
	adrp	x2, .L__func__.dfa_cpu_clk_vote
	add	x2, x2, :lo12:.L__func__.dfa_cpu_clk_vote
	bl	_dev_err
	b	.LBB44_5
.LBB44_8:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.66
	add	x1, x1, :lo12:.L.str.66
	b	.LBB44_7
.Lfunc_end44:
	.size	dfa_cpu_clk_vote, .Lfunc_end44-dfa_cpu_clk_vote
                                        // -- End function
	.globl	dfa_sram_deep_sleep_vote        // -- Begin function dfa_sram_deep_sleep_vote
	.p2align	2
	.type	dfa_sram_deep_sleep_vote,@function
dfa_sram_deep_sleep_vote:               // @dfa_sram_deep_sleep_vote
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-48]!           // 16-byte Folded Spill
	str	x21, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	stp	x20, x19, [sp, #32]             // 16-byte Folded Spill
	tbz	w1, #0, .LBB45_7
// %bb.1:
	mov	x19, x0
	ldr	x21, [x0, #296]
	mov	w20, #99
.LBB45_2:                               // =>This Inner Loop Header: Depth=1
	ldr	x8, [x21, #32]
	add	x8, x8, #1028
	//APP
.Ltmp597:
	ldr	w8, [x8]
.Ltmp598:
	.section	.altinstructions,"a",@progbits
.Ltmp599:
	.word	.Ltmp597-.Ltmp599
.Ltmp601:
	.word	.Ltmp600-.Ltmp601
	.hword	1
	.byte	.Ltmp598-.Ltmp597
	.byte	.Ltmp602-.Ltmp600
	.text

	.text	1
.Ltmp600:
	ldar	w8, [x8]
.Ltmp602:
.Ltmp603:
.org (.Ltmp603-(.Ltmp602-.Ltmp600))+(.Ltmp598-.Ltmp597), 0
.Ltmp604:
.org (.Ltmp604-(.Ltmp598-.Ltmp597))+(.Ltmp602-.Ltmp600), 0
	.text


	//NO_APP
	//APP
	dmb	oshld
	//NO_APP
	mov	w8, w8
	//APP
	eor	x9, x8, x8
.Ltmp605:
	cbnz	x9, .Ltmp605
	//NO_APP
	tbz	w8, #19, .LBB45_4
// %bb.3:                               //   in Loop: Header=BB45_2 Depth=1
	mov	w0, #4295
	bl	__const_udelay
	sub	w20, w20, #1
	cmn	w20, #1
	b.ne	.LBB45_2
	b	.LBB45_8
.LBB45_4:
	cmp	w20, #0
	b.le	.LBB45_8
// %bb.5:
	ldr	x8, [x19, #7048]
	mov	w0, wzr
	add	x8, x8, #40
	//APP
.Ltmp606:
	ldr	w8, [x8]
.Ltmp607:
	.section	.altinstructions,"a",@progbits
.Ltmp608:
	.word	.Ltmp606-.Ltmp608
.Ltmp610:
	.word	.Ltmp609-.Ltmp610
	.hword	1
	.byte	.Ltmp607-.Ltmp606
	.byte	.Ltmp611-.Ltmp609
	.text

	.text	1
.Ltmp609:
	ldar	w8, [x8]
.Ltmp611:
.Ltmp612:
.org (.Ltmp612-(.Ltmp611-.Ltmp609))+(.Ltmp607-.Ltmp606), 0
.Ltmp613:
.org (.Ltmp613-(.Ltmp607-.Ltmp606))+(.Ltmp611-.Ltmp609), 0
	.text


	//NO_APP
	//APP
	dmb	oshld
	//NO_APP
	mov	w9, w8
	orr	w8, w8, #0x2
	//APP
	eor	x9, x9, x9
.Ltmp614:
	cbnz	x9, .Ltmp614
	//NO_APP
	//APP
	dmb	oshst
	//NO_APP
	ldr	x9, [x19, #7048]
	add	x9, x9, #40
	//APP
	str	w8, [x9]
	//NO_APP
.LBB45_6:
	ldp	x20, x19, [sp, #32]             // 16-byte Folded Reload
	ldr	x21, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #48             // 16-byte Folded Reload
	retab
.LBB45_7:
	ldr	x8, [x0, #7048]
	add	x8, x8, #40
	//APP
.Ltmp615:
	ldr	w8, [x8]
.Ltmp616:
	.section	.altinstructions,"a",@progbits
.Ltmp617:
	.word	.Ltmp615-.Ltmp617
.Ltmp619:
	.word	.Ltmp618-.Ltmp619
	.hword	1
	.byte	.Ltmp616-.Ltmp615
	.byte	.Ltmp620-.Ltmp618
	.text

	.text	1
.Ltmp618:
	ldar	w8, [x8]
.Ltmp620:
.Ltmp621:
.org (.Ltmp621-(.Ltmp620-.Ltmp618))+(.Ltmp616-.Ltmp615), 0
.Ltmp622:
.org (.Ltmp622-(.Ltmp616-.Ltmp615))+(.Ltmp620-.Ltmp618), 0
	.text


	//NO_APP
	//APP
	dmb	oshld
	//NO_APP
	mov	w9, w8
	and	w8, w8, #0xfffffffd
	//APP
	eor	x9, x9, x9
.Ltmp623:
	cbnz	x9, .Ltmp623
	//NO_APP
	//APP
	dmb	oshst
	//NO_APP
	ldr	x9, [x0, #7048]
	mov	w0, #42950
	add	x9, x9, #40
	//APP
	str	w8, [x9]
	//NO_APP
	bl	__const_udelay
	mov	w0, wzr
	b	.LBB45_6
.LBB45_8:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.68
	add	x1, x1, :lo12:.L.str.68
	adrp	x2, .L__func__.dfa_sram_deep_sleep_vote
	add	x2, x2, :lo12:.L__func__.dfa_sram_deep_sleep_vote
	bl	_dev_err
	mov	w0, #-110
	b	.LBB45_6
.Lfunc_end45:
	.size	dfa_sram_deep_sleep_vote, .Lfunc_end45-dfa_sram_deep_sleep_vote
                                        // -- End function
	.globl	dfa_lowpower_vote_status_sync   // -- Begin function dfa_lowpower_vote_status_sync
	.p2align	2
	.type	dfa_lowpower_vote_status_sync,@function
dfa_lowpower_vote_status_sync:          // @dfa_lowpower_vote_status_sync
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	x29, sp
	tbz	w1, #0, .LBB46_2
// %bb.1:
	bl	ufs_auto_h8_entry_status_sync
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	retab
.LBB46_2:
	bl	ufs_disable_auto_h8_status_sync
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	retab
.Lfunc_end46:
	.size	dfa_lowpower_vote_status_sync, .Lfunc_end46-dfa_lowpower_vote_status_sync
                                        // -- End function
	.globl	dfa_direct_flush                // -- Begin function dfa_direct_flush
	.p2align	2
	.type	dfa_direct_flush,@function
dfa_direct_flush:                       // @dfa_direct_flush
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-96]!           // 16-byte Folded Spill
	stp	x28, x27, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	stp	x26, x25, [sp, #32]             // 16-byte Folded Spill
	stp	x24, x23, [sp, #48]             // 16-byte Folded Spill
	stp	x22, x21, [sp, #64]             // 16-byte Folded Spill
	stp	x20, x19, [sp, #80]             // 16-byte Folded Spill
	sub	sp, sp, #416
	str	xzr, [sp, #16]
	ldr	w8, [x1, #7276]
	cbnz	w8, .LBB47_23
// %bb.1:
	mov	x20, x1
	mov	x19, x0
	add	x1, sp, #16
	mov	x0, x20
	mov	x21, x2
	bl	ufshcd_trylock_hostlock
	cbz	w0, .LBB47_24
// %bb.2:
	mov	x0, x19
	bl	scsi_device_get
	cbnz	w0, .LBB47_25
// %bb.3:
	ldr	w8, [x19, #2136]
	cmp	w8, #7
	b.hi	.LBB47_5
// %bb.4:
	mov	w9, #1
	lsl	w8, w9, w8
	mov	w9, #208
	tst	w8, w9
	b.ne	.LBB47_21
.LBB47_5:
	ldr	w3, [x20, #1240]
	cmp	w3, #2
	b.ne	.LBB47_42
// %bb.6:
	mov	w22, wzr
.LBB47_7:
	adrp	x8, :got:liblinux_preempt_offset
	adrp	x12, :got:liblinux_preempt_key
	//APP
	mrs	x11, TPIDR_EL0

	//NO_APP
	mov	w9, wzr
	ldr	x8, [x8, :got_lo12:liblinux_preempt_offset]
	ldr	x10, [x20, #88]
	ldr	w8, [x8]
	ldr	x10, [x10, #56]
	ldr	x12, [x12, :got_lo12:liblinux_preempt_key]
	sub	x23, x11, x8
	ldr	x8, [sp, #16]
	//APP
	stlrb	w9, [x10]
	//NO_APP
	ldr	w24, [x12]
	ldr	x9, [x23]
	ldr	x25, [x9, x24, lsl #3]
	ldrb	w9, [x25, #24]
	cbnz	w9, .LBB47_10
// %bb.8:
	ldr	w9, [x25, #12]
	cbz	w9, .LBB47_63
// %bb.9:
	cmp	x8, #1
	b.ne	.LBB47_15
.LBB47_10:
	//APP
	//NO_APP
	ldr	x8, [x23]
	ldr	x25, [x8, x24, lsl #3]
	ldr	w8, [x25, #8]
	sub	w8, w8, #1
	str	w8, [x25, #8]
	ldr	w8, [x25, #8]
	cbnz	w8, .LBB47_12
// %bb.11:
	ldrb	w8, [x25, #24]
	cbz	w8, .LBB47_19
.LBB47_12:
	ldr	w8, [x25, #8]
	tbnz	w8, #31, .LBB47_68
// %bb.13:
	cbz	w22, .LBB47_26
.LBB47_14:
	mov	w0, w22
	add	sp, sp, #416
	ldp	x20, x19, [sp, #80]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #64]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #48]             // 16-byte Folded Reload
	ldp	x26, x25, [sp, #32]             // 16-byte Folded Reload
	ldp	x28, x27, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #96             // 16-byte Folded Reload
	retab
.LBB47_15:
	str	xzr, [x25, #16]
	//APP
	//NO_APP
	ldr	x8, [x23]
	ldr	x8, [x8, x24, lsl #3]
	ldr	w9, [x8, #8]
	sub	w9, w9, #1
	str	w9, [x8, #8]
	ldr	w9, [x8, #8]
	cbnz	w9, .LBB47_17
// %bb.16:
	ldrb	w9, [x8, #24]
	cbz	w9, .LBB47_45
.LBB47_17:
	ldr	w9, [x8, #8]
	tbnz	w9, #31, .LBB47_64
// %bb.18:
	str	wzr, [x25, #12]
	b	.LBB47_10
.LBB47_19:
	ldr	x26, [x25]
	//APP
	mrs	x8, TPIDRRO_EL0
	lsr	x8, x8, #56

	//NO_APP
	adrp	x9, :got:__preempt_disabled
	and	x8, x8, #0xffffffff
	lsl	x8, x8, #2
	mov	w11, #1
	ldr	x9, [x9, :got_lo12:__preempt_disabled]
	ldr	w10, [x9, x8]
	sub	w10, w10, #1
	str	w10, [x9, x8]
	str	w11, [x26, #4]
	ldr	w8, [x26, #8]
	cbz	w8, .LBB47_12
// %bb.20:
	bl	kernel_thread_preempt_enable
	str	wzr, [x26, #8]
	b	.LBB47_12
.LBB47_21:
	ldr	x0, [x20, #96]
	adrp	x1, .L.str.113
	add	x1, x1, :lo12:.L.str.113
	adrp	x2, .L__func__.dfa_direct_flush_get_device_and_check
	add	x2, x2, :lo12:.L__func__.dfa_direct_flush_get_device_and_check
	mov	w3, wzr
	bl	_dev_err
	mov	w22, #-19
.LBB47_22:
	mov	x0, x19
	bl	scsi_device_put
	b	.LBB47_7
.LBB47_23:
	ldr	x0, [x1, #96]
	adrp	x1, .L.str.110
	add	x1, x1, :lo12:.L.str.110
	bl	_dev_err
	mov	w22, #4181
	b	.LBB47_14
.LBB47_24:
	ldr	x0, [x20, #96]
	adrp	x1, .L.str.111
	add	x1, x1, :lo12:.L.str.111
	adrp	x2, .L__func__.dfa_direct_flush_get_device_and_check
	add	x2, x2, :lo12:.L__func__.dfa_direct_flush_get_device_and_check
	bl	_dev_err
	mov	w22, #-5
	b	.LBB47_14
.LBB47_25:
	mov	w3, w0
	ldr	x0, [x20, #96]
	adrp	x1, .L.str.112
	add	x1, x1, :lo12:.L.str.112
	adrp	x2, .L__func__.dfa_direct_flush_get_device_and_check
	add	x2, x2, :lo12:.L__func__.dfa_direct_flush_get_device_and_check
	bl	_dev_err
	mov	w22, #-19
	b	.LBB47_7
.LBB47_26:
	add	x0, sp, #16
	mov	w1, wzr
	mov	w2, #392
	bl	memset
	mov	w8, #53
	add	x0, sp, #16
	mov	w1, #392
	mov	w2, wzr
	mov	w3, #392
	str	xzr, [sp]
	strh	wzr, [sp, #8]
	strb	w8, [sp]
	bl	memset_s
	add	x0, sp, #16
	mov	x2, sp
	mov	x1, x19
	mov	x3, x21
	mov	w4, #3
	mov	x5, xzr
	mov	w6, wzr
	mov	w7, wzr
	bl	ufshcd_compose_scsi_cmd
	mov	w8, #1
	mov	w21, #1000
	mov	w22, #20492
	str	w8, [x20, #7276]
	b	.LBB47_28
.LBB47_27:                              //   in Loop: Header=BB47_28 Depth=1
	mov	w0, #42950
	sub	w21, w21, #1
	bl	__const_udelay
	cbz	w21, .LBB47_31
.LBB47_28:                              // =>This Inner Loop Header: Depth=1
	ldr	x8, [x20]
	add	x8, x8, #5, lsl #12             // =20480
	//APP
.Ltmp624:
	ldr	w8, [x8]
.Ltmp625:
	.section	.altinstructions,"a",@progbits
.Ltmp626:
	.word	.Ltmp624-.Ltmp626
.Ltmp628:
	.word	.Ltmp627-.Ltmp628
	.hword	1
	.byte	.Ltmp625-.Ltmp624
	.byte	.Ltmp629-.Ltmp627
	.text

	.text	1
.Ltmp627:
	ldar	w8, [x8]
.Ltmp629:
.Ltmp630:
.org (.Ltmp630-(.Ltmp629-.Ltmp627))+(.Ltmp625-.Ltmp624), 0
.Ltmp631:
.org (.Ltmp631-(.Ltmp625-.Ltmp624))+(.Ltmp629-.Ltmp627), 0
	.text


	//NO_APP
	mov	w9, w8
	//APP
	dmb	oshld
	//NO_APP
	cmn	w8, #1
	//APP
	eor	x9, x9, x9
.Ltmp632:
	cbnz	x9, .Ltmp632
	//NO_APP
	b.ne	.LBB47_27
// %bb.29:                              //   in Loop: Header=BB47_28 Depth=1
	ldr	x8, [x20]
	add	x8, x8, x22
	//APP
.Ltmp633:
	ldr	w8, [x8]
.Ltmp634:
	.section	.altinstructions,"a",@progbits
.Ltmp635:
	.word	.Ltmp633-.Ltmp635
.Ltmp637:
	.word	.Ltmp636-.Ltmp637
	.hword	1
	.byte	.Ltmp634-.Ltmp633
	.byte	.Ltmp638-.Ltmp636
	.text

	.text	1
.Ltmp636:
	ldar	w8, [x8]
.Ltmp638:
.Ltmp639:
.org (.Ltmp639-(.Ltmp638-.Ltmp636))+(.Ltmp634-.Ltmp633), 0
.Ltmp640:
.org (.Ltmp640-(.Ltmp634-.Ltmp633))+(.Ltmp638-.Ltmp636), 0
	.text


	//NO_APP
	mov	w9, w8
	//APP
	dmb	oshld
	//NO_APP
	tst	w8, #0xff
	//APP
	eor	x9, x9, x9
.Ltmp641:
	cbnz	x9, .Ltmp641
	//NO_APP
	b.ne	.LBB47_27
// %bb.30:
	cmp	w21, #0
	b.gt	.LBB47_32
.LBB47_31:
	ldr	x8, [x20]
	mov	w9, #20492
	ldr	x0, [x20, #96]
	adrp	x1, .L.str.116
	add	x1, x1, :lo12:.L.str.116
	add	x8, x8, #5, lsl #12             // =20480
	//APP
.Ltmp642:
	ldr	w2, [x8]
.Ltmp643:
	.section	.altinstructions,"a",@progbits
.Ltmp644:
	.word	.Ltmp642-.Ltmp644
.Ltmp646:
	.word	.Ltmp645-.Ltmp646
	.hword	1
	.byte	.Ltmp643-.Ltmp642
	.byte	.Ltmp647-.Ltmp645
	.text

	.text	1
.Ltmp645:
	ldar	w2, [x8]
.Ltmp647:
.Ltmp648:
.org (.Ltmp648-(.Ltmp647-.Ltmp645))+(.Ltmp643-.Ltmp642), 0
.Ltmp649:
.org (.Ltmp649-(.Ltmp643-.Ltmp642))+(.Ltmp647-.Ltmp645), 0
	.text


	//NO_APP
	mov	w8, w2
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp650:
	cbnz	x8, .Ltmp650
	//NO_APP
	ldr	x8, [x20]
	add	x8, x8, x9
	//APP
.Ltmp651:
	ldr	w3, [x8]
.Ltmp652:
	.section	.altinstructions,"a",@progbits
.Ltmp653:
	.word	.Ltmp651-.Ltmp653
.Ltmp655:
	.word	.Ltmp654-.Ltmp655
	.hword	1
	.byte	.Ltmp652-.Ltmp651
	.byte	.Ltmp656-.Ltmp654
	.text

	.text	1
.Ltmp654:
	ldar	w3, [x8]
.Ltmp656:
.Ltmp657:
.org (.Ltmp657-(.Ltmp656-.Ltmp654))+(.Ltmp652-.Ltmp651), 0
.Ltmp658:
.org (.Ltmp658-(.Ltmp652-.Ltmp651))+(.Ltmp656-.Ltmp654), 0
	.text


	//NO_APP
	mov	w8, w3
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp659:
	cbnz	x8, .Ltmp659
	//NO_APP
	bl	_dev_err
	adrp	x21, .L.str.117
	add	x21, x21, :lo12:.L.str.117
	ldr	x0, [x20, #96]
	mov	x1, x21
	ldr	x2, [x20, #7088]
	bl	_dev_err
	ldr	x0, [x20, #96]
	mov	x1, x21
	ldr	x2, [x20, #7096]
	bl	_dev_err
	ldr	x0, [x20, #96]
	mov	x1, x21
	ldr	x2, [x20, #7104]
	bl	_dev_err
	ldr	x0, [x20, #96]
	mov	x1, x21
	ldr	x2, [x20, #7112]
	bl	_dev_err
.LBB47_32:
	ldr	x8, [x20, #7056]
	mov	w9, #4912
	add	x8, x8, x9
	//APP
.Ltmp660:
	ldr	w8, [x8]
.Ltmp661:
	.section	.altinstructions,"a",@progbits
.Ltmp662:
	.word	.Ltmp660-.Ltmp662
.Ltmp664:
	.word	.Ltmp663-.Ltmp664
	.hword	1
	.byte	.Ltmp661-.Ltmp660
	.byte	.Ltmp665-.Ltmp663
	.text

	.text	1
.Ltmp663:
	ldar	w8, [x8]
.Ltmp665:
.Ltmp666:
.org (.Ltmp666-(.Ltmp665-.Ltmp663))+(.Ltmp661-.Ltmp660), 0
.Ltmp667:
.org (.Ltmp667-(.Ltmp661-.Ltmp660))+(.Ltmp665-.Ltmp663), 0
	.text


	//NO_APP
	mov	w9, w8
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x9, x9, x9
.Ltmp668:
	cbnz	x9, .Ltmp668
	//NO_APP
	cbz	w8, .LBB47_34
// %bb.33:
	ldr	x0, [x20, #96]
	adrp	x1, .L.str.118
	add	x1, x1, :lo12:.L.str.118
	bl	_dev_err
	//APP
	dmb	oshst
	//NO_APP
	mov	w9, #4912
	ldr	x8, [x20, #7056]
	add	x8, x8, x9
	mov	w9, #1
	//APP
	str	w9, [x8]
	//NO_APP
.LBB47_34:
	ldr	x22, [x20, #224]
	add	x8, sp, #16
	mov	w9, #96
	mov	w10, #14
	mov	x0, x20
	mov	w1, #14
	str	x8, [x22, #3096]
	str	w9, [x22, #3112]
	mov	w9, #49408
	ldr	x8, [sp, #296]
	str	wzr, [x22, #3116]
	str	w10, [x22, #3128]
	strb	wzr, [x22, #3201]
	str	x8, [x22, #3104]
	ldr	x8, [sp, #72]
	ldr	x8, [x8, #120]
	str	wzr, [x22, #3124]
	and	x10, x8, #0xff00
	cmp	x10, x9
	mov	w10, #1
	cset	w9, eq
	strb	w10, [x22, #3133]
	bfi	w8, w9, #7, #1
	strb	w8, [x22, #3132]
	bl	dfa_lrbp_configure
	cbnz	w0, .LBB47_43
// %bb.35:
	add	x1, x22, #3024
	mov	x0, x20
	bl	ufshcd_compose_upiu
	cbnz	w0, .LBB47_43
// %bb.36:
	//APP
	dmb	oshst
	//NO_APP
	mov	x0, x20
	ldr	x9, [x20, #7056]
	mov	w10, #4916
	mov	w8, wzr
	add	x9, x9, x10
	//APP
	str	w8, [x9]
	//NO_APP
	bl	ufs_disable_auto_h8_status_sync
	mov	x0, x20
	mov	w1, #14
	bl	dfa_send_command
	//APP
	dsb	st
	//NO_APP
	mov	w21, #31073
	movk	w21, #65534, lsl #16
	ldr	x25, [x20, #7072]
	mov	w26, #12
	mov	w27, #4192
.LBB47_37:                              // =>This Inner Loop Header: Depth=1
	ldrsw	x8, [x25, #36]
	ldr	x9, [x20, #7056]
	nop
	madd	x8, x8, x26, x9
	add	x8, x8, x27
	//APP
.Ltmp669:
	ldr	w28, [x8]
.Ltmp670:
	.section	.altinstructions,"a",@progbits
.Ltmp671:
	.word	.Ltmp669-.Ltmp671
.Ltmp673:
	.word	.Ltmp672-.Ltmp673
	.hword	1
	.byte	.Ltmp670-.Ltmp669
	.byte	.Ltmp674-.Ltmp672
	.text

	.text	1
.Ltmp672:
	ldar	w28, [x8]
.Ltmp674:
.Ltmp675:
.org (.Ltmp675-(.Ltmp674-.Ltmp672))+(.Ltmp670-.Ltmp669), 0
.Ltmp676:
.org (.Ltmp676-(.Ltmp670-.Ltmp669))+(.Ltmp674-.Ltmp672), 0
	.text


	//NO_APP
	mov	w8, w28
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp677:
	cbnz	x8, .Ltmp677
	//NO_APP
	tbnz	w28, #0, .LBB47_47
// %bb.38:                              //   in Loop: Header=BB47_37 Depth=1
	mov	w0, #42950
	bl	__const_udelay
	adds	w21, w21, #1
	b.lo	.LBB47_37
// %bb.39:
	ldr	x0, [x20, #96]
	adrp	x1, .L.str.119
	add	x1, x1, :lo12:.L.str.119
	bl	_dev_err
	ldp	w6, w5, [x25, #72]
	ldr	w4, [x25, #60]
	cmp	w5, w6
	b.ne	.LBB47_41
// %bb.40:
	cmp	w4, w5
	b.eq	.LBB47_59
.LBB47_41:
	ldr	w2, [x25, #36]
	adrp	x0, .L.str.109
	add	x0, x0, :lo12:.L.str.109
	ldr	w3, [x25, #64]
	adrp	x1, .L__func__.wait_for_command_completion
	add	x1, x1, :lo12:.L__func__.wait_for_command_completion
	bl	printk
	b	.LBB47_59
.LBB47_42:
	ldr	x0, [x20, #96]
	adrp	x1, .L.str.114
	add	x1, x1, :lo12:.L.str.114
	adrp	x2, .L__func__.dfa_direct_flush_get_device_and_check
	add	x2, x2, :lo12:.L__func__.dfa_direct_flush_get_device_and_check
	bl	_dev_err
	mov	w22, #4181
	b	.LBB47_22
.LBB47_43:
	mov	x0, x20
	bl	dfa_pack_fail_rollback
.LBB47_44:
	mov	x0, x20
	str	wzr, [x20, #7276]
	bl	ufs_cmd_compl_status_sync
	ldr	x0, [x20, #96]
	adrp	x1, .L.str.115
	add	x1, x1, :lo12:.L.str.115
	ldr	x3, [x19, #120]
	adrp	x2, .L__func__.dfa_send_scsi_sync_cache_on_specified_disk
	add	x2, x2, :lo12:.L__func__.dfa_send_scsi_sync_cache_on_specified_disk
	mov	w4, wzr
	bl	_dev_err
	mov	x0, x19
	bl	scsi_device_put
	mov	w22, wzr
	b	.LBB47_14
.LBB47_45:
	ldr	x26, [x8]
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
	str	w12, [x26, #4]
	ldr	w9, [x26, #8]
	cbz	w9, .LBB47_17
// %bb.46:
	mov	x27, x8
	bl	kernel_thread_preempt_enable
	mov	x8, x27
	str	wzr, [x26, #8]
	b	.LBB47_17
.LBB47_47:
	add	x21, x25, #68
	mov	x0, x21
	bl	__raw_spin_lock_irqsave
	ldrsw	x9, [x25, #36]
	//APP
	dmb	oshst
	//NO_APP
	ldr	x10, [x20, #7056]
	mov	w11, #12
	mov	w8, wzr
	madd	x9, x9, x11, x10
	mov	w10, #4192
	add	x9, x9, x10
	//APP
	str	w28, [x9]
	//NO_APP
	ldr	x9, [x25, #48]
	ldr	w10, [x25, #36]
	add	x9, x9, x10, lsl #3
	add	x9, x9, #3556
	//APP
.Ltmp678:
	ldr	w9, [x9]
.Ltmp679:
	.section	.altinstructions,"a",@progbits
.Ltmp680:
	.word	.Ltmp678-.Ltmp680
.Ltmp682:
	.word	.Ltmp681-.Ltmp682
	.hword	1
	.byte	.Ltmp679-.Ltmp678
	.byte	.Ltmp683-.Ltmp681
	.text

	.text	1
.Ltmp681:
	ldar	w9, [x9]
.Ltmp683:
.Ltmp684:
.org (.Ltmp684-(.Ltmp683-.Ltmp681))+(.Ltmp679-.Ltmp678), 0
.Ltmp685:
.org (.Ltmp685-(.Ltmp679-.Ltmp678))+(.Ltmp683-.Ltmp681), 0
	.text


	//NO_APP
	mov	w10, w9
	//APP
	dmb	oshld
	//NO_APP
	lsr	w9, w9, #5
	//APP
	eor	x10, x10, x10
.Ltmp686:
	cbnz	x10, .Ltmp686
	//NO_APP
	ldr	w10, [x25, #76]
	ldr	w11, [x25, #32]
	add	w10, w10, #1
	udiv	w12, w10, w11
	msub	w10, w12, w11, w10
	stp	w9, w10, [x25, #72]
	//APP
	dmb	oshst
	//NO_APP
	ldr	x9, [x25, #48]
	ldr	w10, [x25, #36]
	ldr	w11, [x25, #76]
	add	x9, x9, x10, lsl #3
	lsl	w10, w11, #5
	add	x9, x9, #3552
	//APP
	str	w10, [x9]
	//NO_APP
	//APP
	stlrb	w8, [x21]
	//NO_APP
	ldr	x8, [x23]
	ldr	x21, [x8, x24, lsl #3]
	ldrb	w8, [x21, #24]
	cbnz	w8, .LBB47_55
// %bb.48:
	ldr	w8, [x21, #12]
	cbz	w8, .LBB47_63
// %bb.49:
	cmp	x0, #1
	b.eq	.LBB47_55
// %bb.50:
	str	xzr, [x21, #16]
	//APP
	//NO_APP
	ldr	x8, [x23]
	ldr	x25, [x8, x24, lsl #3]
	ldr	w8, [x25, #8]
	sub	w8, w8, #1
	str	w8, [x25, #8]
	ldr	w8, [x25, #8]
	cbnz	w8, .LBB47_53
// %bb.51:
	ldrb	w8, [x25, #24]
	cbnz	w8, .LBB47_53
// %bb.52:
	ldr	x26, [x25]
	//APP
	mrs	x8, TPIDRRO_EL0
	lsr	x8, x8, #56

	//NO_APP
	adrp	x9, :got:__preempt_disabled
	and	x8, x8, #0xffffffff
	lsl	x8, x8, #2
	mov	w11, #1
	ldr	x9, [x9, :got_lo12:__preempt_disabled]
	ldr	w10, [x9, x8]
	sub	w10, w10, #1
	str	w10, [x9, x8]
	str	w11, [x26, #4]
	ldr	w8, [x26, #8]
	cbnz	w8, .LBB47_67
.LBB47_53:
	ldr	w8, [x25, #8]
	tbnz	w8, #31, .LBB47_68
.LBB47_54:
	str	wzr, [x21, #12]
.LBB47_55:
	//APP
	//NO_APP
	ldr	x8, [x23]
	ldr	x21, [x8, x24, lsl #3]
	ldr	w8, [x21, #8]
	sub	w8, w8, #1
	str	w8, [x21, #8]
	ldr	w8, [x21, #8]
	cbnz	w8, .LBB47_58
// %bb.56:
	ldrb	w8, [x21, #24]
	cbnz	w8, .LBB47_58
// %bb.57:
	ldr	x23, [x21]
	//APP
	mrs	x8, TPIDRRO_EL0
	lsr	x8, x8, #56

	//NO_APP
	adrp	x9, :got:__preempt_disabled
	and	x8, x8, #0xffffffff
	lsl	x8, x8, #2
	mov	w11, #1
	ldr	x9, [x9, :got_lo12:__preempt_disabled]
	ldr	w10, [x9, x8]
	sub	w10, w10, #1
	str	w10, [x9, x8]
	str	w11, [x23, #4]
	ldr	w8, [x23, #8]
	cbnz	w8, .LBB47_65
.LBB47_58:
	ldr	w8, [x21, #8]
	tbnz	w8, #31, .LBB47_66
.LBB47_59:
	ldr	x8, [x20, #7088]
	tbnz	w8, #14, .LBB47_62
.LBB47_60:
	ldr	x0, [x20, #96]
	adrp	x1, .L.str.12
	add	x1, x1, :lo12:.L.str.12
	mov	w2, #14
	bl	_dev_err
.LBB47_61:
	mov	w8, #7120
	mov	w9, #1
	add	x8, x20, x8
	//APP
	// atomic_sub
	prfm	pstl1strm, [x8]
.Ltmp687:
	ldxr	w10, [x8]
	sub	w10, w10, w9
	stxr	w11, w10, [x8]
	cbnz	w11, .Ltmp687

	//NO_APP
	str	xzr, [x22, #3096]
	b	.LBB47_44
.LBB47_62:
	mov	w8, #7088
	mov	w9, #16384
	add	x8, x20, x8
	//APP
	// atomic64_fetch_andnot
	prfm	pstl1strm, [x8]
.Ltmp688:
	ldxr	x10, [x8]
	bic	x11, x10, x9
	stlxr	w12, x11, [x8]
	cbnz	w12, .Ltmp688
	dmb	ish
	//NO_APP
	tbz	w10, #14, .LBB47_60
	b	.LBB47_61
.LBB47_63:
	adrp	x0, .L.str.9
	add	x0, x0, :lo12:.L.str.9
	adrp	x1, .L.str.10
	add	x1, x1, :lo12:.L.str.10
	adrp	x3, .L__func__.arch_local_irq_restore
	add	x3, x3, :lo12:.L__func__.arch_local_irq_restore
	mov	w2, #80
	b	.LBB47_70
.LBB47_64:
	str	wzr, [x8, #8]
	b	.LBB47_69
.LBB47_65:
	bl	kernel_thread_preempt_enable
	str	wzr, [x23, #8]
	ldr	w8, [x21, #8]
	tbz	w8, #31, .LBB47_59
.LBB47_66:
	str	wzr, [x21, #8]
	b	.LBB47_69
.LBB47_67:
	bl	kernel_thread_preempt_enable
	str	wzr, [x26, #8]
	ldr	w8, [x25, #8]
	tbz	w8, #31, .LBB47_54
.LBB47_68:
	str	wzr, [x25, #8]
.LBB47_69:
	adrp	x0, .L.str.9
	add	x0, x0, :lo12:.L.str.9
	adrp	x1, .L.str.10
	add	x1, x1, :lo12:.L.str.10
	adrp	x3, .L__func__.__preempt_count_sub
	add	x3, x3, :lo12:.L__func__.__preempt_count_sub
	mov	w2, #154
.LBB47_70:
	bl	printk
	adrp	x0, .L.str.11
	add	x0, x0, :lo12:.L.str.11
	bl	panic
.Lfunc_end47:
	.size	dfa_direct_flush, .Lfunc_end47-dfa_direct_flush
                                        // -- End function
	.globl	dfa_auto_h8_switch              // -- Begin function dfa_auto_h8_switch
	.p2align	2
	.type	dfa_auto_h8_switch,@function
dfa_auto_h8_switch:                     // @dfa_auto_h8_switch
// %bb.0:
	pacib	x30, sp
	sub	sp, sp, #32
	mov	w8, #1
	strb	w0, [sp, #9]
	add	x0, sp, #8
	stp	x29, x30, [sp, #16]             // 16-byte Folded Spill
	add	x29, sp, #16
	stur	wzr, [sp, #10]
	strb	w8, [sp, #8]
	bl	dfa_lp_ctrl
	ldp	x29, x30, [sp, #16]             // 16-byte Folded Reload
	add	sp, sp, #32
	retab
.Lfunc_end48:
	.size	dfa_auto_h8_switch, .Lfunc_end48-dfa_auto_h8_switch
                                        // -- End function
	.globl	dfa_lp_ctrl                     // -- Begin function dfa_lp_ctrl
	.p2align	2
	.type	dfa_lp_ctrl,@function
dfa_lp_ctrl:                            // @dfa_lp_ctrl
// %bb.0:
	pacib	x30, sp
	sub	sp, sp, #80
	adrp	x9, dfa_sdev
	stp	x29, x30, [sp, #64]             // 16-byte Folded Spill
	add	x29, sp, #64
	mov	x8, x0
	ldr	x0, [x9, :lo12:dfa_sdev]
	stur	xzr, [x29, #-8]
	stur	xzr, [x29, #-24]
	cbz	x0, .LBB49_3
// %bb.1:
	ldrh	w9, [x8, #2]
	mov	w10, #315
	ldrh	w11, [x8]
	movk	w10, #2070, lsl #16
	ldrb	w8, [x8, #4]
	mov	x3, xzr
	rev	w9, w9
	mov	w4, wzr
	lsr	w9, w9, #16
	mov	x5, xzr
	sturb	w8, [x29, #-8]
	mov	w8, #32768
	sub	x1, x29, #16
	sub	x6, x29, #24
	sturh	w9, [x29, #-10]
	mov	w9, #1
	mov	w2, #3
	mov	w7, #3000
	stur	w10, [x29, #-16]
	sturh	w11, [x29, #-12]
	str	xzr, [sp, #24]
	str	w8, [sp, #16]
	str	x9, [sp, #8]
	str	wzr, [sp]
	bl	__scsi_execute
	cbnz	w0, .LBB49_4
.LBB49_2:
	ldp	x29, x30, [sp, #64]             // 16-byte Folded Reload
	add	sp, sp, #80
	retab
.LBB49_3:
	adrp	x8, dfa_hba
	adrp	x1, .L.str.70
	add	x1, x1, :lo12:.L.str.70
	adrp	x2, .L__func__.dfa_lp_ctrl
	add	x2, x2, :lo12:.L__func__.dfa_lp_ctrl
	ldr	x8, [x8, :lo12:dfa_hba]
	ldr	x0, [x8, #96]
	bl	_dev_err
	b	.LBB49_2
.LBB49_4:
	adrp	x8, dfa_hba
	mov	w3, w0
	adrp	x1, .L.str.71
	add	x1, x1, :lo12:.L.str.71
	adrp	x2, .L__func__.dfa_lp_ctrl
	add	x2, x2, :lo12:.L__func__.dfa_lp_ctrl
	ldr	x8, [x8, :lo12:dfa_hba]
	ldr	x0, [x8, #96]
	bl	_dev_err
	b	.LBB49_2
.Lfunc_end49:
	.size	dfa_lp_ctrl, .Lfunc_end49-dfa_lp_ctrl
                                        // -- End function
	.globl	dfa_pltfrm_freeze               // -- Begin function dfa_pltfrm_freeze
	.p2align	2
	.type	dfa_pltfrm_freeze,@function
dfa_pltfrm_freeze:                      // @dfa_pltfrm_freeze
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	str	x19, [sp, #16]                  // 8-byte Folded Spill
	mov	x19, x0
	ldr	x0, [x0, #88]
	mov	x29, sp
	bl	scsi_block_requests
	mov	x0, x19
	mov	w1, #1
	bl	dfa_mcq_transfer_req_compl_all
	mov	x0, x19
	bl	dfa_freeze_ssu_power_down
	ldr	x19, [sp, #16]                  // 8-byte Folded Reload
	mov	w0, wzr
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.Lfunc_end50:
	.size	dfa_pltfrm_freeze, .Lfunc_end50-dfa_pltfrm_freeze
                                        // -- End function
	.globl	dfa_pltfrm_thaw                 // -- Begin function dfa_pltfrm_thaw
	.p2align	2
	.type	dfa_pltfrm_thaw,@function
dfa_pltfrm_thaw:                        // @dfa_pltfrm_thaw
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	str	x19, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	mov	x19, x0
	bl	dfa_thaw_ssu_power_active
	ldr	x0, [x19, #88]
	bl	scsi_unblock_requests
	ldr	x19, [sp, #16]                  // 8-byte Folded Reload
	mov	w0, wzr
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.Lfunc_end51:
	.size	dfa_pltfrm_thaw, .Lfunc_end51-dfa_pltfrm_thaw
                                        // -- End function
	.globl	dfa_pltfrm_restore              // -- Begin function dfa_pltfrm_restore
	.p2align	2
	.type	dfa_pltfrm_restore,@function
dfa_pltfrm_restore:                     // @dfa_pltfrm_restore
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	mov	x8, #4294967297
	str	x19, [sp, #16]                  // 8-byte Folded Spill
	mov	x29, sp
	mov	x19, x0
	str	x8, [x0, #208]
	bl	dfa_force_reset_sync
	str	xzr, [x19, #208]
	ldr	x19, [sp, #16]                  // 8-byte Folded Reload
	mov	w0, wzr
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.Lfunc_end52:
	.size	dfa_pltfrm_restore, .Lfunc_end52-dfa_pltfrm_restore
                                        // -- End function
	.globl	dfa_resume_post_handle          // -- Begin function dfa_resume_post_handle
	.p2align	2
	.type	dfa_resume_post_handle,@function
dfa_resume_post_handle:                 // @dfa_resume_post_handle
// %bb.0:
	ret
.Lfunc_end53:
	.size	dfa_resume_post_handle, .Lfunc_end53-dfa_resume_post_handle
                                        // -- End function
	.p2align	2                               // -- Begin function dfa_mcq_transfer_req_check
	.type	dfa_mcq_transfer_req_check,@function
dfa_mcq_transfer_req_check:             // @dfa_mcq_transfer_req_check
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	x8, #-6984
	mov	w1, wzr
	add	x0, x0, x8
	mov	x29, sp
	bl	dfa_mcq_transfer_req_compl_all
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	retab
.Lfunc_end54:
	.size	dfa_mcq_transfer_req_check, .Lfunc_end54-dfa_mcq_transfer_req_check
                                        // -- End function
	.p2align	2                               // -- Begin function dfa_acore_irq_handler
	.type	dfa_acore_irq_handler,@function
dfa_acore_irq_handler:                  // @dfa_acore_irq_handler
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	ldr	x8, [x1, #296]
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	ldr	x8, [x8, #32]
	add	x8, x8, #12
	//APP
.Ltmp689:
	ldr	w8, [x8]
.Ltmp690:
	.section	.altinstructions,"a",@progbits
.Ltmp691:
	.word	.Ltmp689-.Ltmp691
.Ltmp693:
	.word	.Ltmp692-.Ltmp693
	.hword	1
	.byte	.Ltmp690-.Ltmp689
	.byte	.Ltmp694-.Ltmp692
	.text

	.text	1
.Ltmp692:
	ldar	w8, [x8]
.Ltmp694:
.Ltmp695:
.org (.Ltmp695-(.Ltmp694-.Ltmp692))+(.Ltmp690-.Ltmp689), 0
.Ltmp696:
.org (.Ltmp696-(.Ltmp690-.Ltmp689))+(.Ltmp694-.Ltmp692), 0
	.text


	//NO_APP
	//APP
	dmb	oshld
	//NO_APP
	mov	w8, w8
	//APP
	eor	x9, x8, x8
.Ltmp697:
	cbnz	x9, .Ltmp697
	//NO_APP
	tbnz	w8, #22, .LBB55_2
.LBB55_1:
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	mov	w0, #1
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.LBB55_2:
	//APP
	dmb	oshst
	//NO_APP
	mov	w9, #1
	ldr	x8, [x1, #7048]
	mov	x19, x1
	add	x8, x8, #12
	//APP
	str	w9, [x8]
	//NO_APP
	ldr	x8, [x1, #7048]
	add	x8, x8, #636
	//APP
.Ltmp698:
	ldr	w20, [x8]
.Ltmp699:
	.section	.altinstructions,"a",@progbits
.Ltmp700:
	.word	.Ltmp698-.Ltmp700
.Ltmp702:
	.word	.Ltmp701-.Ltmp702
	.hword	1
	.byte	.Ltmp699-.Ltmp698
	.byte	.Ltmp703-.Ltmp701
	.text

	.text	1
.Ltmp701:
	ldar	w20, [x8]
.Ltmp703:
.Ltmp704:
.org (.Ltmp704-(.Ltmp703-.Ltmp701))+(.Ltmp699-.Ltmp698), 0
.Ltmp705:
.org (.Ltmp705-(.Ltmp699-.Ltmp698))+(.Ltmp703-.Ltmp701), 0
	.text


	//NO_APP
	mov	w8, w20
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x8, x8, x8
.Ltmp706:
	cbnz	x8, .Ltmp706
	//NO_APP
	tbnz	w20, #24, .LBB55_9
// %bb.3:
	and	w8, w20, #0xffffff
	cmp	w8, #7
	b.eq	.LBB55_8
// %bb.4:
	cmp	w8, #3
	b.ne	.LBB55_9
// %bb.5:
	ldr	w8, [x19, #7120]
	cbnz	w8, .LBB55_9
// %bb.6:
	ldr	w8, [x19, #7272]
	cbnz	w8, .LBB55_9
// %bb.7:
	mov	x0, x19
	bl	ufs_auto_h8_entry_status_sync
	b	.LBB55_9
.LBB55_8:
	mov	x0, x19
	bl	dfa_dsm_handler
.LBB55_9:
	tbnz	w20, #26, .LBB55_14
// %bb.10:
	tbz	w20, #25, .LBB55_1
// %bb.11:
	mov	x0, x19
	bl	dfa_dump_uic_error
	mov	w9, #7408
	mov	x8, xzr
	add	x9, x19, x9
	mov	w20, #1
	//APP
	prfm	pstl1strm, [x9]
.Ltmp707:
	ldxr	w2, [x9]
	eor	w10, w2, w8
	cbnz	w10, .Ltmp708
	stlxr	w10, w20, [x9]
	cbnz	w10, .Ltmp707
	dmb	ish
.Ltmp708:
	//NO_APP
	ldr	x0, [x19, #96]
	cbnz	w2, .LBB55_18
// %bb.12:
	adrp	x1, .L.str.96
	add	x1, x1, :lo12:.L.str.96
	bl	_dev_err
	str	w20, [x19, #7276]
	mov	w8, #7320
	ldr	x1, [x19, #7312]
	add	x2, x19, x8
	mov	w0, #12
	mov	w3, #200
	bl	queue_delayed_work_on
	tbnz	w0, #0, .LBB55_1
// %bb.13:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.97
	add	x1, x1, :lo12:.L.str.97
	bl	_dev_err
	b	.LBB55_1
.LBB55_14:
	mov	x0, x19
	bl	dfa_dump_uic_error
	mov	w8, #7408
	mov	w9, #2
	add	x8, x19, x8
	//APP
	prfm	pstl1strm, [x8]
.Ltmp709:
	ldxr	w2, [x8]
	eor	w10, w2, #0x1
	cbnz	w10, .Ltmp710
	stlxr	w10, w9, [x8]
	cbnz	w10, .Ltmp709
	dmb	ish
.Ltmp710:
	//NO_APP
	cmp	w2, #2
	b.eq	.LBB55_19
// %bb.15:
	cmp	w2, #1
	b.ne	.LBB55_21
// %bb.16:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.92
	add	x1, x1, :lo12:.L.str.92
	bl	_dev_err
	mov	w8, #7320
	add	x0, x19, x8
	bl	cancel_delayed_work
	mov	w8, #7176
	mov	w9, #7232
	add	x0, x19, x8
	add	x1, x19, x9
	bl	kthread_queue_work
	tbz	w0, #0, .LBB55_23
.LBB55_17:
	str	wzr, [x19, #7408]
	b	.LBB55_1
.LBB55_18:
	adrp	x1, .L.str.98
	add	x1, x1, :lo12:.L.str.98
	b	.LBB55_20
.LBB55_19:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.94
	add	x1, x1, :lo12:.L.str.94
.LBB55_20:
	bl	_dev_err
	b	.LBB55_1
.LBB55_21:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.95
	add	x1, x1, :lo12:.L.str.95
	bl	_dev_err
	mov	w8, #7176
	mov	w9, #7232
	add	x0, x19, x8
	add	x1, x19, x9
	bl	kthread_queue_work
	tbnz	w0, #0, .LBB55_1
// %bb.22:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.93
	add	x1, x1, :lo12:.L.str.93
	adrp	x2, .L__func__.dfa_proc_immediately_reset
	add	x2, x2, :lo12:.L__func__.dfa_proc_immediately_reset
	bl	_dev_err
	b	.LBB55_1
.LBB55_23:
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.93
	add	x1, x1, :lo12:.L.str.93
	adrp	x2, .L__func__.dfa_proc_immediately_reset
	add	x2, x2, :lo12:.L__func__.dfa_proc_immediately_reset
	bl	_dev_err
	b	.LBB55_17
.Lfunc_end55:
	.size	dfa_acore_irq_handler, .Lfunc_end55-dfa_acore_irq_handler
                                        // -- End function
	.p2align	2                               // -- Begin function dfa_mcq_write_msi_msg
	.type	dfa_mcq_write_msi_msg,@function
dfa_mcq_write_msi_msg:                  // @dfa_mcq_write_msi_msg
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	ldr	x8, [x0, #24]
	mov	x29, sp
	cbz	x8, .LBB56_3
// %bb.1:
	ldr	x8, [x8, #120]
	cbz	x8, .LBB56_4
// %bb.2:
	//APP
	dmb	oshst
	//NO_APP
	ldr	x9, [x8, #7056]
	ldr	w10, [x1]
	add	x9, x9, #16
	//APP
	str	w10, [x9]
	//NO_APP
	//APP
	dmb	oshst
	//NO_APP
	ldr	x8, [x8, #7056]
	ldr	w9, [x1, #4]
	add	x8, x8, #20
	//APP
	str	w9, [x8]
	//NO_APP
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	retab
.LBB56_3:
	adrp	x0, .L.str.99
	add	x0, x0, :lo12:.L.str.99
	b	.LBB56_5
.LBB56_4:
	adrp	x0, .L.str.100
	add	x0, x0, :lo12:.L.str.100
.LBB56_5:
	adrp	x1, .L__func__.dfa_mcq_write_msi_msg
	add	x1, x1, :lo12:.L__func__.dfa_mcq_write_msi_msg
	bl	printk
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	retab
.Lfunc_end56:
	.size	dfa_mcq_write_msi_msg, .Lfunc_end56-dfa_mcq_write_msi_msg
                                        // -- End function
	.p2align	2                               // -- Begin function dfa_mcq_esi_handler
	.type	dfa_mcq_esi_handler,@function
dfa_mcq_esi_handler:                    // @dfa_mcq_esi_handler
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	ldr	x8, [x1, #24]
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	ldrh	w4, [x1, #80]
	str	x23, [sp, #16]                  // 8-byte Folded Spill
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	mov	x29, sp
	ldr	x19, [x8, #120]
	sub	w3, w4, #160
	cmp	w3, #60
	b.ne	.LBB57_13
// %bb.1:
	ldr	w8, [x19, #7120]
	cbnz	w8, .LBB57_3
.LBB57_2:
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	mov	w0, #1
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldr	x23, [sp, #16]                  // 8-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	retab
.LBB57_3:
	adrp	x8, :got:liblinux_preempt_offset
	adrp	x10, :got:liblinux_preempt_key
	//APP
	mrs	x9, TPIDR_EL0

	//NO_APP
	mov	w11, #80
	ldr	x8, [x8, :got_lo12:liblinux_preempt_offset]
	ldr	x10, [x10, :got_lo12:liblinux_preempt_key]
	ldr	w8, [x8]
	ldr	w22, [x10]
	sub	w10, w4, #220
	sub	x23, x9, x8
	ldr	x9, [x19, #7072]
	ldr	x8, [x23]
	nop
	umaddl	x21, w10, w11, x9
	ldr	x8, [x8, x22, lsl #3]
	add	x20, x21, #68
	ldr	w9, [x8, #8]
	cbnz	w9, .LBB57_5
// %bb.4:
	ldrb	w9, [x8, #24]
	cbz	w9, .LBB57_14
.LBB57_5:
	ldr	w10, [x8, #8]
	mov	x9, xzr
	mov	w11, #1
	add	w10, w10, #1
	str	w10, [x8, #8]
	//APP
	//NO_APP
	//APP
	prfm	pstl1strm, [x20]
.Ltmp711:
	ldaxr	w1, [x20]
	eor	w8, w1, w9
	cbnz	w8, .Ltmp712
	stxr	w8, w11, [x20]
	cbnz	w8, .Ltmp711

.Ltmp712:
	//NO_APP
	cbnz	w1, .LBB57_20
.LBB57_6:
	ldr	x8, [x19, #7056]
	mov	w9, #4912
	add	x8, x8, x9
	//APP
.Ltmp713:
	ldr	w8, [x8]
.Ltmp714:
	.section	.altinstructions,"a",@progbits
.Ltmp715:
	.word	.Ltmp713-.Ltmp715
.Ltmp717:
	.word	.Ltmp716-.Ltmp717
	.hword	1
	.byte	.Ltmp714-.Ltmp713
	.byte	.Ltmp718-.Ltmp716
	.text

	.text	1
.Ltmp716:
	ldar	w8, [x8]
.Ltmp718:
.Ltmp719:
.org (.Ltmp719-(.Ltmp718-.Ltmp716))+(.Ltmp714-.Ltmp713), 0
.Ltmp720:
.org (.Ltmp720-(.Ltmp714-.Ltmp713))+(.Ltmp718-.Ltmp716), 0
	.text


	//NO_APP
	mov	w9, w8
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x9, x9, x9
.Ltmp721:
	cbnz	x9, .Ltmp721
	//NO_APP
	cbnz	w8, .LBB57_11
.LBB57_7:
	mov	w8, wzr
	//APP
	stlrb	w8, [x20]
	//NO_APP
	//APP
	//NO_APP
	ldr	x8, [x23]
	ldr	x19, [x8, x22, lsl #3]
	ldr	w8, [x19, #8]
	sub	w8, w8, #1
	str	w8, [x19, #8]
	ldr	w8, [x19, #8]
	cbnz	w8, .LBB57_9
// %bb.8:
	ldrb	w8, [x19, #24]
	cbz	w8, .LBB57_18
.LBB57_9:
	ldr	w8, [x19, #8]
	tbz	w8, #31, .LBB57_2
// %bb.10:
	adrp	x0, .L.str.9
	add	x0, x0, :lo12:.L.str.9
	adrp	x1, .L.str.10
	add	x1, x1, :lo12:.L.str.10
	adrp	x3, .L__func__.__preempt_count_sub
	add	x3, x3, :lo12:.L__func__.__preempt_count_sub
	mov	w2, #154
	str	wzr, [x19, #8]
	bl	printk
	adrp	x0, .L.str.11
	add	x0, x0, :lo12:.L.str.11
	bl	panic
.LBB57_11:
	//APP
	dmb	oshst
	//NO_APP
	mov	w10, #4912
	ldr	x9, [x19, #7056]
	add	x9, x9, x10
	//APP
	str	w8, [x9]
	//NO_APP
	tbz	w8, #0, .LBB57_7
// %bb.12:
	mov	x0, x19
	mov	x1, x21
	bl	dfa_mcq_transfer_req_compl
	b	.LBB57_7
.LBB57_13:
	mov	w2, w0
	ldr	x0, [x19, #96]
	adrp	x1, .L.str.101
	add	x1, x1, :lo12:.L.str.101
	bl	_dev_err
	b	.LBB57_2
.LBB57_14:
	ldr	x11, [x8]
	mov	w9, #2
	str	w9, [x11, #4]
	adrp	x9, :got:__preempt_disabled
	//APP
	//NO_APP
	//APP
	mrs	x12, TPIDRRO_EL0
	lsr	x12, x12, #56

	//NO_APP
	ldr	x9, [x9, :got_lo12:__preempt_disabled]
	ldr	w10, [x9, w12, uxtw #2]
	cmp	w10, #0
	b.gt	.LBB57_21
// %bb.15:
	ldr	w11, [x11, #4]
	cmp	w11, #3
	b.eq	.LBB57_21
// %bb.16:
	and	x11, x12, #0xffffffff
.LBB57_17:
	add	w10, w10, #1
	str	w10, [x9, x11, lsl #2]
	b	.LBB57_5
.LBB57_18:
	ldr	x20, [x19]
	//APP
	mrs	x8, TPIDRRO_EL0
	lsr	x8, x8, #56

	//NO_APP
	adrp	x9, :got:__preempt_disabled
	and	x8, x8, #0xffffffff
	lsl	x8, x8, #2
	mov	w11, #1
	ldr	x9, [x9, :got_lo12:__preempt_disabled]
	ldr	w10, [x9, x8]
	sub	w10, w10, #1
	str	w10, [x9, x8]
	str	w11, [x20, #4]
	ldr	w8, [x20, #8]
	cbz	w8, .LBB57_9
// %bb.19:
	bl	kernel_thread_preempt_enable
	str	wzr, [x20, #8]
	b	.LBB57_9
.LBB57_20:
	mov	x0, x20
	bl	queued_spin_lock_slowpath
	b	.LBB57_6
.LBB57_21:
	str	x8, [x29, #24]                  // 8-byte Folded Spill
	bl	kernel_thread_preempt_disable
	adrp	x9, :got:__preempt_disabled
	ldr	x9, [x9, :got_lo12:__preempt_disabled]
	ldr	x8, [x29, #24]                  // 8-byte Folded Reload
	//APP
	mrs	x11, TPIDRRO_EL0
	lsr	x11, x11, #56

	//NO_APP
	ldr	w10, [x9, w11, uxtw #2]
	and	x11, x11, #0xffffffff
	b	.LBB57_17
.Lfunc_end57:
	.size	dfa_mcq_esi_handler, .Lfunc_end57-dfa_mcq_esi_handler
                                        // -- End function
	.p2align	2                               // -- Begin function dfa_dump_uic_error
	.type	dfa_dump_uic_error,@function
dfa_dump_uic_error:                     // @dfa_dump_uic_error
// %bb.0:
	pacib	x30, sp
	sub	sp, sp, #48
	ldr	x9, [x0, #7048]
	stp	x29, x30, [sp, #16]             // 16-byte Folded Spill
	str	x19, [sp, #32]                  // 8-byte Folded Spill
	mov	x8, x0
	adrp	x1, .L.str.91
	add	x1, x1, :lo12:.L.str.91
	add	x9, x9, #572
	//APP
.Ltmp722:
	ldr	w19, [x9]
.Ltmp723:
	.section	.altinstructions,"a",@progbits
.Ltmp724:
	.word	.Ltmp722-.Ltmp724
.Ltmp726:
	.word	.Ltmp725-.Ltmp726
	.hword	1
	.byte	.Ltmp723-.Ltmp722
	.byte	.Ltmp727-.Ltmp725
	.text

	.text	1
.Ltmp725:
	ldar	w19, [x9]
.Ltmp727:
.Ltmp728:
.org (.Ltmp728-(.Ltmp727-.Ltmp725))+(.Ltmp723-.Ltmp722), 0
.Ltmp729:
.org (.Ltmp729-(.Ltmp723-.Ltmp722))+(.Ltmp727-.Ltmp725), 0
	.text


	//NO_APP
	mov	w9, w19
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x9, x9, x9
.Ltmp730:
	cbnz	x9, .Ltmp730
	//NO_APP
	add	x29, sp, #16
	ldr	x9, [x0, #7048]
	ldr	x0, [x0, #96]
	add	x9, x9, #544
	//APP
.Ltmp731:
	ldr	w2, [x9]
.Ltmp732:
	.section	.altinstructions,"a",@progbits
.Ltmp733:
	.word	.Ltmp731-.Ltmp733
.Ltmp735:
	.word	.Ltmp734-.Ltmp735
	.hword	1
	.byte	.Ltmp732-.Ltmp731
	.byte	.Ltmp736-.Ltmp734
	.text

	.text	1
.Ltmp734:
	ldar	w2, [x9]
.Ltmp736:
.Ltmp737:
.org (.Ltmp737-(.Ltmp736-.Ltmp734))+(.Ltmp732-.Ltmp731), 0
.Ltmp738:
.org (.Ltmp738-(.Ltmp732-.Ltmp731))+(.Ltmp736-.Ltmp734), 0
	.text


	//NO_APP
	mov	w9, w2
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x9, x9, x9
.Ltmp739:
	cbnz	x9, .Ltmp739
	//NO_APP
	ldr	x9, [x8, #7048]
	add	x9, x9, #548
	//APP
.Ltmp740:
	ldr	w3, [x9]
.Ltmp741:
	.section	.altinstructions,"a",@progbits
.Ltmp742:
	.word	.Ltmp740-.Ltmp742
.Ltmp744:
	.word	.Ltmp743-.Ltmp744
	.hword	1
	.byte	.Ltmp741-.Ltmp740
	.byte	.Ltmp745-.Ltmp743
	.text

	.text	1
.Ltmp743:
	ldar	w3, [x9]
.Ltmp745:
.Ltmp746:
.org (.Ltmp746-(.Ltmp745-.Ltmp743))+(.Ltmp741-.Ltmp740), 0
.Ltmp747:
.org (.Ltmp747-(.Ltmp741-.Ltmp740))+(.Ltmp745-.Ltmp743), 0
	.text


	//NO_APP
	mov	w9, w3
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x9, x9, x9
.Ltmp748:
	cbnz	x9, .Ltmp748
	//NO_APP
	ldr	x9, [x8, #7048]
	add	x9, x9, #552
	//APP
.Ltmp749:
	ldr	w4, [x9]
.Ltmp750:
	.section	.altinstructions,"a",@progbits
.Ltmp751:
	.word	.Ltmp749-.Ltmp751
.Ltmp753:
	.word	.Ltmp752-.Ltmp753
	.hword	1
	.byte	.Ltmp750-.Ltmp749
	.byte	.Ltmp754-.Ltmp752
	.text

	.text	1
.Ltmp752:
	ldar	w4, [x9]
.Ltmp754:
.Ltmp755:
.org (.Ltmp755-(.Ltmp754-.Ltmp752))+(.Ltmp750-.Ltmp749), 0
.Ltmp756:
.org (.Ltmp756-(.Ltmp750-.Ltmp749))+(.Ltmp754-.Ltmp752), 0
	.text


	//NO_APP
	mov	w9, w4
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x9, x9, x9
.Ltmp757:
	cbnz	x9, .Ltmp757
	//NO_APP
	ldr	x9, [x8, #7048]
	add	x9, x9, #556
	//APP
.Ltmp758:
	ldr	w5, [x9]
.Ltmp759:
	.section	.altinstructions,"a",@progbits
.Ltmp760:
	.word	.Ltmp758-.Ltmp760
.Ltmp762:
	.word	.Ltmp761-.Ltmp762
	.hword	1
	.byte	.Ltmp759-.Ltmp758
	.byte	.Ltmp763-.Ltmp761
	.text

	.text	1
.Ltmp761:
	ldar	w5, [x9]
.Ltmp763:
.Ltmp764:
.org (.Ltmp764-(.Ltmp763-.Ltmp761))+(.Ltmp759-.Ltmp758), 0
.Ltmp765:
.org (.Ltmp765-(.Ltmp759-.Ltmp758))+(.Ltmp763-.Ltmp761), 0
	.text


	//NO_APP
	mov	w9, w5
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x9, x9, x9
.Ltmp766:
	cbnz	x9, .Ltmp766
	//NO_APP
	ldr	x9, [x8, #7048]
	add	x9, x9, #560
	//APP
.Ltmp767:
	ldr	w6, [x9]
.Ltmp768:
	.section	.altinstructions,"a",@progbits
.Ltmp769:
	.word	.Ltmp767-.Ltmp769
.Ltmp771:
	.word	.Ltmp770-.Ltmp771
	.hword	1
	.byte	.Ltmp768-.Ltmp767
	.byte	.Ltmp772-.Ltmp770
	.text

	.text	1
.Ltmp770:
	ldar	w6, [x9]
.Ltmp772:
.Ltmp773:
.org (.Ltmp773-(.Ltmp772-.Ltmp770))+(.Ltmp768-.Ltmp767), 0
.Ltmp774:
.org (.Ltmp774-(.Ltmp768-.Ltmp767))+(.Ltmp772-.Ltmp770), 0
	.text


	//NO_APP
	mov	w9, w6
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x9, x9, x9
.Ltmp775:
	cbnz	x9, .Ltmp775
	//NO_APP
	ldr	x9, [x8, #7048]
	add	x9, x9, #564
	//APP
.Ltmp776:
	ldr	w7, [x9]
.Ltmp777:
	.section	.altinstructions,"a",@progbits
.Ltmp778:
	.word	.Ltmp776-.Ltmp778
.Ltmp780:
	.word	.Ltmp779-.Ltmp780
	.hword	1
	.byte	.Ltmp777-.Ltmp776
	.byte	.Ltmp781-.Ltmp779
	.text

	.text	1
.Ltmp779:
	ldar	w7, [x9]
.Ltmp781:
.Ltmp782:
.org (.Ltmp782-(.Ltmp781-.Ltmp779))+(.Ltmp777-.Ltmp776), 0
.Ltmp783:
.org (.Ltmp783-(.Ltmp777-.Ltmp776))+(.Ltmp781-.Ltmp779), 0
	.text


	//NO_APP
	mov	w9, w7
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x9, x9, x9
.Ltmp784:
	cbnz	x9, .Ltmp784
	//NO_APP
	ldr	x8, [x8, #7048]
	add	x8, x8, #568
	//APP
.Ltmp785:
	ldr	w8, [x8]
.Ltmp786:
	.section	.altinstructions,"a",@progbits
.Ltmp787:
	.word	.Ltmp785-.Ltmp787
.Ltmp789:
	.word	.Ltmp788-.Ltmp789
	.hword	1
	.byte	.Ltmp786-.Ltmp785
	.byte	.Ltmp790-.Ltmp788
	.text

	.text	1
.Ltmp788:
	ldar	w8, [x8]
.Ltmp790:
.Ltmp791:
.org (.Ltmp791-(.Ltmp790-.Ltmp788))+(.Ltmp786-.Ltmp785), 0
.Ltmp792:
.org (.Ltmp792-(.Ltmp786-.Ltmp785))+(.Ltmp790-.Ltmp788), 0
	.text


	//NO_APP
	mov	w9, w8
	//APP
	dmb	oshld
	//NO_APP
	//APP
	eor	x9, x9, x9
.Ltmp793:
	cbnz	x9, .Ltmp793
	//NO_APP
	str	w19, [sp, #8]
	str	w8, [sp]
	bl	_dev_err
	mov	w8, #1
	movk	w8, #57005, lsl #16
	cmp	w19, w8
	b.eq	.LBB58_2
.LBB58_1:
	ldp	x29, x30, [sp, #16]             // 16-byte Folded Reload
	ldr	x19, [sp, #32]                  // 8-byte Folded Reload
	add	sp, sp, #48
	retab
.LBB58_2:
	mov	w0, #35
	mov	x1, xzr
	movk	w0, #32768, lsl #16
	mov	x2, xzr
	bl	rdr_syserr_process_for_ap
	b	.LBB58_1
.Lfunc_end58:
	.size	dfa_dump_uic_error, .Lfunc_end58-dfa_dump_uic_error
                                        // -- End function
	.type	dfa_sdev,@object                // @dfa_sdev
	.local	dfa_sdev
	.comm	dfa_sdev,8,8
	.type	dfa_hba,@object                 // @dfa_hba
	.local	dfa_hba
	.comm	dfa_hba,8,8
	.type	.L.str,@object                  // @.str
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str:
	.asciz	"dfa_sys_ctrl iomap error!\n"
	.size	.L.str, 27

	.type	.L.str.1,@object                // @.str.1
.L.str.1:
	.asciz	"que_proc iomap error!\n"
	.size	.L.str.1, 23

	.type	.L.str.6,@object                // @.str.6
.L.str.6:
	.asciz	"SLOWAUTO_MODE"
	.size	.L.str.6, 14

	.type	.L.str.7,@object                // @.str.7
.L.str.7:
	.asciz	"%s:[RX, TX]: gear=[%d, %d], lane[%d, %d], pwr[%s, %s], rate = %d\n"
	.size	.L.str.7, 66

	.type	.L__func__.dfa_link_startup,@object // @__func__.dfa_link_startup
.L__func__.dfa_link_startup:
	.asciz	"dfa_link_startup"
	.size	.L__func__.dfa_link_startup, 17

	.type	.L.str.8,@object                // @.str.8
.L.str.8:
	.asciz	"Controller uie init failed\n"
	.size	.L.str.8, 28

	.type	.L.str.9,@object                // @.str.9
.L.str.9:
	.asciz	"BUG: failure at %s:%d/%s()!\n"
	.size	.L.str.9, 29

	.type	.L.str.10,@object               // @.str.10
.L.str.10:
	.asciz	"ldk"
	.size	.L.str.10, 4

	.type	.L.str.11,@object               // @.str.11
.L.str.11:
	.asciz	"BUG!"
	.size	.L.str.11, 5

	.type	.L.str.12,@object               // @.str.12
.L.str.12:
	.asciz	"[DFA] clear tag:%d error\n"
	.size	.L.str.12, 26

	.type	.L.str.13,@object               // @.str.13
.L.str.13:
	.asciz	"\0013%s timeout, stop:%u id:%u\n"
	.size	.L.str.13, 29

	.type	.L__func__.dfa_mcq_stop_run_sq,@object // @__func__.dfa_mcq_stop_run_sq
.L__func__.dfa_mcq_stop_run_sq:
	.asciz	"dfa_mcq_stop_run_sq"
	.size	.L__func__.dfa_mcq_stop_run_sq, 20

	.type	.L.str.14,@object               // @.str.14
.L.str.14:
	.asciz	"[DFA] inflt_reqs:%d need requeue\n"
	.size	.L.str.14, 34

	.type	.L.str.15,@object               // @.str.15
.L.str.15:
	.asciz	"[DFA] tag:%d op:0x%x reused error\n"
	.size	.L.str.15, 35

	.type	.L.str.16,@object               // @.str.16
.L.str.16:
	.asciz	"UFS_PRDT_CONFIG: 0x%x\n"
	.size	.L.str.16, 23

	.type	.L.str.17,@object               // @.str.17
.L.str.17:
	.asciz	"dfa dhq->id %d\n"
	.size	.L.str.17, 16

	.type	.L.str.18,@object               // @.str.18
.L.str.18:
	.asciz	"THR950GFCV10"
	.size	.L.str.18, 13

	.type	.L.str.19,@object               // @.str.19
.L.str.19:
	.asciz	"[%s]READ FSR FAILED\n"
	.size	.L.str.19, 21

	.type	.L__func__.dfa_is_need_report_bit_error,@object // @__func__.dfa_is_need_report_bit_error
.L__func__.dfa_is_need_report_bit_error:
	.asciz	"dfa_is_need_report_bit_error"
	.size	.L__func__.dfa_is_need_report_bit_error, 29

	.type	.L.str.20,@object               // @.str.20
.L.str.20:
	.asciz	"is_need_report_bit_error: ufs_type is %s.\n"
	.size	.L.str.20, 43

	.type	.L.str.21,@object               // @.str.21
.L.str.21:
	.asciz	"950 cs"
	.size	.L.str.21, 7

	.type	.L.str.22,@object               // @.str.22
.L.str.22:
	.asciz	"not 950"
	.size	.L.str.22, 8

	.type	.L.str.23,@object               // @.str.23
.L.str.23:
	.asciz	"950 es"
	.size	.L.str.23, 7

	.type	.L.str.24,@object               // @.str.24
.L.str.24:
	.asciz	"%s: error_code = 0x%x, entry.\n"
	.size	.L.str.24, 31

	.type	.L__func__.dfa_dmd_handle,@object // @__func__.dfa_dmd_handle
.L__func__.dfa_dmd_handle:
	.asciz	"dfa_dmd_handle"
	.size	.L__func__.dfa_dmd_handle, 15

	.type	.L.str.25,@object               // @.str.25
.L.str.25:
	.asciz	"%s: error_code = 0x%x, end.\n"
	.size	.L.str.25, 29

	.type	.L.str.26,@object               // @.str.26
.L.str.26:
	.asciz	"%s error_code = 0x%x.\n"
	.size	.L.str.26, 23

	.type	.L__func__.dfa_dsm_handler,@object // @__func__.dfa_dsm_handler
.L__func__.dfa_dsm_handler:
	.asciz	"dfa_dsm_handler"
	.size	.L__func__.dfa_dsm_handler, 16

	.type	.L.str.27,@object               // @.str.27
.L.str.27:
	.asciz	"%s ufs_type is %s.\n"
	.size	.L.str.27, 20

	.type	.L.str.28,@object               // @.str.28
.L.str.28:
	.asciz	"not 950 ES"
	.size	.L.str.28, 11

	.type	.L.str.29,@object               // @.str.29
.L.str.29:
	.asciz	"950 ES"
	.size	.L.str.29, 7

	.type	.L.str.30,@object               // @.str.30
.L.str.30:
	.asciz	"MPHY_SYS_CLK_STAT: 0x%x\n"
	.size	.L.str.30, 25

	.type	.L.str.31,@object               // @.str.31
.L.str.31:
	.asciz	"%s ov_flag = %d counter = %d.\n"
	.size	.L.str.31, 31

	.type	.L.str.32,@object               // @.str.32
.L.str.32:
	.asciz	"[DFA] dfa_acore irq resource not available\n"
	.size	.L.str.32, 44

	.type	.L.str.33,@object               // @.str.33
.L.str.33:
	.asciz	"MCQ init failed %d\n"
	.size	.L.str.33, 20

	.type	.L.str.34,@object               // @.str.34
.L.str.34:
	.asciz	"MCQ ESI not available %d\n"
	.size	.L.str.34, 26

	.type	.L.str.35,@object               // @.str.35
.L.str.35:
	.asciz	"dfa DEV_ID 0x%x, ESILBA 0x%x, ESIUBA 0x%x, QUE_CR 0x%x CQIS 0x%x, CQIE 0x%x\n"
	.size	.L.str.35, 77

	.type	.L.str.36,@object               // @.str.36
.L.str.36:
	.asciz	"lrbp addr is NULL\n"
	.size	.L.str.36, 19

	.type	.L.str.37,@object               // @.str.37
.L.str.37:
	.asciz	"Command Descriptor Memory allocation failed\n"
	.size	.L.str.37, 45

	.type	.L.str.38,@object               // @.str.38
.L.str.38:
	.asciz	"LRB Memory allocation failed\n"
	.size	.L.str.38, 30

	.type	.L.str.39,@object               // @.str.39
.L.str.39:
	.asciz	"[DFA] dhq submit entries is full, tag = %u\n"
	.size	.L.str.39, 44

	.type	.L.str.40,@object               // @.str.40
.L.str.40:
	.asciz	"[DFA] op:%u tag:%d error\n"
	.size	.L.str.40, 26

	.type	.L.str.41,@object               // @.str.41
.L.str.41:
	.asciz	"[DFA] in pm progress\n"
	.size	.L.str.41, 22

	.type	.L.str.42,@object               // @.str.42
.L.str.42:
	.asciz	"%s, queue dhba->eh_worker fail\n"
	.size	.L.str.42, 32

	.type	.L__func__.dfa_exec_dev_cmd,@object // @__func__.dfa_exec_dev_cmd
.L__func__.dfa_exec_dev_cmd:
	.asciz	"dfa_exec_dev_cmd"
	.size	.L__func__.dfa_exec_dev_cmd, 17

	.type	.L.str.43,@object               // @.str.43
.L.str.43:
	.asciz	"[DFA] SCSI command result err = 0x%x\n"
	.size	.L.str.43, 38

	.type	.L.str.44,@object               // @.str.44
.L.str.44:
	.asciz	"timedout, op:0x%x, lun:%u, sq:%u, cpu:%u\n"
	.size	.L.str.44, 42

	.type	.L.str.45,@object               // @.str.45
.L.str.45:
	.asciz	"[DFA] QUE_PROC %u SQH:0x%08x SQT:0x%08x CQH:0x%08x CQT:0x%08x CQIE:0x%08x CQIS:0x%08x\n"
	.size	.L.str.45, 87

	.type	.L__func__.dfa_exec_spec_cmd,@object // @__func__.dfa_exec_spec_cmd
.L__func__.dfa_exec_spec_cmd:
	.asciz	"dfa_exec_spec_cmd"
	.size	.L__func__.dfa_exec_spec_cmd, 18

	.type	.L.str.46,@object               // @.str.46
.L.str.46:
	.asciz	"[DFA] need to flush eh_work\n"
	.size	.L.str.46, 29

	.type	.L.str.47,@object               // @.str.47
.L.str.47:
	.asciz	"[DFA] queuecommand_directly err:%d\n"
	.size	.L.str.47, 36

	.type	.L.str.48,@object               // @.str.48
.L.str.48:
	.asciz	"[DFA] queue dhba->eh_worker fail\n"
	.size	.L.str.48, 34

	.type	.L.str.49,@object               // @.str.49
.L.str.49:
	.asciz	"\0013%s, [DFA] set dev pwr mode err:%d\n"
	.size	.L.str.49, 37

	.type	.L__func__.dfa_suspend,@object  // @__func__.dfa_suspend
.L__func__.dfa_suspend:
	.asciz	"dfa_suspend"
	.size	.L__func__.dfa_suspend, 12

	.type	.L.str.50,@object               // @.str.50
.L.str.50:
	.asciz	"\0013%s, [DFA] queue dhba->eh_worker fail\n"
	.size	.L.str.50, 40

	.type	.L.str.51,@object               // @.str.51
.L.str.51:
	.asciz	"\0013%s, [DFA] set dev active pwr mode err:%d\n"
	.size	.L.str.51, 44

	.type	.L.str.52,@object               // @.str.52
.L.str.52:
	.asciz	"%s ++\n"
	.size	.L.str.52, 7

	.type	.L__func__.dfa_resume,@object   // @__func__.dfa_resume
.L__func__.dfa_resume:
	.asciz	"dfa_resume"
	.size	.L__func__.dfa_resume, 11

	.type	.L.str.53,@object               // @.str.53
.L.str.53:
	.asciz	"ssu fail, need to flush error handle work\n"
	.size	.L.str.53, 43

	.type	.L.str.54,@object               // @.str.54
.L.str.54:
	.asciz	"%s --\n"
	.size	.L.str.54, 7

	.type	.L.str.55,@object               // @.str.55
.L.str.55:
	.asciz	"resume inline crypt key failed, ret:%d\n"
	.size	.L.str.55, 40

	.type	.L.str.56,@object               // @.str.56
.L.str.56:
	.asciz	"[DFA] tag:%d - type:%d - op:0x%x - cpu:%u - sq:%u - issue:%lld - compl:%lld\n"
	.size	.L.str.56, 77

	.type	.L__func__.dfa_dump_lrbp_status,@object // @__func__.dfa_dump_lrbp_status
.L__func__.dfa_dump_lrbp_status:
	.asciz	"dfa_dump_lrbp_status"
	.size	.L__func__.dfa_dump_lrbp_status, 21

	.type	.L.str.57,@object               // @.str.57
.L.str.57:
	.asciz	"ufshcd"
	.size	.L.str.57, 7

	.type	dfa_mcq_params_init.registered,@object // @dfa_mcq_params_init.registered
	.local	dfa_mcq_params_init.registered
	.comm	dfa_mcq_params_init.registered,1,1
	.type	dfa_mcq_params_init.__key,@object // @dfa_mcq_params_init.__key
	.local	dfa_mcq_params_init.__key
	.comm	dfa_mcq_params_init.__key,1,1
	.type	.L.str.58,@object               // @.str.58
.L.str.58:
	.asciz	"(&dhba->eh_worker)->lock"
	.size	.L.str.58, 25

	.type	.L.str.59,@object               // @.str.59
.L.str.59:
	.asciz	"dfa_eh_worker"
	.size	.L.str.59, 14

	.type	dfa_mcq_params_init.__key.60,@object // @dfa_mcq_params_init.__key.60
	.local	dfa_mcq_params_init.__key.60
	.comm	dfa_mcq_params_init.__key.60,1,1
	.type	.L.str.61,@object               // @.str.61
.L.str.61:
	.asciz	"&dhba->dfa_lock"
	.size	.L.str.61, 16

	.type	.L.str.62,@object               // @.str.62
.L.str.62:
	.asciz	"dfa_reset_workqueue"
	.size	.L.str.62, 20

	.type	.L.str.63,@object               // @.str.63
.L.str.63:
	.asciz	"[DFA] alloc dfa reset workqueue failed!\n"
	.size	.L.str.63, 41

	.type	.L.str.64,@object               // @.str.64
.L.str.64:
	.asciz	"[DFA] log area map error\n"
	.size	.L.str.64, 26

	.type	.L.str.65,@object               // @.str.65
.L.str.65:
	.asciz	"[DFA] log area map virtual error\n"
	.size	.L.str.65, 34

	.type	.L.str.66,@object               // @.str.66
.L.str.66:
	.asciz	"%s try enable fail\n"
	.size	.L.str.66, 20

	.type	.L__func__.dfa_cpu_clk_vote,@object // @__func__.dfa_cpu_clk_vote
.L__func__.dfa_cpu_clk_vote:
	.asciz	"dfa_cpu_clk_vote"
	.size	.L__func__.dfa_cpu_clk_vote, 17

	.type	.L.str.67,@object               // @.str.67
.L.str.67:
	.asciz	"%s enable fail\n"
	.size	.L.str.67, 16

	.type	.L.str.68,@object               // @.str.68
.L.str.68:
	.asciz	"%s: dfa_cpu autodiv timeout\n"
	.size	.L.str.68, 29

	.type	.L__func__.dfa_sram_deep_sleep_vote,@object // @__func__.dfa_sram_deep_sleep_vote
.L__func__.dfa_sram_deep_sleep_vote:
	.asciz	"dfa_sram_deep_sleep_vote"
	.size	.L__func__.dfa_sram_deep_sleep_vote, 25

	.type	.L.str.69,@object               // @.str.69
.L.str.69:
	.asciz	"%s: failed to set timestamp %d\n"
	.size	.L.str.69, 32

	.type	.L__func__.dfa_set_timestamp_attr,@object // @__func__.dfa_set_timestamp_attr
.L__func__.dfa_set_timestamp_attr:
	.asciz	"dfa_set_timestamp_attr"
	.size	.L__func__.dfa_set_timestamp_attr, 23

	.type	.L.str.70,@object               // @.str.70
.L.str.70:
	.asciz	"%s: scsi_device is null\n"
	.size	.L.str.70, 25

	.type	.L__func__.dfa_lp_ctrl,@object  // @__func__.dfa_lp_ctrl
.L__func__.dfa_lp_ctrl:
	.asciz	"dfa_lp_ctrl"
	.size	.L__func__.dfa_lp_ctrl, 12

	.type	.L.str.71,@object               // @.str.71
.L.str.71:
	.asciz	"%s: scsi execute err %d\n"
	.size	.L.str.71, 25

	.type	.L.str.72,@object               // @.str.72
.L.str.72:
	.asciz	"\0013%s mcq stop run err status: %d SQRTS: %x\n"
	.size	.L.str.72, 44

	.type	.L__func__.dfa_mcq_check_stop_run_status,@object // @__func__.dfa_mcq_check_stop_run_status
.L__func__.dfa_mcq_check_stop_run_status:
	.asciz	"dfa_mcq_check_stop_run_status"
	.size	.L__func__.dfa_mcq_check_stop_run_status, 30

	.type	.L.str.73,@object               // @.str.73
.L.str.73:
	.asciz	"[DFA] tag:%d is not sent but completed\n"
	.size	.L.str.73, 40

	.type	.L__func__.__preempt_count_sub,@object // @__func__.__preempt_count_sub
.L__func__.__preempt_count_sub:
	.asciz	"__preempt_count_sub"
	.size	.L__func__.__preempt_count_sub, 20

	.type	.L.str.74,@object               // @.str.74
.L.str.74:
	.asciz	"[DFA] invalid tag:%u - %x QUE_PROC %u SQH:0x%08x SQT:0x%08x CQH:0x%08x CQT:0x%08x CQIE:0x%08x CQIS:0x%08x\n"
	.size	.L.str.74, 107

	.type	.L.str.75,@object               // @.str.75
.L.str.75:
	.asciz	"[DFA] get tag err:%llu - %llu\n"
	.size	.L.str.75, 31

	.type	.L.str.76,@object               // @.str.76
.L.str.76:
	.asciz	"[DFA] pericrg_perstat0 0x%x\n"
	.size	.L.str.76, 29

	.type	.L.str.77,@object               // @.str.77
.L.str.77:
	.asciz	"[DFA] pericrg_perrststat0 0x%x\n"
	.size	.L.str.77, 32

	.type	.L.str.78,@object               // @.str.78
.L.str.78:
	.asciz	"[DFA] pericrg_adiv_iu_s1 0x%x\n"
	.size	.L.str.78, 31

	.type	.L.str.79,@object               // @.str.79
.L.str.79:
	.asciz	"[DFA] pericrg_clkdiv26 0x%x\n"
	.size	.L.str.79, 29

	.type	.L.str.80,@object               // @.str.80
.L.str.80:
	.asciz	"[DFA] acore_dfa_commu_info2 %u = 0x%x\n"
	.size	.L.str.80, 39

	.type	.L.str.81,@object               // @.str.81
.L.str.81:
	.asciz	"[DFA] dfa_acore_commu_info2 %u = 0x%x\n"
	.size	.L.str.81, 39

	.type	.L.str.82,@object               // @.str.82
.L.str.82:
	.asciz	"dfa hw queue memory allocation failed\n"
	.size	.L.str.82, 39

	.type	.L.str.83,@object               // @.str.83
.L.str.83:
	.asciz	"SQE allocation failed\n"
	.size	.L.str.83, 23

	.type	.L.str.84,@object               // @.str.84
.L.str.84:
	.asciz	"CQE allocation failed\n"
	.size	.L.str.84, 23

	.type	.L.str.85,@object               // @.str.85
.L.str.85:
	.asciz	"[DFA] dfa acore irq err = %d\n"
	.size	.L.str.85, 30

	.type	.L.str.86,@object               // @.str.86
.L.str.86:
	.asciz	"dfa_acore_irq"
	.size	.L.str.86, 14

	.type	.L.str.87,@object               // @.str.87
.L.str.87:
	.asciz	"[DFA] request dfa_acore irq err = %d\n"
	.size	.L.str.87, 38

	.type	.L.str.88,@object               // @.str.88
.L.str.88:
	.asciz	"Failed to request Platform MSI %d\n"
	.size	.L.str.88, 35

	.type	.L.str.89,@object               // @.str.89
.L.str.89:
	.asciz	"dfa-esi"
	.size	.L.str.89, 8

	.type	.L.str.90,@object               // @.str.90
.L.str.90:
	.asciz	"%s: Fail to request IRQ for %d, err = %d\n"
	.size	.L.str.90, 42

	.type	.L__func__.dfa_mcq_config_esi,@object // @__func__.dfa_mcq_config_esi
.L__func__.dfa_mcq_config_esi:
	.asciz	"dfa_mcq_config_esi"
	.size	.L__func__.dfa_mcq_config_esi, 19

	.type	.L.str.91,@object               // @.str.91
.L.str.91:
	.asciz	"[DFA] 0x%x - 0x%x - 0x%x - 0x%x - 0x%x - 0x%x - 0x%x - 0x%x\n"
	.size	.L.str.91, 61

	.type	.L.str.92,@object               // @.str.92
.L.str.92:
	.asciz	"dfa reset immediately, exist delay request %d.\n"
	.size	.L.str.92, 48

	.type	.L.str.93,@object               // @.str.93
.L.str.93:
	.asciz	"%s queue dhba->eh_worker fail\n"
	.size	.L.str.93, 31

	.type	.L__func__.dfa_proc_immediately_reset,@object // @__func__.dfa_proc_immediately_reset
.L__func__.dfa_proc_immediately_reset:
	.asciz	"dfa_proc_immediately_reset"
	.size	.L__func__.dfa_proc_immediately_reset, 27

	.type	.L.str.94,@object               // @.str.94
.L.str.94:
	.asciz	"dfa reset immediately, work doing %d.\n"
	.size	.L.str.94, 39

	.type	.L.str.95,@object               // @.str.95
.L.str.95:
	.asciz	"dfa reset immediately, directly %d.\n"
	.size	.L.str.95, 37

	.type	.L.str.96,@object               // @.str.96
.L.str.96:
	.asciz	"dfa reset delay\n"
	.size	.L.str.96, 17

	.type	.L.str.97,@object               // @.str.97
.L.str.97:
	.asciz	"dfa reset delay, work have be pending.\n"
	.size	.L.str.97, 40

	.type	.L.str.98,@object               // @.str.98
.L.str.98:
	.asciz	"dfa reset delay, wrong status %d.\n"
	.size	.L.str.98, 35

	.type	.L.str.99,@object               // @.str.99
.L.str.99:
	.asciz	"\0013%s, dev error\n"
	.size	.L.str.99, 17

	.type	.L__func__.dfa_mcq_write_msi_msg,@object // @__func__.dfa_mcq_write_msi_msg
.L__func__.dfa_mcq_write_msi_msg:
	.asciz	"dfa_mcq_write_msi_msg"
	.size	.L__func__.dfa_mcq_write_msi_msg, 22

	.type	.L.str.100,@object              // @.str.100
.L.str.100:
	.asciz	"\0013%s, hba error\n"
	.size	.L.str.100, 17

	.type	.L.str.101,@object              // @.str.101
.L.str.101:
	.asciz	"dfa msi irq error irq:%d que_id:%u, idx:%u\n"
	.size	.L.str.101, 44

	.type	.L.str.102,@object              // @.str.102
.L.str.102:
	.asciz	"[DFA] set tag:%d error\n"
	.size	.L.str.102, 24

	.type	.L__func__.arch_local_irq_restore,@object // @__func__.arch_local_irq_restore
.L__func__.arch_local_irq_restore:
	.asciz	"arch_local_irq_restore"
	.size	.L__func__.arch_local_irq_restore, 23

	.type	__init_completion.__key,@object // @__init_completion.__key
	.local	__init_completion.__key
	.comm	__init_completion.__key,1,1
	.type	.L.str.103,@object              // @.str.103
.L.str.103:
	.asciz	"&x->wait"
	.size	.L.str.103, 9

	.type	.L.str.104,@object              // @.str.104
.L.str.104:
	.asciz	"%s timedout, op:%u, lun:%u\n"
	.size	.L.str.104, 28

	.type	.L__func__.dfa_wait_for_dev_cmd,@object // @__func__.dfa_wait_for_dev_cmd
.L__func__.dfa_wait_for_dev_cmd:
	.asciz	"dfa_wait_for_dev_cmd"
	.size	.L__func__.dfa_wait_for_dev_cmd, 21

	.type	.L.str.105,@object              // @.str.105
.L.str.105:
	.asciz	"[DFA] OCS:0x%x op:0x%x tag:%d need retry\n"
	.size	.L.str.105, 42

	.type	.L.str.106,@object              // @.str.106
.L.str.106:
	.asciz	"[DFA] OCS:%d error handled with DFA for tag %d\n"
	.size	.L.str.106, 48

	.type	.L.str.107,@object              // @.str.107
.L.str.107:
	.asciz	"[DFA] Reject UPIU not fully implemented\n"
	.size	.L.str.107, 41

	.type	.L.str.108,@object              // @.str.108
.L.str.108:
	.asciz	"[DFA] Unexpected request response code = %x\n"
	.size	.L.str.108, 45

	.type	.L.str.109,@object              // @.str.109
.L.str.109:
	.asciz	"\0013%s, [DFA] ID:%u - SQH:%u - SQT:%u - CQH:%u - CQT:%u\n"
	.size	.L.str.109, 55

	.type	.L.str.110,@object              // @.str.110
.L.str.110:
	.asciz	"[DFA] blocked\n"
	.size	.L.str.110, 15

	.type	.L.str.111,@object              // @.str.111
.L.str.111:
	.asciz	"%s, can't get the hostlock!\n"
	.size	.L.str.111, 29

	.type	.L__func__.dfa_direct_flush_get_device_and_check,@object // @__func__.dfa_direct_flush_get_device_and_check
.L__func__.dfa_direct_flush_get_device_and_check:
	.asciz	"dfa_direct_flush_get_device_and_check"
	.size	.L__func__.dfa_direct_flush_get_device_and_check, 38

	.type	.L.str.112,@object              // @.str.112
.L.str.112:
	.asciz	"%s, scsi_device_get error, %d\n"
	.size	.L.str.112, 31

	.type	.L.str.113,@object              // @.str.113
.L.str.113:
	.asciz	"%s, scsi_device not online, %d\n"
	.size	.L.str.113, 32

	.type	.L.str.114,@object              // @.str.114
.L.str.114:
	.asciz	"%s, ufshcd_state isn't operational, ufshcd_state = %d\n"
	.size	.L.str.114, 55

	.type	.L.str.115,@object              // @.str.115
.L.str.115:
	.asciz	"DFA:<%s> Emergency sync cache lun=%llu ret = %d \r\n"
	.size	.L.str.115, 51

	.type	.L__func__.dfa_send_scsi_sync_cache_on_specified_disk,@object // @__func__.dfa_send_scsi_sync_cache_on_specified_disk
.L__func__.dfa_send_scsi_sync_cache_on_specified_disk:
	.asciz	"dfa_send_scsi_sync_cache_on_specified_disk"
	.size	.L__func__.dfa_send_scsi_sync_cache_on_specified_disk, 43

	.type	.L.str.116,@object              // @.str.116
.L.str.116:
	.asciz	"[DFA] wait clear timeout dfx1:0x%x dfx4:%x\n"
	.size	.L.str.116, 44

	.type	.L.str.117,@object              // @.str.117
.L.str.117:
	.asciz	"outstandings:0x%lx\n"
	.size	.L.str.117, 20

	.type	.L.str.118,@object              // @.str.118
.L.str.118:
	.asciz	"[DFA] mcq hw queue flush err intr\n"
	.size	.L.str.118, 35

	.type	.L.str.119,@object              // @.str.119
.L.str.119:
	.asciz	"[DFA] mcq hw synccache queue err intr\n"
	.size	.L.str.119, 39

	.type	.L__func__.wait_for_command_completion,@object // @__func__.wait_for_command_completion
.L__func__.wait_for_command_completion:
	.asciz	"wait_for_command_completion"
	.size	.L__func__.wait_for_command_completion, 28

	.ident	"OHOS (BiSheng Mobile STD 203.2.0.B048) clang version 15.0.4 (llvm-project 911c6ef03e04)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym kthread_worker_fn
	.addrsig_sym dfa_error_handler
	.addrsig_sym dfa_proc_reset_req_work_fn
	.addrsig_sym delayed_work_timer_fn
	.addrsig_sym dfa_mcq_transfer_req_check
	.addrsig_sym dfa_acore_irq_handler
	.addrsig_sym dfa_mcq_write_msi_msg
	.addrsig_sym dfa_mcq_esi_handler
	.addrsig_sym jiffies
	.addrsig_sym dfa_mcq_params_init.__key
	.addrsig_sym dfa_mcq_params_init.__key.60
	.addrsig_sym __init_completion.__key

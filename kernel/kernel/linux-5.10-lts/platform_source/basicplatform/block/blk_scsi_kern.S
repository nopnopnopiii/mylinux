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
	.file	"blk_scsi_kern.c"
	.globl	blk_scsi_kern_ioctl             // -- Begin function blk_scsi_kern_ioctl
	.p2align	2
	.type	blk_scsi_kern_ioctl,@function
blk_scsi_kern_ioctl:                    // @blk_scsi_kern_ioctl
// %bb.0:
	pacib	x30, sp
	sub	sp, sp, #288
	stp	x20, x19, [sp, #272]            // 16-byte Folded Spill
	mov	x19, x1
	stp	x28, x27, [sp, #208]            // 16-byte Folded Spill
	mov	x28, x1
	mov	x27, x19
	stp	x29, x30, [sp, #192]            // 16-byte Folded Spill
	stp	x22, x21, [sp, #256]            // 16-byte Folded Spill
	add	x29, sp, #192
	ldr	x8, [x1, #32]
	stp	x24, x23, [sp, #240]            // 16-byte Folded Spill
	ldr	x9, [x28, #24]!
	ldr	x11, [x27, #144]!
	mov	x21, x27
	mov	x24, x0
	ldp	w10, w0, [x1, #40]
	stp	x9, x8, [x29, #-32]
	ldr	x8, [x27, #8]
	ldr	x12, [x21, #-48]!
	stp	x26, x25, [sp, #224]            // 16-byte Folded Spill
	ldr	x26, [x24]
	ldp	x6, x5, [x19, #72]
	stur	w10, [x29, #-16]
	ldp	w22, w20, [x1]
	ldp	w14, w15, [x1, #8]
	ldp	w2, w3, [x19, #56]
	ldp	w30, w7, [x19, #64]
	ldp	w17, w16, [x19, #88]
	stp	x8, x12, [x29, #-56]
	ldr	x25, [x1, #16]
	ldp	w10, w12, [x27, #-8]
	ldr	x1, [x1, #48]
	stur	x11, [x29, #-64]
	ldur	w13, [x27, #-40]
	ldur	w4, [x27, #-24]
	ldur	w23, [x27, #-16]
	ldr	x9, [x26, #1360]
	stur	w13, [x29, #-40]
	cbz	x9, .LBB0_6
// %bb.1:
	stur	x25, [x29, #-80]                // 8-byte Folded Spill
	mov	x25, #-22
	cmp	w22, #81
	stur	w16, [x29, #-68]                // 4-byte Folded Spill
	b.ne	.LBB0_7
// %bb.2:
	cbnz	w20, .LBB0_7
// %bb.3:
	and	w8, w14, #0xfffffffd
	cbnz	w8, .LBB0_7
// %bb.4:
	cmp	w3, #0
	mov	w8, #32
	stp	w4, w2, [sp, #40]               // 8-byte Folded Spill
	mov	w2, wzr
	str	x1, [sp, #64]                   // 8-byte Folded Spill
	cinc	w1, w8, ne
	str	w0, [sp, #60]                   // 4-byte Folded Spill
	mov	x0, x26
	stp	w12, w10, [sp, #52]             // 8-byte Folded Spill
	stp	w30, w23, [sp, #32]             // 8-byte Folded Spill
	mov	w23, w3
	str	w7, [sp, #76]                   // 4-byte Folded Spill
	stp	x5, x6, [sp, #80]               // 16-byte Folded Spill
	stur	w17, [x29, #-92]                // 4-byte Folded Spill
	stur	x15, [x29, #-88]                // 8-byte Folded Spill
	str	w14, [sp, #48]                  // 4-byte Folded Spill
	bl	blk_get_request
	cmn	x0, #1, lsl #12                 // =4096
	b.ls	.LBB0_8
// %bb.5:
	mov	x25, x0
	b	.LBB0_7
.LBB0_6:
	mov	x25, #-6
.LBB0_7:
	mov	x0, x25
	ldp	x20, x19, [sp, #272]            // 16-byte Folded Reload
	ldp	x22, x21, [sp, #256]            // 16-byte Folded Reload
	ldp	x24, x23, [sp, #240]            // 16-byte Folded Reload
	ldp	x26, x25, [sp, #224]            // 16-byte Folded Reload
	ldp	x28, x27, [sp, #208]            // 16-byte Folded Reload
	ldp	x29, x30, [sp, #192]            // 16-byte Folded Reload
	add	sp, sp, #288
	retab
.LBB0_8:
	str	w23, [sp, #28]                  // 4-byte Folded Spill
	ldur	x23, [x29, #-88]                // 8-byte Folded Reload
	mov	x25, x0
	cmp	w23, #16
	b.hi	.LBB0_20
// %bb.9:
	ldr	x0, [x25, #312]
.LBB0_10:
	ldur	x1, [x29, #-80]                 // 8-byte Folded Reload
	mov	x2, x23
	bl	memcpy
	ldur	w0, [x29, #-92]                 // 4-byte Folded Reload
	strh	w23, [x25, #320]
	bl	__msecs_to_jiffies
	str	w0, [x25, #232]
	cbnz	w0, .LBB0_13
// %bb.11:
	ldr	w0, [x26, #1108]
	str	w0, [x25, #232]
	cbnz	w0, .LBB0_13
// %bb.12:
	ldr	w9, [sp, #28]                   // 4-byte Folded Reload
	mov	w8, #6000
	ldr	x23, [sp, #80]                  // 8-byte Folded Reload
	b	.LBB0_15
.LBB0_13:
	ldr	w9, [sp, #28]                   // 4-byte Folded Reload
	cmp	w0, #699
	ldr	x23, [sp, #80]                  // 8-byte Folded Reload
	b.hi	.LBB0_16
// %bb.14:
	mov	w8, #700
.LBB0_15:
	str	w8, [x25, #232]
.LBB0_16:
	mov	w3, w9
	ldr	x2, [sp, #88]                   // 8-byte Folded Reload
	cbnz	w9, .LBB0_18
// %bb.17:
	ldr	w8, [sp, #76]                   // 4-byte Folded Reload
	mov	x2, x23
	mov	w3, w8
	cbz	w8, .LBB0_19
.LBB0_18:
	mov	x0, x26
	mov	x1, x25
	mov	w4, #3264
	bl	blk_rq_map_kern
	cbnz	w0, .LBB0_22
.LBB0_19:
	mov	x26, x25
	b	.LBB0_26
.LBB0_20:
	mov	x0, x23
	mov	w1, #3520
	bl	__kmalloc
	ldur	x23, [x29, #-88]                // 8-byte Folded Reload
	str	x0, [x25, #312]
	cbnz	x0, .LBB0_10
// %bb.21:
	ldr	x23, [sp, #80]                  // 8-byte Folded Reload
	mov	x26, #-12
	b	.LBB0_23
.LBB0_22:
	mov	w8, w0
	ldr	x0, [x25, #312]
	sxtw	x26, w8
.LBB0_23:
	add	x8, x25, #296
	cmp	x0, x8
	b.eq	.LBB0_25
// %bb.24:
	bl	kfree
.LBB0_25:
	mov	x0, x25
	bl	blk_put_request
.LBB0_26:
	ldur	w9, [x29, #-68]                 // 4-byte Folded Reload
	cmn	x26, #4095
	b.lo	.LBB0_28
// %bb.27:
	mov	x25, x26
	b	.LBB0_7
.LBB0_28:
	mov	w8, #1
	ldr	x0, [x24]
	bic	w3, w8, w9, lsr #4
	mov	x1, xzr
	mov	x2, x26
	bl	blk_execute_rq
	ldr	w24, [x26, #324]
	add	x25, x26, #296
	str	xzr, [sp, #80]                  // 8-byte Folded Spill
	and	w8, w24, #0xff
	ubfx	w9, w24, #16, #8
	lsr	w10, w24, #24
	stp	w9, w8, [sp, #20]               // 8-byte Folded Spill
	orr	w8, w8, w9
	orr	w8, w8, w10
	cmp	w8, #0
	ldr	w8, [x26, #328]
	cset	w9, ne
	stp	w9, w10, [sp, #12]              // 8-byte Folded Spill
	cbz	w8, .LBB0_34
// %bb.29:
	ldp	w11, w10, [sp, #52]             // 8-byte Folded Reload
	ldr	x9, [sp, #64]                   // 8-byte Folded Reload
	cbz	x9, .LBB0_31
// %bb.30:
	ldr	w9, [sp, #60]                   // 4-byte Folded Reload
	ldr	x1, [x26, #344]
	ldr	x0, [sp, #64]                   // 8-byte Folded Reload
	cmp	w9, w8
	csel	w2, w9, w8, lo
	str	x2, [sp, #80]                   // 8-byte Folded Spill
	bl	memcpy
	ldp	w11, w10, [sp, #52]             // 8-byte Folded Reload
	ldr	w24, [x26, #324]
.LBB0_31:
	ldr	w8, [x26, #24]
	ldr	w9, [x26, #332]
	ldr	x0, [x26, #312]
	tst	w8, #0x1
	csel	w16, w9, w10, eq
	csel	w8, w11, w9, eq
	cmp	x0, x25
	stp	w16, w8, [sp, #52]              // 8-byte Folded Spill
	b.eq	.LBB0_33
// %bb.32:
	bl	kfree
.LBB0_33:
	mov	x0, x26
	cmp	w24, #0
	csel	w24, w24, wzr, lt
	bl	blk_put_request
	ldr	w10, [sp, #48]                  // 4-byte Folded Reload
	stp	w22, w20, [x19]
	ldur	x9, [x29, #-88]                 // 8-byte Folded Reload
	sxtw	x25, w24
	ldur	w11, [x29, #-92]                // 4-byte Folded Reload
	stp	w10, w9, [x19, #8]
	ldur	x10, [x29, #-80]                // 8-byte Folded Reload
	ldp	x8, x9, [x29, #-32]
	str	x10, [x19, #16]
	ldur	w10, [x29, #-16]
	stp	x8, x9, [x28]
	ldr	w8, [sp, #60]                   // 4-byte Folded Reload
	str	w10, [x28, #16]
	ldr	w10, [sp, #44]                  // 4-byte Folded Reload
	ldur	x9, [x29, #-48]
	str	w8, [x19, #44]
	ldr	x8, [sp, #64]                   // 8-byte Folded Reload
	str	x8, [x19, #48]
	ldr	w8, [sp, #28]                   // 4-byte Folded Reload
	stp	w10, w8, [x19, #56]
	ldr	w10, [sp, #32]                  // 4-byte Folded Reload
	ldr	w8, [sp, #76]                   // 4-byte Folded Reload
	stp	w10, w8, [x19, #64]
	ldr	x8, [sp, #88]                   // 8-byte Folded Reload
	ldur	w10, [x29, #-68]                // 4-byte Folded Reload
	stp	x8, x23, [x19, #72]
	ldur	w8, [x29, #-40]
	stp	w11, w10, [x19, #88]
	ldr	x10, [sp, #80]                  // 8-byte Folded Reload
	str	x9, [x21]
	ldr	w9, [sp, #16]                   // 4-byte Folded Reload
	str	w8, [x21, #8]
	ldr	w8, [sp, #20]                   // 4-byte Folded Reload
	stp	w9, w8, [x19, #108]
	ldr	w9, [sp, #24]                   // 4-byte Folded Reload
	ldr	w8, [sp, #40]                   // 4-byte Folded Reload
	stp	w9, w8, [x19, #116]
	ldr	w9, [sp, #12]                   // 4-byte Folded Reload
	ldr	w8, [sp, #36]                   // 4-byte Folded Reload
	stp	w9, w8, [x19, #124]
	ldr	w9, [sp, #52]                   // 4-byte Folded Reload
	stp	w10, w9, [x19, #132]
	ldr	w10, [sp, #56]                  // 4-byte Folded Reload
	ldp	x8, x9, [x29, #-64]
	str	w10, [x19, #140]
	stp	x8, x9, [x27]
	b	.LBB0_7
.LBB0_34:
	ldp	w11, w10, [sp, #52]             // 8-byte Folded Reload
	b	.LBB0_31
.Lfunc_end0:
	.size	blk_scsi_kern_ioctl, .Lfunc_end0-blk_scsi_kern_ioctl
                                        // -- End function
	.ident	"OHOS (BiSheng Mobile STD 203.2.0.B048) clang version 15.0.4 (llvm-project 911c6ef03e04)"
	.section	".note.GNU-stack","",@progbits
	.addrsig

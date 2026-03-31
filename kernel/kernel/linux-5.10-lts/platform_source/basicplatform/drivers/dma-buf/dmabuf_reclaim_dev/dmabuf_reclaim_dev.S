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
	.file	"dmabuf_reclaim_dev.c"
	.p2align	2                               // -- Begin function dmabuf_reclaim_cdev_ioctl
	.type	dmabuf_reclaim_cdev_ioctl,@function
dmabuf_reclaim_cdev_ioctl:              // @dmabuf_reclaim_cdev_ioctl
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	mov	w8, #39932
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	movk	w8, #16379, lsl #16
	mov	x29, sp
	add	w8, w1, w8
	cmp	w8, #4
	b.hi	.LBB0_7
// %bb.1:
	adrp	x9, .LJTI0_0
	add	x9, x9, :lo12:.LJTI0_0
	adr	x10, .LBB0_2
	ldrb	w11, [x9, x8]
	add	x10, x10, x11, lsl #2
	br	x10
.LBB0_2:
	adrp	x8, :got:kmalloc_caches
	mov	x19, x2
	mov	w1, #3264
	mov	w2, #24
	ldr	x8, [x8, :got_lo12:kmalloc_caches]
	ldr	x0, [x8, #48]
	bl	kmem_cache_alloc_trace
	cbz	x0, .LBB0_30
// %bb.3:
	mov	x20, x0
	cbz	x19, .LBB0_27
// %bb.4:
	mov	x1, x19
	mov	w2, #24
	bl	__arch_copy_from_user
	cbnz	x0, .LBB0_39
// %bb.5:
	bl	is_dmabuf_reclaim_enable
	tbz	w0, #0, .LBB0_38
// %bb.6:
	ldr	w0, [x20]
	ldr	x1, [x20, #8]
	bl	mm_dmabuf_reclaim_ino
                                        // kill: def $w0 killed $w0 def $x0
	cbz	w0, .LBB0_38
	b	.LBB0_34
.LBB0_7:
	mov	w8, #25601
	movk	w8, #16388, lsl #16
	cmp	w1, w8
	b.ne	.LBB0_35
// %bb.8:
	mov	x0, x2
	mov	x19, x2
	bl	mm_dmabuf_init_swap_space
                                        // kill: def $w0 killed $w0 def $x0
	sxtw	x19, w0
	b	.LBB0_29
.LBB0_9:
	adrp	x8, :got:kmalloc_caches
	mov	x19, x2
	mov	w1, #3264
	mov	w2, #24
	ldr	x8, [x8, :got_lo12:kmalloc_caches]
	ldr	x0, [x8, #48]
	bl	kmem_cache_alloc_trace
	cbz	x0, .LBB0_30
// %bb.10:
	mov	x20, x0
	cbz	x19, .LBB0_27
// %bb.11:
	mov	x1, x19
	mov	w2, #24
	bl	__arch_copy_from_user
	cbnz	x0, .LBB0_39
// %bb.12:
	bl	is_dmabuf_reclaim_enable
	tbz	w0, #0, .LBB0_38
// %bb.13:
	bl	get_dmabuf_resume_batch_enable
	mov	w8, w0
	ldr	w0, [x20]
	tbz	w8, #0, .LBB0_36
// %bb.14:
	bl	mm_dmabuf_resume_pid_batch
	b	.LBB0_37
.LBB0_15:
	adrp	x8, :got:kmalloc_caches
	mov	x19, x2
	mov	w1, #3264
	mov	w2, #24
	ldr	x8, [x8, :got_lo12:kmalloc_caches]
	ldr	x0, [x8, #48]
	bl	kmem_cache_alloc_trace
	cbz	x0, .LBB0_30
// %bb.16:
	mov	x20, x0
	cbz	x19, .LBB0_27
// %bb.17:
	mov	x1, x19
	mov	w2, #24
	bl	__arch_copy_from_user
	cbnz	x0, .LBB0_39
// %bb.18:
	bl	is_dmabuf_reclaim_enable
	tbz	w0, #0, .LBB0_38
// %bb.19:
	ldr	w0, [x20]
	bl	mm_dmabuf_clear_pid
                                        // kill: def $w0 killed $w0 def $x0
	cbnz	w0, .LBB0_34
	b	.LBB0_38
.LBB0_20:
	adrp	x8, :got:kmalloc_caches
	mov	x19, x2
	mov	w1, #3264
	mov	w2, #24
	ldr	x8, [x8, :got_lo12:kmalloc_caches]
	ldr	x0, [x8, #48]
	bl	kmem_cache_alloc_trace
	cbz	x0, .LBB0_30
// %bb.21:
	mov	x20, x0
	cbz	x19, .LBB0_27
// %bb.22:
	mov	x1, x19
	mov	w2, #24
	bl	__arch_copy_from_user
	cbnz	x0, .LBB0_39
// %bb.23:
	bl	is_dmabuf_reclaim_enable
	tbz	w0, #0, .LBB0_38
// %bb.24:
	ldr	w0, [x20]
	ldr	w1, [x20, #16]
	bl	mm_dmabuf_reclaim_fd
                                        // kill: def $w0 killed $w0 def $x0
	cbnz	w0, .LBB0_34
	b	.LBB0_38
.LBB0_25:
	adrp	x8, :got:kmalloc_caches
	mov	x19, x2
	mov	w1, #3264
	mov	w2, #24
	ldr	x8, [x8, :got_lo12:kmalloc_caches]
	ldr	x0, [x8, #48]
	bl	kmem_cache_alloc_trace
	cbz	x0, .LBB0_30
// %bb.26:
	mov	x20, x0
	cbnz	x19, .LBB0_31
.LBB0_27:
	mov	x19, #-22
.LBB0_28:
	mov	x0, x20
	bl	kfree
.LBB0_29:
	mov	x0, x19
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.LBB0_30:
	mov	x19, #-12
	b	.LBB0_29
.LBB0_31:
	mov	x1, x19
	mov	w2, #24
	bl	__arch_copy_from_user
	cbnz	x0, .LBB0_39
// %bb.32:
	bl	is_dmabuf_reclaim_enable
	tbz	w0, #0, .LBB0_38
// %bb.33:
	ldr	w0, [x20]
	ldr	w1, [x20, #16]
	bl	mm_dmabuf_resume_fd
                                        // kill: def $w0 killed $w0 def $x0
	cbz	w0, .LBB0_38
.LBB0_34:
	sxtw	x19, w0
	b	.LBB0_28
.LBB0_35:
	adrp	x0, .L.str
	add	x0, x0, :lo12:.L.str
	adrp	x1, .L__func__.dmabuf_reclaim_cdev_ioctl
	add	x1, x1, :lo12:.L__func__.dmabuf_reclaim_cdev_ioctl
	bl	printk
	mov	x19, #-14
	b	.LBB0_29
.LBB0_36:
	bl	mm_dmabuf_resume_pid
.LBB0_37:
                                        // kill: def $w0 killed $w0 def $x0
	cbnz	w0, .LBB0_34
.LBB0_38:
	mov	x0, x19
	mov	x1, x20
	mov	w2, #24
	bl	__arch_copy_to_user
	mov	x8, #-14
	cmp	x0, #0
	csel	x19, xzr, x8, eq
	b	.LBB0_28
.LBB0_39:
	sub	x8, x20, x0
	mov	x2, x0
	add	x0, x8, #24
	mov	w1, wzr
	bl	memset
	mov	x19, #-14
	b	.LBB0_28
.Lfunc_end0:
	.size	dmabuf_reclaim_cdev_ioctl, .Lfunc_end0-dmabuf_reclaim_cdev_ioctl
	.section	.rodata,"a",@progbits
.LJTI0_0:
	.byte	(.LBB0_2-.LBB0_2)>>2
	.byte	(.LBB0_9-.LBB0_2)>>2
	.byte	(.LBB0_15-.LBB0_2)>>2
	.byte	(.LBB0_20-.LBB0_2)>>2
	.byte	(.LBB0_25-.LBB0_2)>>2
                                        // -- End function
	.section	.exit.text,"ax",@progbits
	.p2align	2                               // -- Begin function dmabuf_cdev_exit
	.type	dmabuf_cdev_exit,@function
dmabuf_cdev_exit:                       // @dmabuf_cdev_exit
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	adrp	x19, :got:dmabuf_reclaim_dev
	adrp	x20, :got:dmabuf_reclaim_class
	mov	x29, sp
	ldr	x19, [x19, :got_lo12:dmabuf_reclaim_dev]
	ldr	x20, [x20, :got_lo12:dmabuf_reclaim_class]
	ldr	x8, [x19]
	ldr	x0, [x20]
	ldr	w1, [x8, #104]
	bl	device_destroy
	ldr	x0, [x20]
	bl	class_destroy
	ldr	x0, [x19]
	bl	cdev_del
	ldr	x8, [x19]
	mov	w1, #1
	ldr	w0, [x8, #104]
	bl	unregister_chrdev_region
	ldr	x0, [x19]
	bl	kfree
	str	xzr, [x19]
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.Lfunc_end1:
	.size	dmabuf_cdev_exit, .Lfunc_end1-dmabuf_cdev_exit
                                        // -- End function
	.section	.init.text,"ax",@progbits
	.p2align	2                               // -- Begin function dmabuf_cdev_init
	.type	dmabuf_cdev_init,@function
dmabuf_cdev_init:                       // @dmabuf_cdev_init
// %bb.0:
	pacib	x30, sp
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	adrp	x0, .L.str.5
	add	x0, x0, :lo12:.L.str.5
	adrp	x1, .L__func__.dmabuf_cdev_init
	add	x1, x1, :lo12:.L__func__.dmabuf_cdev_init
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	bl	printk
	adrp	x8, :got:kmalloc_caches
	mov	w1, #3264
	mov	w2, #112
	ldr	x8, [x8, :got_lo12:kmalloc_caches]
	ldr	x0, [x8, #56]
	bl	kmem_cache_alloc_trace
	adrp	x20, :got:dmabuf_reclaim_dev
	ldr	x20, [x20, :got_lo12:dmabuf_reclaim_dev]
	str	x0, [x20]
	cbz	x0, .LBB2_5
// %bb.1:
	add	x0, x0, #104
	adrp	x3, .L.str.6
	add	x3, x3, :lo12:.L.str.6
	mov	w1, wzr
	mov	w2, #1
	bl	alloc_chrdev_region
	tbnz	w0, #31, .LBB2_6
// %bb.2:
	adrp	x1, :got:dmabuf_reclaim_fops
	ldr	x0, [x20]
	ldr	x1, [x1, :got_lo12:dmabuf_reclaim_fops]
	bl	cdev_init
	ldr	x0, [x20]
	mov	w2, #1
	ldr	w1, [x0, #104]
	bl	cdev_add
	tbnz	w0, #31, .LBB2_7
// %bb.3:
	adrp	x1, .L.str.7
	add	x1, x1, :lo12:.L.str.7
	adrp	x2, dmabuf_cdev_init.__key
	add	x2, x2, :lo12:dmabuf_cdev_init.__key
	mov	x0, xzr
	bl	__class_create
	adrp	x19, :got:dmabuf_reclaim_class
	cmn	x0, #1, lsl #12                 // =4096
	ldr	x19, [x19, :got_lo12:dmabuf_reclaim_class]
	str	x0, [x19]
	b.ls	.LBB2_11
.LBB2_4:
	ldr	x0, [x20]
	bl	cdev_del
	mov	w19, #-16
	b	.LBB2_8
.LBB2_5:
	mov	w19, #-12
	b	.LBB2_10
.LBB2_6:
	mov	w19, w0
	b	.LBB2_9
.LBB2_7:
	mov	w19, w0
.LBB2_8:
	ldr	x8, [x20]
	mov	w1, #1
	ldr	w0, [x8, #104]
	bl	unregister_chrdev_region
.LBB2_9:
	ldr	x0, [x20]
	bl	kfree
.LBB2_10:
	mov	w0, w19
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	retab
.LBB2_11:
	ldr	x8, [x20]
	adrp	x4, .L.str.7
	add	x4, x4, :lo12:.L.str.7
	mov	x1, xzr
	mov	x3, xzr
	ldr	w2, [x8, #104]
	bl	device_create
	cmn	x0, #4095
	b.hs	.LBB2_13
// %bb.12:
	mov	w19, wzr
	b	.LBB2_10
.LBB2_13:
	ldr	x0, [x19]
	bl	class_destroy
	b	.LBB2_4
.Lfunc_end2:
	.size	dmabuf_cdev_init, .Lfunc_end2-dmabuf_cdev_init
                                        // -- End function
	.section	.pac_init_section,"ax",@progbits
	.p2align	2                               // -- Begin function __pauth_pac_globals
	.type	.L__pauth_pac_globals,@function
.L__pauth_pac_globals:                  // @__pauth_pac_globals
	.cfi_startproc
// %bb.0:
	adrp	x8, :got:dmabuf_reclaim_fops
	adrp	x9, __initcall__kmod_dmabuf_reclaim_dev__212_239_dmabuf_cdev_init6
	mov	w10, #3922
	mov	w12, #46976
	ldr	x8, [x8, :got_lo12:dmabuf_reclaim_fops]
	ldr	x13, [x9, :lo12:__initcall__kmod_dmabuf_reclaim_dev__212_239_dmabuf_cdev_init6]
	ldr	x11, [x8, #80]
	pacia	x13, x12
	str	x13, [x9, :lo12:__initcall__kmod_dmabuf_reclaim_dev__212_239_dmabuf_cdev_init6]
	pacia	x11, x10
	str	x11, [x8, #80]
	ret
.Lfunc_end3:
	.size	.L__pauth_pac_globals, .Lfunc_end3-.L__pauth_pac_globals
	.cfi_endproc
                                        // -- End function
	.type	dmabuf_reclaim_fops,@object     // @dmabuf_reclaim_fops
	.data
	.globl	dmabuf_reclaim_fops
	.p2align	3
dmabuf_reclaim_fops:
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.xword	dmabuf_reclaim_cdev_ioctl
	.xword	0
	.xword	0
	.xword	0                               // 0x0
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.xword	0
	.byte	0                               // 0x0
	.zero	7
	.size	dmabuf_reclaim_fops, 264

	.type	dmabuf_reclaim_dev,@object      // @dmabuf_reclaim_dev
	.bss
	.globl	dmabuf_reclaim_dev
	.p2align	3
dmabuf_reclaim_dev:
	.xword	0
	.size	dmabuf_reclaim_dev, 8

	.type	dmabuf_reclaim_class,@object    // @dmabuf_reclaim_class
	.globl	dmabuf_reclaim_class
	.p2align	3
dmabuf_reclaim_class:
	.xword	0
	.size	dmabuf_reclaim_class, 8

	.type	__initcall__kmod_dmabuf_reclaim_dev__212_239_dmabuf_cdev_init6,@object // @__initcall__kmod_dmabuf_reclaim_dev__212_239_dmabuf_cdev_init6
	.section	.initcall6.init,"aw",@progbits
	.p2align	3
__initcall__kmod_dmabuf_reclaim_dev__212_239_dmabuf_cdev_init6:
	.xword	dmabuf_cdev_init
	.size	__initcall__kmod_dmabuf_reclaim_dev__212_239_dmabuf_cdev_init6, 8

	.type	__exitcall_dmabuf_cdev_exit,@object // @__exitcall_dmabuf_cdev_exit
	.section	.exitcall.exit,"aw",@progbits
	.p2align	3
__exitcall_dmabuf_cdev_exit:
	.xword	dmabuf_cdev_exit
	.size	__exitcall_dmabuf_cdev_exit, 8

	.type	__UNIQUE_ID_file213,@object     // @__UNIQUE_ID_file213
	.section	.modinfo,"a",@progbits
__UNIQUE_ID_file213:
	.asciz	"dmabuf_reclaim_dev.file=platform_source/basicplatform/drivers/dma-buf/dmabuf_reclaim_dev/dmabuf_reclaim_dev"
	.size	__UNIQUE_ID_file213, 108

	.type	__UNIQUE_ID_license214,@object  // @__UNIQUE_ID_license214
__UNIQUE_ID_license214:
	.asciz	"dmabuf_reclaim_dev.license=GPL v2"
	.size	__UNIQUE_ID_license214, 34

	.type	.L.str,@object                  // @.str
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str:
	.asciz	"\0013%s: dmabuf cdev ioctl error!\n"
	.size	.L.str, 32

	.type	.L__func__.dmabuf_reclaim_cdev_ioctl,@object // @__func__.dmabuf_reclaim_cdev_ioctl
.L__func__.dmabuf_reclaim_cdev_ioctl:
	.asciz	"dmabuf_reclaim_cdev_ioctl"
	.size	.L__func__.dmabuf_reclaim_cdev_ioctl, 26

	.type	.L.str.5,@object                // @.str.5
.L.str.5:
	.asciz	"\0016%s: HELLO KERNEL FOR DMA_REC CDEV!\n"
	.size	.L.str.5, 38

	.type	.L__func__.dmabuf_cdev_init,@object // @__func__.dmabuf_cdev_init
.L__func__.dmabuf_cdev_init:
	.asciz	"dmabuf_cdev_init"
	.size	.L__func__.dmabuf_cdev_init, 17

	.type	.L.str.6,@object                // @.str.6
.L.str.6:
	.asciz	"dmabuf"
	.size	.L.str.6, 7

	.type	dmabuf_cdev_init.__key,@object  // @dmabuf_cdev_init.__key
	.local	dmabuf_cdev_init.__key
	.comm	dmabuf_cdev_init.__key,1,1
	.type	.L.str.7,@object                // @.str.7
.L.str.7:
	.asciz	"dma_reclaim"
	.size	.L.str.7, 12

	.type	.Lg__usr1_hmos_for_chipset_src_increment_sourcecode_out_generic_generic_arm_64only_general_8425P_phone_standard_hongmeng_build_tmp_work_shared_sharedrepo_hm_ldk_nashvilleoh_git_platform_source_basicplatform_drivers_dma_buf_dmabuf_reclaim_dev_dmabuf_reclaim_dev__pauth_pac_globals,@object // @g__usr1_hmos_for_chipset_src_increment_sourcecode_out_generic_generic_arm_64only_general_8425P_phone_standard_hongmeng_build_tmp_work_shared_sharedrepo_hm_ldk_nashvilleoh_git_platform_source_basicplatform_drivers_dma_buf_dmabuf_reclaim_dev_dmabuf_reclaim_dev__pauth_pac_globals
	.section	.preinit_array,"awR",@preinit_array,unique,1
	.p2align	3
.Lg__usr1_hmos_for_chipset_src_increment_sourcecode_out_generic_generic_arm_64only_general_8425P_phone_standard_hongmeng_build_tmp_work_shared_sharedrepo_hm_ldk_nashvilleoh_git_platform_source_basicplatform_drivers_dma_buf_dmabuf_reclaim_dev_dmabuf_reclaim_dev__pauth_pac_globals:
	.xword	.L__pauth_pac_globals
	.size	.Lg__usr1_hmos_for_chipset_src_increment_sourcecode_out_generic_generic_arm_64only_general_8425P_phone_standard_hongmeng_build_tmp_work_shared_sharedrepo_hm_ldk_nashvilleoh_git_platform_source_basicplatform_drivers_dma_buf_dmabuf_reclaim_dev_dmabuf_reclaim_dev__pauth_pac_globals, 8

	.ident	"OHOS (BiSheng Mobile STD 203.2.0.B048) clang version 15.0.4 (llvm-project 911c6ef03e04)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym dmabuf_reclaim_cdev_ioctl
	.addrsig_sym dmabuf_cdev_exit
	.addrsig_sym dmabuf_cdev_init
	.addrsig_sym .L__pauth_pac_globals
	.addrsig_sym dmabuf_reclaim_fops
	.addrsig_sym __initcall__kmod_dmabuf_reclaim_dev__212_239_dmabuf_cdev_init6
	.addrsig_sym __exitcall_dmabuf_cdev_exit
	.addrsig_sym __UNIQUE_ID_file213
	.addrsig_sym __UNIQUE_ID_license214
	.addrsig_sym dmabuf_cdev_init.__key

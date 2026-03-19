	.arch armv8.5-a
	.build_version macos,  13, 0
	.text
	.align	2
	.p2align 5,,15
	.globl __ZNKSt5ctypeIcE8do_widenEc
	.weak_definition __ZNKSt5ctypeIcE8do_widenEc
__ZNKSt5ctypeIcE8do_widenEc:
LFB2347:
	mov	w0, w1
	ret
LFE2347:
	.section __TEXT,__text_startup,regular,pure_instructions
	.align	2
	.p2align 5,,15
	.globl _main
_main:
LFB11743:
	stp	x29, x30, [sp, -96]!
LCFI0:
	mov	x0, 8
	mov	x29, sp
LCFI1:
	stp	x19, x20, [sp, 16]
	stp	x21, x22, [sp, 32]
	stp	x23, x24, [sp, 48]
	stp	x25, x26, [sp, 64]
	str	x27, [sp, 80]
LCFI2:
	bl	__Znwm
	mov	x1, 4648277765399773184
	mov	x24, x0
	mov	x20, x0
	fmov	d31, x1
	mov	x1, 4608
	add	x2, x0, x1
	add	x1, x0, 192
	str	d31, [x0]
L4:
	mov	x0, x24
	.p2align 5,,15
L5:
	ldp	q2, q24, [x0, 32]
	ldp	q25, q23, [x1, 32]
	ldp	q31, q29, [x0]
	ldp	q30, q28, [x1]
	ldp	q21, q1, [x0, 64]
	fmul	v22.2d, v24.2d, v24.2d
	ldp	q20, q5, [x1, 64]
	fmul	v24.2d, v23.2d, v24.2d
	ldp	q17, q0, [x0, 96]
	fmul	v27.2d, v29.2d, v29.2d
	fmla	v22.2d, v2.2d, v2.2d
	ldp	q4, q3, [x1, 96]
	fmul	v29.2d, v28.2d, v29.2d
	fmla	v24.2d, v25.2d, v2.2d
	ldp	q26, q19, [x0, 128]
	fmla	v27.2d, v31.2d, v31.2d
	fmla	v29.2d, v30.2d, v31.2d
	fmla	v24.2d, v5.2d, v1.2d
	fmla	v22.2d, v1.2d, v1.2d
	ldp	q2, q1, [x1, 128]
	fmla	v29.2d, v20.2d, v21.2d
	fmla	v27.2d, v21.2d, v21.2d
	fmla	v24.2d, v0.2d, v3.2d
	fmla	v22.2d, v0.2d, v0.2d
	ldr	q0, [x1, 160]
	fmla	v29.2d, v4.2d, v17.2d
	fmla	v27.2d, v17.2d, v17.2d
	fmla	v24.2d, v19.2d, v1.2d
	fmla	v22.2d, v19.2d, v19.2d
	ldp	q7, q19, [x0, 160]
	add	x0, x0, 192
	fmla	v29.2d, v26.2d, v2.2d
	fmla	v27.2d, v26.2d, v26.2d
	fmla	v29.2d, v7.2d, v0.2d
	fmla	v27.2d, v7.2d, v7.2d
	ldr	q7, [x1, 176]
	fmla	v22.2d, v19.2d, v19.2d
	fmla	v24.2d, v7.2d, v19.2d
	fadd	v22.2d, v22.2d, v27.2d
	fadd	v24.2d, v24.2d, v29.2d
	ext	v27.16b, v22.16b, v22.16b, #8
	ext	v19.16b, v24.16b, v24.16b, #8
	fadd	v27.2d, v22.2d, v27.2d
	fadd	v19.2d, v19.2d, v24.2d
	fdiv	d27, d19, d27
	dup	v27.2d, v27.d[0]
	fmls	v30.2d, v27.2d, v31.2d
	str	q30, [x1]
	ldr	q30, [x0, -176]
	fmls	v28.2d, v27.2d, v30.2d
	str	q28, [x1, 16]
	ldr	q28, [x0, -160]
	fmls	v25.2d, v27.2d, v28.2d
	str	q25, [x1, 32]
	ldr	q25, [x0, -144]
	fmls	v23.2d, v27.2d, v25.2d
	str	q23, [x1, 48]
	ldr	q23, [x0, -128]
	fmls	v20.2d, v27.2d, v23.2d
	str	q20, [x1, 64]
	ldr	q20, [x0, -112]
	fmls	v5.2d, v27.2d, v20.2d
	str	q5, [x1, 80]
	ldr	q18, [x0, -96]
	fmls	v4.2d, v27.2d, v18.2d
	str	q4, [x1, 96]
	ldr	q16, [x0, -80]
	fmls	v3.2d, v27.2d, v16.2d
	str	q3, [x1, 112]
	ldr	q6, [x0, -64]
	fmls	v2.2d, v27.2d, v6.2d
	str	q2, [x1, 128]
	ldr	q21, [x0, -48]
	fmls	v1.2d, v27.2d, v21.2d
	str	q1, [x1, 144]
	ldr	q17, [x0, -32]
	fmls	v0.2d, v27.2d, v17.2d
	str	q0, [x1, 160]
	ldr	q26, [x0, -16]
	fmls	v7.2d, v27.2d, v26.2d
	str	q7, [x1, 176]
	cmp	x0, x1
	bne	L5
	add	x1, x0, 192
	cmp	x1, x2
	bne	L4
	mov	x26, 0
	adrp	x25, __ZSt4cout@GOTPAGE
	ldr	x25, [x25, __ZSt4cout@GOTPAGEOFF]
	adrp	x27, __ZNKSt5ctypeIcE8do_widenEc@GOTPAGE
	ldr	x27, [x27, __ZNKSt5ctypeIcE8do_widenEc@GOTPAGEOFF]
	cmp	x26, 23
	beq	L7
L21:
	mov	x0, 4416
	mov	x19, x20
	add	x23, x24, x0
	b	L8
	.p2align 2,,3
L13:
	add	x19, x19, 192
	cmp	x19, x23
	beq	L19
L8:
	ldp	q26, q25, [x20]
	ldp	q28, q0, [x20, 32]
	ldp	q27, q29, [x19, 192]
	ldp	q24, q23, [x19, 224]
	ldp	q21, q19, [x20, 64]
	ldp	q22, q20, [x19, 256]
	ldp	q17, q7, [x20, 96]
	fmul	v29.2d, v25.2d, v29.2d
	ldp	q18, q16, [x19, 288]
	fmul	v0.2d, v23.2d, v0.2d
	ldp	q5, q3, [x20, 128]
	fmla	v29.2d, v27.2d, v26.2d
	ldp	q6, q4, [x19, 320]
	fmla	v0.2d, v28.2d, v24.2d
	ldp	q1, q30, [x20, 160]
	fmla	v29.2d, v22.2d, v21.2d
	ldp	q2, q31, [x19, 352]
	fmla	v0.2d, v20.2d, v19.2d
	fmla	v29.2d, v18.2d, v17.2d
	fmla	v0.2d, v16.2d, v7.2d
	fmla	v29.2d, v6.2d, v5.2d
	fmla	v0.2d, v4.2d, v3.2d
	fmla	v29.2d, v2.2d, v1.2d
	fmla	v0.2d, v31.2d, v30.2d
	fadd	v0.2d, v0.2d, v29.2d
	faddp	d0, v0.2d
	fcvtzs	w0, d0
	cbz	w0, L13
	mov	x0, x25
	bl	__ZNSo9_M_insertIdEERSoT_
	mov	x22, x0
	ldr	x0, [x0]
	ldr	x0, [x0, -24]
	add	x0, x22, x0
	ldr	x21, [x0, 240]
	cbz	x21, L20
	ldrsb	w0, [x21, 56]
	cbz	w0, L10
	ldrsb	w1, [x21, 67]
L11:
	mov	x0, x22
	add	x19, x19, 192
	bl	__ZNSo3putEc
	bl	__ZNSo5flushEv
	cmp	x19, x23
	bne	L8
L19:
	add	x26, x26, 1
	add	x20, x20, 192
	cmp	x26, 23
	bne	L21
L7:
	ldr	x27, [sp, 80]
	mov	w0, 0
	ldp	x19, x20, [sp, 16]
	ldp	x21, x22, [sp, 32]
	ldp	x23, x24, [sp, 48]
	ldp	x25, x26, [sp, 64]
	ldp	x29, x30, [sp], 96
LCFI3:
	ret
L10:
LCFI4:
	mov	x0, x21
	bl	__ZNKSt5ctypeIcE13_M_widen_initEv
	ldr	x0, [x21]
	mov	w1, 10
	ldr	x2, [x0, 48]
	cmp	x2, x27
	beq	L11
	mov	x0, x21
	blr	x2
	mov	w1, w0
	b	L11
L20:
	bl	__ZSt16__throw_bad_castv
LFE11743:
	.section	__TEXT,__StaticInit,regular,pure_instructions
	.align	2
	.p2align 5,,15
__GLOBAL__sub_I_Integra.cpp:
LFB14106:
	adrp	x1, __ZStL8__ioinit@PAGE
	stp	x29, x30, [sp, -32]!
LCFI5:
	mov	x29, sp
LCFI6:
	add	x1, x1, __ZStL8__ioinit@PAGEOFF;
	mov	x0, x1
	str	x1, [x29, 24]
	bl	__ZNSt8ios_base4InitC1Ev
	adrp	x2, ___dso_handle@PAGE
	ldr	x1, [x29, 24]
	add	x2, x2, ___dso_handle@PAGEOFF;
	ldp	x29, x30, [sp], 32
LCFI7:
	adrp	x0, __ZNSt8ios_base4InitD1Ev@GOTPAGE
	ldr	x0, [x0, __ZNSt8ios_base4InitD1Ev@GOTPAGEOFF]
	b	___cxa_atexit
LFE14106:
	.zerofill __DATA,__bss,__ZStL8__ioinit,1,0
	.section __TEXT,__eh_frame,coalesced,no_toc+strip_static_syms+live_support
EH_frame1:
	.set L$set$0,LECIE1-LSCIE1
	.long L$set$0
LSCIE1:
	.long	0
	.byte	0x3
	.ascii "zR\0"
	.uleb128 0x1
	.sleb128 -8
	.uleb128 0x1e
	.uleb128 0x1
	.byte	0x10
	.byte	0xc
	.uleb128 0x1f
	.uleb128 0
	.align	3
LECIE1:
LSFDE1:
	.set L$set$1,LEFDE1-LASFDE1
	.long L$set$1
LASFDE1:
	.long	LASFDE1-EH_frame1
	.quad	LFB2347-.
	.set L$set$2,LFE2347-LFB2347
	.quad L$set$2
	.uleb128 0
	.align	3
LEFDE1:
LSFDE3:
	.set L$set$3,LEFDE3-LASFDE3
	.long L$set$3
LASFDE3:
	.long	LASFDE3-EH_frame1
	.quad	LFB11743-.
	.set L$set$4,LFE11743-LFB11743
	.quad L$set$4
	.uleb128 0
	.byte	0x4
	.set L$set$5,LCFI0-LFB11743
	.long L$set$5
	.byte	0xe
	.uleb128 0x60
	.byte	0x9d
	.uleb128 0xc
	.byte	0x9e
	.uleb128 0xb
	.byte	0x4
	.set L$set$6,LCFI1-LCFI0
	.long L$set$6
	.byte	0xd
	.uleb128 0x1d
	.byte	0x4
	.set L$set$7,LCFI2-LCFI1
	.long L$set$7
	.byte	0x93
	.uleb128 0xa
	.byte	0x94
	.uleb128 0x9
	.byte	0x95
	.uleb128 0x8
	.byte	0x96
	.uleb128 0x7
	.byte	0x97
	.uleb128 0x6
	.byte	0x98
	.uleb128 0x5
	.byte	0x99
	.uleb128 0x4
	.byte	0x9a
	.uleb128 0x3
	.byte	0x9b
	.uleb128 0x2
	.byte	0x4
	.set L$set$8,LCFI3-LCFI2
	.long L$set$8
	.byte	0xa
	.byte	0xde
	.byte	0xdd
	.byte	0xdb
	.byte	0xd9
	.byte	0xda
	.byte	0xd7
	.byte	0xd8
	.byte	0xd5
	.byte	0xd6
	.byte	0xd3
	.byte	0xd4
	.byte	0xc
	.uleb128 0x1f
	.uleb128 0
	.byte	0x4
	.set L$set$9,LCFI4-LCFI3
	.long L$set$9
	.byte	0xb
	.align	3
LEFDE3:
LSFDE5:
	.set L$set$10,LEFDE5-LASFDE5
	.long L$set$10
LASFDE5:
	.long	LASFDE5-EH_frame1
	.quad	LFB14106-.
	.set L$set$11,LFE14106-LFB14106
	.quad L$set$11
	.uleb128 0
	.byte	0x4
	.set L$set$12,LCFI5-LFB14106
	.long L$set$12
	.byte	0xe
	.uleb128 0x20
	.byte	0x9d
	.uleb128 0x4
	.byte	0x9e
	.uleb128 0x3
	.byte	0x4
	.set L$set$13,LCFI6-LCFI5
	.long L$set$13
	.byte	0xd
	.uleb128 0x1d
	.byte	0x4
	.set L$set$14,LCFI7-LCFI6
	.long L$set$14
	.byte	0xde
	.byte	0xdd
	.byte	0xc
	.uleb128 0x1f
	.uleb128 0
	.align	3
LEFDE5:
	.private_extern ___dso_handle
	.ident	"GCC: (Homebrew GCC 15.2.0_1) 15.2.0"
	.mod_init_func
_Mod.init:
	.align	3
	.xword	__GLOBAL__sub_I_Integra.cpp
	.subsections_via_symbols

	.file	"ap.c"
	.intel_syntax noprefix
	.text
	.p2align 4
	.globl	start
	.def	start;	.scl	2;	.type	32;	.endef
	.seh_proc	start
start:
	.seh_endprologue
	xor	r9d, r9d
	cmp	ecx, 1
	jle	.L1
	mov	r9d, 1
	cmp	ecx, 3
	jle	.L1
	mov	r9d, ecx
	and	r9d, 1
	je	.L1
	movsx	rax, ecx
	mov	edx, ecx
	imul	rax, rax, 1431655766
	sar	edx, 31
	shr	rax, 32
	sub	eax, edx
	lea	eax, [rax+rax*2]
	cmp	ecx, eax
	je	.L7
	cmp	ecx, 24
	jle	.L1
	mov	r8d, 5
	jmp	.L3
	.p2align 5
	.p2align 4,,10
	.p2align 3
.L13:
	add	r8d, 2
	mov	eax, r8d
	imul	eax, r8d
	cmp	eax, ecx
	jg	.L1
.L3:
	mov	eax, ecx
	cdq
	idiv	r8d
	test	edx, edx
	jne	.L13
.L7:
	xor	r9d, r9d
.L1:
	mov	eax, r9d
	ret
	.seh_endproc
	.ident	"GCC: (MinGW-W64 x86_64-ucrt-posix-seh, built by Brecht Sanders, r3) 14.2.0"

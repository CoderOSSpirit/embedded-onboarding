	.file	"example.c"
	.text
	.section .rdata,"dr"
.LC0:
	.ascii "Hello, world!\0"
.LC1:
	.ascii "The sum of 3 and 4 is: %d\12\0"
.LC2:
	.ascii "Debug mode is disabled.\0"
.LC3:
	.ascii "You provided %d argument(s):\12\0"
.LC4:
	.ascii "Argument %d: %s\12\0"
	.align 8
.LC5:
	.ascii "No additional arguments provided.\0"
	.text
	.globl	main
	.def	main;	.scl	2;	.type	32;	.endef
	.seh_proc	main
main:
	pushq	%rbp
	.seh_pushreg	%rbp
	movq	%rsp, %rbp
	.seh_setframe	%rbp, 0
	subq	$48, %rsp
	.seh_stackalloc	48
	.seh_endprologue
	movl	%ecx, 16(%rbp)
	movq	%rdx, 24(%rbp)
	call	__main
	leaq	.LC0(%rip), %rax
	movq	%rax, %rcx
	call	puts
	leaq	.LC1(%rip), %rax
	movl	$7, %edx
	movq	%rax, %rcx
	call	printf
	leaq	.LC2(%rip), %rax
	movq	%rax, %rcx
	call	puts
	cmpl	$1, 16(%rbp)
	jle	.L2
	movl	16(%rbp), %eax
	leal	-1(%rax), %edx
	leaq	.LC3(%rip), %rax
	movq	%rax, %rcx
	call	printf
	movl	$1, -4(%rbp)
	jmp	.L3
.L4:
	movl	-4(%rbp), %eax
	cltq
	leaq	0(,%rax,8), %rdx
	movq	24(%rbp), %rax
	addq	%rdx, %rax
	movq	(%rax), %rdx
	movl	-4(%rbp), %eax
	leaq	.LC4(%rip), %rcx
	movq	%rdx, %r8
	movl	%eax, %edx
	call	printf
	addl	$1, -4(%rbp)
.L3:
	movl	-4(%rbp), %eax
	cmpl	16(%rbp), %eax
	jl	.L4
	jmp	.L5
.L2:
	leaq	.LC5(%rip), %rax
	movq	%rax, %rcx
	call	puts
.L5:
	movl	$0, %eax
	addq	$48, %rsp
	popq	%rbp
	ret
	.seh_endproc
	.def	__main;	.scl	2;	.type	32;	.endef
	.ident	"GCC: (Rev7, Built by MSYS2 project) 16.2.0"
	.def	puts;	.scl	2;	.type	32;	.endef
	.def	printf;	.scl	2;	.type	32;	.endef

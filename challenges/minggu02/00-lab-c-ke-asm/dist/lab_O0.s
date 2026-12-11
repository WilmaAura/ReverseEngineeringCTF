	.file	"lab_asm.c"
	.intel_syntax noprefix
	.text
	.globl	"hitung_rumus"
	.type	"hitung_rumus", @function
"hitung_rumus":
.LFB0:
	.cfi_startproc
	push	rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	mov	rbp, rsp
	.cfi_def_cfa_register 6
	mov	DWORD PTR -20[rbp], edi
	mov	DWORD PTR -24[rbp], esi
	mov	DWORD PTR -28[rbp], edx
	mov	edx, DWORD PTR -20[rbp]
	mov	eax, DWORD PTR -24[rbp]
	add	eax, edx
	mov	DWORD PTR -8[rbp], eax
	mov	eax, DWORD PTR -8[rbp]
	add	eax, eax
	sub	eax, DWORD PTR -28[rbp]
	mov	DWORD PTR -4[rbp], eax
	mov	eax, DWORD PTR -4[rbp]
	pop	rbp
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE0:
	.size	"hitung_rumus", .-"hitung_rumus"
	.globl	"klasifikasi_nilai"
	.type	"klasifikasi_nilai", @function
"klasifikasi_nilai":
.LFB1:
	.cfi_startproc
	push	rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	mov	rbp, rsp
	.cfi_def_cfa_register 6
	mov	DWORD PTR -4[rbp], edi
	mov	DWORD PTR -8[rbp], esi
	mov	eax, DWORD PTR -4[rbp]
	cmp	eax, DWORD PTR -8[rbp]
	jle	.L4
	mov	eax, 1
	jmp	.L5
.L4:
	mov	eax, DWORD PTR -4[rbp]
	cmp	eax, DWORD PTR -8[rbp]
	jne	.L6
	mov	eax, 0
	jmp	.L5
.L6:
	mov	eax, -1
.L5:
	pop	rbp
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE1:
	.size	"klasifikasi_nilai", .-"klasifikasi_nilai"
	.globl	"jumlah_deret"
	.type	"jumlah_deret", @function
"jumlah_deret":
.LFB2:
	.cfi_startproc
	push	rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	mov	rbp, rsp
	.cfi_def_cfa_register 6
	mov	DWORD PTR -20[rbp], edi
	mov	DWORD PTR -8[rbp], 0
	mov	DWORD PTR -4[rbp], 1
	jmp	.L8
.L9:
	mov	eax, DWORD PTR -4[rbp]
	add	DWORD PTR -8[rbp], eax
	add	DWORD PTR -4[rbp], 1
.L8:
	mov	eax, DWORD PTR -4[rbp]
	cmp	eax, DWORD PTR -20[rbp]
	jle	.L9
	mov	eax, DWORD PTR -8[rbp]
	pop	rbp
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE2:
	.size	"jumlah_deret", .-"jumlah_deret"
	.section	.rodata
.LC0:
	.string	"Rumus       : %d\n"
.LC1:
	.string	"Klasifikasi : %d\n"
.LC2:
	.string	"Deret       : %d\n"
	.text
	.globl	"main"
	.type	"main", @function
"main":
.LFB3:
	.cfi_startproc
	push	rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	mov	rbp, rsp
	.cfi_def_cfa_register 6
	sub	rsp, 16
	mov	edx, 4
	mov	esi, 5
	mov	edi, 7
	call	"hitung_rumus"
	mov	DWORD PTR -12[rbp], eax
	mov	eax, DWORD PTR -12[rbp]
	mov	esi, 20
	mov	edi, eax
	call	"klasifikasi_nilai"
	mov	DWORD PTR -8[rbp], eax
	mov	edi, 5
	call	"jumlah_deret"
	mov	DWORD PTR -4[rbp], eax
	mov	eax, DWORD PTR -12[rbp]
	lea	rdx, .LC0[rip]
	mov	esi, eax
	mov	rdi, rdx
	mov	eax, 0
	call	"printf"@PLT
	mov	eax, DWORD PTR -8[rbp]
	lea	rdx, .LC1[rip]
	mov	esi, eax
	mov	rdi, rdx
	mov	eax, 0
	call	"printf"@PLT
	mov	eax, DWORD PTR -4[rbp]
	lea	rdx, .LC2[rip]
	mov	esi, eax
	mov	rdi, rdx
	mov	eax, 0
	call	"printf"@PLT
	mov	eax, 0
	leave
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE3:
	.size	"main", .-"main"
	.ident	"GCC: (GNU) 16.2.1 20261122"
	.section	.note.GNU-stack,"",@progbits

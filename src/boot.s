BITS 32

section .multiboot
	ALIGN 4
	DD 0x1BADB002
	DD 0x00000000
	DD -(0x1BADB002 + 0x00000000)

global start
global gdt_flush
extern kmain
extern setup_gdt

start:
	CLI
	MOV esp, stack_space
	CALL setup_gdt
	CALL kmain
	HLT

gdt_flush:
	MOV eax, [esp + 4]
	LGDT [eax]
	JMP 0x08:reload_segments

reload_segments:
	MOV ax, 0x10
	MOV ds, ax
	MOV es, ax
	MOV fs, ax
	MOV gs, ax
	MOV ax, 0x18
	MOV ss, ax
	RET

HaltKernel:
	CLI
	HLT
	JMP HaltKernel

section .bss
	RESB 4096
stack_space:

section .note.GNU-stack noalloc noexec nowrite progbits
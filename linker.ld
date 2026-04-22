OUTPUT_FORMAT(elf32-i386)
ENTRY(start)

PHDRS
{
	text PT_LOAD FLAGS(0x5); /* R + X */
	data PT_LOAD FLAGS(0x6); /* R + W */
}

SECTIONS
{
	. = 0x100000;

	/* Multiboot header - first 8KB for GRUB to find it */
	.multiboot : { *(.multiboot) } :text

	/* Executable code (and read-only data) */
	.text : { *(.text) *(.rodata*) } :text

	/* Initialized global variables */
	.data : { *(.data) } :data

	/* Uninitialized globals + stack */
	.bss : { *(.bss) *(COMMON) } :data
}
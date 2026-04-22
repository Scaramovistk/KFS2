#ifndef GDT_H
#define GDT_H

#include "stdint.h"

#define GDT_BASE_ADDRESS 0x00000800

struct gdtr
{
	uint16_t limit;
	uint32_t base;
} __attribute__((packed));

extern const uint64_t gdt_template[];
extern const uint16_t gdt_template_size;

void setup_gdt(void);
void gdt_flush(struct gdtr *descriptor);

#endif

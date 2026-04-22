#include "gdt.h"

const uint64_t gdt_template[] = {
	// Null descriptor
	0x0000000000000000ULL,
	// Kernel code (ring 0)
	0x00CF9A000000FFFFULL,
	// Kernel data
	0x00CF92000000FFFFULL,
	// Kernel stack
	0x00CF96000000FFFFULL,
	// User code (ring 3)
	0x00CFFA000000FFFFULL,
	// User data
	0x00CFF2000000FFFFULL,
	// User stack
	0x00CFF6000000FFFFULL
};

const uint16_t gdt_template_size = sizeof(gdt_template);

void setup_gdt(void)
{
	uint8_t		*destination;
	const uint8_t	*source;
	struct gdtr	descriptor;
	uint16_t	i;

	destination = (uint8_t *)GDT_BASE_ADDRESS;
	source = (const uint8_t *)gdt_template;
	i = 0;
	while (i < gdt_template_size)
	{
		destination[i] = source[i];
		i++;
	}
	descriptor.limit = gdt_template_size - 1;
	descriptor.base = GDT_BASE_ADDRESS;
	gdt_flush(&descriptor);
}

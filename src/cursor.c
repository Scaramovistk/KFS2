#include "kernel.h"

#define VGA_CTRL_PORT		0x3D4	// VGA index register (select which register to access)
#define VGA_DATA_PORT		0x3D5	// VGA data register (read/write selected register)
#define CURSOR_HIGH_BYTE	0x0E	// Cursor location high byte register
#define CURSOR_LOW_BYTE	0x0F	// Cursor location low byte register

extern uint16_t column;
extern uint16_t line;

static void write_cursor_position(uint16_t position) {
	uint8_t high_byte = (position >> 8) & 0xFF;
	uint8_t low_byte = position & 0xFF;

	outb(VGA_CTRL_PORT, CURSOR_HIGH_BYTE);
	outb(VGA_DATA_PORT, high_byte);
	outb(VGA_CTRL_PORT, CURSOR_LOW_BYTE);
	outb(VGA_DATA_PORT, low_byte);
}

void set_cursor(uint16_t x, uint16_t y) {
	if (x >= width)
		x = width - 1;
	if (y >= height)
		y = height - 1;

	column = x;
	line = y;
	write_cursor_position(y * width + x);
}
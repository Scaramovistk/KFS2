#include "kernel.h"

uint16_t column = 0;
uint16_t line = 0;
uint16_t* const vga = (uint16_t* const) vga_ptr;
const uint16_t defaultColor = (COLOR_BLUE << 8) | (COLOR_LIGHT_GREY << 12);
uint16_t currentColor = defaultColor;

static void clear_line(uint16_t y) {
	for (uint16_t x = 0; x < width; x++) {
		vga[y * width + x] = ' ' | defaultColor;
	}
}

void reset_screen() {
	line = 0;
	column = 0;
	currentColor = defaultColor;

	for (uint16_t y = 0; y < height; y++) {
		clear_line(y);
	}
	set_cursor(0, 0);
}

void set_text_color(uint8_t bg, uint8_t fg)
{
	currentColor = ((bg & 0xF) << 12) | ((fg & 0xF) << 8);
}

void reset_text_color(void)
{
	currentColor = defaultColor;
}

void scroll_screen() {
	for (uint16_t y = 1; y < height; y++) {
		for (uint16_t x = 0; x < width; x++) {
			vga[(y - 1) * width + x] = vga[y * width + x];
		}
	}
	clear_line(height - 1);
}

void handle_newline() {
	if (line < height - 2) {
		line++;
		column = 0;
	} else {
		scroll_screen();
		column = 0;
	}
	set_cursor(column, line);
}

void print_text(const char* str) {
	while (*str) {
		switch (*str) {
			case '\n':
				handle_newline();
				break;
			case '\r':
				column = 0;
				set_cursor(column, line);
				break;
			case '\t': {
				uint16_t tab_space = 4 - (column % 4);
				while (tab_space--) {
					vga[line * width + column++] = ' ' | currentColor;
				}
				set_cursor(column, line);
				break;
			}
			default:
				if (column == width) {
					handle_newline();
				}
				vga[line * width + column++] = *str | currentColor;
				set_cursor(column, line);
				break;
		}
		str++;
	}
}

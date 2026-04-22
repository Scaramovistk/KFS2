#ifndef VGA_H
#define VGA_H

#include "stdint.h"

#define vga_ptr			0xB8000
#define width			80
#define height			25

#define COLOR_BLACK			0x0
#define COLOR_BLUE			0x1
#define COLOR_GREEN			0x2
#define COLOR_CYAN			0x3
#define COLOR_RED			0x4
#define COLOR_MAGENTA		0x5
#define COLOR_BROWN			0x6
#define COLOR_LIGHT_GREY	0x7
#define COLOR_DARK_GREY		0x8
#define COLOR_LIGHT_BLUE	0x9
#define COLOR_LIGHT_GREEN	0xA
#define COLOR_LIGHT_CYAN	0xB
#define COLOR_LIGHT_RED		0xC
#define COLOR_LIGHT_MAGENTA	0xD
#define COLOR_YELLOW		0xE
#define COLOR_WHITE			0xF

extern uint16_t column;
extern uint16_t line;

void reset_screen(void);
void scroll_screen(void);
void handle_newline(void);
void print_text(const char* str);
void set_text_color(uint8_t bg, uint8_t fg);
void reset_text_color(void);

#endif
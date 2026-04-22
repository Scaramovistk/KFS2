#include "kernel.h"

#define NUM_SCREENS 5
#define VGA_SIZE (width * height)

static uint16_t screen_buffers[NUM_SCREENS][VGA_SIZE];
static uint16_t screen_column[NUM_SCREENS];
static uint16_t screen_line[NUM_SCREENS];
static uint8_t current_screen = 0;

extern uint16_t column;
extern uint16_t line;
extern uint16_t* const vga;
extern uint16_t currentColor;

void init_screens(void)
{
	for (int s = 0; s < NUM_SCREENS; s++) {
		screen_column[s] = 0;
		screen_line[s] = 0;
		for (int i = 0; i < VGA_SIZE; i++) {
			screen_buffers[s][i] = ' ' | currentColor;
		}
	}
	current_screen = 0;
}

static void screen_memcpy(uint16_t *dest, uint16_t *src, uint32_t count)
{
	for (uint32_t i = 0; i < count; i++) {
		dest[i] = src[i];
	}
}

void switch_screen(uint8_t screen)
{
	if (screen >= NUM_SCREENS || screen == current_screen)
		return;
	
	screen_memcpy(screen_buffers[current_screen], vga, VGA_SIZE);
	screen_column[current_screen] = column;
	screen_line[current_screen] = line;
	
	screen_memcpy(vga, screen_buffers[screen], VGA_SIZE);
	column = screen_column[screen];
	line = screen_line[screen];
	
	set_cursor(column, line);
	
	current_screen = screen;
}

uint8_t get_current_screen(void)
{
	return current_screen;
}

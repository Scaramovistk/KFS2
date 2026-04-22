#include "kernel.h"

#define SCANCODE_BACKSPACE	0x0E
#define SCANCODE_LEFT_SHIFT	0x2A
#define SCANCODE_RIGHT_SHIFT	0x36
#define SCANCODE_SPACE		0x39
#define SCANCODE_F1		0x3B
#define SCANCODE_F5		0x3F
#define SCANCODE_RELEASE	0x80
#define KBD_STATUS_PORT		0x64
#define KBD_DATA_PORT		0x60
#define KBD_OUTPUT_BUFFER_FULL	0x01

static int shift = 0;

static char scancode_to_ascii[128] = {
	0, 27, '1','2','3','4','5','6','7','8','9','0','-','=', '\b',
	'\t', 'q','w','e','r','t','y','u','i','o','p','[',']','\n', 0,
	'a','s','d','f','g','h','j','k','l',';','\'','`', 0, '\\',
	'z','x','c','v','b','n','m',',','.','/', 0, '*', 0, ' ',
	0,0,0,0,0,0,0,0,0,0,0, 0, 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
};

static char scancode_shift[128] = {
	0, 0, '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', 0,
	0, 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n',
	0, 'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~',
	0, '|', 'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0, '*', 0, ' ', 0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
};

static uint8_t read_scancode(void)
{
	while (!(inb(KBD_STATUS_PORT) & KBD_OUTPUT_BUFFER_FULL)) {}
	return inb(KBD_DATA_PORT);
}

static void handle_backspace(void)
{
	extern uint16_t column;
	extern uint16_t line;
	extern uint16_t* const vga;
	extern uint16_t currentColor;
	
	if (column > 0 && shell_backspace()) {
		column--;
		vga[line * width + column] = ' ' | currentColor;
		set_cursor(column, line);
	}
}

void keyboard_handler(void)
{
	uint8_t scancode = read_scancode();

	if (scancode < SCANCODE_RELEASE)
	{
		if (scancode == SCANCODE_LEFT_SHIFT || scancode == SCANCODE_RIGHT_SHIFT) {
			shift = 1;
		}
		else if (scancode == SCANCODE_BACKSPACE) {
			handle_backspace();
		}
		else if (scancode >= SCANCODE_F1 && scancode <= SCANCODE_F5) {
			switch_screen(scancode - SCANCODE_F1);
		}
		else if (scancode <= SCANCODE_SPACE) {
			char c;
			if (shift)
				c = scancode_shift[scancode];
			else
				c = scancode_to_ascii[scancode];
			
			if (c != 0) {
				shell_handle_char(c);
			}
		}
	}
	else
	{
		uint8_t release_code = scancode - SCANCODE_RELEASE;
		if (release_code == SCANCODE_LEFT_SHIFT || release_code == SCANCODE_RIGHT_SHIFT) {
			shift = 0;
		}
	}
}

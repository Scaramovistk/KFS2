#include "kernel.h"

void kmain(void);

void kmain(void) {
	reset_screen();
	init_screens();

	printk_color(COLOR_WHITE, COLOR_BLACK, "42\n");
	printk("\n");
	printk("Welcome to Kernel From Scratch\n");
	printk_color(COLOR_BLACK, COLOR_GREEN, "=====================================\n");
	printk("\n");
	printk_color(COLOR_CYAN, COLOR_LIGHT_BLUE, "Features:\n");
	printk("  - VGA text mode with colors\n");
	printk("  - Scroll support\n");
	printk("  - Cursor support\n");
	printk("  - Keyboard input\n");
	printk("  - Multiple screens (F1-F5)\n");
	printk("\n");
	printk("Press F1-F5 to switch between screens.\n");
	printk("Type on your keyboard to test input...\n");
	printk_color(COLOR_DARK_GREY, COLOR_GREEN, "=====================================\n");
	print_kernel_stack();
	shell_init();

	while (1) {
		keyboard_handler();
	}
}
#include "kernel.h"

#define SHELL_BUFFER_SIZE 128
#define KBD_STATUS_PORT 0x64
#define KBD_INPUT_BUFFER_FULL 0x02
#define KBD_RESET_COMMAND 0xFE
#define ASCII_PRINTABLE_MIN 32
#define ASCII_PRINTABLE_MAX 126

static char shell_buffer[SHELL_BUFFER_SIZE];
static uint32_t shell_length = 0;

static void shell_print_prompt(void)
{
	printk("\n> ");
}

static uint32_t get_esp(void)
{
	uint32_t esp;

	__asm__ volatile ("mov %%esp, %0" : "=r"(esp));
	return (esp);
}

static uint32_t get_ebp(void)
{
	uint32_t ebp;

	__asm__ volatile ("mov %%ebp, %0" : "=r"(ebp));
	return (ebp);
}

void print_kernel_stack(void)
{
	uint32_t esp;
	uint32_t ebp;
	uint32_t *stack;

	esp = get_esp();
	ebp = get_ebp();
	stack = (uint32_t *)esp;

	printk_color(COLOR_BLACK, COLOR_YELLOW, "\nKernel stack dump:\n");
	printk("  ESP = 0x%x\n", esp);
	printk("  EBP = 0x%x\n", ebp);

	for (uint32_t *addr = stack; (uint32_t)addr <= ebp; addr++)
	{
		printk("  @ 0x%x => 0x%x\n", (uint32_t)addr, *addr);
	}
}

static void shell_halt(void)
{
	printk("Halting kernel...\n");
	__asm__ volatile ("cli");
	while (1)
		__asm__ volatile ("hlt");
}

static void shell_reboot(void)
{
	printk("Rebooting...\n");
	while (inb(KBD_STATUS_PORT) & KBD_INPUT_BUFFER_FULL)
	{
	}
	outb(KBD_STATUS_PORT, KBD_RESET_COMMAND);
	shell_halt();
}

static void execute_command(const char *command)
{
	if (command[0] == '\0')
		return;
	if (ft_strcmp(command, "help") == 0)
	{
		printk("Commands: help, stack, clear, halt, reboot\n");
		return;
	}
	if (ft_strcmp(command, "stack") == 0)
	{
		print_kernel_stack();
		return;
	}
	if (ft_strcmp(command, "clear") == 0)
	{
		reset_screen();
		return;
	}
	if (ft_strcmp(command, "halt") == 0)
	{
		shell_halt();
		return;
	}
	if (ft_strcmp(command, "reboot") == 0)
	{
		shell_reboot();
		return;
	}
	printk("Unknown command: %s\n", (char *)command);
}

bool shell_backspace(void)
{
	if (shell_length == 0)
		return (false);
	shell_length--;
	shell_buffer[shell_length] = '\0';
	return (true);
}

void shell_handle_char(char c)
{
	if (c == '\n')
	{
		print_char('\n');
		shell_buffer[shell_length] = '\0';
		execute_command(shell_buffer);
		shell_length = 0;
		shell_buffer[0] = '\0';
		shell_print_prompt();
		return;
	}
	if (c < ASCII_PRINTABLE_MIN || c > ASCII_PRINTABLE_MAX)
		return;
	if (shell_length >= SHELL_BUFFER_SIZE - 1)
		return;
	shell_buffer[shell_length++] = c;
	shell_buffer[shell_length] = '\0';
	print_char(c);
}

void shell_init(void)
{
	shell_length = 0;
	shell_buffer[0] = '\0';
	printk("\nMini shell ready. Type 'help'.\n");
	shell_print_prompt();
}

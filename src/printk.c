#include "kernel.h"

static int	handle_format_specifier(va_list args, char specifier)
{
	int	count = 0;

	switch (specifier)
	{
		case 'c':
			count = print_char(va_arg(args, int));
			break;
		case 's':
			count = print_string(va_arg(args, char *));
			break;
		case 'p':
			count = print_pointer(va_arg(args, void *));
			break;
		case 'd':
		case 'i':
			count = print_int(va_arg(args, int));
			break;
		case 'u':
			count = print_unsigned_int(va_arg(args, unsigned int));
			break;
		case 'x':
			count = print_hex(va_arg(args, unsigned int));
			break;
		case 'X':
			count = print_hex_upper(va_arg(args, unsigned int));
			break;
		case '%':
			count = print_char('%');
			break;
	}
	return (count);
}

static int	vprintk(const char *format, va_list args)
{
	int			total_count = 0;
	uint32_t	i;

	for (i = 0; format[i] != '\0'; i++)
	{
		if (format[i] == '%')
		{
			i++;
			total_count += handle_format_specifier(args, format[i]);
		}
		else
			total_count += print_char(format[i]);
	}
	return (total_count);
}

int	printk(const char *format, ...)
{
	va_list	args;
	int		result;

	va_start(args, format);
	result = vprintk(format, args);
	va_end(args);
	return (result);
}

int	printk_color(uint8_t bg, uint8_t fg, const char *format, ...)
{
	va_list	args;
	int		result;

	set_text_color(bg, fg);
	va_start(args, format);
	result = vprintk(format, args);
	va_end(args);
	reset_text_color();
	return (result);
}

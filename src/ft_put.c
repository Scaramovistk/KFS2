#include "kernel.h"

int to_upper(int c) {
	if (c >= 'a' && c <= 'z') {
		return c - ('a' - 'A');
	}
	return c;
}

int print_char(int c) {
	char str[2] = {(char)c, '\0'};
	print_text(str);
	return 1;
}

int print_string(char* str) {
	if (!str) {
		return print_string("(null)");
	}

	int count = 0;
	while (*str) {
		count += print_char(*str++);
	}
	return count;
}

int print_int(int num) {
	long n = num;
	int count = 0;

	if (n < 0) {
		count += print_char('-');
		n = -n;
	}

	if (n > 9) {
		count += print_int(n / 10);
	}
	count += print_char((n % 10) + '0');

	return count;
}

int print_unsigned_int(unsigned int num) {
	if (num > 9) {
		return print_unsigned_int(num / 10) + print_char((num % 10) + '0');
	}
	return print_char(num + '0');
}

int print_hex(unsigned long num) {
	if (num > 15) {
		return print_hex(num / 16) + print_char(HEX[num % 16]);
	}
	return print_char(HEX[num % 16]);
}

int print_hex_upper(unsigned long num) {
	if (num > 15) {
		return print_hex_upper(num / 16) + print_char(to_upper(HEX[num % 16]));
	}
	return print_char(to_upper(HEX[num % 16]));
}

int print_pointer(void* ptr) {
	if (!ptr) {
		return print_string("(nil)");
	}

	int count = print_string("0x");
	count += print_hex((unsigned long)ptr);
	return count;
}

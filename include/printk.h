#ifndef PRINTK_H
#define PRINTK_H

#ifndef HEX
#define HEX "0123456789abcdef"
#endif

int printk(const char *str, ...);

int print_char(int c);
int print_string(char *str);
int print_pointer(void *ptr);
int print_int(int nbr);
int print_unsigned_int(unsigned int nbr);
int print_hex_upper(unsigned long nb);
int print_hex(unsigned long nb);
int to_upper(int c);

#endif
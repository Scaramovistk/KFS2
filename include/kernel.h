#ifndef KERNEL_H
#define KERNEL_H

#include "stdint.h"
#include "stdarg.h"
#include "vga.h"

#ifndef HEX
#define HEX "0123456789abcdef"
#endif

void set_cursor(uint16_t x, uint16_t y);

uint8_t inb(uint16_t port);
void outb(uint16_t port, uint8_t value);

void keyboard_handler(void);
bool shell_backspace(void);
void shell_handle_char(char c);
void shell_init(void);
void print_kernel_stack(void);

void init_screens(void);
void switch_screen(uint8_t screen);
uint8_t get_current_screen(void);

void *ft_memset(void *s, int c, uint32_t n);
size_t ft_strlen(const char *s);
int ft_strcmp(const char *s1, const char *s2);

int print_char(int c);
int print_string(char* str);
int print_int(int num);
int print_unsigned_int(unsigned int num);
int print_hex(unsigned long num);
int print_hex_upper(unsigned long num);
int print_pointer(void* ptr);
int to_upper(int c);

int printk(const char* format, ...);
int printk_color(uint8_t bg, uint8_t fg, const char* format, ...);

#endif
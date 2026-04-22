#ifndef UTILS_H
#define UTILS_H

#include "stdint.h"

void *ft_memset(void *s, int c, uint32_t n);
size_t ft_strlen(const char *s);
int ft_strcmp(const char *s1, const char *s2);

void keyboard_handler(void);

void init_screens(void);
void switch_screen(uint8_t screen);
uint8_t get_current_screen(void);

#endif
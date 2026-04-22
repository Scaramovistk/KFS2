#include "kernel.h"

uint8_t inb(uint16_t port)
{
	uint8_t value;

	__asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
	return (value);
}

void outb(uint16_t port, uint8_t value)
{
	__asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

void	*ft_memset(void *s, int c, uint32_t n)
{
	uint32_t		i = 0;
	unsigned char	*d;

	d = (unsigned char *)s;
	while (i < n) {
		d[i] = (unsigned char)c;
		i++;
	}
	return (s);
}

size_t	ft_strlen(const char *s)
{
	size_t len = 0;
	while (s[len])
		len++;
	return len;
}

int	ft_strcmp(const char *s1, const char *s2)
{
	while (*s1 && *s1 == *s2) {
		s1++;
		s2++;
	}
	return (unsigned char)*s1 - (unsigned char)*s2;
}
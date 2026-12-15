#include <lib/string.h>

#include <stdint.h>
#include <stddef.h>

void *memcpy(void *restrict dest, const void *restrict src, size_t n)
{
	uint8_t *d = dest;
	const uint8_t *s = src;

	while (n--)
		*d++ = *s++;

	return dest;
}

size_t strlen(const char *s)
{
	size_t n = 0;

	while (s[n]) n++;

	return n;
}

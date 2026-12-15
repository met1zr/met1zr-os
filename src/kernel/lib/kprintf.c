#include "drivers/vga.h"
#include <lib/kprintf.h>

#include <stdarg.h>

char *dtoa(int decimal, char *dest)
{
	int count = 0;
	int negative = 0;

	if (decimal < 0)
	{
		negative = 1;
		decimal *= -1;
	}

	while (decimal != 0)
	{
		dest[count] = '0' + decimal % 10;
		decimal /= 10;

		count++;
	}

	if (negative) dest[count++] = '-';

	for (int i = 0; i < count / 2; i++)
	{
		char temp = dest[i];
		dest[i] = dest[count - i - 1];
		dest[count - i - 1] = temp;
	}

	dest[count] = '\0';

	return dest;
}

char *dtox(unsigned int hexadecimal, char *dest)
{
	int count = 0;
	
	char hex_code[] = "0123456789ABCDEF";

	while (hexadecimal != 0)
	{
		dest[count] = hex_code[hexadecimal % 16];
		hexadecimal /= 16;

		count++;
	}

	for (int i = 0; i < count / 2; i++)
	{
		char temp = dest[i];
		dest[i] = dest[count - i - 1];
		dest[count - i - 1] = temp;
	}

	dest[count] = '\0';

	return dest;
}

void kprintf(const char *fmt, ...)
{
	va_list ap;
	va_start(ap, fmt);

	while (*fmt)
	{
		if (*fmt != '%')
		{
			vga_putc(*fmt++);
			continue;
		}

		fmt++;

		switch (*fmt) 
		{
			case 'c':
				{
					vga_putc(va_arg(ap, int));
					break;
				}
			case 's':
				{
					vga_puts(va_arg(ap, char*));
					break;
				}
			case 'd':
				{
					char buffer[12];
					dtoa(va_arg(ap, int), buffer);
					vga_puts(buffer);
					break;
				}
			case 'x':
				{
					char buffer[9];
					dtox(va_arg(ap, int), buffer);
					vga_puts("0x");
					vga_puts(buffer);
					break;
				}
		}

		fmt++;
	}

	va_end(ap);
}

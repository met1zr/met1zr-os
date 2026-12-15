#include "drivers/vga.h"
#include <lib/kprintf.h>
#include <lib/string.h>

#include <stdarg.h>
#include <stdint.h>

void dtoa(int decimal, char *dest)
{
	int count = 0;
	int negative = 0;

	if (decimal == 0)
	{
		dest[0] = '0';
		dest[1] = '\0';

		return;
	}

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

	return;
}

void dtox(unsigned int hexadecimal, char *dest)
{
	int count = 0;
	
	char hex_code[] = "0123456789ABCDEF";

	if (hexadecimal == 0)
	{
		dest[0] = '0';
		dest[1] = '\0';

		return;
	}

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

	return;
}

static void put_padded(const char *s, int width, char pad)
{
	int len = (int)strlen(s);

	if (pad == '0' && *s == '-')
	{
		vga_putc('-');
		s++;
		len--;
		width--;
	}

	for (int i = len; i < width; i++)
		vga_putc(pad);

	vga_puts(s);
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

		char pad = ' ';

		if (*fmt == '0') 
		{
			pad = '0';
			fmt++;
		}

		int width = 0;
		while (*fmt >= '0' && *fmt <= '9')
			width = width * 10 + (*fmt++ - '0');

		switch (*fmt) 
		{
			case 'c':
				{
					char buffer[2] = { (char)va_arg(ap, int), '\0' };
					put_padded(buffer, width, ' ');
					break;
				}
			case 's':
				{
					put_padded(va_arg(ap, char*), width, ' ');
					break;
				}
			case 'd':
				{
					char buffer[12];
					dtoa(va_arg(ap, int), buffer);
					put_padded(buffer, width, pad);
					break;
				}
			case 'x':
				{
					char buffer[9];
					dtox(va_arg(ap, unsigned int), buffer);
					put_padded(buffer, width, pad);
					break;
				}
			case '%':
				{
					vga_putc('%');
					break;
				}
			case '\0':
				{
					va_end(ap);
					return;
				}
		}

		fmt++;
	}

	va_end(ap);
}

void boot_log_ok(char *msg)
{
	uint8_t curr_fg = vga_currcolor() & 0x0F;

	vga_setfg(VGA_COLOR_GREEN);
	kprintf("[ OK ]");
	vga_setfg(curr_fg);
	kprintf(" : %s\n", msg);

	return;
}

void boot_log_error(char *msg)
{
	uint8_t curr_fg = vga_currcolor() & 0x0F;

	vga_setfg(VGA_COLOR_RED);
	kprintf("[ ERROR ]");
	vga_setfg(curr_fg);
	kprintf(" : %s\n", msg);
	
	return;
}

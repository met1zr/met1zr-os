#include <drivers/vga.h>
#include <lib/string.h>

#include <stdint.h>
#include <stddef.h>

#define VGA_COLUMNS 80
#define VGA_ROWS    25
#define VGA_MEMORY  ((volatile uint16_t *)0xB8000)
#define VGA_CRTC_INDEX 0x3D4
#define VGA_CRTC_DATA  0x3D5

static size_t cursor_x = 0;
static size_t cursor_y = 0;

static uint8_t color = VGA_COLOR_WHITE | (VGA_COLOR_BLACK << 4);

void vga_setcolor(uint8_t fg, uint8_t bg)
{
	color = fg | (bg << 4);
	
	return;
}

void vga_setfg(uint8_t fg)
{
	color = (color & 0xF0) | fg;
}

void vga_setbg(uint8_t bg)
{
	color = (color & 0x0F) | bg << 4;
}

uint8_t vga_currcolor(void)
{
	return color;
}

void vga_clear(void)
{
	for (int index = 0; index < VGA_ROWS * VGA_COLUMNS; index++)
	{
		VGA_MEMORY[index] = (' ' | color << 8);
	}

	cursor_x = 0;
	cursor_y = 0;

	return;
}

void vga_scroll(void)
{
	for (int row = 1; row < VGA_ROWS; row++) 
		memcpy((void*)&VGA_MEMORY[(row - 1) * VGA_COLUMNS], (void*)&VGA_MEMORY[row * VGA_COLUMNS] , VGA_COLUMNS);
	
	for (int col = 0; col < VGA_COLUMNS; col++)
		VGA_MEMORY[(VGA_ROWS - 1) * VGA_COLUMNS + col] = (' ' | color << 8);

	cursor_x = VGA_ROWS - 1;
	cursor_y = 0;

	return;
}

void vga_putc(char c)
{
	if (c == '\n')
	{
		cursor_x++;
		cursor_y = 0;
	
		return;
	}

	if (c == '\t')
	{
		cursor_y = (cursor_y + 4) & ~3;
		if (cursor_y >= VGA_COLUMNS)
		{
			cursor_x++;
			cursor_y = 0;
		}
		return;
	}

	if (cursor_y == VGA_COLUMNS)
	{
		cursor_x++;
		cursor_y = 0;
	}

	if (cursor_x == VGA_ROWS)
	{
		vga_scroll();
	}

	int index = VGA_COLUMNS * cursor_x + cursor_y;
	VGA_MEMORY[index] = c | (color << 8);

	cursor_y++;

	return;
}

void vga_puts(const char *s)
{
	while (*s != '\0')
	{
		vga_putc(*s);
		s++;
	}

	return;
}

#include <stdint.h>
#include <drivers/vga.h>
#include <cpu/gdt.h>
#include <lib/kprintf.h>

#define MULTIBOOT2_MAGIC 0x36D76289

void kernel_main(uint32_t magic, void *mb_info)
{
	(void)mb_info;

	/* Check boot magic*/
	if (magic != MULTIBOOT2_MAGIC)
	{
		vga_clear();
		vga_puts("GRUB ERROR!\n");
		return;
	}

	vga_setcolor(VGA_COLOR_YELLOW, VGA_COLOR_BLUE);
	vga_clear();

	vga_puts("GRUB OK!\n");
	gdt_init();

	kprintf("%c %s %d %x\n", 'H', "Hello", 14, 14312);

	return;
}

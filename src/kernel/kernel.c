#include <stdint.h>
#include <drivers/vga.h>
#include <cpu/gdt.h>
#include <cpu/idt.h>
#include <lib/kprintf.h>

#define MULTIBOOT2_MAGIC 0x36D76289

void kernel_main(uint32_t magic, void *mb_info)
{
	(void)mb_info;
	
	vga_setcolor(VGA_COLOR_YELLOW, VGA_COLOR_BLUE);
	vga_clear();

	kprintf("MULTIBOOT MAGIC : %x\n", magic);

	/* Check boot magic*/
	if (magic != MULTIBOOT2_MAGIC)
	{
		vga_clear();
		vga_puts("GRUB ERROR!\n");
		return;
	}

	vga_puts("GRUB OK!\n");

	gdt_init();
	idt_init();

	vga_setfg(VGA_COLOR_WHITE);
	vga_setbg(VGA_COLOR_RED);

	__asm__ volatile ("int3");

	volatile int zero = 0;
	volatile int x = 10/zero;

	return;
}

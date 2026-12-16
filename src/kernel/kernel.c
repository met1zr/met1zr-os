#include <stdint.h>
#include <drivers/vga.h>
#include <drivers/pic.h>
#include <cpu/gdt.h>
#include <cpu/idt.h>
#include <cpu/io.h>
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
		boot_log_error("GRUB ERROR");
		return;
	}

	boot_log_ok("GRUB OK");

	gdt_init();
	idt_init();
	pic_remap();

	__asm__ volatile ("sti");
	pic_unmask(1);

	for(;;) ;

	return;
}

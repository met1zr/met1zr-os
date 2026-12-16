#include <drivers/pic.h>
#include <cpu/io.h>
#include <lib/kprintf.h>

void pic_remap(void)
{
	// ICW1: start initialization, ICW4 will follow
	outb(PIC1_CMD, 0x11);  io_wait();
	outb(PIC2_CMD, 0x11);  io_wait();

	// ICW2: vector offsets (this is the actual "remap")
	outb(PIC1_DATA, PIC1_OFFSET);  io_wait();   // master → 32
	outb(PIC2_DATA, PIC2_OFFSET);  io_wait();   // slave  → 40

	// ICW3: tell them how they're wired together
	outb(PIC1_DATA, 0x04);  io_wait();   // master: slave is on IRQ2 (bit 2 = 0000 0100)
	outb(PIC2_DATA, 0x02);  io_wait();   // slave: my cascade identity is 2

	// ICW4: 8086 mode
	outb(PIC1_DATA, 0x01);  io_wait();
	outb(PIC2_DATA, 0x01);  io_wait();

	// Mask everything for now (1 = disabled)
	outb(PIC1_DATA, 0xFF);
	outb(PIC2_DATA, 0xFF);

	boot_log_ok("PIC REMAPPED");
}

void pic_send_eoi(uint8_t irq)
{
	if (irq >= 8)
		outb(PIC2_CMD, 0x20);   // slave first
	outb(PIC1_CMD, 0x20);       // master always
}

void pic_mask(uint8_t irq)
{
	uint16_t port = (irq < 8) ? PIC1_DATA : PIC2_DATA;
	uint8_t  bit  = irq % 8;
	outb(port, inb(port) | (1 << bit));      // set bit = disable
}

void pic_unmask(uint8_t irq)
{
	uint16_t port = (irq < 8) ? PIC1_DATA : PIC2_DATA;
	uint8_t  bit  = irq % 8;
	outb(port, inb(port) & ~(1 << bit));     // clear bit = enable
}

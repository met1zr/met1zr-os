#include <cpu/isr.h>
#include <cpu/io.h>
#include <drivers/pic.h>
#include <lib/kprintf.h>
#include <stdint.h>

static const char *exception_names[32] = {
	"Divide Error",         "Debug",
	"NMI",                  "Breakpoint",
	"Overflow",             "Bound Range Exceeded",
	"Invalid Opcode",       "Device Not Available",
	"Double Fault",         "Coprocessor Segment Overrun",
	"Invalid TSS",          "Segment Not Present",
	"Stack-Segment Fault",  "General Protection Fault",
	"Page Fault",           "Reserved",
	"x87 FPU Error",        "Alignment Check",
	"Machine Check",        "SIMD Floating-Point",
	"Virtualization",       "Control Protection",
	"Reserved",             "Reserved",
	"Reserved",             "Reserved",
	"Reserved",             "Reserved",
	"Hypervisor Injection", "VMM Communication",
	"Security Exception",   "Reserved"
};

static const char *irq_names[16] = {
	"Timer (PIT)",          "Keyboard",
	"Cascade (slave PIC)",  "COM2",
	"COM1",                 "LPT2 / Sound",
	"Floppy Disk",          "LPT1 / Spurious",
	"RTC (Real-Time Clock)","ACPI / Free",
	"Free",                 "Free",
	"PS/2 Mouse",           "FPU / Coprocessor",
	"Primary ATA",          "Secondary ATA / Spurious"
};

void isr_handler(struct regs *r)
{
	if (r->int_no < 32)
	{
		kprintf("EXCEPTION: %s  vec=0x%02x  err=0x%08x  eip=0x%08x\n",
	  exception_names[r->int_no], r->int_no, r->err_code, r->eip);

		if (r->int_no == 3)
			return;

		for (;;)
			__asm__ volatile ("cli; hlt");
	}

	if (r->int_no >= 32 && r->int_no < 48)
	{
		uint8_t irq = r->int_no - 32;

		kprintf("IRQ %d: %s\n", irq, irq_names[irq]);

		if (irq == 1)
		{
			uint8_t scancode = inb(0x60);
			kprintf("Scancode : 0x%02x\n", scancode);
		}

		pic_send_eoi(irq);

		return;
	}

	kprintf("Unhandled interrupt 0x%02x\n", r->int_no);
}

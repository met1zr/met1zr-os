#include <cpu/isr.h>
#include <lib/kprintf.h>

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

	kprintf("Unhandled interrupt 0x%02x\n", r->int_no);
}

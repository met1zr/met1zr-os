#include <cpu/idt.h>

static struct idt_entry idt[256];
static struct idt_ptr   idtp;

void idt_set_gate(uint8_t n, uint32_t handler, uint16_t sel, uint8_t flags) {
	idt[n].offset_low  = handler & 0xFFFF;
	idt[n].offset_high = (handler >> 16) & 0xFFFF;
	idt[n].selector    = sel;
	idt[n].zero        = 0;
	idt[n].type_attr   = flags;
}

void idt_init(void) {
	idtp.limit = sizeof(idt) - 1;	
	idtp.base  = (uint32_t)&idt;
	__asm__ volatile ("lidt %0" : : "m"(idtp));
}

#include <cpu/idt.h>
#include <lib/kprintf.h>

extern void     idt_flush(struct idt_ptr *ptr);
extern uint32_t isr_table[256];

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
	for (int i = 0; i < 256; i++)
		idt_set_gate(i, isr_table[i], 0x08, 0x8E);
	
	idtp.limit = sizeof(idt) - 1;	
	idtp.base  = (uint32_t)&idt;
	idt_flush(&idtp);

	boot_log_ok("IDT LOADED!");
}

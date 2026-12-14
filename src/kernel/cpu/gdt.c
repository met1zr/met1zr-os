#include <cpu/gdt.h>

#include <stdint.h>
#include <drivers/vga.h>

extern void gdt_flush(struct gdt_ptr *ptr);

static struct gdt_entry gdt[6];
static struct gdt_ptr gdtr;

static void gdt_set_entry(int i, uint32_t base, uint32_t limit, uint8_t access, uint8_t flags)
{
	gdt[i].limit_low   = limit & 0xFFFF;
	gdt[i].base_low    = base & 0xFFFF;
	gdt[i].base_mid    = (base >> 16) & 0xFF;
	gdt[i].access      = access;
	gdt[i].granularity = ((limit >> 16) & 0x0F) | ((flags & 0x0F) << 4);
	gdt[i].base_high   = (base >> 24) & 0xFF;
}

void gdt_init(void)
{
	gdt_set_entry(0, 0, 0,       0,    0);    // null
	gdt_set_entry(1, 0, 0xFFFFF, 0x9A, 0xC);  // kernel code
	gdt_set_entry(2, 0, 0xFFFFF, 0x92, 0xC);  // kernel data
	gdt_set_entry(3, 0, 0xFFFFF, 0xFA, 0xC);  // user code
	gdt_set_entry(4, 0, 0xFFFFF, 0xF2, 0xC);  // user data

	gdtr.limit = sizeof(gdt) - 1;
	gdtr.base  = (uint32_t)&gdt;

	gdt_flush(&gdtr);

	vga_puts("GDT OK!\n");
}

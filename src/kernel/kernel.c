#include <stdint.h>

#define MULTIBOOT2_MAGIC 0x36D76289

void kernel_main(uint32_t magic, void *mb_info)
{
	(void)mb_info;

	/* Check boot magic*/
	if (magic != MULTIBOOT2_MAGIC) {
		return;
	}
}

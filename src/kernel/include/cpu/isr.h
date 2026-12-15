#ifndef ISR_H
#define ISR_H

#include <stdint.h>

struct regs {
	uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax;
	uint32_t int_no, err_code;
	uint32_t eip, cs, eflags;
}	__attribute__((packed));

#endif

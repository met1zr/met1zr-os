#ifndef PIC_H
#define PIC_H

#include <stdint.h>

#define PIC1_CMD   0x20
#define PIC1_DATA  0x21
#define PIC2_CMD   0xA0
#define PIC2_DATA  0xA1

#define PIC1_OFFSET 0x20   // IRQ 0–7  → vectors 32–39
#define PIC2_OFFSET 0x28   // IRQ 8–15 → vectors 40–47

void pic_remap(void);
void pic_send_eoi(uint8_t irq);
void pic_mask(uint8_t irq);
void pic_unmask(uint8_t irq);

#endif

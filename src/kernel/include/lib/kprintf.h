#ifndef KPRINTF_H
#define KPRINTF_H

void kprintf(const char *fmt, ...);

void boot_log_ok(char *msg);
void boot_log_error(char *msg);

#endif

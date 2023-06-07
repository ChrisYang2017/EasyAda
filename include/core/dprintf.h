#ifndef DPRINTF_H
#define DPRINTF_H

#include <plat/config.h>
#include <stdlib/stdarg.h>
#include <stdlib/stdint.h>
#include <stdlib/stddef.h>

extern unsigned char dprintf_regs_index;

static char *fmt_d(char *buf, char *bufend, int64_t value, char long_flag);
static char *fmt_x(char *buf, char *bufend, uint64_t value, int X);
static char *fmt_s(char *buf, char *bufend, const char *s);

int vsnprintf(char *buf, size_t size, const char *fmt, va_list ap);
int debug_printf(const char *fmt, ...);
#define dprintf(...) (void)debug_printf(__VA_ARGS__)

void print_line(void);
void set_available_lock_flag(int val);

#endif

#ifndef __UART_H__
#define __UART_H__

#include <plat/device.h>
#include <stdlib/stdint.h>
#include <tools/macros.h>

void uart_init(unsigned int clk);
char uart_getchar(void);
void uart_putchar(const char c);
#endif

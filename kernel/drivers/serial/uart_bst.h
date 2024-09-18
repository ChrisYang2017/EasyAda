#ifndef __UART_BST_H__
#define __UART_BST_H__

#include <plat/device.h>
#include <stdlib/stdint.h>
#include <tools/macros.h>

void serial_init(unsigned int clk);
char serial_getchar(void);
void serial_putchar(const char c);
#endif

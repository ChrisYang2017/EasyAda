#ifndef __UART_H__
#define __UART_H__

#include <plat/device.h>
#include <stdlib/stdint.h>
#include <tools/macros.h>

#define BIT(x) (1 << (x))
#define MU_IO 0x00
/* When DLAB=1, MU_IIR is a baud rate register.
 * Otherwise IRQ enable */
#define MU_IIR 0x04
#define MU_IER 0x08
#define MU_LCR 0x0C
#define MU_MCR 0x10
#define MU_LSR 0x14
#define MU_MSR 0x18
#define MU_SCRATCH 0x1C
#define MU_CNTL 0x20

#define MU_LSR_TXIDLE BIT(6)

void uart_init(unsigned int clk);
char uart_getchar(void);
void uart_putchar(const char c);
#endif

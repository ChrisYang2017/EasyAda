#include <plat/uart.h>

#define UART_REG(mmio, x) ((volatile uint32_t *)((mmio) + (x)))

void uart_putchar(const char c)
{
	volatile void *mmio = (void *)DEVICE_VBASE_UART + 0x5040;
	while (!(*UART_REG(mmio, MU_LSR) & MU_LSR_TXIDLE))
		;
	*UART_REG(mmio, MU_IO) = (c & 0xff);
}

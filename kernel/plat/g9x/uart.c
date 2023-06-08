#include <plat/uart.h>

static DW_APB_UART_uart_TypeDef *uart1 =
	(DW_APB_UART_uart_TypeDef *)DEVICE_VBASE_UART;
void uart_putchar(const char c)
{
	while (1 != ((uart1->LSR.THRE)))
		;
	uart1->THR.THR8 = c;
}

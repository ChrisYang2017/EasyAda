#include "uart_bst.h"

#define UART_TX  0
#define UART_RX  0
#define UART_LSR 5

#define UART_LSR_THRE 0x20 /* Transmit-hold-register empty */
#define UART_LSR_TEMT 0x40 /* Transmitter empty */
#define BOTH_EMPTY    (UART_LSR_TEMT | UART_LSR_THRE)

#define UART_REG(mmio, x) ((volatile uint32_t *)((mmio) + (x)))

void serial_putchar(const char c)
{
    volatile unsigned int *mmio = (void *)DEVICE_VBASE_UART;
    *UART_REG(mmio, UART_TX)    = (c & 0xff);
    while (!(*UART_REG(mmio, UART_LSR) & BOTH_EMPTY)) {
        ;
    }
}

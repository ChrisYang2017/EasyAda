cmake_minimum_required(VERSION 3.7.2)

add_sources(
    DEP "UART_PL011"
    CFILES kernel/drivers/serial/uart_pl011.c
)

add_sources(
    DEP "UART_RPI4B"
    CFILES kernel/drivers/serial/uart_rpi4b_mini.c
)


add_sources(
    DEP "UART_G9X"
    CFILES kernel/drivers/serial/uart_g9x.c
)


add_sources(
    DEP "UART_BSTA1000"
    CFILES kernel/drivers/serial/uart_bst.c
)

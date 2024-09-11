/*
 * Copyright (c) 2024 iSOFT INFRASTRUCTURE SOFTWARE CO., LTD.
 * easyAda is licensed under Mulan PubL v2.
 * You can use this software according to the terms and conditions of the Mulan PubL v2.
 * You may obtain a copy of Mulan PubL v2 at:
 *          http://license.coscl.org.cn/MulanPubL-2.0
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
 * EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
 * MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
 * See the Mulan PubL v2 for more details.
 */

#ifndef __UART_RPI4B_H__
#define __UART_RPI4B_H__

#include <plat/device.h>
#include <stdlib/stdint.h>
#include <tools/macros.h>

#define BIT(x) (1 << (x))
#define MU_IO  0x00
/* When DLAB=1, MU_IIR is a baud rate register.
 * Otherwise IRQ enable */
#define MU_IIR     0x04
#define MU_IER     0x08
#define MU_LCR     0x0C
#define MU_MCR     0x10
#define MU_LSR     0x14
#define MU_MSR     0x18
#define MU_SCRATCH 0x1C
#define MU_CNTL    0x20

#define MU_LSR_TXIDLE BIT(6)

void serial_init(unsigned int clk);
char serial_getchar(void);
void serial_putchar(const char c);
#endif

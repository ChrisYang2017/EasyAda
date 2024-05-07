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

#ifndef __IRQN_H__
#define __IRQN_H__

enum exception_numbers {
    IRQN_SGI0  = 0,
    IRQN_SGI1  = 1,
    IRQN_SGI2  = 2,
    IRQN_SGI3  = 3,
    IRQN_SGI4  = 4,
    IRQN_SGI5  = 5,
    IRQN_SGI6  = 6,
    IRQN_SGI7  = 7,
    IRQN_SGI8  = 8,
    IRQN_SGI9  = 9,
    IRQN_SGI10 = 10,
    IRQN_SGI11 = 11,
    IRQN_SGI12 = 12,
    IRQN_SGI13 = 13,
    IRQN_SGI14 = 14,
    IRQN_SGI15 = 15,

    IRQN_TIMER0 = 30,
    IRQN_UART13 = 125,
    IRQN_COUNT,
};

#endif

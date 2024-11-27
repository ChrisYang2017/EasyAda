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

#ifndef CORTEX_A55_EXCEPTION_H
#define CORTEX_A55_EXCEPTION_H

#include <arch/cpu.h>
#include <hal/interrupt_ctrl.h>

static inline unsigned int exception_current_irq(void)
{
    return interrupt_acknowledge();
}

static inline void exception_disable_irq(unsigned int irq)
{
    interrupt_irq_disable(irq);
}

static inline void exception_enable_irq(unsigned int irq)
{
    interrupt_irq_enable(irq);
}

static inline void exception_finish(unsigned int irq)
{
    interrupt_irq_finish(irq);
}

#endif

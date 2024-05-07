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
#include <arch/driver/gic_v2.h>

static inline unsigned int exception_current_irq(void)
{
    return arm_gic_acknowledge_interrupt();
}

static inline void exception_disable_irq(unsigned int irq)
{
    gicv2_int_disable(irq);
}

static inline void exception_enable_irq(unsigned int irq)
{
    gicv2_int_enable(irq);
}

static inline void exception_finish(unsigned int irq)
{
    unsigned int cpu = current_cpu();

    arm_gic_end_of_interrupt(cpu, irq);
}

#endif

#ifndef CORTEX_A55_EXCEPTION_H
#define CORTEX_A55_EXCEPTION_H

#include <arch/cortex-a55/cpu.h>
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

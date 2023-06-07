#include <plat/uart.h>
#include <arch/cortex-a55/exception.h>
#include <arch/armv8-a/regs.h>
#include <core/dprintf.h>
#include <core/interrupt.h>
#include <core/schedule.h>


void irq_traps_entry(context_t *context)
{
	unsigned int irq = exception_current_irq();

	irq_handler_entry(irq);
	context_restore_current();
}

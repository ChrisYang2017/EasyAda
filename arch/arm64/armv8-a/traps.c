#include "dprintf.h"
#include "exception.h"
#include "interrupt.h"
#include "regs.h"
#include "schedule.h"
#include "uart.h"
void irq_traps_entry(context_t *context)
{
	unsigned int irq = exception_current_irq();

	irq_handler_entry(irq);
	context_restore_current();
}
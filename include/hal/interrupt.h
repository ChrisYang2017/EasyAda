#ifndef HALINTERRUPT_H
#define HALINTERRUPT_H
#include <stdlib/stdint.h>

void interrupt_init_controller(void);
void interrupt_init_local_controller(void);
void interrupt_sgi_trigger(unsigned int id, int security, unsigned int filter, unsigned char cpulist);
uint32_t interrupt_acknowledge(void);
void interrupt_irq_enable(uint32_t irqn);
void interrupt_irq_disable(uint32_t irqn);
void interrupt_irq_ack(unsigned int irqn);
void interrupt_irq_finish(unsigned int irqn);

#endif

#ifndef INTERRUPT_H
#define INTERRUPT_H

#include <core/notification.h>
#include <core/handler.h>

notification_t *irq_register(unsigned int irq);
void irq_unregister(notification_t *ntfn);

void irq_prepare_wait(notification_t *ntfn);

void irq_ack_enable(notification_t *ntfn);

void irq_handler_entry(unsigned int irq);
void irq_handler_init(void);

void BOOTONLY irq_setup_handler(unsigned int irq, handler_t handler);
void BOOTONLY irq_clean_handler(unsigned int irq);

#endif

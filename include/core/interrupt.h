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

#ifndef INTERRUPT_H
#define INTERRUPT_H

#include <core/notification.h>
#include <core/handler.h>

notification_t *irq_register(unsigned int irq);
void            irq_unregister(notification_t *ntfn);

void irq_prepare_wait(notification_t *ntfn);

void irq_ack_enable(notification_t *ntfn);

void irq_handler_entry(unsigned int irq);
void irq_handler_init(void);

void BOOTONLY irq_setup_handler(unsigned int irq, handler_t handler);
void BOOTONLY irq_clean_handler(unsigned int irq);

#endif

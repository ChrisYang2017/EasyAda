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

#ifndef CAPS_IRQ_H
#define CAPS_IRQ_H

#include <core/interrupt.h>
#include <caps/capability.h>

void cap_irqc_init(capability_t *cap);

void cap_irqh_init(capability_t *cap, notification_t *ntfn);

void cap_irqc_dispatcher(capability_t *cap, unsigned long tag, unsigned long cptr, unsigned long irqn, unsigned long m0,
                         unsigned long m1, unsigned long m2, unsigned long m3);

void cap_irqh_dispatcher(capability_t *cap, unsigned long tag, unsigned long m0, unsigned long m1, unsigned long m2,
                         unsigned long m3, unsigned long m4, unsigned long m5);

#endif

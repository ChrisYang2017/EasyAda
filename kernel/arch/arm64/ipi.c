/*
 * Copyright (c) 2024-2025 iSOFT INFRASTRUCTURE SOFTWARE CO., LTD.
 * easyAda is licensed under Mulan PubL v2.
 * You can use this software according to the terms and conditions of the Mulan PubL v2.
 * You may obtain a copy of Mulan PubL v2 at:
 *          http://license.coscl.org.cn/MulanPubL-2.0
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
 * EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
 * MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
 * See the Mulan PubL v2 for more details.
 */

#include <plat/config.h>
#include <arch/utils.h>
#include <hal/interrupt_ctrl.h>
#include <core/schedule.h>
#include <core/smp.h>
#include <core/interrupt.h>
#include <core/schedule.h>
#include <core/task.h>
#include <core/timer.h>
#include <core/ipi.h>

int32_t send_ipi_all_mode(uint32_t action, uint32_t cpu, ipi_data_t *data, uint64_t timeout_ms)
{
    return 0;
}

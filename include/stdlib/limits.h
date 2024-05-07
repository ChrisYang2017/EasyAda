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

#ifndef LIMITS_H
#define LIMITS_H

#include <plat/config.h>

#ifdef CONFIG_ARCH_32

#define INT_MAX (2147483647)
#define INT_MIN (-2147483648)

#define WORD_BITS  (32)
#define WORD_SHIFT (5)

#else    // CONFIG_ARCH_64

#define INT_MAX (2147483647)
#define INT_MIN (-2147483648)

#define WORD_BITS  (64)
#define WORD_SHIFT (6)

#endif    // CONFIG_ARCH_32

#endif

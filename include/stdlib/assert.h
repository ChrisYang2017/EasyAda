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

#ifndef STDLIB_ASSERT_H
#define STDLIB_ASSERT_H

#include <plat/config.h>
#include <core/dprintf.h>

#ifdef CONFIG_DEBUG

#ifdef assert
#undef assert
#endif

#define assert(x)                                                 \
    do {                                                          \
        if (!(x)) {                                               \
            dprintf(#x " failed at %s.%d\n", __FILE__, __LINE__); \
            while (1)                                             \
                ;                                                 \
        }                                                         \
    } while (0)

#else
#define assert(x)
#endif

#define assert_param(x) assert(x)

#endif

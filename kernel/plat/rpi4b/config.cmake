#[[
 * Copyright (c) 2024 iSOFT INFRASTRUCTURE SOFTWARE CO., LTD.
 * easyAda is licensed under Mulan PubL v2.
 * You can use this software according to the terms and conditions of the Mulan PubL v2.
 * You may obtain a copy of Mulan PubL v2 at:
 *          http://license.coscl.org.cn/MulanPubL-2.0
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
 * EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
 * MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
 * See the Mulan PubL v2 for more details.
]]

cmake_minimum_required(VERSION 3.7.2)

declare_platform(rpi4b PlatformRPI4B PLAT_RPI4B KernelArchARM)

if(PlatformRPI4B)
    set(KernelArmCortexA57 ON)
    set(ArmCortexA53 ON)
    set(UART_RPI4B ON)
endif()

add_sources(
    DEP "PlatformRPI4B"
    CFILES 
        kernel/plat/rpi4b/device.c
        kernel/arch/arm64/gic_v2.c
)

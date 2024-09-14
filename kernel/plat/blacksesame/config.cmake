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

declare_platform(blacksesame PlatformBSTA1000 PLAT_BST_A1000 KernelArchARM)

if(PlatformBSTA1000)
    config_set(UartBsta1000 UART_BSTA1000 ON)
    config_set(ArmCortexA55 ARCH_CORTEXA55 ON)
    config_set(DriverGicV2 DRIVER_GIC_V2 ON)

endif()

add_sources(
    DEP "PlatformBSTA1000"
    CFILES 
        kernel/plat/blacksesame/device.c
        kernel/arch/arm64/gic_v2.c
)

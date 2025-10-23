#[[
 * Copyright (c) 2025 iSOFT INFRASTRUCTURE SOFTWARE CO., LTD.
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

declare_platform(rk3588 PlatformRK3588 PLAT_RK3588 KernelArchARM)

if(PlatformRK3588)
    config_set(UartRk3588 UART_RK3588 ON)
    config_set(ArmCortexA55 ARCH_CORTEXA55 ON)
    config_set(DriverGicV3 DRIVER_GIC_V3 ON)

endif()

add_sources(
    DEP "PlatformRK3588"
    CFILES
        kernel/plat/rk3588/device.c
        kernel/arch/arm64/gic_v3.c
)

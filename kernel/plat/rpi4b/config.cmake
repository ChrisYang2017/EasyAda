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

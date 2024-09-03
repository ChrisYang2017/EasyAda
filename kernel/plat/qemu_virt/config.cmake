cmake_minimum_required(VERSION 3.7.2)

declare_platform(qemu_virt PlatformQEMUVirt PLAT_QEMU_VIRT KernelArchARM)

if(PlatformQEMUVirt)
    #set(KernelArchARM "KernelArchARM")
    set(UART_PL011 "KernelArchARM")
    set(ArmCortexA53 ON)

endif()



add_sources(
    DEP "PlatformQEMUVirt"
    CFILES 
        kernel/plat/qemu_virt/device.c
        kernel/arch/arm64/gic_v2.c
)

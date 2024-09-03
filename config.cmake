cmake_minimum_required (VERSION 3.7.2)
set(configure_string "")
include(helpers.cmake)
set(KernelPlatformFind OFF)

file(GLOB result ${CMAKE_CURRENT_LIST_DIR}/kernel/plat/*/config.cmake)
list(SORT result)
foreach(file ${result})
    include("${file}")
endforeach()

if(NOT KernelPlatformFind) 
    message(FATAL_ERROR "Unsupported Platform")
endif()

config_choice(
    KernelArch
    ARCH
    "Architecture to use when building the kernel"
    "arm64;KernelArchARM;ARCH_ARM"
)

config_choice(KernelPlatform PLAT "Select the platform" ${kernel_platforms})

config_option(kernelSMP SMP "SMP supported" DEFAULT ON)
config_option(TESTVIRT TESTE "SMP supported" DEFAULT ON DEPENDS  PlatformQEMUVirt)
config_string(TESTRPB4B TESTSTR "test" DEFAULT "test rpi4b" DEPENDS  PlatformRPI4B)


write_autoconfig("${CMAKE_CURRENT_LIST_DIR}/include/generated/autoconf.h"  "${configure_string}")

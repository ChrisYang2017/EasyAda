
ifeq ($(ROOT_DIR),)
  $(error "ROOT_DIR: empty")
endif

include $(ROOT_DIR)/.config

ifeq ($(CONFIG_DEBUG_BUILD),y)
    CFLAGS += -g
endif

ifeq ($(CONFIG_ARCH_ARM64),y)
  ARCH := arm64
else
  $(warning "Unsupported Archtecture!")
endif
export ARCH

ifeq (${CONFIG_ARMV8_A},y)
  ARMV := armv8-a
  CFLAGS += -march=${ARMV}
  export ARMV
else
  $(warning "Unkown ARM Architecture Version!")
endif

ifeq (${CONFIG_CPU_CORTEX_A53},y)
  CPU := cortex-a53
else ifeq (${CONFIG_CPU_CORTEX_A55},y)
  CPU := cortex-a55
else
  $(warning "Unkown CPU!")
endif


# platform
ifeq ($(CONFIG_PLAT_G9X),y)
  PLAT := g9x
  OFORMAT := elf64-littleaarch64
else ifeq ($(CONFIG_PLAT_RK3566),y)
  PLAT := rk3566
  OFORMAT := elf64-littleaarch64
else
  $(warning "Unsupported Platform!")
endif

export CPU
export ARCH
export PLAT
export OFORMAT
export CFLAGS

# messages formats
ifeq (${V},1)
  Q :=
  quiet_make :=
else
  Q :=@
  quiet_make := -s
endif
export Q

ukernel:

# default args
MAKE        := make --no-print-directory
export MAKE

# by platform
platforms := $(patsubst plat/%/defconfig, %, $(wildcard plat/*/defconfig))
.PHONY: ${platforms}
${platforms}:
	${Q}if [ -f .config ]; then make distclean; fi
	${Q}cp -v $(patsubst %,plat/%/defconfig,$@) .config
	${Q}mkdir -p include/generated
	${Q}cp -v $(patsubst %,plat/%/autoconf.h,$@) include/generated/autoconf.h

.config:
	$(Q)echo "support platforms are $(platforms)"
	@false

# layout
ROOT_DIR := $(shell pwd)
OUTDIR  = $(ROOT_DIR)/output
K_OUTDIR  = $(OUTDIR)/kernel

export ROOT_DIR
export K_OUTDIR

# toolchains
CROSS_COMPILE ?= aarch64-none-elf-

CC := ${CROSS_COMPILE}gcc
LD := ${CROSS_COMPILE}ld

export CC
export LD

# cflags
CFLAGS := -fasm -ffreestanding -ffunction-sections -fdata-sections -Wall -nostdinc -g -Wno-unused-function
LDFLAGS := -nostdlib

export LDFLAGS
export LDSCRIPT

-include $(ROOT_DIR)/.config

# setup debug or optimization options
ifeq (${CONFIG_DEBUG_BUILD}, y)
  CFLAGS += -g
endif

ifeq (${CONFIG_ARCH_ARM64},y)
  ARCH := arm64
else
  $(warning "Unsupported Archtecture!")
endif

export ARCH

ifeq (${CONFIG_ARMV8_A},y)
  ARMV := armv8-a
else
  $(warning "Unkown ARM Architecture Version!")
endif
CFLAGS += -march=${ARMV}

export ARMV

ifeq (${CONFIG_CPU_CORTEX_A53},y)
  CPU := cortex-a53
else ifeq (${CONFIG_CPU_CORTEX_A55},y)
  CPU := cortex-a55
else
  $(warning "Unkown CPU!")
endif

export CPU

CFLAGS += -mcpu=cortex-a53

# CFLAGS done
export CFLAGS

# platform
ifeq (${CONFIG_PLAT_G9X},y)
  PLAT := g9x
  OFORMAT := elf64-littleaarch64
else
  $(warning "Unsupported Platform!")
endif

export PLAT
export OFORMAT

# header
INCLUDES := -I${ROOT_DIR}/include

# <uapi/xxx.h>
INCLUDES += -I${ROOT_DIR}

# include/arch/*
INCLUDES += -I${ROOT_DIR}/include/arch/${ARCH}

# include/plat/***/
INCLUDES +=  \
-I${ROOT_DIR}/include/                                                          \
-I${ROOT_DIR}/include/plat/${PLAT}                                              \
-I${ROOT_DIR}/include/arch/${ARCH}/${CPU}                                       \
-I${ROOT_DIR}/include/arch/${ARCH}/${ARMV}                                      \
-I${ROOT_DIR}/include/arch/${ARCH}/driver                                       \

export INCLUDES

-include build/${PLAT}/Makefile

ukernel : $(K_OUTDIR)
	$(Q)$(MAKE) -f ${ROOT_DIR}/Makefile.build.mk

$(K_OUTDIR)/kernel_linker.lds: plat/${PLAT}/kernel_linker.lds
	$(Q)echo " CPP     $@"
	${Q}${CC} -E -x c -P -Wp,-MD,$(K_OUTDIR)/kernel_linker.lds.dep,-MT,'kernel_linker.lds' ${CFLAGS} ${INCLUDES} -o $@ $<

$(K_OUTDIR): $(OUTDIR)
	$(Q)echo ' mkdir    $@'
	$(Q)-mkdir $@

$(OUTDIR):
	$(Q)echo ' mkdir    $@'
	$(Q)-mkdir $@

clean:
	$(Q)rm -fR $(OUTDIR)
	$(Q)echo " CLEAN   "

distclean: clean
	@rm -rf .config

.PHONY: clean distclean

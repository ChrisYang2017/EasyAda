ifeq (${V},1)
  Q :=
  quiet_make :=
else
  Q :=@
  quiet_make := -s
endif

export Q

# default args
MAKE        := make --no-print-directory $(quiet_make)
export MAKE

# layout
ROOT_DIR := $(shell pwd)
OUTDIR  = $(ROOT_DIR)/output
K_OUTDIR  = $(OUTDIR)/kernel
K_DIR = $(ROOT_DIR)

export ROOT_DIR
export K_OUTDIR
export K_DIR

CFLAGS := -fasm -ffreestanding -ffunction-sections -fdata-sections -Wall -nostdinc -g -Wno-unused-function
LDFLAGS := -nostdlib

CROSS_COMPILE ?= aarch64-none-elf-
CC := ${CROSS_COMPILE}gcc
LD := ${CROSS_COMPILE}ld
AR := ${CROSS_COMPILE}ar
OBJCOPY := ${CROSS_COMPILE}objcopy
OBJDUMP := ${CROSS_COMPILE}objdump

export CC
export LD
export AR
export OBJDUMP
export OBJCOPY
export CFLAGS
export LDFLAGS

ifneq ("$(wildcard $(ROOT_DIR)/.config)","")
  include $(ROOT_DIR)/scripts/config.mk
else
  $(info "ignore config.mk")
endif

define check_empty
    ifeq ($$($(1)),)
        $$(error "$(1): empty")
    endif
endef

var_list = PLAT ARCH
$(foreach var_name,$(var_list),$(eval $(call check_empty,$(var_name))))


USER_INCLUDES := -I${ROOT_DIR}/include/uapi

# header
KERNEL_INCLUDES	:= \
		-I${ROOT_DIR}/include/arch/${ARCH}  \
		-I${ROOT_DIR}/include/plat/${PLAT}/plat  \
		-I${ROOT_DIR}/include/arch/${ARCH}/${CPU}  \
		-I${ROOT_DIR}/include/arch/${ARCH}/${ARMV}  \
		-I${ROOT_DIR}/include/arch/${ARCH}/driver  \
		-I${ROOT_DIR}/include  \
		$(USER_INCLUDES)

INCLUDES := $(KERNEL_INCLUDES)

export INCLUDES

# by platform
platforms := $(patsubst plat/%/defconfig, %, $(wildcard plat/*/defconfig))
.PHONY: ${platforms}_config
${platforms}_config:
	${Q}if [ -f .config ]; then make distclean; fi
	${Q}cp -v $(patsubst %_config,plat/%/defconfig,$@) .config
	${Q}mkdir -p include/generated
	${Q}cp -v $(patsubst %_config,plat/%/autoconf.h,$@) include/generated/autoconf.h

config:
	$(Q)echo "support platforms:"
	$(Q)for plat in "$(platforms)"; 	\
	do 					\
		echo " make $${plat}_config"; 	\
	done;

kernel : $(K_OUTDIR)
	$(Q)$(MAKE) -f ${ROOT_DIR}/scripts/Makefile.build.mk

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

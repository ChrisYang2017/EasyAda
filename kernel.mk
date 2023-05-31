
define check_empty
    ifeq ($$($(1)),)
        $$(error "$(1): empty")
    endif
endef

var_list = ROOT_DIR K_DIR K_OUTDIR ARCH CC LD AR OBJCOPY OBJDUMP PLAT OFORMAT CPU ARMV
$(foreach var_name,$(var_list),$(eval $(call check_empty,$(var_name))))

## TODO refine the path in C
export PLAT
export OFORMAT

# header
INCLUDES := -I${K_DIR}/include

# <uapi/xxx.h>
INCLUDES += -I${K_DIR}

# include/arch/*
INCLUDES += -I${K_DIR}/include/arch/${ARCH}

# include/plat/***/
INCLUDES +=  \
-I${K_DIR}/include/                                                          \
-I${K_DIR}/include/plat/${PLAT}                                              \
-I${K_DIR}/include/arch/${ARCH}/${CPU}                                       \
-I${K_DIR}/include/arch/${ARCH}/${ARMV}                                      \
-I${K_DIR}/include/arch/${ARCH}/driver                                       \

export INCLUDES

kernel : $(K_OUTDIR)
	$(Q)$(MAKE) -C ${K_DIR} -f ${ROOT_DIR}/scripts/Makefile.build.mk obj=kernel BUILD_DIR=$(K_OUTDIR)

$(K_OUTDIR)/kernel_linker.lds: plat/${PLAT}/kernel_linker.lds
	$(Q)echo " CPP     $@"
	${Q}${CC} -E -x c -P -Wp,-MD,$(K_OUTDIR)/kernel_linker.lds.dep,-MT,'kernel_linker.lds' ${CFLAGS} ${INCLUDES} -o $@ $<

$(K_OUTDIR):
	$(Q)-mkdir $@

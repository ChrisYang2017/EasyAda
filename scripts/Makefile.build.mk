
self      	:= ${ROOT_DIR}/scripts/Makefile.build.mk

-include ${ROOT_DIR}/.config

CONFIG_EXTRA_LD_LIBS:= -L $(shell dirname $(shell ${CC} -print-libgcc-file-name)) -lgcc

obj-y    :=
subdir-y        :=

ifeq ($(obj),)
obj := .
endif

kbuild-dir  := ${ROOT_DIR}/$(obj)

-include $(kbuild-dir)/Kbuild

__subdir-y  := $(patsubst %/,%,$(filter %/, $(obj-y)))
subdir-y    += $(strip $(__subdir-y))
subdir-y    := $(addprefix $(obj)/,$(subdir-y))
.PHONY      : $(subdir-y)

subdir_objs := $(foreach f,$(subdir-y),$(K_OUTDIR)/$(f)/built-in.o)

cur_objs    := $(filter-out %/, $(obj-y))
cur_objs    := $(addprefix $(K_OUTDIR)/$(obj)/,$(cur_objs))

build : $(K_OUTDIR)/$(obj) $(subdir-y) $(K_OUTDIR)/$(obj)/built-in.o
.PHONY : build

$(subdir-y):
	$(Q)$(MAKE) -f $(self) obj=$@

$(K_OUTDIR)/$(obj)/built-in.o : $(cur_objs) $(subdir_objs)
	$(Q)echo " LD      $@"
	${Q}${LD} --start-group $(filter %.o,$^) --end-group -Map=$@.map ${LDFLAGS} -r -o $@

$(K_OUTDIR)/$(obj)/%.o : $(obj)/%.c
	$(Q)echo ' CC      $@'
	${Q}${CC} ${CFLAGS} ${INCLUDES} -M -MF $@.dep -c $< -o $@
	${Q}${CC} ${CFLAGS} ${INCLUDES} -c $< -o $@

$(K_OUTDIR)/$(obj)/%.o : $(obj)/%.S
	$(Q)echo ' AS      $@'
	${Q}${CC} ${CFLAGS} ${INCLUDES} -M -MF $@.dep -c $< -o $@
	${Q}${CC} ${CFLAGS} ${INCLUDES} -c $< -o $@

$(K_OUTDIR)/$(obj):
	$(Q)echo ' mkdir   $@'
	$(Q)-mkdir $@

.PHONY : $(PHONY)

.PHONY: FORCE

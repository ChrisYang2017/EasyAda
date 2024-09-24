#include <plat/config.h>
ENTRY(_start);
OUTPUT_ARCH(aarch64);
OUTPUT_FORMAT("elf64-littleaarch64");


SECTIONS {

    . = LINK_CONFIG_KERNEL_VBASE;
    boot_start = .;
    boot_physic_start = .;

    .boot.physic :
    {
        *(.entry);
    }

    . = ALIGN(CONFIG_PAGE_SIZE);
    boot_physic_end = .;

    .boot :
    {
        *(.boot.physic);
        *(.boot);
    }

    . = ALIGN(CONFIG_PAGE_SIZE);
    .boot.data :
    {
        *(.boot.data);

    }
    boot_end = .;

    k_ro_start = .;
#ifdef CONFIG_BUILT_IN_SM
    .sm.text :
    {
        *(.vector.sm);
        *(.text.sm);
    }
#endif

    k_text_start = .;
    .text :
    {
        *(.vector);
        *(.text);
        *(.text.*);
    }
    . = ALIGN(CONFIG_PAGE_SIZE);
    k_text_end = .;


    rs_idle_start = .;
    .idle :
    {
        *.o(.idle)
    }
    . = ALIGN(CONFIG_PAGE_SIZE);
    rs_idle_end = .;

    k_ro_end = .;


    k_rw_start = .;

    k_data_start = .;
    .data :
    {
        *(.data);
        *(.data.*)
    }
    . = ALIGN(CONFIG_PAGE_SIZE);
    k_data_end = .;

    k_stack_start = .;
    .stack :
    {
        *(.stack);
    }
    . = ALIGN(CONFIG_PAGE_SIZE);
    k_stack_end = .;

    rs_idlestack_start = .;
    .idle_stack :
    {
        *.o(.idle_stack)
    }
    rs_idlestack_end = .;


    bss_start = .;
    .bss :
    {
        *(.bss);
        *(.bss.*)
    }
    bss_end = .;

    k_rw_end = .;


}


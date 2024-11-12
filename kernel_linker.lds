/*
 * Copyright (c) 2024 iSOFT INFRASTRUCTURE SOFTWARE CO., LTD.
 * easyAda is licensed under Mulan PubL v2.
 * You can use this software according to the terms and conditions of the Mulan PubL v2.
 * You may obtain a copy of Mulan PubL v2 at:
 *          http://license.coscl.org.cn/MulanPubL-2.0
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
 * EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
 * MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
 * See the Mulan PubL v2 for more details.
 */

#include <plat/config.h>
ENTRY(_start);
OUTPUT_ARCH(aarch64);
OUTPUT_FORMAT("elf64-littleaarch64");


SECTIONS {

    . = LINK_CONFIG_KERNEL_VBASE;
    boot_start = .;

    .boot :
    {
        *(.entry);
    }

    . = ALIGN(CONFIG_PAGE_SIZE);
    boot_end = .;

    k_ro_start = .;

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


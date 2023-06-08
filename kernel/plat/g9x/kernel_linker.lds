#include <plat/config.h>
ENTRY(_start);
OUTPUT_ARCH(aarch64);
OUTPUT_FORMAT("elf64-littleaarch64");

SECTIONS {
    
   . = LINK_CONFIG_EXEC_ADDR;
    k_ro_start = .;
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
    k_text_end = .;


    . = ALIGN(CONFIG_PAGE_SIZE);
    k_ro_end = .;
//--------------------------------rootserver_code-------------------------------------
    rs_ro_start = .;
    .rootserver :
    {
        *.o(.rootserver)
        
        *.o(.idle)
    }       
//-------------------------------kernel_data-------------------------------------------
    . = ALIGN(CONFIG_PAGE_SIZE);
    k_rw_start = .;         
    .idle_stack :
    {
        *.o(.idle_stack)
    } 
    . = ALIGN(CONFIG_PAGE_SIZE); 
    .rootserver_stack :
    {
        *.o(.rootserver_stack)
    }

    . = ALIGN(CONFIG_PAGE_SIZE);
    k_ro_shared_start = .;
    .rodata_shared :
    {
        *.o(.shared_ro)
    }
    . = ALIGN(CONFIG_PAGE_SIZE);
    k_ro_shared_end = .;
    rs_ro_end = .;
    rs_ro_size = rs_ro_end - rs_ro_start;
//-----------------------------------rootserver_code_end--------------------------------- 
   . = ALIGN(CONFIG_PAGE_SIZE);
    k_rodata_start = .;
    .rodata :
    {           
        *(.rodata);
        *(.rodata.*)
    }
    k_rodata_end = .;
    . = ALIGN(CONFIG_PAGE_SIZE);
    k_data_start = .;
    .data :
    {
        *(.data);
        *(.data.*)
    }
    k_data_end = .;

   . = ALIGN(CONFIG_PAGE_SIZE);  
    k_stack_start = .;
    .stack :
    {
        *(.stack);
    }
    k_stack_end = .;

    bss_start = .;
    .bss :
    {
        *(.bss);
        *(.bss.*)
    }
    bss_end = .;

    . = ALIGN(CONFIG_PAGE_SIZE);
    k_shared_start = .;
    .bss_shared :
    {
        *(.shared_bss);
    }
    . = ALIGN(CONFIG_PAGE_SIZE);
    k_shared_end = .;
   
    k_rw_end = .;
//--------------------------kernel_data_end----------------------------------

    
    
}


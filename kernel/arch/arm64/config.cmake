cmake_minimum_required(VERSION 3.7.2)


add_sources(
    DEP "KernelArchARM"
    PREFIX kernel/arch/arm64/
    CFILES
        context.c
        cpsr.c
        cpu.c
        exception_decode.c
        exception_fun.c
        generic_timers.c
        halt.c
        idle.c
        ipi.c
        pagetable.c
        traps.c
        scr.c 
    ASMFILES
        tools.S
        entry.S 
        atomic.S 
        exception.S 
        smc.S 
)


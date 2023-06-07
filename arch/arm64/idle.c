
#include <core/dprintf.h>

#include <arch/idle.h>
#include <arch/cortex-a55/cpu.h>

void __attribute__((section(".idle"))) idle(void)
{
	while (1) {
		;
	}
}

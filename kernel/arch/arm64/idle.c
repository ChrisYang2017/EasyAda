
#include <core/dprintf.h>

#include <arch/idle.h>
#include <arch/cpu.h>

void __attribute__((section(".idle"))) idle(void)
{
	while (1) {
		;
	}
}


#include "idle.h"
#include "cpu.h"
#include "dprintf.h"
void __attribute__((section(".idle"))) idle(void)
{
	while (1) {
		;
	}
}

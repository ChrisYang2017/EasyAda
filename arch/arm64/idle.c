
#include <core/dprintf.h>

#include "idle.h"
#include "cpu.h"

void __attribute__((section(".idle"))) idle(void)
{
	while (1) {
		;
	}
}

#include <core/dprintf.h>
#include <stdlib/halt.h>

void halt(void)
{
	dprintf("oops: system will be halt permanently!\n");

	while (1) {
		;
	}
}

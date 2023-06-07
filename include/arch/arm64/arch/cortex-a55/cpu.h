#ifndef CORTEX_A55_CPU_H
#define CORTEX_A55_CPU_H
#include <arch/armv8-a/scr.h>

static inline unsigned int current_cpu(void)
{
	word_t mpidr = scr_read_MPIDR();
	return (mpidr & 0xff00) >> 8;
}

void cpu_init(void);

#endif

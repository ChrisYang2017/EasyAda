#ifndef TIMER_H
#define TIMER_H

#include <arch/cortex-a55/cpu.h>
#include <plat/config.h>
#include "stdlib/assert.h"
#include <arch/cortex-a55/timers.h>

typedef struct ti__time {
	unsigned long time;
} time_t;

typedef struct time_data_t {
	time_t boottime;
	unsigned int countdown;
} time_data_t;

extern time_data_t time_datas[];

void timer_datas_init(unsigned int core);
void timer_handler(void);
void timer_next(unsigned int us);

static inline time_data_t *get_time_data(unsigned int core)
{
	assert(core < CONFIG_SMP_CORES);
	return time_datas + core;
	;
}

static inline time_t timer_current(void)
{
	unsigned int core = current_cpu();
	return get_time_data(core)->boottime;
}
static inline int timer_expired(time_t t, unsigned int core)
{
	return (t.time <= get_time_data(core)->boottime.time);
}
#endif

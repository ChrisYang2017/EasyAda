#ifndef FAULT_H
#define FAULT_H

#include <uapi/fault.h>

void fault_callback(void *task, unsigned result);
void fault_report(void *_task, int type, unsigned long info0,
		  unsigned long info1);
void hardfault_handler(int type, unsigned long status, unsigned long addr);

#endif

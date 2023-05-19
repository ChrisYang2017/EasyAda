#ifndef SYSCALL_H
#define SYSCALL_H

#include <task.h>
#include "context.h"
void syscall_handler(context_t *context);
#endif

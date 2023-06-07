#ifndef SYSCALL_H
#define SYSCALL_H

#include <core/task.h>
#include <arch/armv8-a/context.h>
void syscall_handler(context_t *context);
#endif

#ifndef STDDEF_H
#define STDDEF_H

typedef unsigned int size_t;

#ifndef bool
#define true (1)
#define false (0)
typedef char bool;
#endif

#ifdef offsetof
#undef offsetof
#endif
#define offsetof(a, b) ((unsigned long)(&(((a *)(0))->b)))

#ifndef NULL
#define NULL ((void *)0)
#endif
#endif

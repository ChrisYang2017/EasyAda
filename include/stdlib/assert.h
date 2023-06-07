#ifndef STDLIB_ASSERT_H
#define STDLIB_ASSERT_H

#include <plat/config.h>
#include <core/dprintf.h>

#ifdef CONFIG_DEBUG

#ifdef assert
#undef assert
#endif

#define assert(x)                                                             \
	do {                                                                  \
		if (!(x)) {                                                   \
			dprintf(#x " failed at %s.%d\n", __FILE__, __LINE__); \
			while (1)                                             \
				;                                             \
		}                                                             \
	} while (0)

#else
#define assert(x)
#endif

#define assert_param(x) assert(x)

#endif

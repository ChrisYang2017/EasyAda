#ifndef LIMITS_H
#define LIMITS_H

#include <plat/config.h>

#ifdef CONFIG_ARCH_32

#define INT_MAX (2147483647)
#define INT_MIN (-2147483648)

#define WORD_BITS (32)
#define WORD_SHIFT (5)

#else // CONFIG_ARCH_64

#define INT_MAX (2147483647)
#define INT_MIN (-2147483648)

#define WORD_BITS (64)
#define WORD_SHIFT (6)

#endif // CONFIG_ARCH_32

#endif

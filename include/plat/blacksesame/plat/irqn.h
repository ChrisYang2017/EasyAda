#ifndef __IRQN_H__
#define __IRQN_H__

enum exception_numbers {
    IRQN_SGI0  = 0,
    IRQN_SGI1  = 1,
    IRQN_SGI2  = 2,
    IRQN_SGI3  = 3,
    IRQN_SGI4  = 4,
    IRQN_SGI5  = 5,
    IRQN_SGI6  = 6,
    IRQN_SGI7  = 7,
    IRQN_SGI8  = 8,
    IRQN_SGI9  = 9,
    IRQN_SGI10 = 10,
    IRQN_SGI11 = 11,
    IRQN_SGI12 = 12,
    IRQN_SGI13 = 13,
    IRQN_SGI14 = 14,
    IRQN_SGI15 = 15,

    IRQN_TIMER0 = 30,
    IRQN_UART13 = 33,
    IRQN_COUNT,
};

#endif

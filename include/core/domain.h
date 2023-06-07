#ifndef DOMAIN_H
#define DOMAIN_H

#include <plat/config.h>

typedef unsigned short dom_t;

typedef struct dschedule {
	dom_t domainId;
	unsigned int timeLength;
} dschedule_t;

extern const dschedule_t domSchedule[];
extern dom_t domScheduleLength;
extern dom_t curDomainId;
extern unsigned int curDomainTime;

void deductCurDomainTime(int offset);

void domain_init(unsigned int dom_id);

unsigned int getCurDomainId(void);

unsigned int getCurDomainTime(void);

#endif

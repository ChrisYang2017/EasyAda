#ifndef __UAPI_BOOTINFO_H__
#define __UAPI_BOOTINFO_H__
#include "caps/capability.h"
#include "stdlib/stdint.h"

#define MAX_RAM_INFO 16
#define FLAG_RAM_USER 0x0UL
#define FLAG_RAM_KERNEL 0x1UL
#define FLAG_RAM_KDEV 0x2UL

typedef struct region {
	uint64_t pbase;
	uint64_t vbase;
	uint64_t size;
	unsigned int directmap;
} region_t;

static inline void region_init(region_t *r, uint64_t pbase, uint64_t vbase,
			       uint64_t size)
{
	r->pbase = pbase;
	r->vbase = vbase;
	r->size = size;
}
typedef struct boot_info {
	void *ipcbuffer;
	unsigned int ipcbufferlen;

	void *stack;
	unsigned int stacklen;

	unsigned int guardlen;
	unsigned int guard;
	unsigned int radix;
	unsigned int freeindex;
	capability_t *cspace;

	const unsigned int *caps_size;

	struct {
		unsigned long long vbase;
		int size;
		int flag;
	} initsect[MAX_RAM_INFO];

} bootinfo_t;
#endif

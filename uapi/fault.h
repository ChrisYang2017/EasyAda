#ifndef __UAPI_FAULT_H__
#define __UAPI_FAULT_H__

enum fault_type {
	FAULT_INS,
	FAULT_DATA,
	FAULT_FPU,
	FAULT_CHILD_EXIT,
	FAULT_UNRECOVERY
};

typedef struct fault_backup {
	unsigned long retcode;
	unsigned long cptr;
	unsigned long tag;
	unsigned long msgs[3];
} fault_backup_t;

#endif

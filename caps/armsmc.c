#include <core/schedule.h>
#include <core/task.h>

#include <caps/capability.h>

#include <uapi/errors.h>
#include <uapi/ipcbuffer.h>

void cap_armsmc_dispatcher(capability_t *cap, unsigned long tag,
			   unsigned long m0, unsigned long m1)
{
	(void)cap;
	(void)tag;
	(void)m0;
	(void)m1;
}

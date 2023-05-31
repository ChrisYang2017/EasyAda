#include <core/schedule.h>

#include <caps/mutex.h>

#include <uapi/errors.h>
#include <uapi/ipcops.h>

static inline void cap_mutex_set_obj(capability_t *cap, mutex_t *obj)
{
	cap_set_long_info(cap, (unsigned long)obj);
}

void cap_mutex_init(capability_t *cap, mutex_t *obj)
{
	mutex_get(obj);
	cap_basic_init(cap, CAP_MUTEX);
	cap_mutex_set_obj(cap, obj);
}

void cap_mutex_dispatcher(capability_t *cap, unsigned long tag,
			  unsigned long m0, unsigned long m1, unsigned long m2,
			  unsigned long m3, unsigned long m4, unsigned long m5)
{
	mutex_t *mutex = cap_mutex_get_obj(cap);
	switch (msgtag_get_op(tag)) {
	case CAP_MUTEX_OP_LOCK:
		mutex_lock(mutex);
		break;

	case CAP_MUTEX_OP_UNLOCK:
		mutex_unlock(mutex);
		break;

	case CAP_MUTEX_OP_TRYLOCK:
		task_set_retcode(current(), mutex_trylock(mutex));
		break;

	case CAP_MUTEX_OP_OWNER:
		(*(cptr_t *)m0) = mutex_owner(mutex);
		task_set_retcode(current(), 0);
		break;

	case CAP_MUTEX_OP_DESTROY:
		task_set_retcode(current(), mutex_destroy(cap, mutex));
		break;

	default:
		task_set_retcode(current(), ERR_TO_RETCODE(-ENOSYS));
		break;
	}
}

#ifndef MUTEX_H
#define MUTEX_H

#include <core/object.h>
#include <core/task.h>

#include <stdlib/stdint.h>
#include <tools/list.h>


typedef struct mutex {
	atomic_t lock;
	list_t wait_list;
	tcb_t *owner;
	list_t ownerlist;
	int maxsem;
	object_t obj;
} DEFAULT_ALINMENT mutex_t;

static inline void mutex_get(mutex_t *mutex)
{
	object_get(&mutex->obj);
}

static inline void mutex_put(mutex_t *mutex)
{
	object_put(&mutex->obj, offset_of(mutex_t, obj), sizeof(mutex_t));
}

void mutex_init(mutex_t *mutex, int sema);
void mutex_lock(mutex_t *mutex);
void mutex_unlock(mutex_t *mutex);
int mutex_trylock(mutex_t *mutex);
cptr_t mutex_owner(mutex_t *mutex);
unsigned long mutex_destroy(capability_t *cap, mutex_t *mutex);

#endif

/* The place of owners and contexts on the build machine: a mutex, malloc(), a struct. MIT licence. */
#ifndef OWNER_PLACE_H
#define OWNER_PLACE_H
#include <pthread.h>
#include <stdlib.h>
#include "owner_core.h"
struct Task { struct TaskContextNode *context; ULONG id; };
struct OwnerPlace { struct OwnerTable table; pthread_mutex_t lock; long blocks; long fail; };
#define PLACE_TABLE(op)         (&(op)->table)
#define PLACE_CONTEXT(op, me)   ((me)->context)
#define PLACE_TASKID(task)      ((task)->id)
extern __thread int locked;     /* a second lock, or a call with the lock held, is an error */
void bad(const char *what, int line);
static inline void place_Lock(struct OwnerPlace *op) { if (locked) bad("lock taken twice", __LINE__); pthread_mutex_lock(&op->lock); locked = 1; }
static inline void place_Unlock(struct OwnerPlace *op) { locked = 0; pthread_mutex_unlock(&op->lock); }
static inline void *place_Alloc(struct OwnerPlace *op, size_t size)
{
    if (locked) bad("allocates with the lock", __LINE__);
    if (__atomic_load_n(&op->fail, __ATOMIC_RELAXED) && __atomic_sub_fetch(&op->fail, 1, __ATOMIC_RELAXED) == 0) return NULL;
    __atomic_add_fetch(&op->blocks, 1, __ATOMIC_RELAXED); return calloc(1, size);
}
static inline void place_Free(struct OwnerPlace *op, void *m, size_t size)
{
    if (locked) bad("frees with the lock", __LINE__);
    __atomic_sub_fetch(&op->blocks, 1, __ATOMIC_RELAXED); free(m);
}
#endif

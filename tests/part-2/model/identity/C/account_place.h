/* the account's own lock on the build machine. Whoever has it may take that of life.c, never the other way round: checked */
#include <pthread.h>
extern struct OwnerPlace place; extern __thread int locked; static struct OwnerPlace *const place_ = &place; static pthread_mutex_t acc_ = PTHREAD_MUTEX_INITIALIZER; static __thread int acc_locked;
static inline void acc_Lock(struct OwnerPlace *op) { if (locked || acc_locked) bad("the account's lock inside another", __LINE__); pthread_mutex_lock(&acc_); acc_locked = 1; }
static inline void acc_Unlock(struct OwnerPlace *op) { acc_locked = 0; pthread_mutex_unlock(&acc_); }

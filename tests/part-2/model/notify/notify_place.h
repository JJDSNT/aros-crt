/* Host place for rom/task/notify_core.c (patches/part-2/experiments). MIT licence */
#include <stddef.h>
#include <pthread.h>
#include "tiny.h"
struct Task { pthread_cond_t c; int signal; };
extern __thread struct Task *me_; extern pthread_mutex_t big_;
void call_(struct MinNode *hook, struct Task *about, APTR msg);
#define NP_Lock(p) pthread_mutex_lock(&big_)
#define NP_Unlock(p) pthread_mutex_unlock(&big_)
#define NP_Me() me_
#define NP_Clear() (me_->signal = 0)
#define NP_Wake(t) ((t)->signal = 1, pthread_cond_signal(&(t)->c))
#define NP_Wait() do { pthread_mutex_lock(&big_); while (!me_->signal) pthread_cond_wait(&me_->c, &big_); pthread_mutex_unlock(&big_); } while (0)
#define NP_Call(h, t, m) call_(h, t, m)

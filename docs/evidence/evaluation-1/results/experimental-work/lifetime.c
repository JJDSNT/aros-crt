#define _POSIX_C_SOURCE 200809L
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* Abstract lifetime mechanisms, NOT compiled AROS code. */
typedef struct Object { unsigned refs; int value; } Object;
static Object *make(void) { Object *p = malloc(sizeof *p); if (!p) exit(3); *p=(Object){1,42}; return p; }
static void drop(Object *p) { if (!--p->refs) free(p); }
static pthread_mutex_t lock=PTHREAD_MUTEX_INITIALIZER;
static pthread_barrier_t looked, removed;
static Object *slot;
static int fixed;
static void barrier(pthread_barrier_t *b) { int n=pthread_barrier_wait(b); if(n && n!=PTHREAD_BARRIER_SERIAL_THREAD) exit(4); }
static void *reader(void *unused) {
    (void)unused;
    pthread_mutex_lock(&lock);
    Object *p=slot;
    if(fixed) ++p->refs;
    pthread_mutex_unlock(&lock);
    barrier(&looked); barrier(&removed);
    volatile int value=p->value; /* bad: lookup lock did not pin p */
    if(value!=42) exit(5);
    if(fixed) drop(p);
    return NULL;
}
static int lookup(void) {
    pthread_t t;
    slot=make();
    pthread_barrier_init(&looked,NULL,2); pthread_barrier_init(&removed,NULL,2);
    if(pthread_create(&t,NULL,reader,NULL)) return 4;
    barrier(&looked);
    pthread_mutex_lock(&lock); Object *p=slot; slot=NULL; drop(p); pthread_mutex_unlock(&lock);
    barrier(&removed); pthread_join(t,NULL);
    pthread_barrier_destroy(&looked); pthread_barrier_destroy(&removed);
    return 0;
}
static int owner(void) {
    Object *base=make(), *worker=base;
    if(fixed) ++worker->refs;
    drop(base);
    volatile int value=worker->value;
    if(value!=42) return 5;
    if(fixed) drop(worker);
    return 0;
}
static int identity(void) {
    /* Force address reuse without relying on the host allocator. */
    struct Cell { unsigned generation; int live, program; } cell={1,1,7};
    struct Cell *saved=&cell;
    unsigned saved_generation=cell.generation;
    cell.live=0; cell.generation++; cell.live=1; cell.program=8;
    int accepted=saved==&cell && cell.live;
    if(fixed) accepted=accepted && saved_generation==cell.generation;
    if(accepted && saved->program!=7) { puts("detected wrong program accepted after address reuse"); return 2; }
    return 0;
}
static int callback(void) {
    /* A token models code residency; no call through an invalid C pointer. */
    unsigned active=0; int registered=1, loaded=1, saved=registered;
    if(fixed && saved) ++active; /* pin at snapshot */
    registered=0; if(!active) loaded=0; /* concurrent unregister/unload */
    if(saved && !loaded) { puts("detected callback would enter unloaded code"); return 2; }
    if(fixed) { --active; if(!active && !registered) loaded=0; }
    return loaded ? 5 : 0;
}
static int nested(void) {
    /* malloc.c context selection: (task, return address), one task slot.
       Opening outer -> inner -> closing inner -> opening outer again. */
    int outer=1, inner=2, later=3;
    int *taskslot=&outer, *saved=taskslot;
    taskslot=&inner; /* different pr_ReturnAddr creates a fresh context */
    taskslot=fixed ? saved : NULL; /* last inner close clears current slot */
    int *chosen=taskslot ? taskslot : &later;
    if(chosen!=&outer) { puts("detected outer program split across pools after nested run"); return 2; }
    return 0;
}
int main(int argc,char **argv) {
    if(argc!=3) return 3;
    fixed=!strcmp(argv[2],"fixed");
    int r=!strcmp(argv[1],"lookup") ? lookup() : !strcmp(argv[1],"owner") ? owner() : !strcmp(argv[1],"identity") ? identity() : !strcmp(argv[1],"callback") ? callback() : !strcmp(argv[1],"nested") ? nested() : 3;
    if(!r) puts("PASS");
    return r;
}
